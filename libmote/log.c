/*
 * MoTE, *the* modal text editor.
 *
 * Copyright (C) 2026- Vladislav Kurbakov <heaprot@undecla.red>
 *
 * SPDX-License-Identifier: AGPL-3.0-or-later
 *
 * This source file is part of Mote, a piece of free-as-in-freedom software.
 * Permission to redistribute and modify it is granted under the terms of the
 * GNU Affero General Public License, version 3 or any subsequent version
 * published by the Free Software Foundation.
 *
 * Native plugins linking libmote fall under the "combined work" as per FSF, so
 * be sure to publish the source when distributing such a plugin.
 *
 * No warranty is provided, including any implied warranty of "MERCHANTABILITY"
 * or "FITNESS FOR A PARTICULAR PURPOSE," hear that? An editor dismantling its
 * own premise! *Allegedly* you won't regret, but it's not something I'd bet my
 * entire savings on. Also, you don't pay me, and it's not like I expect you to.
 *
 * The full text of the license can be found in the "LICENSE" file, along with
 * all the legal disclaimers and other stuff you won't read.
 *
 * Enjoy!
 */

#include "mote/allocator.h"
#include <mote/annotations.h>
#include <mote/arena.h>
#include <mote/iter.h>
#include <mote/list.h>
#include <mote/log.h>
#include <mote/mem.h>
#include <mote/spinlock.h>

#include <assert.h>
#include <errno.h>
#include <stdarg.h>
#include <string.h>
#include <time.h>

bool log_init(
    log* self,
    arena* memory)
{
    assert(self);
    assert(memory && memory->mem.addr);
    memset(self, 0, sizeof(log));
    self->memory = memory;
    return true;
}

u16 log_mkthread(
    log* self,
    const char* restrict name)
{
    assert(alignmentof(log_pageh) == alignmentof(log_thread));
    assert(self && self->memory && self->memory->mem.addr);
    assert(name && name[0]);

    spinlock_lock(&self->lock);

    struct
    {
        log self;
        arena memory;
        struct
        {
            bool reset;
            log_pageh state;
        } page;
    } old =
    {
        .self = *self,
        .memory = *self->memory,
        .page = { .state = {{0}}, .reset = false },
    };

    arena* memory = self->memory;
    void* base = memory->mem.ptr;

    allocator a = arena_allocator(memory);

    const u8 page_size = self->config.page_size ? self->config.page_size : 16;

    log_pageh* page = 0;
    do
    {
        dlist32h* last = dlist32_last(base, &self->pages);
        bool need_page = !last;
        if (!need_page)
        {
            page = containerof(last, log_pageh, pages);
            need_page = page->capacity <= page->size;
            if (!need_page)
                break;
        }
        allocation pagea = allocate(
            &a, alignmentof(log_pageh), 1,
            sizeof(log_pageh) + sizeof(log_thread) * page_size);
        if (allocation_failed(&pagea))
        {
            if (pagea.data.error == allocerror_oom)
                errno = ENOBUFS;
            goto fail;
        }
        page = pagea.data.ptr;
        memset(page, 0, sizeof(log_pageh));
        page->capacity = page_size;
        dlist32_append(base, &self->pages, &page->pages);
        ++self->size.pages;
    }
    while (0);

    old.page.state = *page;
    old.page.reset = true;

    log_thread* thread =
        (log_thread*)((uaddr)page + sizeof(log_pageh))
        + page->size++;
    memset(thread, 0, sizeof(log_thread));

    if (!arena_align(memory, alignmentof(u32)))
    {
        errno = ENOBUFS;
        goto fail;
    }

    uaddr name_addr = (uaddr)arena_top(self->memory);
    usize name_size = strlen(name) + 1;
    if (arena_writer()->write(memory, name, name_size) < name_size)
    {
        errno = ENOBUFS;
        goto fail;
    }

    thread->name =
        (name_addr - alignaddr((usize)base, alignmentof(u32)))
        / alignmentof(u32);

    spinlock_unlock(&self->lock);
    return ++self->size.threads;

fail:
    if (old.page.reset)
        *page = old.page.state;
    *self->memory = old.memory;
    *self = old.self;
    spinlock_unlock(&self->lock);
    return 0;
}

static inline log_thread* get_thread(
    const log* self,
    u16 tag)
{
    assert(self);
    if (!tag)
        return 0;
    void* base = self->memory->mem.ptr;
    dlist32h* page_node = dlist32_first(base, &self->pages);
    for (
        u32 total = 0, next = 0;
        page_node; page_node = dlist32h_next(base, page_node), total = next)
    {
        log_pageh* page = containerof(page_node, log_pageh, pages);
        next += page->size;
        if (next < tag)
            continue;
        return (log_thread*)((uaddr)page + sizeof(log_pageh)) + (tag - total);
    }
    return 0;
}

const log_thread* log_get_thread(
    const log* self,
    u16 tag)
{
    return get_thread(self, tag);
}

static inline log_entryh* get_entry(
    const log* self,
    u32 id)
{
    return containerof(
        list32h_at(self->memory->mem.ptr, id), log_entryh, entries);
}

const log_entryh* log_get_entry(
    const log* self,
    u32 id)
{
    return get_entry(self, id);
}

static inline log_frame* get_frame(
    const log* self,
    u32 id)
{
    return containerof(
        list32h_at(self->memory->mem.ptr, id), log_frame, frames);
}

const log_frame* log_get_frame(
    const log* self,
    u32 id)
{
    return get_frame(self, id);
}

const char* log_thread_name(
    const log* self,
    const dlist32* thread_)
{
    log_thread* thread = containerof(thread_, log_thread, frames);
    if (!thread)
        return thread_ ? "<unknown>" : "<default>";
    uaddr addr = alignaddr(self->memory->mem.addr, alignmentof(u32))
                 + thread->name * alignmentof(u32);
    return (const char*)addr;
}

struct log_thread_size log_thread_size(
    const log* self,
    const dlist32* thread_)
{
    log_thread* thread = containerof(thread_, log_thread, frames);
    if (!thread)
        return (struct log_thread_size){0};
    return thread->size;
}

static always_inline i32 log_generic_write(
    log* self,
    log_level level,
    const u16* tags,
    i32 (*const write)(
        arena*,
        const char* restrict,
        void*),
    const char* restrict data,
    void* extra,
    bool lock)
{
    assert(self);
    assert(ll_trace <= level && level <= ll_error);

    if (lock)
        spinlock_lock(&self->lock);

    struct timespec now;
    clock_gettime(self->config.clock, &now);

    arena* memory = self->memory;
    void* base = memory->mem.ptr;
    allocator a = arena_allocator(memory);

    struct
    {
        log self;
        arena memory;
    } old =
    {
        .self = *self,
        .memory = *memory,
    };

    usize tags_n = 0;
    if (tags)
    {
        for (usize i = 0; tags[i]; ++i)
            tags_n += tags[i] <= self->size.threads;
    }

    allocation framesa = alloc(&a, log_frame, tags_n);
    if (tags_n && allocation_failed(&framesa))
    {
        if (framesa.data.error == allocerror_oom)
            errno = ENOBUFS;
        goto fail;
    }
    log_frame* frames = framesa.data.ptr;

    allocation entrya = alloc(&a, log_entryh);
    if (allocation_failed(&entrya))
    {
        errno = ENOBUFS;
        goto fail;
    }
    log_entryh* entry = entrya.data.ptr;
    memset(entry, 0, sizeof(log_entryh));

    i32 wrote = write(memory, data, extra);
    if (wrote < 0)
    {
        errno = ENOBUFS;
        goto fail;
    }

    usize entryi =
        alignaddr((uaddr)entry, alignmentof(log_entryh))
        - alignaddr((uaddr)base, alignmentof(log_entryh));
    entryi /= alignmentof(u32);
    entryi += 1;

    for (usize ti = 0, fi = 0; fi < tags_n && tags[ti]; ++ti)
    {
        if (self->size.threads < tags[ti])
            continue;
        log_thread* thread = get_thread(self, tags[ti]);
        log_frame* frame = frames + fi++;

        thread->size.bytes += wrote;
        ++thread->size.entries;

        frame->entry = entryi;
        dlist32_append(base, &thread->frames, &frame->frames);
    }

    entry->at = now;
    entry->size = wrote;
    entry->level = level;

    dlist32_append(base, &self->entries, &entry->entries);
    self->size.bytes += wrote;
    ++self->size.entries;

    if (0)
    {
fail:
        *self = old.self;
        *memory = old.memory;
        wrote = -1;
    }

    if (lock)
        spinlock_unlock(&self->lock);
    return wrote;
}

static inline i32 log_write_writefn(
    arena* memory,
    const char* restrict data,
    void* extra)
{
    return arena_writer()->write(memory, data, *(u32*)extra);
}

i32 log_write(
    log* self,
    log_level level,
    const u16* tags,
    const char* restrict data,
    i32 size)
{
    return log_generic_write(
        self, level, tags, log_write_writefn, data, &size, true);
}

static inline i32 log_vprintf_writefn(
    arena* memory,
    const char* restrict fmt,
    void* extra)
{
    return arena_writer()->vprintf(memory, fmt, *(va_list*)extra);
}

i32 log_vprintf(
    log* self,
    log_level level,
    const u16* tags,
    const char* restrict fmt,
    va_list arg)
{
    va_list argcopy;
    va_copy(argcopy, arg);
    i32 wrote = log_generic_write(
        self, level, tags, log_vprintf_writefn, fmt, &argcopy, true);
    va_end(argcopy);
    return wrote;
}

i32 log_printf(
    log* self,
    log_level level,
    const u16* tags,
    const char* restrict fmt,
    ...)
{
    va_list arg;
    va_start(arg, fmt);
    i32 wrote = log_generic_write(
        self, level, tags, log_vprintf_writefn, fmt, &arg, true);
    va_end(arg);
    return wrote;
}

log_builder log_build(
    log* self,
    log_level level,
    const u16* tags)
{
    assert(self);
    assert(ll_trace <= level && level <= ll_error);

    struct timespec now;
    clock_gettime(self->config.clock, &now);

    log_builder builder = { .log = self, .entry = 0 };
    arena* memory = self->memory;
    void* base = memory->mem.ptr;
    allocator a = arena_allocator(memory);

    const struct
    {
        log self;
        arena memory;
    } old =
    {
        .self = *self,
        .memory = *memory,
    };

    u32 tags_n = 0;
    if (tags)
    {
        for (u32 i = 0; tags[i]; ++i)
            tags_n += tags[i] <= self->size.threads;
    }

    allocation framesa = alloc(&a, log_frame, tags_n);
    if (tags_n && allocation_failed(&framesa))
    {
        if (framesa.data.error == allocerror_oom)
            errno = ENOBUFS;
        goto fail;
    }
    log_frame* frames = framesa.data.ptr;

    allocation entrya = alloc(&a, log_entryh);
    if (allocation_failed(&entrya))
    {
        if (framesa.data.error == allocerror_oom)
            errno = ENOBUFS;
        goto fail;
    }
    log_entryh* entry = entrya.data.ptr;

    usize entryi =
        alignaddr((uaddr)entry, alignmentof(log_entryh))
        - alignaddr((uaddr)base, alignmentof(log_entryh));
    entryi /= alignmentof(u32);
    entryi += 1;

    for (usize ti = 0, fi = 0; fi < tags_n && tags[ti]; ++ti)
    {
        if (self->size.threads < tags[ti])
            continue;
        log_thread* thread = get_thread(self, ti);
        log_frame* frame = frames + fi++;

        thread->size.bytes = 0;
        ++thread->size.entries;

        frame->entry = entryi;
        dlist32_append(base, &thread->frames, &frame->frames);
    }

    entry->at = now;
    entry->size = 0;
    entry->level = level;

    builder.entry = entry;

    dlist32_append(base, &self->entries, &entry->entries);
    self->size.bytes += 0;
    ++self->size.entries;

    if (0)
    {
fail:
        *self = old.self;
        *memory = old.memory;
    }

    return builder;
}

const char* log_entry_data(const log_entryh* entry)
{
    assert(alignptr(entry, alignmentof(u32)) == entry);
    return entry ? (void*)((uaddr)entry + sizeof(log_entryh)) : 0;
}

const char* log_frame_data(
    const log* log,
    const log_frame* frame)
{
    if (!frame)
        return 0;
    log_entryh* entry = containerof(
        list32h_at(log->memory->mem.ptr, frame->entry),
        log_entryh,
        entries);
    return log_entry_data(entry);
}

static i32 log_writer_write(
    void* self_,
    const char* restrict data,
    i32 size)
{
    struct log_writer* self = self_;
    return log_write(self->log, self->level, self->tags, data, size);
}

static i32 log_writer_vprintf(
    void* self_,
    const char* restrict fmt,
    va_list arg)
{
    struct log_writer* self = self_;
    return log_vprintf(self->log, self->level, self->tags, fmt, arg);
}

const writer* log_writer(void)
{
    static const writer vt =
    { .write   = log_writer_write,
      .vprintf = log_writer_vprintf };
    return &vt;
}

static i32 log_builder_writer_generic_write(
    log_builder* self,
    i32 (*const write)(
        arena*,
        const char* restrict,
        void*),
    const char* restrict data,
    void* extra,
    bool denull)
{
    assert(self);
    assert(self->entry);
    assert(self->log);
    assert(data);

    i32 wrote = write(self->log->memory, data, extra);
    if (wrote < 0)
        goto fail;

    for (usize i = 0; self->tags && self->tags[i]; ++i)
    {
        if (self->log->size.threads < self->tags[i])
            continue;
        get_thread(self->log, self->tags[i])->size.bytes += wrote;
    }

    self->entry->size += wrote;
    if (0)
    {
fail:
        errno = ENOBUFS;
    }
    return wrote;
}

static i32 log_builder_writer_write(
    void* self_,
    const char* restrict data,
    i32 size)
{
    log_builder* self = self_;
    return log_builder_writer_generic_write(self, log_write_writefn, data, &size, false);
}

static i32 log_builder_writer_vprintf(
    void* self_,
    const char* restrict fmt,
    va_list arg)
{
    log_builder* self = self_;
    va_list argcopy;
    va_copy(argcopy, arg);
    i32 wrote = log_builder_writer_generic_write(self, log_vprintf_writefn, fmt, &argcopy, true);
    va_end(argcopy);
    return wrote;
}

const writer* log_builder_writer(void)
{
    static const writer vt =
    { .write = log_builder_writer_write,
      .vprintf = log_builder_writer_vprintf };
    return &vt;
}

i32 log_builder_write(
    log_builder* self,
    const char* restrict data,
    i32 size)
{
    assert(0 <= size);
    return log_builder_writer_write(self, data, size);
}

i32 log_builder_vprintf(
    log_builder* self,
    const char* restrict fmt,
    va_list arg)
{
    return log_builder_writer_vprintf(self, fmt, arg);
}

i32 log_builder_printf(
    log_builder* self,
    const char* restrict fmt,
    ...)
{
    va_list arg;
    va_start(arg, fmt);
    i32 wrote = log_builder_writer_vprintf(self, fmt, arg);
    va_end(arg);
    return wrote;
}

usize log_iter_advance(
    void* it_,
    usize steps)
{
    if (!it_ || !steps)
        return 0;

    log_it* it = it_;

    listh_it lit = dlisth_mkiter(
        it->base, &it->h->entries, list_size_32, it->dir);
    usize traversed = iter_advance(listh_iter(), &lit, steps);
    it->h = containerof(lit.h, log_entryh, entries);
    return traversed;
}

bool log_iter_done(const void* it_)
{
    const log_it* it = it_;
    return !it || !it->h;
}

void log_iter_peek(
    const void* it_,
    void* out_)
{
    assert(out_);
    const log_it* it = it_;
    void** out = out_;
    *out = it->h;
}

const iter* log_iter(void)
{
    static const iter vt =
    { .advance = log_iter_advance,
      .peek = log_iter_peek,
      .done = log_iter_done };
    return &vt;
}

log_it log_mkiter(
    const log* log,
    dlist_direction dir)
{
    assert(log && log->memory && log->memory->mem.addr);
    assert(dir == !!dir);

    const void* base = log->memory->mem.ptr;
    log_entryh* h = containerof(
        dlist32_first(base, &log->entries), log_entryh, entries);

    return (log_it){ .base = base, .dir = dir, .h = h };
}

usize log_thread_iter_advance(
    void* it_,
    usize steps)
{
    if (!it_ || !steps)
        return 0;

    log_thread_it* it = it_;
    listh_it lit = dlisth_mkiter(it->base, &it->frame, list_size_32, it->dir);
    usize traversed = iter_advance(listh_iter(), &lit, steps);
    it->frame = containerof(lit.h, log_frame, frames);
    return traversed;
}

bool log_thread_iter_done(const void* it_)
{
    const log_thread_it* it = it_;
    return !it || !it->frame;
}

void log_thread_iter_peek(
    const void* it_,
    void* out_)
{
    assert(out_);
    const log_thread_it* it = it_;
    void** out = out_;

    assert(it->frame->entry);
    log_entryh* h = containerof(
        list32h_at(it->base, it->frame->entry), log_entryh, entries);
    *out = h;
}

const iter* log_thread_iter(void)
{
    static const iter vt =
    { .advance = log_thread_iter_advance,
      .peek = log_thread_iter_peek,
      .done = log_thread_iter_done };
    return &vt;
}

log_thread_it log_thread_mkiter(
    const log* log,
    u16 tag,
    dlist_direction dir)
{
    assert(log && log->memory && log->memory->mem.addr);
    assert(dir == !!dir);

    log_thread* thread = get_thread(log, tag);
    if (!thread)
        return (log_thread_it){0};

    const void* base = log->memory->mem.ptr;
    log_frame* frame = containerof(
        list32h_at(base, !dir ? thread->frames.first : thread->frames.last),
        log_frame, frames);
    return (log_thread_it){ .base = base, .dir = dir, .frame = frame };
}

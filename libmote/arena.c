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

#include <mote/allocator.h>
#include <mote/arena.h>
#include <mote/atomic.h>
#include <mote/bool.h>
#include <mote/int.h>
#include <mote/mem.h>
#include <mote/writer.h>

#include <assert.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static allocation arena_allocator_allocate(
    void* self_,
    u32 item_align,
    u32 item_size,
    usize n)
{
    arena* self = self_;
    if (!self || !item_size || !n)
        goto fail;

    uaddr addr = alignaddr(self->mem.addr + self->used, item_align);
    uaddr used = addr - self->mem.addr + item_size * n;

    if (!addr || self->capacity < used)
        goto fail;

    self->used = used;
    allocation a =
    { .data.ptr = (void*)addr,
      .item = { .align = item_align, .size = item_size, .n = n },
      .size = item_size * n };

    return a;
fail:
    return (allocation){0};
}

static allocation arena_allocator_allocate_atomic(
    void* self_,
    u32 item_align,
    u32 item_size,
    usize n,
    i32 retries)
{
    arena* self = self_;
    allocation a = {0};

    if (!self || !item_size || !n)
        goto terminate;


    uaddr old;
    uaddr addr = 0;
    uaddr used;

    for (; 0 <= retries; --retries)
    {
        old = self->used;
        addr = alignaddr(self->mem.addr + old, item_align);
        used = addr - self->mem.addr + item_size * n;

        if (!addr || self->capacity < used)
            goto terminate;
        if (atomic_isize_cas(&self->used, old, used))
            break;
    }

    if (retries < 0)
    {
        a.data.error = allocerror_retry;
        goto terminate;
    }

    a = (allocation)
    { .data.ptr = (void*)addr,
      .item = { .align = item_align, .size = item_size, .n = n },
      .size = item_size * n };

terminate:
    return a;
}

static void arena_allocator_deallocate(
    void* self,
    allocation* memory)
{
    (void)self, (void)memory;
}

allocator arena_allocator(arena* self)
{
    static const allocator_vt vt =
    { .allocate = arena_allocator_allocate,
      .allocate_atomic = arena_allocator_allocate_atomic,
      .deallocate = arena_allocator_deallocate };
    return (allocator){ .self = self, .vt = &vt };
}

arena* arena_align(
    arena* self,
    usize alignment)
{
    uaddr addr;
    if (!self || !(addr = alignaddr(self->mem.addr + self->used, alignment)))
        return 0;
    uaddr used = addr - self->mem.addr;
    bool overflow = self->capacity < used;
    self->used = overflow ? self->used : used;
    return overflow ? 0 : self;
}

void* arena_top(arena* self)
{
    return (void*)(self->mem.addr + self->used);
}

void arena_reset(arena* self)
{
    self->used = 0;
}

i32 arena_writer_write(
    void* self_,
    const char* restrict data,
    i32 size)
{
    arena* self = self_;
    assert(self);

    isize avail = self->capacity - self->used;
    avail = avail < 0 ? 0 : avail;
    size = avail < size ? avail : size;

    return memmove(arena_top(self), data, size) ? size : -1;
}

i32 arena_writer_vprintf(
    void* self_,
    const char* restrict fmt,
    va_list arg)
{
    arena* self = self_;
    assert(self);

    isize avail = self->capacity - self->used;
    avail = avail < 0 ? 0 : avail;

    i32 wrote = vsnprintf(arena_top(self), avail, fmt, arg);
    wrote = avail - 1 < wrote ? avail - 1 : wrote;
    self->used += wrote < 0 ? 0 : wrote;

    return wrote;
}

const writer* arena_writer(void)
{
    static const writer vt =
    { .write   = arena_writer_write,
      .vprintf = arena_writer_vprintf };
    return &vt;
}

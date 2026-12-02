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

#include "mote/fs.h"
#include <mote/annotations.h>
#include <mote/arena.h>
#include <mote/bool.h>
#include <mote/endian.h>
#include <mote/int.h>
#include <mote/mem.h>
#include <mote/terminfo.h>
#include <mote/writer.h>

#include <assert.h>
#include <limits.h>
#include <string.h>
#include <unistd.h>

static always_inline bool terminfo_wide_nums(const terminfo* self)
{
    const bool short_nums = self->canonical.magic == terminfo16_magic;
    const bool wide_nums  = self->canonical.magic == terminfo32_magic;
    assert(short_nums || wide_nums);
    return wide_nums;
}

bool terminfo_init(
    terminfo* self,
    const void* data)
{
    assert(self);

    if (!data)
        return false;

    memset(self, 0, sizeof(terminfo));

    const u16 magic = u16le_load(data);
    if (magic != terminfo16_magic && magic != terminfo32_magic)
        return false;

    self->canonical.magic = magic;

    const u8* cursor = data;

    self->data = cursor; cursor += 2;

    self->canonical.size.names = u16le_load(cursor); cursor += 2;
    self->canonical.size.bools = u16le_load(cursor); cursor += 2;
    self->canonical.size.nums  = u16le_load(cursor); cursor += 2;

    self->canonical.size.string.entries = u16le_load(cursor); cursor += 2;
    self->canonical.size.string.bytes   = u16le_load(cursor); cursor += 2;

    self->canonical.location.names = (void*)cursor;
    cursor += self->canonical.size.names;

    self->canonical.location.bools = (void*)cursor;
    cursor += self->canonical.size.bools + (self->canonical.size.bools & 1);

    self->canonical.location.nums = cursor;
    cursor += self->canonical.size.nums * (2 << terminfo_wide_nums(self));

    self->canonical.location.string.offsets = cursor;
    cursor += self->canonical.size.string.entries * 2;

    self->canonical.location.string.table = (void*)cursor;

    return true;
}

static bool terminfo_path_lookup_try(
    const char *prefix_,
    const char *name_,
    const usize name_len,
    arena* sink)
{
    assert(prefix_ && *prefix_);
    assert(name_);
    assert(sink);

    fspnode fsprefix = fspnode(prefix_);
    fspnode fsname = fspnode(name_, .size = name_len);

    const char *const *cursor = prefix;
    const writer* w = arena_writer();

    for (const char* part = *cursor; part; part = *++cursor)
    {
        const usize len = strlen(part);
        const bool first = cursor == prefix;
        if (w_printf(w, sink, first ? "%s" : "/%s", part) < len + !first)
            goto fail;
    }

    struct { arena sink; } old = { .sink = *sink };
    const usize sufsz = sizeof("/?/") - 1 + name_len;

    bool failed;

    failed =
        0
        || w_printf(w, sink, "/%c/%s", *name, name) < sufsz
        || w_write(w, sink, "", 1) < 1
        || access(sink->mem.ptr, R_OK);

    if (!failed)
        return true;

    *sink = old.sink;
    failed =
        0
        || w_printf(w, sink, "/%c/%s", *name, name) < sufsz
        || w_write(w, sink, "", 1) < 1
        || access(sink->mem.ptr, R_OK);

    if (!failed)
        return true;

fail:
    arena_reset(sink);
    return false;
}

bool terminfo_path_lookup(
    const char *restrict name,
    const terminfo_lookup_env* env,
    char* out,
    usize outsize)
{
    assert(name);
    assert(out);

    const usize name_len = strnlen(name, PATH_MAX);
    if (!name_len || outsize < name_len + 4)
        return false;

    if (name[0] == '.')
        return false;

    arena sink = arena(out, outsize);
    const writer* w = arena_writer();

    const char* prefix[3] = { env->terminfo, 0 };

    if (env->terminfo && terminfo_path_lookup_try(prefix, name, name_len, &sink))
        return true;

    prefix[0] = env->terminfo, prefix[1] = ".terminfo", prefix[2] = 0;
    if (env->home && terminfo_path_lookup_try(prefix, name, name_len, &sink))
        return true;

    bool default_visited = false;

    do
    {
        if (!env->terminfo_dirs)
            break;

        const char* end = env->terminfo_dirs + strlen(env->terminfo_dirs);
        const usize sufsz = sizeof("/?/") - 1 + name_len;

        for (const char* cursor = env->terminfo_dirs; cursor < end;)
        {
            const usize rem    = (usize)end - (usize)cursor;
            const char* colon  = memchr(cursor, ':', rem);
            const usize rootsz = colon ? (usize)colon - (usize)cursor : rem;



            const bool failed =
                0
                || w_write(w, &sink, cursor, rootsz) < rootsz
                || w_printf(w, &sink, "/%c/%s", *name, name) < sufsz
                || w_write(w, &sink, "", 1) <= 0
                || access(sink.mem.ptr, R_OK);

            if (!failed)
                return true;

            arena_reset(&sink);
            cursor = colon + 1;
        }
    }
    while (0);

    return false;
}

bool terminfo_getb(
    const terminfo* self,
    terminfo_bool key)
{
    assert(0 <= key && key < tib_n);

    if (!self || !self->data || self->canonical.size.bools <= key)
        return false;

    return self->canonical.location.bools[key] == 1;
}

i32 terminfo_getn(
    const terminfo* self,
    terminfo_num key)
{
    assert(0 <= key && key < tin_n);

    if (!self || !self->data || self->canonical.size.nums <= key)
        return terminfo_capability_absent;

    const bool wide = terminfo_wide_nums(self);
    const void* location =
        (const u8*)self->canonical.location.nums + (2 << wide) * key;
    return wide ? i32be_load(location) : i16be_load(location);
}

const char* terminfo_gets(
    const terminfo* self,
    terminfo_string key)
{
    assert(0 <= key && key < tis_n);

    if (!self || !self->data || self->canonical.size.string.entries <= key)
        return 0;

    const i16 offset = i16le_load(
        (const u8*)self->canonical.location.string.offsets + 2 * key);
    if (offset < 0)
        return 0;

    return self->canonical.location.string.table + offset;
}

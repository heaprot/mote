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

#include <mote/annotations.h>
#include <mote/bool.h>
#include <mote/fs.h>
#include <mote/int.h>
#include <mote/iter.h>
#include <mote/list.h>
#include <mote/mem.h>
#include <mote/reader.h>

#include <assert.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

fspnode fspnode_create(fspnode_create_options options)
{
    const char* data = options.data;
    const u16 size = options.size;

    return (fspnode)
           { .in.segments = {0}, .data = data,
             .size = !size ? -strnlen(data, PATH_MAX) : size };
}

static always_inline u16 fspnode_size(const fspnode* node)
{
    return !node ? 0 : node->size * (1 - (node->size < 0) * 2);
}

static always_inline u16 fspath_prepare_insert(
    const fspath* self,
    const fspnode* node)
{
    u16 size = fspnode_size(node);
    return size
           * (size <= SIZE_MAX - self->size.bytes)
           * (SIZE_MAX != self->size.segments)
           * !memchr(node->data, '/', size);
}

bool fspath_insert(
    fspath* self,
    fspnode* prev,
    fspnode* node)
{
    assert(self);

    if (!node)
        return false;

    u16 size = fspath_prepare_insert(self, node);

    if (!size)
        return false;

    dlist_insert(&self->segments, &prev->in.segments, &node->in.segments);
    self->size.segments += 1;
    self->size.bytes += size;

    return true;
}

bool fspath_prepend(
    fspath* self,
    fspnode* node)
{
    return fspath_insert(self, 0, node);
}

bool fspath_append(
    fspath* self,
    fspnode* node)
{
    return fspath_insert(self, 0, node);
}

fspnode* fspath_excise(
    fspath* self,
    fspnode* node)
{
    assert(self);

    if (!self->size.segments || !node)
        return 0;

    dlist_excise(&self->segments, &node->in.segments);
    self->size.segments -= 1;

    u16 size = fspnode_size(node);
    self->size.bytes = self->size.bytes < size ? 0 : self->size.bytes - size;

    return node;
}

fspnode* fspath_unprepend(fspath* self)
{
    assert(self);
    return fspath_excise(self, containerof(
        self->segments.first, fspnode, in.segments));
}

fspnode* fspath_unappend(fspath* self)
{
    assert(self);
    return fspath_excise(self, containerof(
        self->segments.last, fspnode, in.segments));
}

static usize fspath_iter_advance(
    void* it_,
    usize steps)
{
    fspath_it* it = it_;
    const iter* iter = listh_iter();
    listh_it liter = dlisth_mkiter(
        0, &it->node->in.segments, list_size_ptr, dlist_dir_forward);
    const usize traversed = iter_advance(iter, &liter, steps);
    it->node = !liter.h ? 0 : containerof(liter.h, fspnode, in.segments);
    return traversed;
}

static bool fspath_iter_done(const void* it_)
{
    const fspath_it* it = it_;
    return !it->node;
}

static void fspath_iter_peek(
    const void* it_,
    void* out_)
{
    const fspath_it* it = it_;
    fspnode** out = out_;
    *out = it->node;
}

fspath_it fspath_mkiter(const fspath* self)
{
    return (fspath_it)
           { .path = self,
             .node = containerof(self->segments.first, fspnode, in.segments) };
}

const iter* fspath_iter(void)
{
    static const iter vt =
    { .advance = fspath_iter_advance,
      .done = fspath_iter_done,
      .peek = fspath_iter_peek };
    return &vt;
}

i32 fspath_it_reader_read(
    void *restrict dest,
    void *restrict src,
    i32 size)
{
    assert(dest);
    assert(src);

    const iter* iter = fspath_iter();

    fspath_it* it = src;
    char* out = dest;

    if (!it->path->size.segments && it->path->absolute)
    {
        if (size < 1)
            goto nametoolong;
        *out = '/';
        return 1;
    }

    i32 written = 0;

    for (fspnode* node; iter_peek(iter, it, &node); iter_step(iter, it))
    {
        bool insert_slash =
            (written && node->in.segments.prev) ||
            (it->path->absolute && !node->in.segments.prev);

        u16 nodesz = fspnode_size(node);
        u16 reqsz = nodesz + insert_slash;
        i32 rem = size - written;

        if (rem < reqsz)
        {
            if (!written)
                goto nametoolong;
            break;
        }

        if (insert_slash)
            out[written++] = '/';

        memcpy(out, node->data, nodesz);
        written += nodesz;
    }

    return written;

nametoolong:
    errno = ENAMETOOLONG;
    return -1;
}

const reader* fspath_it_reader(void)
{
    static const reader vt = { .read = fspath_it_reader_read };
    return &vt;
}

void fspath_normalize(fspath* self)
{
    const iter* iter = fspath_iter();
    fspath_it it = fspath_mkiter(self);

    for (fspnode* node; iterate(iter, &it, &node);)
    {
        u16 size = fspnode_size(node);

        if (!size || (size == 1 && node->data[0] == '.'))
        {
            fspath_excise(self, node);
            continue;
        }

        if (size == 2 && !memcmp(node->data, "..", 2))
        {
            if (!node->in.segments.prev)
                continue;

            fspnode* prev = containerof(node->in.segments.prev, fspnode, in.segments);
            u16 prev_size = fspnode_size(prev);

            if (prev_size == 2 && !memcmp(node->data, "..", 2))
                continue;

            fspath_excise(self, node);
            fspath_excise(self, prev);
            continue;
        }
    }
}

typedef struct fspath_location
{
    i32 dir;
    char path[PATH_MAX];
} fspath_location;

typedef i32 fspath_op_fn(
    const fspath_location* path,
    va_list arg);

typedef i32 fspath_op_fn_2(
    const fspath_location* p1,
    const fspath_location* p2,
    va_list arg);

static always_inline bool fspath_locate(
    const fspath* self,
    fspath_location* out)
{
    errno = 0;

    out->dir = -1;
    out->path[0] = 0;

    static const u32 cap = PATH_MAX - 1;
    const iter* iter = fspath_iter();
    const reader* reader = fspath_it_reader();
    fspath_it it = fspath_mkiter(self);

    for (;;)
    {
        i32 partsz = r_read(reader, out->path, &it, cap);
        if (partsz < 0)
            goto fail;

        out->path[partsz] = 0;

        if (iter_done(iter, &it))
            break;

        static const u32 dir_flags = O_DIRECTORY | O_CLOEXEC | O_RDONLY;

        if (out->dir < 0)
        {
            out->dir = open(out->path, dir_flags);
            if (out->dir < 0)
                goto fail;
        }
        else
        {
            i32 ndir = openat(out->dir, out->path, dir_flags);
            if (ndir < 0)
                goto fail;
            close(out->dir);
            out->dir = ndir;
        }
    }

    return true;
fail:
    if (0 <= out->dir)
    {
        i32 errno_ = errno;
        close(out->dir);
        errno = errno_;
    }
    return false;
}

static always_inline i32 fspath_op(
    const fspath* self,
    fspath_op_fn op,
    ...)
{
    assert(self);
    errno = 0;

    fspath_location lo;
    if (!fspath_locate(self, &lo))
        return -1;

    va_list arg;
    va_start(arg, op);
    i32 result = op(&lo, arg);
    va_end(arg);

    if (0 <= lo.dir)
    {
        i32 errno_ = errno;
        close(lo.dir);
        errno = errno_;
    }

    return result;
}

static always_inline i32 fspath_op_2(
    const fspath* self,
    fspath_op_fn op,
    ...)
{
    assert(self);
    errno = 0;

    fspath_location lo;
    if (!fspath_locate(self, &lo))
        return -1;

    va_list arg;
    va_start(arg, op);
    i32 result = op(&lo, arg);
    va_end(arg);

    if (0 <= lo.dir)
    {
        i32 errno_ = errno;
        close(lo.dir);
        errno = errno_;
    }

    return result;
}

i32 fspath_op_open(
    const fspath_location* lo,
    va_list arg)
{
    u32 flags = va_arg(arg, u32);
    u32 mode  = va_arg(arg, u32);
    return lo->dir < 0
        ? open(lo->path, flags, mode)
        : openat(lo->dir, lo->path, flags, mode);
}

i32 fspath_open(
    const fspath* self,
    u32 flags,
    u32 mode)
{
    return fspath_op(self, fspath_op_open, flags, mode);
}

i32 fspath_op_mkdir(
    const fspath_location* lo,
    va_list arg)
{
    u32 mode = va_arg(arg, u32);
    return lo->dir < 0
        ? mkdir(lo->path, mode)
        : mkdirat(lo->dir, lo->path, mode);
}

i32 fspath_mkdir(
    const fspath *restrict self,
    u32 mode)
{
    return fspath_op(self, fspath_op_mkdir, mode);
}

i32 fspath_op_unlink(
    const fspath_location* lo,
    va_list arg)
{
    u32 flags = va_arg(arg, u32);
    return unlinkat(lo->dir < 0 ? AT_FDCWD : lo->dir, lo->path, flags);
}

i32 fspath_unlink(
    const fspath *restrict self,
    u32 flags)
{
    return fspath_op(self, fspath_op_unlink, flags);
}

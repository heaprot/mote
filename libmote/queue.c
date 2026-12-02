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

#include <mote/int.h>
#include <mote/mem.h>
#include <mote/queue.h>

#include <assert.h>

i32 deque_push_front(
    deque* self,
    const void* items,
    i32 n)
{
    assert(self);
    assert(items);
    assert(0 <= n);

    const i32 isz = self->item.size;

    {
        const i32 avail = self->capacity - self->size;
        n = avail < n ? avail : n;
    }

    uaddr ibase = (uaddr)items;
    uaddr obase = (uaddr)self->buffer;

    for (u32 i = 0; i < n; ++i)
    {
        --self->start;
        self->start += self->start < 0 ? self->capacity : 0;
        uaddr iaddr = ibase + isz * i;
        uaddr oaddr = obase + isz * self->start;
        memacpy(oaddr, iaddr, isz);
    }

    self->size += n;
    return n;
}

i32 deque_push_back(
    deque* self,
    const void* items,
    i32 n)
{
    assert(self);
    assert(items);
    assert(0 <= n);

    const i32 isz = self->item.size;

    {
        const i32 avail = self->capacity - self->size;
        n = avail < n ? avail : n;
    }

    const uaddr ibase = (uaddr)items;
    const uaddr obase = (uaddr)self->buffer;

    i32 tail = self->end - self->capacity + n;
    tail = tail < 0 ? 0 : tail;
    const i32 head = n - tail;
    const i32 headsz = head * isz;
    const i32 tailsz = tail * isz;

    uaddr iaddr = ibase;
    uaddr oaddr = obase + isz * self->end;
    memacpy(oaddr, iaddr, headsz);

    iaddr += headsz;
    oaddr = obase;
    memacpy(oaddr, iaddr, tailsz);

    self->size += n;
    self->end += n;
    self->end -= self->capacity <= self->end ? self->capacity : 0;

    return n;
}

inline i32 deque_peek_front(
    const deque* self,
    void* out,
    i32 n)
{
    assert(self);
    assert(out);
    assert(0 <= n);

    const i32 isz = self->item.size;

    n = self->size <= n ? self->size : n;
    const uaddr ibase = (uaddr)self->buffer;
    const uaddr obase = (uaddr)out;

    i32 tail = self->start - self->capacity + n;
    tail = tail < 0 ? 0 : tail;
    const i32 head = n - tail;
    const i32 headoff = self->start * isz;
    const i32 headsz = head * isz;
    const i32 tailsz = tail * isz;

    uaddr iaddr = ibase + headoff;
    uaddr oaddr = obase;
    memacpy(oaddr, iaddr, headsz);

    iaddr = ibase;
    oaddr += headsz;
    memacpy(oaddr, iaddr, tailsz);

    return n;
}

inline i32 deque_peek_back(
    const deque* self,
    void* out,
    i32 n)
{
    assert(self);
    assert(out);
    assert(0 <= n);

    const i32 isz = self->item.size;

    n = self->size <= n ? self->size : n;
    const uaddr ibase = (uaddr)self->buffer;
    const uaddr obase = (uaddr)out;

    for (i32 i = 0, cur = self->end; i < n; ++i)
    {
        --cur;
        cur += cur < 0 ? self->capacity : 0;
        uaddr iaddr = ibase + cur * isz;
        uaddr oaddr = obase + i * isz;
        memacpy(oaddr, iaddr, isz);
    }

    return n;
}

i32 deque_pop_front(
    deque* self,
    void* out,
    i32 n)
{
    n = deque_peek_front(self, out, n);
    const i32 wrap = self->start - self->capacity + n;
    self->start = wrap < 0 ? self->start + n : wrap;
    self->size -= n;
    return n;
}

i32 deque_pop_back(
    deque* self,
    void* out,
    i32 n)
{
    n = deque_peek_back(self, out, n);
    const i32 wrap = self->end - n + self->capacity;
    self->end = wrap < self->capacity ? wrap : self->end - n;
    self->size -= n;
    return n;
}

bool deque_full(const deque* self)
{
    return self->size == self->capacity;
}

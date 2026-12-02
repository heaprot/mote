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
#include <mote/annotations.h>
#include <mote/bool.h>
#include <mote/int.h>
#include <mote/mem.h>

#include <assert.h>

static always_inline void assert_allocator(const allocator* allocator)
{
    assert(allocator);
    assert(allocator->self);
    assert(allocator->vt);
}

static always_inline bool bad_layout(
    u32 item_align,
    u32 item_size)
{
    return !item_size
           || !item_align
           || !!(item_align & (item_align - 1));
}

static always_inline allocation allocerror(usize error)
{
    allocation failure = {0};
    failure.data.error = error;
    return failure;
}

allocation allocate(
    const allocator* allocator,
    u32 item_align,
    u32 item_size,
    usize count)
{
    assert_allocator(allocator);

    if (!count)
        return allocerror(allocerror_badcount);
    if (bad_layout(item_align, item_size))
        return allocerror(allocerror_badlayout);

    return allocator->vt->allocate(
        allocator->self, item_align, item_size, count);
}

allocation allocate_atomic(
    const allocator* allocator,
    u32 item_align,
    u32 item_size,
    usize count,
    i32 retries)
{
    assert_allocator(allocator);

    if (!count)
        return allocerror(allocerror_badcount);
    if (bad_layout(item_align, item_size))
        return allocerror(allocerror_badlayout);
    if (retries < 0)
        return allocerror(allocerror_retry);

    return allocator->vt->allocate_atomic(
        allocator->self, item_align, item_size, count, retries);
}

void deallocate(
    const allocator* allocator,
    allocation* buffer)
{
    assert_allocator(allocator);
    assert(buffer);
    assert(buffer->data.error != allocerror_oom);
    assert(buffer->data.error != allocerror_retry);

    allocator->vt->deallocate(allocator->self, buffer);
    *buffer = (struct allocation){0};
}

bool allocation_failed(allocation* a)
{
    return !a->data.ptr || (uaddr)-4 < a->data.error;
}

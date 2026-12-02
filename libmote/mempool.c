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
#include <mote/btree.h>
#include <mote/int.h>
#include <mote/mem.h>
#include <mote/mempool.h>

#include <assert.h>
#include <stdint.h>

mempool mempool_create(
    void* ptr,
    u64 size)
{
    assert(ptr);

    mempool pool = {0};

    pool.ref.ptr = ptr,
    pool.base.ptr = alignptr(ptr, alignmentof(u32));

    assert(size <= UINTPTR_MAX - pool.ref.addr);

    const u64 capacity = size <= pool.base.addr - pool.ref.addr
        ? 0 : (pool.ref.addr + size - pool.base.addr) >> 2;

    pool.capacity = min(UINT32_MAX, capacity);

    return pool;
}

allocation mempool_allocator_allocate(
    void* self_,
    u32 item_align,
    u32 item_size,
    usize n)
{
}

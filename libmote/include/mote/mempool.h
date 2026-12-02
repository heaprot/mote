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

#ifndef mote_mempool_h
#define mote_mempool_h

#include "allocator.h"
#include "btree.h"
#include "int.h"
#include "spinlock.h"

typedef enum
{
    mempnodek_free = 0,
    mempnodek_small = 1,
    mempnodek_big = 2,
} mempnodek;

typedef struct mempnode
{
    struct { u32 tail; } size;
    struct { btree32h nodes; } in;
    union
    {
        struct { btree32h free; } in;
        u8 data[1];
    } tail;
} mempnode;

typedef struct mempool
{
    union
    {
        void* ptr;
        uaddr addr;
    } ref, base;

    struct
    {
        u32 root;
        u32 n;

        u32 total; ///< Total tail size, in DWORDs.

        struct
        {
            u32 min; ///< Minimum tail size, in DWORDs.
            u32 max; ///< Maximum tail size, in DWORDs.
        } size;
    } free;

    struct
    {
        u32 root;
        u32 n;

        u32 total; ///< Total tail size, in DWORDs.
    } nodes;

    spinlock lock;

    u32 used;     ///< DWORDs used.
    u32 capacity; ///< DWORDs owned.
} mempool;

#define mempool(ptr, size) mempool_create((ptr), (size))

mempool mempool_create(
    void* ptr,
    u64 size);

allocator mempool_allocator(mempool*);

void mempool_reset(mempool*);

#endif

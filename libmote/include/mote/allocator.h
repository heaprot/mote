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

/// @file
/// @brief An allocator interface. Allocators, regardless of their
///        representation, should route through this interface for generic
///        allocation features.

#ifndef mote_allocator_h
#define mote_allocator_h

#include "bool.h"
#include "mem.h"

typedef struct allocation
{
    union
    {
        void* ptr;
        uaddr error;
    } data;

    struct
    {
        u32 align;
        u32 size;
        usize n;
    } item;

    usize size;
} allocation;

/// Allocation failed: allocator doesn't have enough remaining capacity.
static const uaddr allocerror_oom = 0;

/// Allocation failed: either a bad (not power of 2) alignment or bad (zero)
/// size.
///
static const uaddr allocerror_badlayout = -1;

/// Allocation failed: count cannot be zero.
static const uaddr allocerror_badcount = -2;

/// Atomic allocation failed: retry budget was reached.
static const uaddr allocerror_retry = -3;

typedef struct allocator_vt
{
    allocation (*allocate)(
        void*,
        u32 item_align,
        u32 item_size,
        usize n);

    allocation (*allocate_atomic)(
        void*,
        u32 item_align,
        u32 item_size,
        usize n,
        i32 retries);

    void (*deallocate)(
        void*,
        allocation*);
} allocator_vt;

typedef struct allocator
{
    void* self;
    const allocator_vt *const vt;
} allocator;

#define alloc(allocator, ...) \
        alloc_apply((allocator), __VA_ARGS__, 2, 1, ())
#define alloc_apply(allocator, type, n, narg, ...) \
        allocate((allocator), alignmentof(type), sizeof(type), (narg == 1 ? 1 : (n)))

allocation allocate(
    const allocator*,
    u32 item_align,
    u32 item_size,
    usize n);

#define atalloc(allocator, type, n, retries) \
        allocate_atomic((allocator), alignmentof(type), sizeof(type), (n), (retries))

allocation allocate_atomic(
    const allocator*,
    u32 item_align,
    u32 item_size,
    usize n,
    i32 retries);

#define dealloc(allocator, allocation) deallocate((allocator), &(allocation))

void deallocate(
    const allocator*,
    allocation*);

/// Check if your allocation went wrong.
bool allocation_failed(allocation*);

#endif

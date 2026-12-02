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

#ifndef mote_arena_h
#define mote_arena_h

#include "allocator.h"
#include "int.h"
#include "writer.h"

typedef struct arena
{
    union
    {
        void* ptr;
        uaddr addr;
    } mem;
    isize used, capacity;
} arena;

#define arena(ptr, size) ((arena){ .mem = {(ptr)}, .used = 0, .capacity = (size) })

allocator arena_allocator(arena*);

arena* arena_align(
    arena*,
    usize alignment);

void* arena_top(arena*);

void arena_reset(arena*);

const writer* arena_writer(void);

#endif

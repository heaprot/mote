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

#ifndef mote_queue_h
#define mote_queue_h

#include "bool.h"
#include "int.h"
#include "mem.h"

typedef struct deque
{
    void* buffer;
    typesz item;
    i32 size, capacity;
    i32 start, end;
} deque;

#define deque(type, buf, cap)                            \
        ((deque){ .buffer = (buf), .item = typesz(type), \
                  .size = 0, .start = 0, .end = 0, .capacity = (cap) })

i32 deque_push_front(
    deque*,
    const void* item,
    i32 n);

i32 deque_push_back(
    deque*,
    const void* item,
    i32 n);

i32 deque_pop_front(
    deque*,
    void* out,
    i32 n);

i32 deque_pop_back(
    deque*,
    void* out,
    i32 n);

i32 deque_peek_front(
    const deque*,
    void* out,
    i32 n);

i32 deque_peek_back(
    const deque*,
    void* out,
    i32 n);

bool deque_full(const deque*);

#endif

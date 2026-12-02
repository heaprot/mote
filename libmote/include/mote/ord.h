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

#ifndef ord_h_INCLUDED
#define ord_h_INCLUDED

#include "bool.h"
#include "equiv.h"

typedef struct ord
{
    // Check if a < b.
    bool (*lt)(
        const void* a,
        const void* b);
} ord;

// Check if a < b.
bool olt(
    const ord*,
    const void* a,
    const void* b);

// Check if a > b.
bool ogt(
    const ord*,
    const void* a,
    const void* b);

// Check if a is less than or equal to b.
bool lteq(
    const ord*,
    const equiv*,
    const void* a,
    const void* b);

// Check if a is greater than or equal to b.
bool gteq(
    const ord*,
    const equiv*,
    const void* a,
    const void* b);

// Check if a is less than or equivalent to b.
bool lteqv(
    const ord*,
    const equiv*,
    const void* a,
    const void* b);

// Check if a is greater than or equivalent to b.
bool gteqv(
    const ord*,
    const equiv*,
    const void* a,
    const void* b);

const ord* u8_ord(void);
const ord* u16_ord(void);
const ord* u32_ord(void);
const ord* u64_ord(void);

const ord* i8_ord(void);
const ord* i16_ord(void);
const ord* i32_ord(void);
const ord* i64_ord(void);

#if UINTPTR_MAX == UINT64_MAX
#define uaddr_ord() u64_ord()
#elif UINTPTR_MAX == UINT32_MAX
#define uaddr_ord() u32_ord()
#endif

#if PTRDIFF_MAX == INT64_MAX
#define isize_ord() i64_ord()
#elif PTRDIFF_MAX == INT32_MAX
#define isize_ord() i32_ord()
#endif

#if SIZE_MAX == UINT64_MAX
#define usize_ord() u64_ord()
#elif SIZE_MAX == UINT32_MAX
#define usize_ord() u32_ord()
#endif

const ord* cstring_ord(void);

#endif

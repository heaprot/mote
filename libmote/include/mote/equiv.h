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

#ifndef mote_equivalence_h
#define mote_equivalence_h

#include "bool.h"

typedef struct equiv
{
    /// Check if operands are equal. Shouldn't check the nullness of input
    /// pointers.
    bool (*eq)(
        const void* a,
        const void* b);

    /// Check if operands are equivalent. Equivalence is defined if both a and b
    /// are not null pointers, implementation shouldn't check for this invariant
    /// on its own.
    bool (*eqv)(
        const void* a,
        const void* b);
} equiv;

/// Check if operands are equal. If either pointer is null, returns true if both
/// pointers are.
bool eeq(
    const equiv*,
    const void* a,
    const void* b);

/// Check if operands are equivalent. If at least one of the operands is a null
/// pointer, the operation will return false.
bool eeqv(
    const equiv*,
    const void* a,
    const void* b);

const equiv* bool_equiv(void);

const equiv* u8_equiv(void);
const equiv* u16_equiv(void);
const equiv* u32_equiv(void);
const equiv* u64_equiv(void);

const equiv* i8_equiv(void);
const equiv* i16_equiv(void);
const equiv* i32_equiv(void);
const equiv* i64_equiv(void);

#if UINTPTR_MAX == UINT64_MAX
#define uaddr_equiv() u64_equiv()
#elif UINTPTR_MAX == UINT32_MAX
#define uaddr_equiv() u32_equiv()
#endif

#if PTRDIFF_MAX == INT64_MAX
#define isize_equiv() i64_equiv()
#elif PTRDIFF_MAX == INT32_MAX
#define isize_equiv() i32_equiv()
#endif

#if SIZE_MAX == UINT64_MAX
#define usize_equiv() u64_equiv()
#elif SIZE_MAX == UINT32_MAX
#define usize_equiv() u32_equiv()
#endif

const equiv *cstring_equiv(void);

#endif

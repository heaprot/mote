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

#ifndef mote_show_h
#define mote_show_h

#include "int.h"

typedef struct show
{
    /// Display the value inside the `target` buffer of `size` bytes.
    ///
    /// @return Amount of bytes actually written.
    /// @retval 0 Cannot display in given space.
    u32 (*apply)(
        const void* config,
        const void* self,
        char* restrict target,
        u32 size);
} show;

/// Display the value inside the `target` buffer of `size` bytes.
///
/// @return Amount of bytes actually written.
/// @retval 0 Cannot display in given space.
u32 display(
    const show*,
    const void* config,
    const void* self,
    char* restrict target,
    u32 size);

const show* ptr_show(void);
const show* byte_show(void);
const show* bool_show(void);

const show* u8_show(void);
const show* u16_show(void);
const show* u32_show(void);
const show* u64_show(void);

const show* i8_show(void);
const show* i16_show(void);
const show* i32_show(void);
const show* i64_show(void);

#if UINTPTR_MAX == UINT64_MAX
#define uaddr_show() u64_show()
#elif UINTPTR_MAX == UINT32_MAX
#define uaddr_show() u32_show()
#endif

#if PTRDIFF_MAX == INT64_MAX
#define isize_show() i64_show()
#elif PTRDIFF_MAX == INT32_MAX
#define isize_show() i32_show()
#endif

#if SIZE_MAX == UINT64_MAX
#define usize_show() u64_show()
#elif SIZE_MAX == UINT32_MAX
#define usize_show() u32_show()
#endif

const show* cstring_show(void);

#endif

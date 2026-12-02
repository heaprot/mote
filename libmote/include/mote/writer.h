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

#ifndef mote_writer_h
#define mote_writer_h

#include "int.h"

#include <stdarg.h>

typedef struct writer
{
    i32 (*const write)(
        void* restrict,
        const char* restrict data,
        i32 size);

    i32 (*const vprintf)(
        void* restrict,
        const char* restrict fmt,
        va_list arg);
} writer;

i32 w_write(
    const writer* w,
    void* restrict dest,
    const char* restrict data,
    i32 n);

i32 w_vprintf(
    const writer* w,
    void* restrict dest,
    const char* restrict fmt,
    va_list arg);

i32 w_printf(
    const writer* w,
    void* restrict dest,
    const char* restrict fmt,
    ...);

#endif

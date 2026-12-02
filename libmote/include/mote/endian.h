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

#ifndef mote_endian_h
#define mote_endian_h

#include "annotations.h"
#include "int.h"

static always_inline u16 u16le_load(const u8* bytes)
{
    return (u16)bytes[1] << 8 | bytes[0];
}

static always_inline u16 u16be_load(const u8* bytes)
{
    return (u16)bytes[0] << 8 | bytes[1];
}

static always_inline u32 u32le_load(const u8* bytes)
{
    return 0
           | (u32)bytes[3] << 030
           | (u32)bytes[2] << 020
           | (u32)bytes[1] << 010
           | bytes[0];
}

static always_inline u32 u32be_load(const u8* bytes)
{
    return 0
           | (u32)bytes[0] << 030
           | (u32)bytes[1] << 020
           | (u32)bytes[2] << 010
           | (u32)bytes[3];
}

static always_inline u64 u64le_load(const u8* bytes)
{
    return 0
           | (u64)bytes[7] << 070
           | (u64)bytes[6] << 060
           | (u64)bytes[5] << 050
           | (u64)bytes[4] << 040
           | (u64)bytes[3] << 030
           | (u64)bytes[2] << 020
           | (u64)bytes[1] << 010
           | (u64)bytes[0];
}

static always_inline u64 u64be_load(const u8* bytes)
{
    return 0
           | (u64)bytes[0] << 070
           | (u64)bytes[1] << 060
           | (u64)bytes[2] << 050
           | (u64)bytes[3] << 040
           | (u64)bytes[4] << 030
           | (u64)bytes[5] << 020
           | (u64)bytes[6] << 010
           | (u64)bytes[7];
}

static always_inline i16 i16le_load(const u8* bytes)
{
    return (i16)u16le_load(bytes);
}

static always_inline i16 i16be_load(const u8* bytes)
{
    return (i16)u16be_load(bytes);
}

static always_inline i32 i32le_load(const u8* bytes)
{
    return (i32)u32le_load(bytes);
}

static always_inline i32 i32be_load(const u8* bytes)
{
    return (i32)u32be_load(bytes);
}

static always_inline i64 i64le_load(const u8* bytes)
{
    return (i64)u64le_load(bytes);
}

static always_inline i64 i64be_load(const u8* bytes)
{
    return (i64)u64be_load(bytes);
}

#endif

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

#include <mote/bool.h>
#include <mote/equiv.h>
#include <mote/int.h>

#include <assert.h>
#include <string.h>

bool eeq(
    const equiv* equiv,
    const void* a,
    const void* b)
{
    assert(equiv);
    return !a || !b ? a == b : equiv->eq(a, b);
}

bool eeqv(
    const equiv* equiv,
    const void* a,
    const void* b)
{
    assert(equiv);
    return a && b && equiv->eqv(a, b);
}

static bool bool_equiv_eq(
    const void* a_,
    const void* b_)
{
    const bool* a = a_, *b = b_;
    return !*a == !*b;
}

const equiv* bool_equiv(void)
{
    static const equiv vt = { .eq = bool_equiv_eq, .eqv = bool_equiv_eq };
    return &vt;
}

static bool u8_equiv_eq(
    const void* a_,
    const void* b_)
{
    const u8* a = a_, *b = b_;
    return *a == *b;
}

const equiv* u8_equiv(void)
{
    static const equiv vt = { .eq = u8_equiv_eq, .eqv = u8_equiv_eq };
    return &vt;
}

static bool u16_equiv_eq(
    const void* a_,
    const void* b_)
{
    const u16* a = a_, *b = b_;
    return *a == *b;
}

const equiv* u16_equiv(void)
{
    static const equiv vt = { .eq = u16_equiv_eq, .eqv = u16_equiv_eq };
    return &vt;
}

static bool u32_equiv_eq(
    const void* a_,
    const void* b_)
{
    const u32* a = a_, *b = b_;
    return *a == *b;
}

const equiv* u32_equiv(void)
{
    static const equiv vt = { .eq = u32_equiv_eq, .eqv = u32_equiv_eq };
    return &vt;
}

static bool u64_equiv_eq(
    const void* a_,
    const void* b_)
{
    const u64* a = a_, *b = b_;
    return *a == *b;
}

const equiv* u64_equiv(void)
{
    static const equiv vt = { .eq = u64_equiv_eq, .eqv = u64_equiv_eq };
    return &vt;
}

static bool i8_equiv_eq(
    const void* a_,
    const void* b_)
{
    const i8* a = a_, *b = b_;
    return *a == *b;
}

const equiv* i8_equiv(void)
{
    static const equiv vt = { .eq = i8_equiv_eq, .eqv = i8_equiv_eq };
    return &vt;
}

static bool i16_equiv_eq(
    const void* a_,
    const void* b_)
{
    const i16* a = a_, *b = b_;
    return *a == *b;
}

const equiv* i16_equiv(void)
{
    static const equiv vt = { .eq = i16_equiv_eq, .eqv = i16_equiv_eq };
    return &vt;
}

static bool i32_equiv_eq(
    const void* a_,
    const void* b_)
{
    const i32* a = a_, *b = b_;
    return *a == *b;
}

const equiv* i32_equiv(void)
{
    static const equiv vt = { .eq = i32_equiv_eq, .eqv = i32_equiv_eq };
    return &vt;
}

static bool i64_equiv_eq(
    const void* a_,
    const void* b_)
{
    const i64* a = a_, *b = b_;
    return *a == *b;
}

const equiv* i64_equiv(void)
{
    static const equiv vt = { .eq = i64_equiv_eq, .eqv = i64_equiv_eq };
    return &vt;
}

static bool cstring_equiv_eq(
    const void* a_,
    const void* b_)
{
    const char* a = a_, *b = b_;
    return !strcmp(a, b);
}

const equiv* cstring_equiv(void)
{
    static const equiv vt = { .eq = cstring_equiv_eq, .eqv = cstring_equiv_eq };
    return &vt;
}

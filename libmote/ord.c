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
#include <mote/ord.h>

#include <assert.h>
#include <string.h>

bool olt(
    const ord* ord,
    const void* a,
    const void* b)
{
    assert(ord);
    return ord->lt(a, b);
}

bool ogt(
    const ord* ord,
    const void* a,
    const void* b)
{
    assert(ord);
    return ord->lt(b, a);
}

bool lteq(
    const ord* ord,
    const equiv* equiv,
    const void* a,
    const void* b)
{
    assert(ord);
    assert(equiv);
    return ord->lt(a, b) || equiv->eq(a, b);
}

bool gteq(
    const ord* ord,
    const equiv* equiv,
    const void* a,
    const void* b)
{
    assert(ord);
    assert(equiv);
    return ord->lt(b, a) || equiv->eq(a, b);
}

bool lteqv(
    const ord* ord,
    const equiv* equiv,
    const void* a,
    const void* b)
{
    assert(ord);
    assert(equiv);
    return ord->lt(a, b) || equiv->eqv(a, b);
}

bool gteqv(
    const ord* ord,
    const equiv* equiv,
    const void* a,
    const void* b)
{
    assert(ord);
    assert(equiv);
    return ord->lt(b, a) || equiv->eqv(a, b);
}

bool u8_ord_lt(
    const void* a_,
    const void* b_)
{
    const u8* a = a_, *b = b_;
    return a < b;
}

const ord* u8_ord(void)
{
    static const ord vt = { u8_ord_lt };
    return &vt;
}

bool u16_ord_lt(
    const void* a_,
    const void* b_)
{
    const u16* a = a_, *b = b_;
    return a < b;
}

const ord* u16_ord(void)
{
    static const ord vt = { u16_ord_lt };
    return &vt;
}

bool u32_ord_lt(
    const void* a_,
    const void* b_)
{
    const u32* a = a_, *b = b_;
    return a < b;
}

const ord* u32_ord(void)
{
    static const ord vt = { u32_ord_lt };
    return &vt;
}

bool u64_ord_lt(
    const void* a_,
    const void* b_)
{
    const u64* a = a_, *b = b_;
    return a < b;
}

const ord* u64_ord(void)
{
    static const ord vt = { u64_ord_lt };
    return &vt;
}

bool i8_ord_lt(
    const void* a_,
    const void* b_)
{
    const i8* a = a_, *b = b_;
    return a < b;
}

const ord* i8_ord(void)
{
    static const ord vt = { i8_ord_lt };
    return &vt;
}

bool i16_ord_lt(
    const void* a_,
    const void* b_)
{
    const i16* a = a_, *b = b_;
    return a < b;
}

const ord* i16_ord(void)
{
    static const ord vt = { i16_ord_lt };
    return &vt;
}

bool i32_ord_lt(
    const void* a_,
    const void* b_)
{
    const i32* a = a_, *b = b_;
    return a < b;
}

const ord* i32_ord(void)
{
    static const ord vt = { i32_ord_lt };
    return &vt;
}

bool i64_ord_lt(
    const void* a_,
    const void* b_)
{
    const i64* a = a_, *b = b_;
    return a < b;
}

const ord* i64_ord(void)
{
    static const ord vt = { i64_ord_lt };
    return &vt;
}

bool cstring_ord_lt(
    const void* a_,
    const void* b_)
{
    const char* a = a_, *b = b_;
    return strcmp(a, b) < 0;
}

const ord* cstring_ord(void)
{
    static const ord vt = { cstring_ord_lt };
    return &vt;
}

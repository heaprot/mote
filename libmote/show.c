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

#include <mote/annotations.h>
#include <mote/bool.h>
#include <mote/int.h>
#include <mote/show.h>

#include <assert.h>
#include <stdio.h>
#include <string.h>

u32 display(
    const show* show,
    const void* config,
    const void* self,
    char* restrict target,
    u32 size)
{
    assert(show);
    if (!target || size < 2)
        return 0;
    return show->apply(self, config, target, size);
}

static u32 ptr_show_apply(
    const void* self_,
    const void* config,
    char* restrict target,
    u32 size)
{
    const uaddr* self = self_;
    uaddr addr = *self;
    static const i32 width = sizeof(uaddr) * 2;

    if (size < 4 + !!self)
        return snprintf(target, size, "#..");
    if (!self)
        return snprintf(target, size, "#x0000000000000000");

    static const alignas(sizeof(u32)) struct
    {
        u8 start;
        u8 ellipsis;
        u8 end;
    } layout[] = {
        {1, 1, 1},  // #xf.=
        {1, 1, 1},  // #xf.f=
        {1, 2, 1},  // #xf..f=
        {1, 2, 2},  // #xf..cf=
        {2, 2, 2},  // #xf0..cf=
        {2, 2, 3},  // #xf0..7cf=
        {2, 2, 4},  // #xf0..17cf=
        {3, 2, 4},  // #xf0a..17cf=
        {4, 2, 4},  // #xf0ab..17cf=
        {4, 2, 5},  // #xf0ab..317cf=
        {4, 2, 6},  // #xf0ab..8317cf=
        {4, 2, 7},  // #xf0ab..48317cf=
        {4, 2, 8},  // #xf0ab..548317cf=
        {5, 2, 8},  // #xf0ab2..548317cf=
    };

    if (size <= width)
    {
        const u32 li = size - 5;
        const u32 start = layout[li].start;
        const u32 ellipsis = layout[li].ellipsis;
        const u32 end = layout[li].end;
        return snprintf(
            target,
            size,
            "#x%0*x%.*s%0*x",
            start, (u32)uslicex(addr, width - start, start),
            ellipsis, "..",
            end, (u32)uslicex(addr, 0, end));
    }

    #if   UINTPTR_MAX == UINT64_MAX
    return sprintf(target, "#x%016lx", addr);
    #elif UINTPTR_MAX == UINT32_MAX
    return sprintf(target, "#x%08x", (u32)addr);
    #else
    #error unsupported pointer width
    return 0;
    #endif
}

const show* ptr_show(void)
{
    static const show vt = { .apply = ptr_show_apply };
    return &vt;
}

static u32 byte_show_apply(
    const void* config,
    const void* self_,
    char* restrict target,
    u32 size)
{
    const u8* self = self_;
    if (*self < 0x10)
        return sprintf(target, size < 3 ? "%x" : "%02x", *self);
    return size < 3 ? 0 : sprintf(target, "%02x", *self);
}

const show* byte_show(void)
{
    static const show vt = { .apply = byte_show_apply };
    return &vt;
}

static u32 bool_show_apply(
    const void* config,
    const void* self_,
    char* restrict target,
    u32 size)
{
    const bool* self = self_;
    return size < 5 + !*self
        ? sprintf(target, "%s", *self ? "t" : "f")
        : sprintf(target, "%s", *self ? "true" : "false");
}

const show* bool_show(void)
{
    static const show vt = { .apply = bool_show_apply };
    return &vt;
}

static u32 u8_show_apply(
    const void* config,
    const void* self_,
    char* restrict target,
    u32 size)
{
    const u8* self = self_;
    u32 m = u8_magd(*self);
    if (size < m + 1)
        return m == 3 ? sprintf(target, "%d.", udigitd(*self, 2)) : 0;
    return size < m + 1 ? 0 : sprintf(target, "%u", *self);
}

const show* u8_show(void)
{
    static const show vt = { .apply = u8_show_apply };
    return &vt;
}

static u32 u16_show_apply(
    const void* config,
    const void* self_,
    char* restrict target,
    u32 size)
{
    const u16* self = self_;
    u32 m = u16_magd(*self);
    static const struct { u8 start; } layout[] =
    {
        {1}, // 1.=
        {1}, // 1..=
        {2}, // 13..=
    };

    if (size < m + 1)
    {
        if (size <= 2)
            return 0;
        const u32 start = layout[size - 3].start;
        return snprintf(
            target, size, "%d..",
            (u32)usliced(*self, m - start, start));
    }

    return sprintf(target, "%u", *self);
}

const show* u16_show(void)
{
    static const show vt = { .apply = u16_show_apply };
    return &vt;
}

static u32 u32_show_apply(
    const void* config,
    const void* self_,
    char* restrict target,
    u32 size)
{
    const u32* self = self_;
    u32 m = u32_magd(*self);
    static const struct alignas(2)
    {
        u8 start;
        u8 end;
    } layout[] =
    {
        {1, 1}, // 1.=
        {1, 1}, // 1..=
        {1, 1}, // 1..3=
        {1, 2}, // 1..43=
        {2, 2}, // 10..43=
        {2, 3}, // 10..843=
        {2, 4}, // 10..2843=
        {3, 4}, // 105..2843=
    };

    if (size < m + 1)
    {
        if (size <= 2)
            return 0;
        const u32 start = layout[size - 3].start;
        const u32 end = layout[size - 3].end;
        return snprintf(
            target, size, "%d..%0*d",
            (u32)usliced(*self, m - start, start),
            end, (u32)usliced(*self, 0, end));
    }

    return sprintf(target, "%d", *self);
}

const show* u32_show(void)
{
    static const show vt = { .apply = u32_show_apply };
    return &vt;
}

static u32 u64_show_apply(
    const void* config,
    const void* self_,
    char* restrict target,
    u32 size)
{
    const u64* self = self_;
    u32 m = u64_magd(*self);
    static const struct alignas(2)
    {
        u8 start;
        u8 end;
    } layout[] =
    {
        {1, 1},  // 1.=
        {1, 1},  // 1..=
        {1, 1},  // 1..3=
        {1, 2},  // 1..43=
        {2, 2},  // 10..43=
        {2, 3},  // 10..843=
        {2, 4},  // 10..2843=
        {3, 4},  // 105..2843=
        {4, 4},  // 1059..2843=
        {4, 5},  // 1059..12843=
        {4, 6},  // 1059..312843=
        {4, 7},  // 1059..8312843=
        {5, 7},  // 10597..8312843=
        {5, 8},  // 10597..08312843=
        {5, 9},  // 10597..108312843=
        {5, 10}, // 10597..0108312843=
        {6, 10}, // 105970..0108312843=
        {6, 11}, // 105970..40108312843=
    };

    if (size < m + 1)
    {
        if (size <= 2)
            return 0;
        const u32 start = layout[size - 3].start;
        const u32 end = layout[size - 3].end;
        return snprintf(
            target, size, "%ld..%0*ld",
            usliced(*self, m - start, start),
            end, usliced(*self, 0, end));
    }

    return sprintf(target, "%ld", *self);
}

const show* u64_show(void)
{
    static const show vt = { .apply = u64_show_apply };
    return &vt;
}

static u32 i8_show_apply(
    const void* config,
    const void* self_,
    char* restrict target,
    u32 size)
{
    const i8* self = self_;
    const bool negative = *self < 0;
    if (size < 2 + negative)
        return 0;
    u8 nosign = negative ? ~*self + 1 : *self;
    u32 wrote = u8_show_apply(&nosign, config, target + negative, size - negative);
    if (!wrote)
        return 0;
    if (negative)
        *target = '-';
    return negative + wrote;
}

const show* i8_show(void)
{
    static const show vt = { .apply = i8_show_apply };
    return &vt;
}

static u32 i16_show_apply(
    const void* config,
    const void* self_,
    char* restrict target,
    u32 size)
{
    const i16* self = self_;
    const bool negative = *self < 0;
    if (size < 2 + negative)
        return 0;
    u16 nosign = negative ? ~*self + 1 : *self;
    u32 wrote = u16_show_apply(&nosign, config, target + negative, size - negative);
    if (!wrote)
        return 0;
    if (negative)
        *target = '-';
    return negative + wrote;
}

const show* i16_show(void)
{
    static const show vt = { .apply = i16_show_apply };
    return &vt;
}

static u32 i32_show_apply(
    const void* config,
    const void* self_,
    char* restrict target,
    u32 size)
{
    const i32* self = self_;
    const bool negative = *self < 0;
    if (size < 2 + negative)
        return 0;
    u32 nosign = negative ? ~*self + 1 : *self;
    u32 wrote = u32_show_apply(&nosign, config, target + negative, size - negative);
    if (!wrote)
        return 0;
    if (negative)
        *target = '-';
    return negative + wrote;
}

const show* i32_show(void)
{
    static const show vt = { .apply = i32_show_apply };
    return &vt;
}

static u32 i64_show_apply(
    const void* config,
    const void* self_,
    char* restrict target,
    u32 size)
{
    const i64* self = self_;
    const bool negative = *self < 0;
    if (size < 2 + negative)
        return 0;
    u64 nosign = negative ? ~*self + 1 : *self;
    u32 wrote = u64_show_apply(&nosign, config, target + negative, size - negative);
    if (!wrote)
        return 0;
    if (negative)
        *target = '-';
    return negative + wrote;
}

const show* i64_show(void)
{
    static const show vt = { .apply = i64_show_apply };
    return &vt;
}

static u32 cstring_show_apply(
    const void* config,
    const void* self_,
    char* restrict target,
    u32 size)
{
    const char* self = self_;
    u32 len = strnlen(self, size + 1);
    if (size < len + 1)
        return snprintf(target, size, "%.*s..", size < 5 ? 1 : size - 3, self);
    return sprintf(target, "%s", self);
}

const show* cstring_show(void)
{
    static const show vt = { .apply = cstring_show_apply };
    return &vt;
}

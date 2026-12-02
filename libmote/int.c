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

#include <mote/int.h>

#include <assert.h>

static const u64 magoc[] =
{
    01,
    010,
    0100,
    01000,
    010000,
    0100000,
    01000000,
    010000000,
    0100000000,
    01000000000,
    010000000000,
    0100000000000,
    01000000000000,
    010000000000000,
    0100000000000000,
    01000000000000000,
    010000000000000000,
    0100000000000000000,
    01000000000000000000,
    010000000000000000000,
    0100000000000000000000,
    01000000000000000000000,
};
static const usize magoc_n = sizeof(magoc) / sizeof(magoc[0]);

static const u64 magdc[] =
{
    1,
    10,
    100,
    1000,
    10000,
    100000,
    1000000,
    10000000,
    100000000,
    1000000000,
    10000000000,
    100000000000,
    1000000000000,
    10000000000000,
    100000000000000,
    1000000000000000,
    10000000000000000,
    100000000000000000,
    1000000000000000000,
};
static const usize magdc_n = sizeof(magoc) / sizeof(magoc[0]);

static const u64 magxc[] =
{
    0x1,
    0x10,
    0x100,
    0x1000,
    0x10000,
    0x100000,
    0x1000000,
    0x10000000,
    0x100000000,
    0x1000000000,
    0x10000000000,
    0x100000000000,
    0x1000000000000,
    0x10000000000000,
    0x100000000000000,
    0x1000000000000000,
};
static const usize magxc_n = sizeof(magoc) / sizeof(magoc[0]);

u8 u8_mago(u8 x)
{
    return
        1
        + (magoc[1] <= x)
        + (magoc[2] <= x);
}

u8 u16_mago(u16 x)
{
    return
        1
        + (magoc[1] <= x)
        + (magoc[2] <= x)
        + (magoc[3] <= x)
        + (magoc[4] <= x)
        + (magoc[5] <= x);
}

u8 u32_mago(u32 x)
{
    return
        1
        + (magoc[1] <= x)
        + (magoc[2] <= x)
        + (magoc[3] <= x)
        + (magoc[4] <= x)
        + (magoc[5] <= x)
        + (magoc[6] <= x)
        + (magoc[7] <= x)
        + (magoc[8] <= x)
        + (magoc[9] <= x)
        + (magoc[10] <= x);
}

u8 u64_mago(u64 x)
{
    return
        1
        + (magoc[1] <= x)
        + (magoc[2] <= x)
        + (magoc[3] <= x)
        + (magoc[4] <= x)
        + (magoc[5] <= x)
        + (magoc[6] <= x)
        + (magoc[7] <= x)
        + (magoc[8] <= x)
        + (magoc[9] <= x)
        + (magoc[10] <= x)
        + (magoc[11] <= x)
        + (magoc[12] <= x)
        + (magoc[13] <= x)
        + (magoc[14] <= x)
        + (magoc[15] <= x)
        + (magoc[16] <= x)
        + (magoc[17] <= x)
        + (magoc[18] <= x)
        + (magoc[19] <= x)
        + (magoc[20] <= x)
        + (magoc[21] <= x);
}

u8 u8_magd(u8 x)
{
    return
        1
        + (magdc[1] <= x)
        + (magdc[2] <= x);
}

u8 u16_magd(u16 x)
{
    return
        1
        + (magdc[1] <= x)
        + (magdc[2] <= x)
        + (magdc[3] <= x)
        + (magdc[4] <= x);
}

u8 u32_magd(u32 x)
{
    return
        1
        + (magdc[1] <= x)
        + (magdc[2] <= x)
        + (magdc[3] <= x)
        + (magdc[4] <= x)
        + (magdc[5] <= x)
        + (magdc[6] <= x)
        + (magdc[7] <= x)
        + (magdc[8] <= x)
        + (magdc[9] <= x);
}

u8 u64_magd(u64 x)
{
    return
        1
        + (magdc[1] <= x)
        + (magdc[2] <= x)
        + (magdc[3] <= x)
        + (magdc[4] <= x)
        + (magdc[5] <= x)
        + (magdc[6] <= x)
        + (magdc[7] <= x)
        + (magdc[8] <= x)
        + (magdc[9] <= x)
        + (magdc[10] <= x)
        + (magdc[11] <= x)
        + (magdc[12] <= x)
        + (magdc[13] <= x)
        + (magdc[14] <= x)
        + (magdc[15] <= x)
        + (magdc[16] <= x)
        + (magdc[17] <= x)
        + (magdc[18] <= x);
}

u8 u8_magx(u8 x)
{
    return
        1
        + (magxc[1] <= x);
}

u8 u16_magx(u16 x)
{
    return
        1
        + (magxc[1] <= x)
        + (magxc[2] <= x)
        + (magxc[3] <= x);
}

u8 u32_magx(u32 x)
{
    return
        1
        + (magxc[1] <= x)
        + (magxc[2] <= x)
        + (magxc[3] <= x)
        + (magxc[4] <= x)
        + (magxc[5] <= x)
        + (magxc[6] <= x)
        + (magxc[7] <= x);
}

u8 u64_magx(u64 x)
{
    return
        1
        + (magxc[1] <= x)
        + (magxc[2] <= x)
        + (magxc[3] <= x)
        + (magxc[4] <= x)
        + (magxc[5] <= x)
        + (magxc[6] <= x)
        + (magxc[7] <= x)
        + (magxc[8] <= x)
        + (magxc[9] <= x)
        + (magxc[10] <= x)
        + (magxc[11] <= x)
        + (magxc[12] <= x)
        + (magxc[13] <= x)
        + (magxc[14] <= x)
        + (magxc[15] <= x);
}

u8 i8_mago(i8 x)
{
    return u8_mago(x < 0 ? (INT8_MIN == x) - x : x);
}

u8 i16_mago(i16 x)
{
    return u16_mago(x < 0 ? (INT16_MIN == x) - x : x);
}

u8 i32_mago(i32 x)
{
    return u32_mago(x < 0 ? (INT32_MIN == x) - x : x);
}

u8 i64_mago(i64 x)
{
    return u64_mago(x < 0 ? (INT64_MIN == x) - x : x);
}

u8 i8_magd(i8 x)
{
    return u8_magd(x < 0 ? (INT8_MIN == x) - x : x);
}

u8 i16_magd(i16 x)
{
    return u16_magd(x < 0 ? (INT16_MIN == x) - x : x);
}

u8 i32_magd(i32 x)
{
    return u32_magd(x < 0 ? (INT32_MIN == x) - x : x);
}

u8 i64_magd(i64 x)
{
    return u64_magd(x < 0 ? (INT64_MIN == x) - x : x);
}

u8 i8_magx(i8 x)
{
    return u8_magx(x < 0 ? (INT8_MIN == x) - x : x);
}

u8 i16_magx(i16 x)
{
    return u16_magx(x < 0 ? (INT16_MIN == x) - x : x);
}

u8 i32_magx(i32 x)
{
    return u32_magx(x < 0 ? (INT32_MIN == x) - x : x);
}

u8 i64_magx(i64 x)
{
    return u64_magx(x < 0 ? (INT64_MIN == x) - x : x);
}

u8 udigito(
    umax x,
    u8 n)
{
    assert(n < magoc_n);
    return (x >> 3 * n) & 7;
}

u8 udigitd(
    umax x,
    u8 n)
{
    assert(n < magdc_n);
    return (x / magdc[n]) % 10;
}

u8 udigitx(
    umax x,
    u8 n)
{
    assert(n < magxc_n);
    return (x >> 4 * n) & 0xf;
}

u8 idigito(
    imax x,
    i8 n)
{
    assert(n < magoc_n);
    umax d = x < 0 ? ~x + 1 : x;
    return (d >> 3 * n) & 7;
}

u8 idigitd(
    imax x,
    i8 n)
{
    assert(n < magdc_n);
    umax d = x < 0 ? ~x + 1 : x;
    return (d / magdc[n]) % 10;
}

u8 idigitx(
    imax x,
    i8 n)
{
    assert(n < magdc_n);
    umax d = x < 0 ? ~x + 1 : x;
    return (d >> 4 * n) & 0xf;
}

umax usliceo(
    umax x,
    u8 start,
    u8 n)
{
    assert(start < magoc_n);
    assert(n < magoc_n);
    u64 mask = (magoc[n] << 1) - 1;
    return (x >> 3 * start) & mask;
}

umax usliced(
    umax x,
    u8 start,
    u8 n)
{
    assert(start < magdc_n);
    assert(n < magdc_n);
    return
        (x / magoc[start])
        % magoc[start + n < magdc_n ? start + n : magdc_n - 1];
}

umax uslicex(
    umax x,
    u8 start,
    u8 n)
{
    assert(start < magxc_n);
    assert(n < magxc_n);
    u64 mask = (magxc[n] << 1) - 1;
    return (x >> 4 * start) & mask;
}

umax isliceo(
    imax x,
    u8 start,
    u8 n)
{
    assert(start < magxc_n);
    assert(n < magxc_n);
    u64 mask = (magoc[n] << 1) - 1;
    umax d = x < 0 ? ~x + 1 : x;
    return (d >> 3 * start) & mask;
}

umax isliced(
    imax x,
    u8 start,
    u8 n)
{
    assert(start < magxc_n);
    assert(n < magxc_n);
    umax d = x < 0 ? ~x + 1 : x;
    return
        (d / magxc[start])
        % magxc[start + n < magxc_n ? start + n : magxc_n - 1];
}

umax islicex(
    imax x,
    u8 start,
    u8 n)
{
    assert(start < magxc_n);
    assert(n < magxc_n);
    u64 mask = (magxc[n] << 1) - 1;
    umax d = x < 0 ? ~x + 1 : x;
    return (d >> 4 * start) & mask;
}

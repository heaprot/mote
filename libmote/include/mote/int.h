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

#ifndef mote_int_h
#define mote_int_h

#include <stddef.h>
#include <stdint.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uintptr_t uaddr;
typedef size_t usize;
typedef ptrdiff_t isize;

typedef uintmax_t umax;
typedef intmax_t imax;

/// Calculate octal magnitude (i.e. log_8(sign(x) * x), 1 for 0).
u8 u8_mago(u8 x);
/// Calculate octal magnitude (i.e. log_8(sign(x) * x), 1 for 0).
u8 u16_mago(u16 x);
/// Calculate octal magnitude (i.e. log_8(sign(x) * x), 1 for 0).
u8 u32_mago(u32 x);
/// Calculate octal magnitude (i.e. log_8(sign(x) * x), 1 for 0).
u8 u64_mago(u64 x);

/// Calculate decimal magnitude (i.e. log_10(sign(x) * x), 1 for 0).
u8 u8_magd(u8 x);
/// Calculate decimal magnitude (i.e. log_10(sign(x) * x), 1 for 0).
u8 u16_magd(u16 x);
/// Calculate decimal magnitude (i.e. log_10(sign(x) * x), 1 for 0).
u8 u32_magd(u32 x);
/// Calculate decimal magnitude (i.e. log_10(sign(x) * x), 1 for 0).
u8 u64_magd(u64 x);

/// Calculate hexadecimal magnitude (i.e. log_16(sign(x) * x), 1 for 0).
u8 u8_magx(u8 x);
/// Calculate hexadecimal magnitude (i.e. log_16(sign(x) * x), 1 for 0).
u8 u16_magx(u16 x);
/// Calculate hexadecimal magnitude (i.e. log_16(sign(x) * x), 1 for 0).
u8 u32_magx(u32 x);
/// Calculate hexadecimal magnitude (i.e. log_16(sign(x) * x), 1 for 0).
u8 u64_magx(u64 x);

/// Calculate octal magnitude (i.e. log_8(sign(x) * x), 1 for 0).
u8 i8_mago(i8 x);
/// Calculate octal magnitude (i.e. log_8(sign(x) * x), 1 for 0).
u8 i16_mago(i16 x);
/// Calculate octal magnitude (i.e. log_8(sign(x) * x), 1 for 0).
u8 i32_mago(i32 x);
/// Calculate octal magnitude (i.e. log_8(sign(x) * x), 1 for 0).
u8 i64_mago(i64 x);

/// Calculate decimal magnitude (i.e. log_10(sign(x) * x), 1 for 0).
u8 i8_magd(i8 x);
/// Calculate decimal magnitude (i.e. log_10(sign(x) * x), 1 for 0).
u8 i16_magd(i16 x);
/// Calculate decimal magnitude (i.e. log_10(sign(x) * x), 1 for 0).
u8 i32_magd(i32 x);
/// Calculate decimal magnitude (i.e. log_10(sign(x) * x), 1 for 0).
u8 i64_magd(i64 x);

/// Calculate hexadecimal magnitude (i.e. log_16(sign(x) * x), 1 for 0).
u8 i8_magx(i8 x);
/// Calculate hexadecimal magnitude (i.e. log_16(sign(x) * x), 1 for 0).
u8 i16_magx(i16 x);
/// Calculate hexadecimal magnitude (i.e. log_16(sign(x) * x), 1 for 0).
u8 i32_magx(i32 x);
/// Calculate hexadecimal magnitude (i.e. log_16(sign(x) * x), 1 for 0).
u8 i64_magx(i64 x);

#if   UINTMAX_MAX == UINT64_MAX
#define umax_mago u64_mago
#define umax_magd u64_magd
#define umax_magx u64_magx
#define imax_mago i64_mago
#define imax_magd i64_magd
#define imax_magx i64_magx
#elif UINTMAX_MAX == UINT32_MAX
#define umax_mago u32_mago
#define umax_magd u32_magd
#define umax_magx u32_magx
#define imax_mago i32_mago
#define imax_magd i32_magd
#define imax_magx i32_magx
#endif

#if   UINTPTR_MAX == UINT64_MAX
#define uaddr_mago u64_mago
#define uaddr_magd u64_magd
#define uaddr_magx u64_magx
#elif UINTPTR_MAX == UINT32_MAX
#define uaddr_mago u32_mago
#define uaddr_magd u32_magd
#define uaddr_magx u32_magx
#endif

#if   SIZE_MAX == UINT64_MAX
#define usize_mago u64_mago
#define usize_magd u64_magd
#define usize_magx u64_magx
#elif SIZE_MAX == UINT32_MAX
#define usize_mago u32_mago
#define usize_magd u32_magd
#define usize_magx u32_magx
#endif

#if   PTRDIFF_MAX == INT64_MAX
#define isize_mago i64_mago
#define isize_magd i64_magd
#define isize_magx i64_magx
#elif PTRDIFF_MAX == INT32_MAX
#define isize_mago i32_mago
#define isize_magd i32_magd
#define isize_magx i32_magx
#endif

/// Get `n`-th octal digit of `x`.
u8 udigito(
    umax x,
    u8 n);

/// Get `n`-th decimal digit of `x`.
u8 udigitd(
    umax x,
    u8 n);

/// Get `n`-th hexadecimal digit of `x`.
u8 udigitx(
    umax x,
    u8 n);

/// Get `n`-th octal digit of `x`.
u8 idigito(
    imax x,
    i8 n);

/// Get `n`-th decimal digit of `x`.
u8 idigitd(
    imax x,
    i8 n);

/// Get `n`-th hexadecimal digit of `x`.
u8 idigitx(
    imax x,
    i8 n);

/// Get `n` decimal digits of `x` starting at `start`.
umax usliceo(
    umax x,
    u8 start,
    u8 n);

/// Get `n` decimal digits of `x` starting at `start`.
umax usliced(
    umax x,
    u8 start,
    u8 n);

/// Get `n` decimal digits of `x` starting at `start`.
umax uslicex(
    umax x,
    u8 start,
    u8 n);

/// Get `n` decimal digits of `x` starting at `start`.
umax isliceo(
    imax x,
    u8 start,
    u8 n);

/// Get `n` decimal digits of `x` starting at `start`.
umax isliced(
    imax x,
    u8 start,
    u8 n);

/// Get `n` decimal digits of `x` starting at `start`.
umax islicex(
    imax x,
    u8 start,
    u8 n);

#define max(a, b) ((a) < (b) ? (b) : (a))
#define min(a, b) ((a) < (b) ? (a) : (b))

#endif

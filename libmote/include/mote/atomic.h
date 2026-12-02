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

#ifndef mote_atomic_h
#define mote_atomic_h

#include <limits.h>

#include "annotations.h"
#include "arch.h"
#include "bool.h"
#include "int.h"

static always_inline void atomic_barrier(void)
{
    asm volatile ("" ::: "memory");
}

static always_inline bool atomic_u8_cas(
    u8* location,
    u8 old,
    u8 new)
{
    bool ok;
    #if ARCH == x86_64
    asm volatile (
        "lock cmpxchg %[loc], %[new]"
        : [old] "+a"    (old),
          [loc] "+m"    (*location),
          [ok]  "=@ccz" (ok)
        : [new] "q"     (new)
        : "memory"
    );
    #else
    #error atomic_u8_cas() is not implemented for the target architecture
    #endif
    return ok;
}

static always_inline bool atomic_u16_cas(
    u16* location,
    u16 old,
    u16 new)
{
    bool ok;
    #if ARCH == x86_64
    asm volatile (
        "lock cmpxchg %[loc], %[new]"
        : [old] "+a"    (old),
          [loc] "+m"    (*location),
          [ok]  "=@ccz" (ok)
        : [new] "r"     (new)
        : "memory"
    );
    #else
    #error atomic_u16_cas() is not implemented for the target architecture
    #endif
    return ok;
}

static always_inline bool atomic_u32_cas(
    u32* location,
    u32 old,
    u32 new)
{
    bool ok;
    #if ARCH == x86_64
    asm volatile (
        "lock cmpxchg %[loc], %[new]"
        : [old] "+a"    (old),
          [loc] "+m"    (*location),
          [ok]  "=@ccz" (ok)
        : [new] "r"     (new)
        : "memory"
    );
    #else
    #error atomic_u32_cas() is not implemented for the target architecture
    #endif
    return ok;
}

static always_inline bool atomic_u64_cas(
    u64* location,
    u64 old,
    u64 new)
{
    bool ok;
    #if ARCH == x86_64
    asm volatile (
        "lock cmpxchg %[loc], %[new]"
        : [old] "+a"    (old),
          [loc] "+m"    (*location),
          [ok]  "=@ccz" (ok)
        : [new] "r"     (new)
        : "memory"
    );
    #else
    #error atomic_u64_cas() is not implemented for the target architecture
    #endif
    return ok;
}

static always_inline bool atomic_i8_cas(
    i8* location,
    i8 old,
    i8 new)
{
    return atomic_u8_cas((u8*)location, (u8)old, (u8)new);
}

static always_inline bool atomic_i16_cas(
    i16* location,
    i16 old,
    i16 new)
{
    return atomic_u16_cas((u16*)location, (u16)old, (u16)new);
}

static always_inline bool atomic_i32_cas(
    i32* location,
    i32 old,
    i32 new)
{
    return atomic_u32_cas((u32*)location, (u32)old, (u32)new);
}

static always_inline bool atomic_i64_cas(
    i64* location,
    i64 old,
    i64 new)
{
    return atomic_u64_cas((u64*)location, (u64)old, (u64)new);
}

static always_inline u8 atomic_u8_load(const u8* location)
{
    u8 out;
    #if ARCH == x86_64
    asm volatile (
        "mov %[out], %[loc]"
        : [out] "=q" (out)
        : [loc] "m"  (*location)
    );
    #else
    #error atomic_u8_load() is not implemented for the target architecture
    #endif
    return out;
}

static always_inline u16 atomic_u16_load(const u16* location)
{
    u16 out;
    #if ARCH == x86_64
    asm volatile (
        "mov %[out], %[loc]"
        : [out] "=r" (out)
        : [loc] "m"  (*location)
    );
    #else
    #error atomic_u16_load() is not implemented for the target architecture
    #endif
    return out;
}

static always_inline u32 atomic_u32_load(const u32* location)
{
    u32 out;
    #if ARCH == x86_64
    asm volatile (
        "mov %[out], %[loc]"
        : [out] "=r" (out)
        : [loc] "m"  (*location)
    );
    #else
    #error atomic_u32_load() is not implemented for the target architecture
    #endif
    return out;
}

static always_inline u64 atomic_u64_load(const u64* location)
{
    u64 out;
    #if ARCH == x86_64
    asm volatile (
        "mov %[out], %[loc]"
        : [out] "=r" (out)
        : [loc] "m"  (*location)
    );
    #else
    #error atomic_u64_load() is not implemented for the target architecture
    #endif
    return out;
}

static always_inline i8 atomic_i8_load(const i8* location)
{
    return atomic_u8_load((const u8*)location);
}

static always_inline i16 atomic_i16_load(const i16* location)
{
    return atomic_u16_load((const u16*)location);
}

static always_inline i32 atomic_i32_load(const i32* location)
{
    return atomic_u32_load((const u32*)location);
}

static always_inline i64 atomic_i64_load(const i64* location)
{
    return atomic_u64_load((const u64*)location);
}

static always_inline void atomic_u8_store(
    u8* location,
    u8 value)
{
    #if ARCH == x86_64
    asm volatile (
        "mov %[loc], %[new]"
        : [loc] "+m" (*location)
        : [new] "q"  (value)
    );
    #else
    #error atomic_u8_store() is not implemented for the target architecture
    #endif
}

static always_inline void atomic_u16_store(
    u16* location,
    u16 value)
{
    #if ARCH == x86_64
    asm volatile (
        "mov %[loc], %[new]"
        : [loc] "+m" (*location)
        : [new] "r"  (value)
    );
    #else
    #error atomic_u16_store() is not implemented for the target architecture
    #endif
}

static always_inline void atomic_u32_store(
    u32* location,
    u32 value)
{
    #if ARCH == x86_64
    asm volatile (
        "mov %[loc], %[new]"
        : [loc] "+m" (*location)
        : [new] "r"  (value)
    );
    #else
    #error atomic_u32_store() is not implemented for the target architecture
    #endif
}

static always_inline void atomic_u64_store(
    u64* location,
    u64 value)
{
    #if ARCH == x86_64
    asm volatile (
        "mov %[loc], %[new]"
        : [loc] "+m" (*location)
        : [new] "r"  (value)
    );
    #else
    #error atomic_u64_store() is not implemented for the target architecture
    #endif
}

static always_inline void atomic_i8_store(
    i8* location,
    i8 value)
{
    atomic_u8_store((u8*)location, (u8)value);
}

static always_inline void atomic_i16_store(
    i16* location,
    i16 value)
{
    atomic_u16_store((u16*)location, (u16)value);
}

static always_inline void atomic_i32_store(
    i32* location,
    i32 value)
{
    atomic_u32_store((u32*)location, (u32)value);
}

static always_inline void atomic_i64_store(
    i64* location,
    i64 value)
{
    atomic_u64_store((u64*)location, (u64)value);
}

#if UINTPTR_MAX == UINT64_MAX
#define atomic_uaddr_cas atomic_u64_cas
#define atomic_iaddr_cas atomic_i64_cas
#define atomic_uaddr_load atomic_u64_load
#define atomic_iaddr_load atomic_i64_load
#define atomic_uaddr_store atomic_u64_store
#define atomic_iaddr_store atomic_i64_store
#elif UINTPTR_MAX == UINT32_MAX
#define atomic_uaddr_cas atomic_u32_cas
#define atomic_iaddr_cas atomic_i32_cas
#define atomic_uaddr_load atomic_u32_load
#define atomic_iaddr_load atomic_i32_load
#define atomic_uaddr_store atomic_u32_store
#define atomic_iaddr_store atomic_i32_store
#endif

#if SIZE_MAX == UINT64_MAX
#define atomic_usize_cas atomic_u64_cas
#define atomic_isize_cas atomic_i64_cas
#define atomic_usize_load atomic_u64_load
#define atomic_isize_load atomic_i64_load
#define atomic_usize_store atomic_u64_store
#define atomic_isize_store atomic_i64_store
#elif SIZE_MAX == UINT32_MAX
#define atomic_usize_cas atomic_u32_cas
#define atomic_isize_cas atomic_i32_cas
#define atomic_usize_load atomic_u32_load
#define atomic_isize_load atomic_i32_load
#define atomic_usize_store atomic_u32_store
#define atomic_isize_store atomic_i32_store
#endif

#endif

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

#ifndef mote_mem_h
#define mote_mem_h

#include "int.h"

#include <stddef.h>
#include <string.h>

static inline uaddr alignaddr(
    uaddr addr,
    usize alignment)
{
    uaddr mask = (uaddr)alignment - 1;
    addr = (addr + mask) & ~mask;
    return alignment & mask ? 0 : addr;
}

static inline void* alignptr(
    const void* ptr,
    usize alignment)
{
    return (void*)alignaddr((uaddr)ptr, alignment);
}

#define alignmentof(type) ((usize)&((struct { u8 _; type x; } *) 0)->x)
#define containerof(ptr, type, field) ((type*)((uaddr)(ptr) - offsetof(type, field)))

typedef struct typesz { u16 size, alignment; } typesz;
#define typesz(type) ((typesz){ .size = sizeof(type), .alignment = alignmentof(type) })

#define memacpy(dest, src, size) (memcpy((void*)(dest), (const void*)(src), (size)))

#endif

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

#include <mote/allocator.h>
#include <mote/arena.h>
#include <mote/bool.h>
#include <mote/int.h>
#include <mote/mem.h>

#include <stdio.h>

enum { bufsz = 256, max_alignment = 32 };

static void test_arena_alloc(u8* buffer, bool* failed);

int main(void)
{
    bool failed = false;
    u8 buffer[bufsz + max_alignment - 1];

    for (usize offset = 0; offset < max_alignment; ++offset)
        test_arena_alloc(buffer + offset, &failed);

    return failed;
}

static void test_arena_alloc(u8* buffer, bool* failed)
{
    for (usize alignment = 1; alignment <= max_alignment; alignment <<= 1)
    {
        for (
            usize na = 1, nb = 1, nc = 1, lim = bufsz / 4 + bufsz / 2;
            na < lim || nb < lim || nc < lim;
            na += 3, nb += 5, nc += 4)
        {
            arena a = arena(buffer, bufsz);
            allocator aa = arena_allocator(&a);
            const usize counts[] = { na, nb, nc };
            usize used = 0;

            for (usize i = 0; i < sizeof(counts) / sizeof(counts[0]); ++i)
            {
                uaddr addr = alignaddr((uaddr)(buffer + used), alignment);
                usize end = addr - (uaddr)buffer + counts[i];
                bool fits = end <= bufsz;
                allocation mem = allocate(&aa, alignment, 1, counts[i]);
                if (fits == allocation_failed(&mem)
                    || (fits && mem.data.ptr != (void*)addr))
                {
                    printf("allocate(%zu, 1, %zu) with %zu/%d used expected %p\n",
                           alignment, counts[i], used, bufsz, fits ? (void*)addr : (void*)0);
                    *failed = true;
                    return;
                }
                if (fits)
                    used = end;
                if (a.used != (isize)used)
                {
                    printf("arena used %td bytes, expected %zu\n", a.used, used);
                    *failed = true;
                    return;
                }
            }
        }
    }
}

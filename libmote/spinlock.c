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

#include <mote/atomic.h>
#include <mote/bool.h>
#include <mote/pause.h>
#include <mote/spinlock.h>

#include <assert.h>

void spinlock_lock(spinlock* sl)
{
    assert(sl);
    while (!atomic_u8_cas(&sl->held, false, true))
    {
        while (atomic_u8_load(&sl->held))
            cpu_pause();
    }
    atomic_barrier();
}

u32 spinlock_lockn(
    spinlock* sl,
    u32 n)
{
    assert(sl);
    assert(n);

    for (u32 i = 0; i < n; ++i)
    {
        if (!atomic_u8_load(&sl->held) && atomic_u8_cas(&sl->held, false, true))
        {
            atomic_barrier();
            return i + 1;
        }
        cpu_pause();
    }

    return 0;
}

void spinlock_unlock(spinlock* sl)
{
    assert(sl);
    atomic_barrier();
    atomic_u8_store(&sl->held, false);
}

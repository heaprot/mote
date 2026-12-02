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

#ifndef mote_spinlock_h
#define mote_spinlock_h

#include "bool.h"
#include "int.h"

typedef struct spinlock { bool held; } spinlock;

/// Spin until the `spinlock` is acquired.
void spinlock_lock(spinlock*);

/// Poll up to `n` times until the spinlock is acquired.
///
/// @return Attempts it took to acquire.
/// @retval 0 Failed to acquire.
u32 spinlock_lockn(
    spinlock*,
    u32 n);

/// Unlock the `spinlock`.
void spinlock_unlock(spinlock*);

#endif

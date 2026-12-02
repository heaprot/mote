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

#ifndef mote_iterator_h
#define mote_iterator_h

#include "bool.h"
#include "int.h"

typedef struct iter
{
    /// Advance the iterator forward `steps` times.
    ///
    /// @return Count of steps actually advanced.
    usize (*const advance)(void* it, usize steps);

    /// Load the current value of the iterator into `out`. Unsafe: shouldn't
    /// check if the iterator is `done`.
    void (*const peek)(const void* it, void* out);

    /// Check if the iterator is in the done-state, i.e. if it's not pointing
    /// to a usable value.
    ///
    /// @retval true  Iterator was exhausted.
    /// @retval false Iterator points to a usable value.
    bool (*const done)(const void* it);
} iter;

/// Advance the iterator forward `steps` times.
///
/// @return Count of steps actually advanced.
usize iter_advance(
    const iter*,
    void* it,
    usize steps);

/// Load the current value of the iterator into `out`. Checks if the iterator
/// is exhausted before trying to load.
///
/// @return Count of steps actually advanced.
bool iter_peek(
    const iter*,
    const void* it,
    void* out);

/// Check if the iterator is in the done-state, i.e. if it's not pointing
/// to a usable value.
///
/// @retval true  Iterator was exhausted.
/// @retval false Iterator points to a usable value.
bool iter_done(
    const iter*,
    const void* it);

/// Advance the iterator forward once.
///
/// @retval true if the step actually happened.
/// @retval false if the step failed.
bool iter_step(
    const iter*,
    void* it);

/// Pull the current value pointed by an iterator into `out`, then advance.
/// Checks if the iterator is exhausted, intended to be used as a for/while
/// condition.
///
/// @retval true  The value was read successfully.
/// @retval false The iterator was already finished.
bool iterate(
    const iter*,
    void* it,
    void* out);

typedef void foreach_fn(void* it, void* ctx);

void foreach(
    const iter*,
    void* it,
    void* ctx,
    foreach_fn);

#endif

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
#include <mote/int.h>
#include <mote/iter.h>

usize iter_advance(
    const iter* iter,
    void* it,
    usize steps)
{
    return iter->advance(it, steps);
}

bool iter_peek(
    const iter* iter,
    const void* it,
    void* out)
{
    if (iter->done(it))
        return false;
    iter->peek(it, out);
    return true;
}

bool iter_done(
    const iter* iter,
    const void* it)
{
    return iter->done(it);
}

bool iter_step(
    const iter* iter,
    void* it)
{
    return iter->advance(it, 1);
}

bool iterate(
    const iter* iter,
    void* it,
    void* out)
{
    if (iter->done(it))
        return false;
    iter->peek(it, out);
    iter->advance(it, 1);
    return true;
}

void foreach(
    const iter* iter,
    void* it,
    void* ctx,
    foreach_fn fn)
{
    for (; !iter_done(iter, it); iter_step(iter, it))
        fn(it, ctx);
}

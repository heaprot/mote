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

#include <mote/time.h>
#include <string.h>

static bool timespec_equiv_eq(
    const void* a,
    const void* b)
{
    return !memcmp(a, b, sizeof(struct timespec));
}

const equiv* timespec_equiv(void)
{
    static const equiv vt =
    { .eq = timespec_equiv_eq, .eqv = timespec_equiv_eq };
    return &vt;
}

static bool timespec_ord_lt(
    const void* a_,
    const void* b_)
{
    const struct timespec* a = a_, *b = b_;
    return a->tv_sec == b->tv_sec
        ? a->tv_nsec < b->tv_nsec
        : a->tv_sec < b->tv_sec;
}

static bool timespec_ord_gt(
    const void* a_,
    const void* b_)
{
    const struct timespec* a = a_, *b = b_;
    return a->tv_sec == b->tv_sec
        ? a->tv_nsec > b->tv_nsec
        : a->tv_sec > b->tv_sec;
}

const ord* timespec_ord(void)
{
    static const ord vt = { .lt = timespec_ord_lt, .gt = timespec_ord_gt };
    return &vt;
}

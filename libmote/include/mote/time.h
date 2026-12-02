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

#ifndef mote_time_h
#define mote_time_h

#include "annotations.h"
#include "equiv.h"
#include "ord.h"

#include <time.h>

static always_inline struct timespec now(clockid_t clock_id)
{
    struct timespec tm;
    return clock_gettime(clock_id, &tm) < 0 ? (struct timespec){0} : tm;
}

static always_inline struct timespec timediff(
    const struct timespec* a,
    const struct timespec* b)
{
    struct timespec o =
    { .tv_sec  = a->tv_sec - b->tv_sec,
      .tv_nsec = a->tv_nsec - b->tv_nsec };
    o.tv_sec  -= o.tv_nsec < 0;
    o.tv_nsec += (o.tv_nsec < 0) * 1000000000;
    return o;
}

const equiv* timespec_equiv(void);
const ord* timespec_ord(void);

#endif

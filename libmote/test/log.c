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

#include <mote/iter.h>
#include <mote/list.h>
#include <mote/log.h>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void test_log_common(bool* failed);

int main(void)
{
    bool failed = false;

    test_log_common(&failed);

    return failed;
}

void test_log_common(bool* failed)
{
    static const usize log_bufsz = 4096;
    void* log_buffer = malloc(log_bufsz);
    arena memory = arena(log_buffer, log_bufsz);
    log l;
    log_init(&l, &memory);

    static const i32 n = 64;
    static const char template[] = "Loop entry: %d\n";
    static const char template_esc[] = "Loop entry: %d\\n";

    for (i32 i = 0; i < n; ++i)
    {
        i32 expected = 14 + (9 < i);
        i32 got = log_printf(&l, ll_trace + i % 5, 0, template, i);
        if (got != expected)
        {
            printf(
                "log_printf(&l, level, 0, \"%s\", %d) should've written %d bytes, "
                "got %d\n", template_esc, i, expected, got);
            *failed = true;
        }
    }

    i32 entry_n = 0;
    const iter* li = log_iter();
    log_it it = log_mkiter(&l, dlist_dir_forward);
    for (const log_entryh* entry; iterate(li, &it, &entry); ++entry_n)
    {
        if (!entry->at.tv_sec && !entry->at.tv_nsec)
        {
            printf(
                "log_printf(&l, level, 0, \"%s\", %d) failed to store the date\n",
                template_esc, entry_n);
            *failed = true;
        }
        const i32 expected_level = ll_trace + entry_n % 5;
        if (entry->level != expected_level)
        {
            static const char* labels[] = {
                [2 + ll_trace] = "ll_trace",
                [2 + ll_debug] = "ll_debug",
                [2 + ll_info]  = "ll_info",
                [2 + ll_warn]  = "ll_warn",
                [2 + ll_error] = "ll_error",
            };
            const char* expected = labels[2 + expected_level];
            const char* got = labels[2 + entry->level];
            printf(
                "log_printf(&l, %s, 0, \"%s\", %d) stored as %s\n",
                expected, template_esc, entry_n, got);
            *failed = true;
        }
        const i32 expected_size = 14 + (9 < entry_n);
        if (entry->size != expected_size)
        {
            printf(
                "log_printf(&l, 0, 0, \"%s\", %d) should've stored %d bytes "
                "got entry->size = %d\n",
                template_esc, entry_n, expected_size, entry->size);
            *failed = true;
        }
        else
        {
            char expected[32];
            memset(expected, 0, sizeof(expected));
            sprintf(expected, template, entry_n);
            const char* got = log_entry_data(entry);
            if (strncmp(expected, got, entry->size))
            {
                printf(
                    "log_printf(&l, 0, 0, \"%s\", %d) should've stored "
                    " \"%s\", got \"%.*s\"\n",
                    template_esc, entry_n, expected, entry->size, got);
                *failed = true;
            }
        }
    }

    if (entry_n != n)
    {
        printf("Expected %d log entries, iterated over %d\n", n, entry_n);
        *failed = true;
    }

    free(memory.mem.ptr);
}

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
#include <mote/queue.h>

#include <stdio.h>

static void test_deque_back(bool* failed);
static void test_deque_back_wrap(bool* failed);
static void test_deque_front(bool* failed);
static void test_deque_front_wrap(bool* failed);
static void test_deque_back_front_wrap(bool* failed);
static void test_deque_front_back_wrap(bool* failed);

int main(void)
{
    bool failed = false;

    test_deque_back(&failed);
    test_deque_back_wrap(&failed);
    test_deque_front(&failed);
    test_deque_front_wrap(&failed);
    test_deque_back_front_wrap(&failed);
    test_deque_front_back_wrap(&failed);

    return failed;
}

#define str(x) str_(x)
#define str_(x) #x

static void test_deque_back(bool* failed)
{
    {
        #define t u8
        #define cap ((u32)256)
        #define n (cap - 1)
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_back(&dq, input, n);
            const i32 popped = deque_peek_back(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_back(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_back(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_back(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t u16
        #define cap ((u32)256)
        #define n (cap - 1)
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_back(&dq, input, n);
            const i32 popped = deque_peek_back(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_back(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_back(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_back(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t u32
        #define cap ((u32)256)
        #define n (cap - 1)
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_back(&dq, input, n);
            const i32 popped = deque_peek_back(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_back(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_back(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_back(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t umax
        #define cap ((u32)256)
        #define n (cap - 1)
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_back(&dq, input, n);
            const i32 popped = deque_peek_back(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_back(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_back(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_back(&dq, output, %u)/%s[%u]: expected %lu, got %lu\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }
}

static void test_deque_back_wrap(bool* failed)
{
    {
        #define t u8
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_back(&dq, input, n);
            const i32 popped = deque_peek_back(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_back(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_back(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_back(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t u16
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_back(&dq, input, n);
            const i32 popped = deque_peek_back(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_back(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_back(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_back(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t u32
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_back(&dq, input, n);
            const i32 popped = deque_peek_back(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_back(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_back(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_back(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t umax
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_back(&dq, input, n);
            const i32 popped = deque_peek_back(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_back(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_back(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_back(&dq, output, %u)/%s[%u]: expected %lu, got %lu\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }
}

static void test_deque_front(bool* failed)
{
    {
        #define t u8
        #define cap ((u32)256)
        #define n (cap - 1)
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n - 1;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_front(&dq, input, n);
            const i32 popped = deque_peek_front(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_front(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_front(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_front(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t u16
        #define cap ((u32)256)
        #define n (cap - 1)
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n - 1;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_front(&dq, input, n);
            const i32 popped = deque_peek_front(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_front(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_front(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_front(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t u32
        #define cap ((u32)256)
        #define n (cap - 1)
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n - 1;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_front(&dq, input, n);
            const i32 popped = deque_peek_front(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_front(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_front(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_front(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t umax
        #define cap ((u32)256)
        #define n (cap - 1)
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n - 1;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_front(&dq, input, n);
            const i32 popped = deque_peek_front(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_front(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_front(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_front(&dq, output, %u)/%s[%u]: expected %lu, got %lu\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }
}

static void test_deque_front_wrap(bool* failed)
{
    {
        #define t u8
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_front(&dq, input, n);
            const i32 popped = deque_peek_front(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_front(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_front(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_front(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t u16
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_front(&dq, input, n);
            const i32 popped = deque_peek_front(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_front(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_front(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_front(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t u32
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_front(&dq, input, n);
            const i32 popped = deque_peek_front(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_front(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_front(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_front(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t umax
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[n - 1 - i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_front(&dq, input, n);
            const i32 popped = deque_peek_front(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_front(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_front(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_front(&dq, output, %u)/%s[%u]: expected %lu, got %lu\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }
}

static void test_deque_back_front_wrap(bool* failed)
{
    {
        #define t u8
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_back(&dq, input, n);
            const i32 popped = deque_peek_front(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_back(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_front(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_front(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t u16
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_back(&dq, input, n);
            const i32 popped = deque_peek_front(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_back(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_front(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_front(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t u32
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_back(&dq, input, n);
            const i32 popped = deque_peek_front(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_back(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_front(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_front(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t umax
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_back(&dq, input, n);
            const i32 popped = deque_peek_front(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_back(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_front(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_front(&dq, output, %u)/%s[%u]: expected %lu, got %lu\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }
}

static void test_deque_front_back_wrap(bool* failed)
{
    {
        #define t u8
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_front(&dq, input, n);
            const i32 popped = deque_peek_back(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_front(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_back(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_back(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t u16
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_front(&dq, input, n);
            const i32 popped = deque_peek_back(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_front(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_back(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_back(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t u32
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_front(&dq, input, n);
            const i32 popped = deque_peek_back(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_front(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_back(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_back(&dq, output, %u)/%s[%u]: expected %u, got %u\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }

    {
        #define t umax
        #define cap ((u32)256)
        #define n cap
        u8 buffer[cap * sizeof(t)];
        deque dq = deque(t, buffer, cap);
        dq.start = dq.end = n / 2;

        t input[n] = {0};
        t expected[n] = {0};
        t output[n] = {0};

        {
            umax a = 0, b = 1;
            for (u32 i = 0; i < n; ++i)
            {
                umax next = a + b;
                expected[i] = input[i] = (t)a;
                a = b, b = next;
            }
        }

        {
            const i32 pushed = deque_push_front(&dq, input, n);
            const i32 popped = deque_peek_back(&dq, output, n);
            if (pushed != n)
            {
                printf(
                    "deque_push_front(&dq, input, %u)/%s: pushed %u items\n",
                    n, str(t), pushed);
                *failed = true;
            }
            if (popped != n)
            {
                printf(
                    "deque_pop_back(&dq, output, %u)/%s: popped %u items\n",
                    n, str(t), popped);
                *failed = true;
            }
            for (u32 i = 0; i < n; ++i)
            {
                if (expected[i] == output[i])
                    continue;
                printf(
                    "deque_pop_back(&dq, output, %u)/%s[%u]: expected %lu, got %lu\n",
                    n, str(t), i, expected[i], output[i]);
                *failed = true;
            }
        }

        #undef n
        #undef cap
        #undef t
    }
}

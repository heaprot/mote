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

#include "mote/mem.h"
#include <mote/annotations.h>
#include <mote/arena.h>
#include <mote/atomic.h>
#include <mote/bool.h>
#include <mote/equiv.h>
#include <mote/iter.h>
#include <mote/list.h>
#include <mote/log.h>
#include <mote/ord.h>
#include <mote/queue.h>
#include <mote/show.h>
#include <mote/source.h>
#include <mote/spinlock.h>
#include <mote/test.h>
#include <mote/time.h>

#include <assert.h>
#include <errno.h>
#include <pthread.h>
#include <stdarg.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <time.h>

#define job_cap 0x80

struct test_ctx
{
    struct
    {
        listh all;
        listh outcome;
    } results;

    const test* parent;
    struct timespec start, end;

    bool failed;

    log log;

    struct { char* expected, *got; u32 size; } display;
};

typedef struct
{
    u8 jobs;
    bool help;
    bool list;
    u32 logmem;
} config;

static inline i32 test_warnf(
    const char* restrict fmt,
    ...)
{
    va_list arg;
    va_start(arg, fmt);
    fputs("[\x1b[33mwarning\x1b[0m] ", stderr);
    i32 wrote = vfprintf(stderr, fmt, arg);
    va_end(arg);
    return wrote;
}

static inline noreturn void test_fatalf(
    const char* restrict fmt,
    ...)
{
    va_list arg;
    va_start(arg, fmt);
    fputs("[\x1b[31mfatal\x1b[0m] ", stderr);
    vfprintf(stderr, fmt, arg);
    va_end(arg);
    exit(-1);
}

static inline u32 read_numopt(const char* restrict opt)
{
    errno = 0;
    char* end;
    const u32 len = strlen(opt);
    if (10 < len)
        goto fail;

    u64 parsed = strtoul(opt, &end, 10);
    if (end + 2 < opt + len || errno || 0xffffffff < parsed)
        goto fail;

    u64 result = parsed;
    if (end == opt + len)
        return result;
    else if (!strncmp(end, "Ki", 2))
        result <<= 10;
    else if (!strncmp(end, "Mi", 2))
        result <<= 20;
    else if (!strncmp(end, "K", 2))
        result *= 1000;
    else if (!strncmp(end, "M", 2))
        result *= 1000000;
    else
        goto fail;

    if (0xffffffff < result)
        goto fail;

    return result;

fail:
    errno = 0;
    test_warnf("invalid numeric argument '%s'\n", opt);
    return 0;
}

static inline config parse_options(
    int argc,
    const char** argv)
{
    config config = {0};
    for (int i = 1; i < argc; ++i)
    {
        const char* arg = argv[i];
        const char* valstr;
        u32 numval;
        i32 optlen = 2;

        if (arg[0] != '-')
        {
            test_warnf("unexpected argument '%s'\n", arg);
            continue;
        }

        switch ((i32)arg[1])
        {
        case '-':
        {
            if (!strncmp(arg + 2, "jobs", 5))
            {
                optlen = 6;
                if ((valstr = argv[++i]), i < argc)
                    goto missing_value;
                goto jobsv;
            }
            if (!strncmp(arg + 2, "help", 5))
            {
                case 'h':
                    config.help = true;
                    continue;
            }
            if (!strncmp(arg + 2, "list", 5))
            {
                case 'l':
                    config.list = true;
                    continue;
            }
            if (!strncmp(arg + 2, "log-memory", 11))
            {
                optlen = 12;
                if ((valstr = argv[++i]), i < argc)
                    goto missing_value;
                goto logmemv;
            }
            optlen = strlen(arg);
            goto unknown_option;
        }
        case 'j':
        {
            optlen = 2;
            if (arg[2])
                valstr = arg + 2;
            else if (i + 1 < argc)
                valstr = argv[++i];
            else
                goto missing_value;

jobsv:
            numval = read_numopt(valstr);
            static const u32 cap = job_cap;
            if (cap < numval)
            {
                test_warnf("capping jobs to %d\n", cap);
                numval = cap;
            }
            config.jobs = numval;
            continue;
        }
        case 'm':
            optlen = 2;
            if (arg[2])
                valstr = arg + 2;
            else if (i + 1 < argc)
                valstr = argv[++i];
            else
                goto missing_value;

logmemv:
            config.logmem = read_numopt(valstr);
            continue;
        }

unknown_option:
        test_warnf("unknown option '%.*s'\n", optlen, arg);
        continue;

missing_value:
        test_warnf("option '%.*s' expects a value\n", optlen, arg);
    }

    config.jobs = config.jobs ? config.jobs : 1;
    config.logmem = config.logmem ? config.logmem : 0x10000;

    return config;
}

static always_inline void help(const char* argv0)
{
    printf(
        "Usage: %s [options]\n"
        "Options:\n"
        , argv0);

    static const struct { const char *l, *s, *d; } options[] =
    {
        {"list", "l", "List the tests in this suite."},
        {"jobs", "j", "Parallel test cases to run."},
        {"log-memory", "m", "Log memory limit."},
    };
    static const u32 options_n = sizeof(options) / sizeof(options[0]);
    u32 lcw = 0;

    for (int i = 0; i < options_n; ++i)
    {
        u32 l = strlen(options[i].l);
        lcw = lcw < l ? l : lcw;
    }

    for (int i = 0; i < options_n; ++i)
    {
        switch ((!!options[i].l << 1) | (!!options[i].s))
        {
        case 1:
            printf("    %*s  -%s  %s\n", lcw, "", options[i].s, options[i].d);
            break;
        case 2:
            printf("  --%-*s       %s\n", lcw, options[i].l, options[i].d);
            break;
        case 3:
            printf("  --%-*s  -%s  %s\n", lcw, options[i].l, options[i].s, options[i].d);
            break;
        }
    }
}

static always_inline void list_suite(
    const char* argv0,
    const test* suite)
{
    for (const test* cur = suite; cur->run; ++cur)
    {
        assert(cur->name);
        printf("%s:%s\n", argv0, cur->name);
    }
}

typedef struct test_runtime
{
    const test* suite;
    test_ctx* runs;
    u32 n;
    u32 cursor;

    bool stopping;

    config config;

    struct
    {
        deque tasks;
        pthread_mutex_t mutex;
        pthread_cond_t update;
    } output;

    struct
    {
        list consume;
    } worker_memory;

    struct
    {
        struct
        {
            list list;
            u32 size;
        } ok, failed, all;
    } results;
} test_runtime;

typedef struct task
{
    const test* in;
    test_ctx* out;
} task;

static inline task take(test_runtime* rt)
{
    assert(rt);
    task task = {0};
    u32 index;
    do
    {
        if (rt->n <= (index = atomic_u32_load(&rt->cursor)))
            return task;
    }
    while (!atomic_u32_cas(&rt->cursor, index, index + 1));

    task.in  = rt->suite + index;
    task.out = rt->runs + index;
    return task;
}

typedef struct consumer_memory
{
    listh consume;
    test_runtime* rt;
    arena log_arena;
    u8 log_data[];
} consumer_memory;

static consumer_memory* create_consumer_memory(test_runtime* rt)
{
    const u32 logcap = rt->config.logmem;
    consumer_memory* frame = malloc(sizeof(listh) + sizeof(void*) + sizeof(arena) + logcap);
    if (!frame)
        return 0;
    frame->rt = rt;
    frame->log_arena = (arena){ .mem.ptr = frame->log_data, .capacity = logcap, .used = 0 };
    list_append(&rt->worker_memory.consume, &frame->consume);
    return frame;
}

static void destroy_consumer_memory(test_runtime* rt)
{
    while (rt->worker_memory.consume.first)
    {
        listh* h = list_unprepend(&rt->worker_memory.consume);
        free(h);
    }
}

static void* consume(void* cmem_)
{
    assert(cmem_);
    consumer_memory* cmem = cmem_;
    test_runtime* rt = cmem->rt;
    arena* memory = &cmem->log_arena;

    pthread_mutex_t* omutex = &rt->output.mutex;
    pthread_cond_t* oupdate = &rt->output.update;

    task task = {0};
    for (; (task = take(rt)).in;)
    {
        const test* test = task.in;
        test_ctx* ctx = task.out;

        ctx->parent = task.in;

        log_init(&ctx->log, memory);
        ctx->log.config.clock = CLOCK_THREAD_CPUTIME_ID;

        ctx->start = now(CLOCK_THREAD_CPUTIME_ID);
        test->run(ctx);
        ctx->end = now(CLOCK_THREAD_CPUTIME_ID);

        pthread_mutex_lock(omutex);
        while (deque_full(&rt->output.tasks) && !rt->stopping)
            pthread_cond_wait(oupdate, omutex);

        if (rt->stopping)
        {
            pthread_mutex_unlock(omutex);
            goto stop;
        }

        list_append(&rt->results.all.list, &ctx->results.all);

        if (ctx->failed)
        {
            list_append(&rt->results.failed.list, &ctx->results.outcome);
            ++rt->results.failed.size;
        }
        else
        {
            list_append(&rt->results.ok.list, &ctx->results.outcome);
            ++rt->results.ok.size;
        }

        deque_push_back(&rt->output.tasks, &ctx, 1);

        pthread_cond_signal(oupdate);
        pthread_mutex_unlock(omutex);
    }

stop:
    return 0;
}

static void show_outcome(
    const test_runtime* rt,
    const test_ctx* ctx)
{
    struct timespec dur = timediff(&ctx->end, &ctx->start);

    printf(
        "[\x1b[%s\x1b[0m] %s%s\x1b[0m (%d.%09d)\n",
        ctx->failed ? "31m-"  : "32m+",
        ctx->failed ? "\x1b[31m" : "",
        ctx->parent->name,
        (i32)dur.tv_sec, (i32)dur.tv_nsec);

    {
        const iter* iter = log_iter();
        log_it it = log_mkiter(&ctx->log, dlist_dir_forward);
        for (log_entryh* entry; iterate(iter, &it, &entry);)
        {
            const char* data = log_entry_data(entry);
            static const struct
            {
                u8 id;
                char label;
            } color[] =
            {
                [ll_trace + 2] = { 35, '*' },
                [ll_debug + 2] = { 32, '?' },
                [ll_info  + 2] = { 0,  'i' },
                [ll_warn  + 2] = { 33, '!' },
                [ll_error + 2] = { 31, 'E' },
            };

            const u8 l = entry->level + 2;
            const struct timespec at = timediff(&entry->at, &ctx->start);

            printf(
                "<\x1b[%dm%c\x1b[0m> %lu.%09u %.*s",
                color[l].id, color[l].label,
                at.tv_sec, (u32)at.tv_nsec,
                entry->size, data);
        }
    }
}

static void* report(void* rt_)
{
    test_runtime* rt = rt_;

    pthread_mutex_t* mutex = &rt->output.mutex;
    pthread_cond_t* update = &rt->output.update;
    deque* tasks = &rt->output.tasks;

    const test_ctx* jobs[8];

    for (;;)
    {
        pthread_mutex_lock(mutex);

        while (!tasks->size && !rt->stopping)
            pthread_cond_wait(update, mutex);

        if (!tasks->size && rt->stopping)
        {
            pthread_mutex_unlock(mutex);
            break;
        }

        i32 n = deque_pop_front(tasks, jobs, sizeof(jobs) / sizeof(*jobs));
        pthread_cond_signal(update);
        pthread_mutex_unlock(mutex);

        for (i32 i = 0; i < n; ++i)
            show_outcome(rt, jobs[i]);
    }

    return 0;
}

static const char* pthread_failure_reason(u32 error)
{
    switch (errno)
    {
    case EAGAIN:
        return "insufficient resources or a system-imposed thread limit was reached";
    case EINVAL:
        return "invalid attributes object";
    case EPERM:
        return "insufficient permissions to apply chosen thread attributes";
    default:
        return "unknown reason";
    }
}

static void start_threads(
    test_runtime* rt,
    pthread_t* output,
    pthread_t* input)
{
    pthread_attr_t attr;
    if ((errno = pthread_attr_init(&attr)))
    {
        test_fatalf(
            "could not init thread attributes object: %s\n",
            strerror(errno));
    }

    if ((errno = pthread_create(output, &attr, report, rt)))
    {
        test_fatalf(
            "couldn't start the output thread: %s\n",
            pthread_failure_reason(errno));
    }

    for (u32 i = 0; i < rt->config.jobs; ++i)
    {
        consumer_memory* mem = create_consumer_memory(rt);
        if (!mem)
        {
            rt->config.jobs = i;
            if (i)
            {
                test_warnf(
                    "capping jobs to %u due to failure to allocate log area; "
                    "this probably means the following test runs are cooked\n", i);
            }
            break;
        }

        if ((errno = pthread_create(input + i, &attr, consume, mem)))
        {
            rt->config.jobs = i;
            if (i)
            {
                test_warnf(
                    "capping jobs to %u due to an error while starting a "
                    "worker thread: %s\n", i, pthread_failure_reason(errno));
            }
            break;
        }
    }

    if (!rt->config.jobs)
    {
        test_fatalf(
            "couldn't start a single worker thread: %s\n",
            pthread_failure_reason(errno));
    }

    pthread_attr_destroy(&attr);
}

int test_suite_main(
    const test* suite,
    int argc,
    const char** argv)
{
    assert(suite);
    assert(argc);
    assert(argv);

    test_runtime rt = {0};
    rt.config = parse_options(argc, argv);

    if (rt.config.help)
        return help(argv[0]), 0;

    if (rt.config.list)
        return list_suite(argv[0], suite), 0;

    rt.suite = suite;
    for (; suite[rt.n].run; ++rt.n)
        /* Count cases */;

    rt.runs = malloc(sizeof(test_ctx) * rt.n);
    memset(&rt.results, 0, sizeof(rt.results));

    {
        static const u32 dqsize = 32;
        void* buffer = malloc(sizeof(test_ctx*) * dqsize);
        rt.output.tasks = deque(test_ctx*, buffer, dqsize);
    }

    struct
    {
        pthread_t output;
        pthread_t workers[job_cap];
    } threads;

    start_threads(&rt, &threads.output, threads.workers);

    for (i32 i = 0; i < rt.config.jobs; ++i)
        pthread_join(threads.workers[i], 0);

    pthread_mutex_lock(&rt.output.mutex);
    rt.stopping = true;
    pthread_cond_signal(&rt.output.update);
    pthread_mutex_unlock(&rt.output.mutex);
    pthread_join(threads.output, 0);

    free(rt.runs);
    free(rt.output.tasks.buffer);
    destroy_consumer_memory(&rt);

    return !!rt.results.failed.size;
}

void test_fail_(
    test_ctx* ctx,
    source_location loc,
    const char* restrict fmt,
    ...)
{
    assert(ctx);
    ctx->failed = true;

    spinlock_lock(&ctx->log.lock);
    log_builder b = log_build(&ctx->log, ll_error, 0);
    if (!b.entry)
        goto unlock;

    i32 wrote = log_builder_printf(&b, "%s:%u ", loc.file, loc.line);
    if (wrote <= 0)
        goto unlock;

    va_list arg;
    va_start(arg, fmt);
    log_builder_vprintf(&b, fmt, arg);
    va_end(arg);

    log_builder_write(&b, "\n", 1);

unlock:
    spinlock_unlock(&ctx->log.lock);
}

static always_inline void test_fail_comparison(
    test_ctx* ctx,
    source_location loc,
    const show* show,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    va_list arg,
    const char* op)
{
    assert(ctx);
    assert(show);

    ctx->failed = true;

    char expected_str[128] = {0};
    char got_str[128] = {0};

    static const char failed_to_display[] = "<failed to display>";
    if (!display(show, 0, expected, expected_str, 128))
        memmove(expected_str, failed_to_display, sizeof(failed_to_display));
    if (!display(show, 0, got, got_str, 128))
        memmove(got_str, failed_to_display, sizeof(failed_to_display));

    spinlock_lock(&ctx->log.lock);

    log_builder b = log_build(&ctx->log, ll_error, 0);
    if (!b.entry)
        goto unlock;

    u32 width = strlen(op);
    width = 3 < width ? width : 3;

    i32 wrote;
    if ((wrote = log_builder_printf(&b, "%s:%u ", loc.file, loc.line)) <= 0)
        goto unlock;
    if ((wrote = log_builder_vprintf(&b, fmt, arg)) <= 0)
        goto unlock;
    if ((wrote = log_builder_printf(&b, "\n%-*s %s\n%-*s %s\n", width, op, expected_str, width, "got", got_str)) <= 0)
        goto unlock;

unlock:
    spinlock_unlock(&ctx->log.lock);
}

void test_eq_(
    test_ctx* ctx,
    source_location loc,
    const equiv* equiv,
    const show* show,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...)
{
    assert(equiv);
    if (eeq(equiv, expected, got))
        return;

    va_list arg;
    va_start(arg, fmt);
    test_fail_comparison(ctx, loc, show, expected, got, fmt, arg, "eq");
    va_end(arg);
}

void test_neq_(
    test_ctx* ctx,
    source_location loc,
    const equiv* equiv,
    const show* show,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...)
{
    assert(equiv);
    if (!eeq(equiv, expected, got))
        return;

    va_list arg;
    va_start(arg, fmt);
    test_fail_comparison(ctx, loc, show, expected, got, fmt, arg, "neq");
    va_end(arg);
}

void test_eqv_(
    test_ctx* ctx,
    source_location loc,
    const equiv* equiv,
    const show* show,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...)
{
    assert(equiv);
    if (eeqv(equiv, expected, got))
        return;

    va_list arg;
    va_start(arg, fmt);
    test_fail_comparison(ctx, loc, show, expected, got, fmt, arg, "eqv");
    va_end(arg);
}

void test_neqv_(
    test_ctx* ctx,
    source_location loc,
    const equiv* equiv,
    const show* show,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...)
{
    assert(equiv);
    if (!eeqv(equiv, expected, got))
        return;

    va_list arg;
    va_start(arg, fmt);
    test_fail_comparison(ctx, loc, show, expected, got, fmt, arg, "neqv");
    va_end(arg);
}

void test_lt_(
    test_ctx* ctx,
    source_location loc,
    const ord* ord,
    const show* show,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...)
{
    assert(ord);
    if (!olt(ord, expected, got))
        return;

    va_list arg;
    va_start(arg, fmt);
    test_fail_comparison(ctx, loc, show, expected, got, fmt, arg, "lt");
    va_end(arg);
}

void test_gt_(
    test_ctx* ctx,
    source_location loc,
    const ord* ord,
    const show* show,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...)
{
    assert(ord);
    if (!ogt(ord, expected, got))
        return;

    va_list arg;
    va_start(arg, fmt);
    test_fail_comparison(ctx, loc, show, expected, got, fmt, arg, "gt");
    va_end(arg);
}

void test_lteq_(
    test_ctx* ctx,
    source_location loc,
    const ord* ord,
    const equiv* equiv,
    const show* show,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...)
{
    assert(ord);
    if (!lteq(ord, equiv, expected, got))
        return;

    va_list arg;
    va_start(arg, fmt);
    test_fail_comparison(ctx, loc, show, expected, got, fmt, arg, "lteq");
    va_end(arg);
}

void test_gteq_(
    test_ctx* ctx,
    source_location loc,
    const ord* ord,
    const equiv* equiv,
    const show* show,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...)
{
    assert(ord);
    if (!gteq(ord, equiv, expected, got))
        return;

    va_list arg;
    va_start(arg, fmt);
    test_fail_comparison(ctx, loc, show, expected, got, fmt, arg, "gteq");
    va_end(arg);
}

void test_lteqv_(
    test_ctx* ctx,
    source_location loc,
    const ord* ord,
    const equiv* equiv,
    const show* show,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...)
{
    assert(ord);
    if (!lteqv(ord, equiv, expected, got))
        return;

    va_list arg;
    va_start(arg, fmt);
    test_fail_comparison(ctx, loc, show, expected, got, fmt, arg, "lteqv");
    va_end(arg);
}

void test_gteqv_(
    test_ctx* ctx,
    source_location loc,
    const ord* ord,
    const equiv* equiv,
    const show* show,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...)
{
    assert(ord);
    if (!gteqv(ord, equiv, expected, got))
        return;

    va_list arg;
    va_start(arg, fmt);
    test_fail_comparison(ctx, loc, show, expected, got, fmt, arg, "gteqv");
    va_end(arg);
}

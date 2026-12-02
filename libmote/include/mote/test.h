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

#ifndef mote_test_h
#define mote_test_h

#include "equiv.h"
#include "log.h"
#include "ord.h"
#include "show.h"
#include "source.h"

typedef struct test_ctx test_ctx;

typedef struct test
{
    const char* name;
    void (*run)(test_ctx*);
} test;

#define test(name) test_(name)
#define test_(name_) ((test){ .name = (#name_), .run = test_sym(name_) })

#define test_fn(name) void test_sym(name)(test_ctx* ctx)
#define test_sym(name) test_fn_ ## name

#define test_suite(...)                                \
        int main(int argc, const char** argv)          \
        {                                              \
            const test suite[] = { __VA_ARGS__, {0} }; \
            return test_suite_main(suite, argc, argv); \
        } enum {test_suite}

int test_suite_main(
    const test* suite,
    int argc,
    const char** argv);

/// Fail current run and log a message.
void test_fail_(
    test_ctx*,
    source_location,
    const char* restrict fmt,
    ...);
#define test_fail(...) test_fail_(ctx, source_location(), __VA_ARGS__)

/// Fail current run if eq(expected, got) fails.
void test_eq_(
    test_ctx*,
    source_location,
    const equiv*,
    const show*,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...);
#define test_eq(equiv, show, expected, got, ...) \
        test_eq_(ctx, source_location(), (equiv), (show), (expected), (got), __VA_ARGS__)

/// Fail current run if eq(nexpected, got) succeeds.
void test_neq_(
    test_ctx*,
    source_location,
    const equiv*,
    const show*,
    const void* nexpected,
    const void* got,
    const char* restrict fmt,
    ...);
#define test_neq(equiv, show, expected, got, ...) \
        test_neq_(ctx, source_location(), (equiv), (show), (expected), (got), __VA_ARGS__)

/// Fail current run if eqv(expected, got) fails.
void test_eqv_(
    test_ctx*,
    source_location,
    const equiv*,
    const show*,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...);
#define test_eqv(equiv, show, expected, got, ...) \
        test_eqv_(ctx, source_location(), (equiv), (show), (expected), (got), __VA_ARGS__)

/// Fail current run if eqv(nexpected, got) succeeds.
void test_neqv_(
    test_ctx*,
    source_location,
    const equiv*,
    const show*,
    const void* nexpected,
    const void* got,
    const char* restrict fmt,
    ...);
#define test_neqv(equiv, show, expected, got, ...) \
        test_neqv_(ctx, source_location(), (equiv), (show), (expected), (got), __VA_ARGS__)

/// Fail current run if lt(expected, got) fails.
void test_lt_(
    test_ctx*,
    source_location,
    const ord*,
    const show*,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...);
#define test_lt(equiv, show, expected, got, ...) \
        test_lt_(ctx, source_location(), (equiv), (show), (expected), (got), __VA_ARGS__)

/// Fail current run if gt(expected, got) fails.
void test_gt_(
    test_ctx*,
    source_location,
    const ord*,
    const show*,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...);
#define test_gt(equiv, show, expected, got, ...) \
        test_gt_(ctx, source_location(), (equiv), (show), (expected), (got), __VA_ARGS__)

/// Fail current run if lteq(expected, got) fails.
void test_lteq(
    test_ctx*,
    source_location,
    const ord*,
    const equiv*,
    const show*,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...);
#define test_lteq(equiv, show, expected, got, ...) \
        test_lteq_(ctx, source_location(), (equiv), (show), (expected), (got), __VA_ARGS__)

/// Fail current run if gteq(expected, got) fails.
void test_gteq(
    test_ctx*,
    source_location,
    const ord*,
    const equiv*,
    const show*,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...);
#define test_gteq(equiv, show, expected, got, ...) \
        test_gteq_(ctx, source_location(), (equiv), (show), (expected), (got), __VA_ARGS__)

/// Fail current run if lteqv(expected, got) fails.
void test_lteqv(
    test_ctx*,
    source_location,
    const ord*,
    const equiv*,
    const show*,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...);
#define test_lteqv(equiv, show, expected, got, ...) \
        test_lteqv_(ctx, source_location(), (equiv), (show), (expected), (got), __VA_ARGS__)

/// Fail current run if gteqv(expected, got) fails.
void test_gteqv(
    test_ctx*,
    source_location,
    const ord*,
    const equiv*,
    const show*,
    const void* expected,
    const void* got,
    const char* restrict fmt,
    ...);
#define test_gteqv(equiv, show, expected, got, ...) \
        test_gteqv_(ctx, source_location(), (equiv), (show), (expected), (got), __VA_ARGS__)

#endif

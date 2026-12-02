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

#ifndef mote_log_h
#define mote_log_h

#include "arena.h"
#include "bool.h"
#include "int.h"
#include "list.h"
#include "spinlock.h"
#include "time.h"
#include "writer.h"

#include <stdarg.h>

typedef enum
{
    ll_trace = -2,
    ll_debug = -1,
    ll_info  =  0,
    ll_warn  =  1,
    ll_error =  2,
} log_level;

typedef struct log_entryh
{
    dlist32h entries;
    struct timespec at;
    u32 size;
    i8 level;
} log_entryh;

typedef struct log_frame
{
    dlist32h frames;
    u32 entry;
} log_frame;

typedef struct log_thread
{
    u32 name;
    struct log_thread_size
    {
        u32 entries;
        u32 bytes;
    } size;
    dlist32 frames;
} log_thread;

typedef struct log_pageh
{
    dlist32h pages;
    u32 size;
    u32 capacity;
} log_pageh;

typedef struct log
{
    arena* memory;
    dlist32 pages;
    dlist32 entries;
    struct
    {
        u16 pages;
        u16 threads;
        u32 entries;
        usize bytes;
    } size;
    spinlock lock;
    struct
    {
        u8 page_size;
        u8 clock;
    } config;
} log;

bool log_init(
    log*,
    arena* memory);

u16 log_mkthread(
    log*,
    const char* restrict name);

const log_thread* log_get_thread(
    const log*,
    u16);

const log_entryh* log_get_entry(
    const log*,
    u32);

const log_frame* log_get_frame(
    const log*,
    u32);

const char* log_thread_name(
    const log*,
    const dlist32* thread);

struct log_thread_size log_thread_size(
    const log*,
    const dlist32* thread);

i32 log_write(
    log*,
    log_level level,
    const u16* tags,
    const char* restrict data,
    i32 size);

i32 log_vprintf(
    log*,
    log_level level,
    const u16* tags,
    const char* restrict fmt,
    va_list arg);

i32 log_printf(
    log*,
    log_level level,
    const u16* tags,
    const char* restrict fmt,
    ...);

typedef struct log_builder
{
    log* log;
    log_entryh* entry;
    const u16* tags;
} log_builder;

log_builder log_build(
    log*,
    log_level level,
    const u16* tags);

i32 log_builder_write(
    log_builder*,
    const char* restrict data,
    i32 size);

i32 log_builder_vprintf(
    log_builder*,
    const char* restrict fmt,
    va_list arg);

i32 log_builder_printf(
    log_builder*,
    const char* restrict fmt,
    ...);

const char* log_entry_data(const log_entryh*);

const char* log_frame_data(
    const log*,
    const log_frame*);

struct log_writer
{
    log* log;
    i8 level;
    u16* tags;
};

const writer* log_writer(void);

const writer* log_builder_writer(void);

const iter* log_iter(void);

const iter* log_thread_iter(void);

typedef struct log_it
{
    const void* base;
    log_entryh* h;
    dlist_direction dir;
} log_it;

log_it log_mkiter(
    const log*,
    dlist_direction dir);

typedef struct log_thread_it
{
    const void* base;
    log_frame* frame;
    dlist_direction dir;
} log_thread_it;

log_thread_it log_thread_mkiter(
    const log*,
    u16 tag,
    dlist_direction dir);

#endif

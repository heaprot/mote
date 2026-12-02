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

#ifndef mote_list_h
#define mote_list_h

#include "int.h"
#include "iter.h"

typedef enum list_refsize
{
    list_size_ptr = 0,
    list_size_16  = 1,
    list_size_32  = 2,
    list_size_n,
} list_refsize;

typedef enum list_type
{
    listt_single = 0,
    listt_double = 1,
} list_type;

typedef enum dlist_direction
{
    dlist_dir_back = 0,
    dlist_dir_forward = 1,
} dlist_direction;

typedef struct list16h { u16 next; } list16h;
typedef struct list32h { u32 next; } list32h;
typedef struct listh { struct listh* next; } listh;

typedef struct list16 { u16 first, last; } list16;
typedef struct list32 { u32 first, last; } list32;
typedef struct list { struct listh* first, *last; } list;

typedef struct dlist16h { u16 prev; u16 next; } dlist16h;
typedef struct dlist32h { u32 prev; u32 next; } dlist32h;
typedef struct dlisth { struct dlisth* prev, *next; } dlisth;

typedef struct dlist16 { u16 first, last; } dlist16;
typedef struct dlist32 { u32 first, last; } dlist32;
typedef struct dlist { struct dlisth* first, *last; } dlist;

const iter* listh_iter(void);

typedef struct listh_it
{
    const void* base;
    void* h;
    u16 rsz;
    u16 type;
    dlist_direction dir;
} listh_it;

listh_it list_mkiter(
    const void* base,
    const void* list,
    list_refsize rsz);

listh_it listh_mkiter(
    const void* base,
    void* h,
    list_refsize rsz);

listh_it dlist_mkiter(
    const void* base,
    const void* dlist,
    list_refsize rsz,
    dlist_direction dir);

listh_it dlisth_mkiter(
    const void* base,
    void* h,
    list_refsize rsz,
    dlist_direction dir);

list16h* list16_first(
    const void* base,
    const list16*);

list32h* list32_first(
    const void* base,
    const list32*);

listh* list_first(const list*);

list16h* list16_last(
    const void* base,
    const list16*);

list32h* list32_last(
    const void* base,
    const list32*);

listh* list_last(const list*);

dlist16h* dlist16_first(
    const void* base,
    const dlist16*);

dlist32h* dlist32_first(
    const void* base,
    const dlist32*);

dlisth* dlist_first(const dlist*);

dlist16h* dlist16_last(
    const void* base,
    const dlist16*);

dlist32h* dlist32_last(
    const void* base,
    const dlist32*);

dlisth* dlist_last(const dlist*);

list16h* list16h_at(
    const void* base,
    u16 index);

list32h* list32h_at(
    const void* base,
    u32 index);

u16 list16h_index(
    const void* base,
    const list16h*);

u32 list32h_index(
    const void* base,
    const list32h*);

list16h* list16h_next(
    const void* base,
    const list16h*);

list32h* list32h_next(
    const void* base,
    const list32h*);

listh* listh_next(const listh*);

dlist16h* dlist16h_at(
    const void* base,
    u16 index);

dlist32h* dlist32h_at(
    const void* base,
    u32 index);

u16 dlist16h_index(
    const void* base,
    const dlist16h*);

u32 dlist32h_index(
    const void* base,
    const dlist32h*);

dlist16h* dlist16h_prev(
    const void* base,
    const dlist16h*);

dlist32h* dlist32h_prev(
    const void* base,
    const dlist32h*);

dlisth* dlisth_prev(const dlisth*);

dlist16h* dlist16h_next(
    const void* base,
    const dlist16h*);

dlist32h* dlist32h_next(
    const void* base,
    const dlist32h*);

dlisth* dlisth_next(const dlisth*);

void list16_append(
    const void* base,
    list16*,
    list16h*);

void list32_append(
    const void* base,
    list32*,
    list32h*);

void list_append(
    list*,
    listh*);

void list16_prepend(
    const void* base,
    list16*,
    list16h*);

void list32_prepend(
    const void* base,
    list32*,
    list32h*);

void list_prepend(
    list*,
    listh*);

list16h* list16_unprepend(
    const void* base,
    list16*);

list32h* list32_unprepend(
    const void* base,
    list32*);

listh* list_unprepend(list*);

void dlist16_append(
    const void* base,
    dlist16*,
    dlist16h*);

void dlist32_append(
    const void* base,
    dlist32*,
    dlist32h*);

void dlist_append(
    dlist*,
    dlisth*);

void dlist16_prepend(
    const void* base,
    dlist16*,
    dlist16h*);

void dlist32_prepend(
    const void* base,
    dlist32*,
    dlist32h*);

void dlist_prepend(
    dlist*,
    dlisth*);

dlist16h* dlist16_unappend(
    const void* base,
    dlist16*);

dlist32h* dlist32_unappend(
    const void* base,
    dlist32*);

dlisth* dlist_unappend(dlist*);

dlist16h* dlist16_unprepend(
    const void* base,
    dlist16*);

dlist32h* dlist32_unprepend(
    const void* base,
    dlist32*);

dlisth* dlist_unprepend(dlist*);

dlist16h* dlist16_excise(
    const void* base,
    dlist16*,
    dlist16h*);

dlist32h* dlist32_excise(
    const void* base,
    dlist32*,
    dlist32h*);

dlisth* dlist_excise(
    dlist*,
    dlisth*);

dlist16h* dlist16_insert(
    const void* base,
    dlist16*,
    dlist16h* prev,
    dlist16h* insertee);

dlist32h* dlist32_insert(
    const void* base,
    dlist32*,
    dlist32h* prev,
    dlist32h* insertee);

dlisth* dlist_insert(
    dlist*,
    dlisth* prev,
    dlisth* insertee);

#endif

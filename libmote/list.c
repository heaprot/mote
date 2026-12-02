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

#include "mote/annotations.h"
#include <mote/int.h>
#include <mote/list.h>
#include <mote/mem.h>

#include <assert.h>
#include <string.h>

static inline usize ref_step(list_refsize rsz)
{
    return 1 << rsz;
}

static inline usize ref_alignment(list_refsize rsz)
{
    return
        (usize[])
        {
            [list_size_ptr] = sizeof(void*),
            [list_size_16]  = sizeof(u16),
            [list_size_32]  = sizeof(u32),
        }[rsz];
}

static inline uaddr ref_limit(list_refsize rsz)
{
    return
        (usize[])
        {
            [list_size_ptr] = ~(uaddr)0,
            [list_size_16]  = ~(u16)0,
            [list_size_32]  = ~(u32)0,
        }[rsz];
}

static inline usize ref_size(
    list_refsize rsz,
    list_type t)
{
    return
        (usize[])
        {
            [list_size_ptr] = sizeof(void*),
            [list_size_16]  = sizeof(u16),
            [list_size_32]  = sizeof(u32),
        }[rsz] << t;
}

static inline uaddr get_field(
    const void* location,
    list_refsize rsz,
    usize index)
{
    assert(rsz < list_size_n);
    if (!location)
        return 0;
    switch (rsz)
    {
    case list_size_ptr:
        return ((uaddr*)location)[index];
    case list_size_16:
        return ((u16*)location)[index];
    case list_size_32:
        return ((u32*)location)[index];
    default:
        return 0;
    }
}

static inline void* listh_generic_at(
    const void* base,
    list_refsize rsz,
    usize index)
{
    assert(rsz < list_size_n);
    assert(index <= ref_limit(rsz));

    const usize step = ref_step(rsz);
    u8* ptr = alignptr(base, step);
    ptr += step * (index - (rsz != list_size_ptr));
    return index ? ptr : 0;
}

typedef enum
{
    tip_first = 0,
    tip_last  = 1,
    tip_n,
} tip;

static inline void* list_generic_tip(
    const void* base,
    const list_refsize rsz,
    const void* list,
    const tip t)
{
    assert(rsz < list_size_n);
    assert(t < tip_n);

    if (!list)
        return 0;

    usize alignment = ref_alignment(rsz);
    assert(alignptr(list, alignment) == list);

    return listh_generic_at(base, rsz, get_field(list, rsz, t));
}

list16h* list16h_at(
    const void* base,
    u16 index)
{
    return listh_generic_at(base, list_size_16, index);
}

list32h* list32h_at(
    const void* base,
    u32 index)
{
    return listh_generic_at(base, list_size_32, index);
}

dlist16h* dlist16h_at(
    const void* base,
    u16 index)
{
    return listh_generic_at(base, list_size_16, index);
}

dlist32h* dlist32h_at(
    const void* base,
    u32 index)
{
    return listh_generic_at(base, list_size_32, index);
}

static inline usize listh_generic_index(
    const void* base_,
    list_refsize rsz,
    const void* node_)
{
    assert(rsz < list_size_n);
    assert(alignptr(node_, ref_alignment(rsz)) == node_);

    const usize step = ref_step(rsz);
    uaddr base = alignaddr((uaddr)base_, step);
    uaddr node = (uaddr)node_;
    return node & (step - 1) || node < base
        ? 0 : (node - base) / step + (rsz != list_size_ptr);
}

u16 list16h_index(
    const void* base,
    const list16h* node)
{
    return listh_generic_index(base, list_size_16, node);
}

u32 list32h_index(
    const void* base,
    const list32h* node)
{
    return listh_generic_index(base, list_size_32, node);
}

u16 dlist16h_index(
    const void* base,
    const dlist16h* node)
{
    return listh_generic_index(base, list_size_16, node);
}

u32 dlist32h_index(
    const void* base,
    const dlist32h* node)
{
    return listh_generic_index(base, list_size_32, node);
}

static inline void set_field(
    void* location,
    list_refsize rsz,
    usize index,
    uaddr value)
{
    assert(rsz < list_size_n);
    if (!location)
        return;
    switch (rsz)
    {
    case list_size_ptr:
        ((void**)location)[index] = (void*)value;
        break;
    case list_size_16:
        ((u16*)location)[index] = value;
        break;
    case list_size_32:
        ((u32*)location)[index] = value;
        break;
    default:
        ;
    }
}

static inline void* listh_generic_follow(
    const void* base,
    const list_refsize rsz,
    const void* listh,
    u8 index)
{
    assert (rsz < list_size_n);
    if (!listh)
        return 0;

    const usize alignment = ref_alignment(rsz);
    assert(alignptr(listh, alignment) == listh);
    return listh_generic_at(base, rsz, get_field(listh, rsz, index));
}

list16h* list16h_next(
    const void* base,
    const list16h* listh)
{
    return listh_generic_follow(base, list_size_16, listh, 0);
}

list32h* list32h_next(
    const void* base,
    const list32h* listh)
{
    return listh_generic_follow(base, list_size_32, listh, 0);
}

listh* listh_next(const listh* listh)
{
    return listh_generic_follow(0, list_size_ptr, listh, 0);
}

dlist16h* dlist16h_next(
    const void* base,
    const dlist16h* listh)
{
    return listh_generic_follow(base, list_size_16, listh, 1);
}

dlist32h* dlist32h_next(
    const void* base,
    const dlist32h* listh)
{
    return listh_generic_follow(base, list_size_32, listh, 1);
}

dlisth* dlisth_next(const dlisth* listh)
{
    return listh_generic_follow(0, list_size_ptr, listh, 1);
}

static inline void* dlist_generic_prev(
    const void* base,
    const list_refsize rsz,
    const void* listh)
{
    if (!listh)
        return 0;

    const usize alignment = ref_alignment(rsz);
    assert(alignptr(listh, alignment));
    return listh_generic_at(base, rsz, get_field(listh, rsz, 0));
}

dlist16h* dlist16h_prev(
    const void* base,
    const dlist16h* listh)
{
    return dlist_generic_prev(base, list_size_16, listh);
}

dlist32h* dlist32h_prev(
    const void* base,
    const dlist32h* listh)
{
    return dlist_generic_prev(base, list_size_32, listh);
}

dlisth* dlisth_prev(const dlisth* listh)
{
    return dlist_generic_prev(0, list_size_ptr, listh);
}

static always_inline void* list_generic_insert(
    const void* base,
    const list_type t,
    const list_refsize rsz,
    void* self,
    void* prev,
    void* insertee)
{
    assert(t == !!t);
    assert(self);
    assert(insertee);

    const usize alignment = ref_alignment(rsz);
    assert(alignptr(self, alignment) == self);
    assert(alignptr(prev, alignment) == prev);
    assert(alignptr(insertee, alignment) == insertee);

    uaddr first = get_field(self, rsz, 0);
    assert(!first == !get_field(self, rsz, 1));
    assert(!prev || first);

    uaddr previ = listh_generic_index(base, rsz, prev);
    uaddr nodei = listh_generic_index(base, rsz, insertee);
    uaddr nexti = !prev ? first : get_field(prev, rsz, t);

    void* next = listh_generic_at(base, rsz, nexti);

    set_field(prev, rsz, t, nodei);
    set_field(insertee, rsz, t, nexti);
    if (t)
    {
        set_field(insertee, rsz, 0, previ);
        set_field(next, rsz, 0, nodei);
    }

    if (!prev)
        set_field(self, rsz, 0, nodei);
    if (!next)
        set_field(self, rsz, 1, nodei);

    return insertee;
}

static always_inline void list_generic_append(
    const void* base,
    const list_type t,
    const list_refsize rsz,
    void* self,
    void* appendee)
{
    list_generic_insert(
        base, t, rsz, self,
        listh_generic_at(base, rsz, get_field(self, rsz, 1)), appendee);
}

static always_inline void list_generic_prepend(
    const void* base,
    const list_type t,
    const list_refsize rsz,
    void* self,
    void* prependee)
{
    list_generic_insert(base, t, rsz, self, 0, prependee);
}

void list16_append(
    const void* base,
    list16* list,
    list16h* node)
{
    list_generic_append(base, listt_single, list_size_16, list, node);
}

void list32_append(
    const void* base,
    list32* list,
    list32h* node)
{
    list_generic_append(base, listt_single, list_size_32, list, node);
}

void list_append(
    list* list,
    listh* node)
{
    list_generic_append(0, listt_single, list_size_ptr, list, node);
}

void list16_prepend(
    const void* base,
    list16* list,
    list16h* node)
{
    list_generic_prepend(base, listt_single, list_size_16, list, node);
}

void list32_prepend(
    const void* base,
    list32* list,
    list32h* node)
{
    list_generic_prepend(base, listt_single, list_size_32, list, node);
}

void list_prepend(
    list* list,
    listh* node)
{
    list_generic_prepend(0, listt_single, list_size_ptr, list, node);
}

void dlist16_append(
    const void* base,
    dlist16* list,
    dlist16h* node)
{
    list_generic_append(base, listt_double, list_size_16, list, node);
}

void dlist32_append(
    const void* base,
    dlist32* list,
    dlist32h* node)
{
    list_generic_append(base, listt_double, list_size_32, list, node);
}

void dlist_append(
    dlist* list,
    dlisth* node)
{
    list_generic_append(0, listt_double, list_size_ptr, list, node);
}

void dlist16_prepend(
    const void* base,
    dlist16* list,
    dlist16h* node)
{
    list_generic_prepend(base, listt_double, list_size_16, list, node);
}

void dlist32_prepend(
    const void* base,
    dlist32* list,
    dlist32h* node)
{
    list_generic_prepend(base, listt_double, list_size_32, list, node);
}

void dlist_prepend(
    dlist* list,
    dlisth* node)
{
    list_generic_prepend(0, listt_double, list_size_ptr, list, node);
}

static always_inline void* list_generic_remove_next(
    const void* base,
    const list_type t,
    const list_refsize rsz,
    void* list,
    void* prev)
{
    assert(t == !!t);
    assert(list);

    const usize alignment = ref_alignment(rsz);
    assert(alignptr(list, alignment) == list);
    assert(alignptr(prev, alignment) == prev);

    uaddr first = get_field(list, rsz, 0);
    uaddr last  = get_field(list, rsz, 1);
    assert(!first == !last);

    if (!first || !last)
        return 0;

    uaddr previ = listh_generic_index(base, rsz, prev);
    uaddr nodei = !previ ? first : get_field(prev, rsz, t);
    void* node  = listh_generic_at(base, rsz, nodei);

    if (!node)
        return 0;

    uaddr nexti = get_field(node, rsz, t);
    void* next  = listh_generic_at(base, rsz, nexti);

    set_field(prev, rsz, t, nexti);
    memset(node, 0, ref_size(rsz, t));
    if (t)
        set_field(next, rsz, 0, previ);

    if (nodei == first)
    {
        set_field(list, rsz, 0, (nodei != last) * nexti);
        set_field(list, rsz, 1, (nodei != last) * last);
    }
    else if (nodei == last)
        set_field(list, rsz, 1, previ);

    return node;
}

static inline void* list_generic_unprepend(
    const void* base,
    const list_type t,
    const list_refsize rsz,
    void* list)
{
    return list_generic_remove_next(base, t, rsz, list, 0);
}

list16h* list16_unprepend(
    const void* base,
    list16* list)
{
    return list_generic_unprepend(base, listt_single, list_size_16, list);
}

list32h* list32_unprepend(
    const void* base,
    list32* list)
{
    return list_generic_unprepend(base, listt_single, list_size_32, list);
}

listh* list_unprepend(list* list)
{
    return list_generic_unprepend(0, listt_single, list_size_ptr, list);
}

dlist16h* dlist16_unprepend(
    const void* base,
    dlist16* list)
{
    return list_generic_unprepend(base, listt_double, list_size_16, list);
}

dlist32h* dlist32_unprepend(
    const void* base,
    dlist32* list)
{
    return list_generic_unprepend(base, listt_double, list_size_32, list);
}

dlisth* dlist_unprepend(dlist* list)
{
    return list_generic_unprepend(0, listt_double, list_size_ptr, list);
}

static inline void* dlist_generic_unappend(
    const void* base,
    const list_refsize rsz,
    void* list)
{
    void* last = listh_generic_at(base, rsz, get_field(list, rsz, 1));
    void* prev = listh_generic_at(base, rsz, get_field(last, rsz, 0));
    return list_generic_remove_next(base, listt_double, rsz, list, prev);
}

dlist16h* dlist16_unappend(
    const void* base,
    dlist16* list)
{
    return dlist_generic_unappend(base, list_size_16, list);
}

dlist32h* dlist32_unappend(
    const void* base,
    dlist32* list)
{
    return dlist_generic_unappend(base, list_size_16, list);
}

dlisth* dlist_unappend(dlist* list)
{
    return dlist_generic_unappend(0, list_size_16, list);
}

static inline void* dlist_generic_excise(
    const void* base,
    const list_refsize rsz,
    void* list,
    void* node)
{
    void* prev = listh_generic_at(base, rsz, get_field(node, rsz, 0));
    return list_generic_remove_next(base, listt_double, rsz, list, prev);
}

dlist16h* dlist16_excise(
    const void* base,
    dlist16* list,
    dlist16h* node)
{
    return dlist_generic_excise(base, list_size_16, list, node);
}

dlist32h* dlist32_excise(
    const void* base,
    dlist32* list,
    dlist32h* node)
{
    return dlist_generic_excise(base, list_size_32, list, node);
}

dlisth* dlist_excise(
    dlist* list,
    dlisth* node)
{
    return dlist_generic_excise(0, list_size_ptr, list, node);
}

list16h* list16_first(
    const void* base,
    const list16* list)
{
    return list_generic_tip(base, list_size_16, list, tip_first);
}

list32h* list32_first(
    const void* base,
    const list32* list)
{
    return list_generic_tip(base, list_size_32, list, tip_first);
}

listh* list_first(const list* list)
{
    return list_generic_tip(0, list_size_ptr, list, tip_first);
}

list16h* list16_last(
    const void* base,
    const list16* list)
{
    return list_generic_tip(base, list_size_16, list, tip_last);
}

list32h* list32_last(
    const void* base,
    const list32* list)
{
    return list_generic_tip(base, list_size_32, list, tip_last);
}

listh* list_last(const list* list)
{
    return list_generic_tip(0, list_size_ptr, list, tip_last);
}

dlist16h* dlist16_first(
    const void* base,
    const dlist16* dlist)
{
    return list_generic_tip(base, list_size_16, dlist, tip_first);
}

dlist32h* dlist32_first(
    const void* base,
    const dlist32* dlist)
{
    return list_generic_tip(base, list_size_32, dlist, tip_first);
}

dlisth* dlist_first(const dlist* dlist)
{
    return list_generic_tip(0, list_size_ptr, dlist, tip_first);
}

dlist16h* dlist16_last(
    const void* base,
    const dlist16* dlist)
{
    return list_generic_tip(base, list_size_16, dlist, tip_last);
}

dlist32h* dlist32_last(
    const void* base,
    const dlist32* dlist)
{
    return list_generic_tip(base, list_size_32, dlist, tip_last);
}

dlisth* dlist_last(const dlist* dlist)
{
    return list_generic_tip(0, list_size_ptr, dlist, tip_last);
}

listh_it dlist_mkiter(
    const void* base,
    const void* list,
    list_refsize rsz,
    dlist_direction dir)
{
    assert(rsz < list_size_n);
    if (!list)
        return (listh_it){ .base = base, .h = 0, .rsz = rsz };
    return
        (listh_it)
        { .base = base, .rsz = rsz, .dir = dir, .type = listt_double,
          .h = list_generic_tip(base, rsz, list, !dir) };
}

listh_it dlisth_mkiter(
    const void* base,
    void* h,
    list_refsize rsz,
    dlist_direction dir)
{
    assert(rsz < list_size_n);
    assert(dir == !!dir);
    {
        uaddr baddr = (uaddr)base;
        uaddr haddr = (uaddr)h;
        uaddr limit = baddr + (ref_limit(rsz) - 1) * ref_size(rsz, listt_single);
        assert(baddr <= haddr && haddr <= limit);
    }

    return
        (listh_it)
        { .base = base, .h = h, .rsz = rsz, .dir = dir,
          .type = listt_single };
}

listh_it list_mkiter(
    const void* base,
    const void* list,
    list_refsize rsz)
{
    listh_it it = dlist_mkiter(base, list, rsz, 0);
    it.type = listt_single;
    return it;
}

listh_it listh_mkiter(
    const void* base,
    void* h,
    list_refsize rsz)
{
    listh_it it = dlisth_mkiter(base, h, rsz, 0);
    it.type = listt_single;
    return it;
}

static usize listh_it_advance(
    void* it_,
    usize steps)
{
    listh_it* it = it_;

    if (!it)
        return 0;

    usize remaining = steps;
    for (; it->h && remaining; --remaining)
    {
        assert(alignptr(it->h, ref_alignment(it->rsz)) == it->h);
        it->h = listh_generic_follow(it->base, it->rsz, it->h, it->dir);
    }
    return steps - remaining;
}

static void listh_it_peek(
    const void* it_,
    void* out)
{
    const listh_it* it = it_;
    memmove(out, it->h, ref_size(it->rsz, it->type));
}

static bool listh_it_done(const void* it_)
{
    const listh_it* it = it_;
    return !(it && it->h);
}

const iter* listh_iter(void)
{
    static const iter vt =
    { .advance = listh_it_advance,
      .peek = listh_it_peek,
      .done = listh_it_done };
    return &vt;
}

dlist16h* dlist16_insert(
    const void* base,
    dlist16* self,
    dlist16h* prev,
    dlist16h* node)
{
    return list_generic_insert(
        base, listt_double, list_size_16, self, prev, node);
}

dlist32h* dlist32_insert(
    const void* base,
    dlist32* self,
    dlist32h* prev,
    dlist32h* node)
{
    return list_generic_insert(
        base, listt_double, list_size_32, self, prev, node);
}

dlisth* dlist_insert(
    dlist* self,
    dlisth* prev,
    dlisth* node)
{
    return list_generic_insert(
        0, listt_double, list_size_ptr, self, prev, node);
}

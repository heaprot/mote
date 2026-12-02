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

#include <mote/annotations.h>
#include <mote/bool.h>
#include <mote/btree.h>
#include <mote/int.h>

#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef enum btree_kind
{
    btreek_ptr,
    btreek_16,
    btreek_32,
    btreek_n,
} btree_kind;

static const u32 btreek_stride[] =
{
    [btreek_ptr] = 1,
    [btreek_16]  = 2,
    [btreek_32]  = 4,
};

static always_inline btree_ctx btree_context(
    btree_kind kind,
    const void* base,
    void* data,
    u32 stride)
{
    const u32 default_stride = btreek_stride[kind];
    btree_ctx ctx = { .kind = kind, .base = base, .data = data,
                      .stride = stride ? stride : default_stride };
    assert(!(ctx.stride & (ctx.stride - 1)));
    assert(default_stride <= ctx.stride);
    return ctx;
}

static always_inline u32 btree_generic_index(
    const btree_ctx ctx,
    const void* node)
{
    assert(btreek_ptr < ctx.kind && ctx.kind < btreek_n);
    assert(ctx.base);

    return !node ? 0 : ((usize) node - (usize)ctx.base) / (usize)ctx.stride + 1;
}

static always_inline u32 btree_generic_indexw(
    const btree_kind kind,
    const void* base,
    void* h,
    u32 stride)
{
    return btree_generic_index(btree_context(kind, base, 0, stride), h);
}

u16 btree16_index(
    const void* base,
    btree16h* h)
{
    return btree_generic_indexw(btreek_16, base, h, 0);
}

u32 btree32_index(
    const void* base,
    btree32h* h)
{
    return btree_generic_indexw(btreek_32, base, h, 0);
}

u16 btree16_indexst(
    const void* base,
    btree16h* h,
    u32 stride)
{
    return btree_generic_indexw(btreek_16, base, h, stride);
}

u32 btree32_indexst(
    const void* base,
    btree32h* h,
    u32 stride)
{
    return btree_generic_indexw(btreek_32, base, h, stride);
}

static always_inline void* btree_generic_locate(
    const btree_ctx ctx,
    u32 index)
{
    assert(btreek_ptr < ctx.kind && ctx.kind < btreek_n);
    assert(ctx.base);

    return !index ? 0 : ((u64)index - 1) * (u64)ctx.stride + (u8*)ctx.base;
}

static always_inline void* btree_generic_locatew(
    const btree_kind kind,
    const void* base,
    u32 index,
    u32 stride)
{
    return btree_generic_locate(btree_context(kind, base, 0, stride), index);
}

btree16h* btree16_locate(
    void* base,
    u16 index)
{
    return btree_generic_locatew(btreek_16, base, index, 0);
}

btree32h* btree32_locate(
    void* base,
    u32 index)
{
    return btree_generic_locatew(btreek_32, base, index, 0);
}

btree16h* btree16_locatest(
    void* base,
    u16 index,
    u32 stride)
{
    return btree_generic_locatew(btreek_16, base, index, stride);
}

btree32h* btree32_locatest(
    void* base,
    u32 index,
    u32 stride)
{
    return btree_generic_locatew(btreek_32, base, index, stride);
}

static always_inline btreeh_view btree_generic_resolve(
    const btree_ctx ctx,
    void* location)
{
    if (!location)
        return (btreeh_view){0};

    assert(0 <= ctx.kind && ctx.kind < btreek_n);
    btreeh_view resolved = { .location = location };

    switch (ctx.kind)
    {
    case btreek_ptr:
    {
        btreeh* h = location;
        resolved.bf = h->bf;
        memcpy(&resolved.ch, &h->ch, sizeof(resolved.ch));
        resolved.parent = h->parent;
        break;
    }
        u32 left, right, parent;
    case btreek_16:
    {
        btree16h* h = location;
        left = h->ch.ild.left;
        right = h->ch.ild.right;
        parent = h->parent;
        resolved.bf = h->bf;
        goto resolve_references;
    }
    case btreek_32:
    {
        btree32h* h = location;
        left = h->ch.ild.left;
        right = h->ch.ild.right;
        parent = h->parent;
        resolved.bf = h->bf;
        goto resolve_references;
    }
    default:
        abort();
resolve_references:
        resolved.ch.ild.left  = btree_generic_locate(ctx, left);
        resolved.ch.ild.right = btree_generic_locate(ctx, right);
        resolved.parent       = btree_generic_locate(ctx, parent);
    }
    return resolved;
}

btreeh_view btree_aug_resolve(
    const btree_ctx ctx,
    void* location)
{
    return btree_generic_resolve(ctx, location);
}

static always_inline void btree_generic_store(
    const btree_ctx ctx,
    btreeh_view view)
{
    assert(view.location);
    assert(0 <= ctx.kind && ctx.kind < btreek_n);

    switch (ctx.kind)
    {
    case btreek_ptr:
    {
        btreeh* h = (btreeh*)view.location;
        h->bf = view.bf;
        h->parent = view.parent;
        memcpy(&h->ch, &view.ch, sizeof(h->ch));
        break;
    }
    case btreek_16:
    {
        btree16h* h = (btree16h*)view.location;
        h->bf = view.bf;
        h->parent       = btree_generic_index(ctx, view.parent);
        h->ch.ild.left  = btree_generic_index(ctx, view.ch.ild.left);
        h->ch.ild.right = btree_generic_index(ctx, view.ch.ild.right);
        break;
    }
    case btreek_32:
    {
        btree32h* h = (btree32h*)view.location;
        h->bf = view.bf;
        h->parent       = btree_generic_index(ctx, view.parent);
        h->ch.ild.left  = btree_generic_index(ctx, view.ch.ild.left);
        h->ch.ild.right = btree_generic_index(ctx, view.ch.ild.right);
        break;
    }
    default:
        abort();
    }
}

static always_inline btreeh_view btree_generic_rotate(
    const btree_ctx ctx,
    btree_aug_fixup fixup,
    btreeh_view a0,
    btree_direction direction)
{
    btreeh_view b0 = btree_generic_resolve(ctx, a0.ch.ildren[!direction]);
    if (!b0.location)
        return (btreeh_view){0};

    btreeh_view c0 = btree_generic_resolve(ctx, b0.ch.ildren[direction]);
    btreeh_view p0 = btree_generic_resolve(ctx, a0.parent);

    btreeh_view a = a0, b = b0, c = c0, p = p0;

    a.ch.ildren[!direction] = c.location;
    b.ch.ildren[direction]  = a.location;

    a.parent = b.location;
    b.parent = p.location;

    if (c.location)
    {
        c.parent = a.location;
        btree_generic_store(ctx, c);
    }

    {
        i32 d_left = -1 - max(b.bf, 0);
        i32 d_right = 1 - min(b.bf, 0);
        a.bf += direction == btree_d_left ? d_left : d_right;

        d_left = -1 + min(a.bf, 0);
        d_right = 1 + max(a.bf, 0);
        b.bf += direction == btree_d_left ? d_left : d_right;
    }

    if (p.location)
    {
        assert(p.ch.ild.left == a.location || p.ch.ild.right == a.location);
        p.ch.ild.left  = p.ch.ild.left  == a.location ? b.location : p.ch.ild.left;
        p.ch.ild.right = p.ch.ild.right == a.location ? b.location : p.ch.ild.right;
        btree_generic_store(ctx, p);
    }

    btree_generic_store(ctx, a);
    btree_generic_store(ctx, b);

    if (fixup)
    {
        if (c.location)
            fixup(ctx, &c0, &c);
        fixup(ctx, &a0, &a);
        fixup(ctx, &b0, &b);
        if (p.location)
            fixup(ctx, &p0, &p);
    }

    return b;
}

static inline void btree_fixup_nop(
    const btree_ctx ctx,
    const btreeh_view* before,
    const btreeh_view* after)
{
    (void) ctx;
    (void) before;
    (void) after;
}

static always_inline btreeh_view btree_generic_insert(
    const btree_ctx ctx,
    btree_aug_fixup fixup,
    void* parent,
    btree_direction original_direction,
    void* node)
{
    fixup = !fixup ? btree_fixup_nop : fixup;

    struct { btreeh_view node, parent; } ins0 = {0}, ins = {0};

    ins.parent = btree_generic_resolve(ctx, parent);
    btree_direction direction = original_direction;
    for (; ins.parent.ch.ildren[direction];
         ins.parent = btree_generic_resolve(ctx, ins.parent.ch.ildren[direction]),
         direction = !original_direction)
        /* Seek the adjacent node */;
    ins0.parent = ins.parent;
    ins.node = btree_generic_resolve(ctx, node);

    ins.node.parent = ins.parent.location;
    btree_generic_store(ctx, ins.node);
    fixup(ctx, &ins0.node, &ins.node);

    for (bool first = true; ins.parent.location; first = false,
         ins.node = ins0.node = ins.parent,
         ins.parent = ins0.parent = btree_generic_resolve(ctx, ins.parent.parent))
    {
        btree_direction d = first
            ? direction
            : ins.parent.ch.ild.right == ins.node.location;
        ins.parent.bf += d ? 1 : -1;
        ins.parent.ch.ildren[d] = ins.node.location;

        if (!ins.parent.bf)
        {
            btree_generic_store(ctx, ins.parent);
            fixup(ctx, &ins0.parent, &ins.parent);
            break;
        }

        const bool below = ins.parent.bf < -1;
        const bool above = 1 < ins.parent.bf;
        const i8 coeff = above - below;

        if (!coeff)
        {
            btree_generic_store(ctx, ins.parent);
            fixup(ctx, &ins0.parent, &ins.parent);
            continue;
        }

        btreeh_view child = btree_generic_resolve(ctx, ins.parent.ch.ildren[above]);

        btree_generic_store(ctx, ins.parent);
        fixup(ctx, &ins0.parent, &ins.parent);
        if (coeff * child.bf < 0)
        {
            btree_generic_rotate(ctx, fixup, child, above);
            ins.parent = btree_generic_resolve(ctx, ins.parent.location);
        }
        ins.parent = btree_generic_rotate(ctx, fixup, ins.parent, below);
        break;
    }

    for (; ins.parent.location;
         ins.node = ins.parent,
         ins.parent = btree_generic_resolve(ctx, ins.parent.parent))
        fixup(ctx, &ins.parent, &ins.parent);
    return ins.node;
}

static always_inline btreeh_view btree_insertw(
    btree_kind kind,
    void* base,
    void* data,
    btree_aug_fixup fixup,
    void* parent,
    btree_direction direction,
    void* node,
    u32 stride)
{
    return btree_generic_insert(
        btree_context(kind, base, data, stride),
        fixup, parent, direction, node);
}

u16 btree16_insert(
    void* base,
    u16 parent,
    btree_direction direction,
    btree16h* node)
{
    return btree_generic_index(
        btree_context(btreek_16, base, 0, 0),
        btree_insertw(
            btreek_16, base, 0, 0,
            btree_generic_locate(btree_context(btreek_16, base, 0, 0), parent),
            direction, node, 0).location);
}

u16 btree16_insertst(
    void* base,
    u16 parent,
    btree_direction direction,
    btree16h* node,
    u32 stride)
{
    return btree_generic_index(
        btree_context(btreek_16, base, 0, stride),
        btree_insertw(
            btreek_16, base, 0, 0,
            btree_generic_locate(btree_context(btreek_16, base, 0, stride), parent),
            direction, node, stride).location);
}

btree16h* btree16_insertp(
    void* base,
    btree16h* parent,
    btree_direction direction,
    btree16h* node)
{
    return btree_insertw(
        btreek_16, base, 0, 0,
        parent, direction, node, 0).location;
}

btree16h* btree16_insertstp(
    void* base,
    btree16h* parent,
    btree_direction direction,
    btree16h* node,
    u32 stride)
{
    return btree_insertw(
        btreek_16, base, 0, 0,
        parent, direction, node, stride).location;
}

u16 btree16_aug_insert(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    u16 parent,
    btree_direction direction,
    btree16h* node)
{
    return btree_generic_index(
        btree_context(btreek_16, base, data, 0),
        btree_insertw(
            btreek_16, base, data, fixup,
            btree_generic_locate(btree_context(btreek_16, base, data, 0), parent),
            direction, node, 0).location);
}

u16 btree16_aug_insertst(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    u16 parent,
    btree_direction direction,
    btree16h* node,
    u32 stride)
{
    return btree_generic_index(
        btree_context(btreek_16, base, data, stride),
        btree_insertw(
            btreek_16, base, data, fixup,
            btree_generic_locate(btree_context(btreek_16, base, data, stride), parent),
            direction, node, stride).location);
}

btree16h* btree16_aug_insertp(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    btree16h* parent,
    btree_direction direction,
    btree16h* node)
{
    return btree_insertw(
        btreek_16, base, data, fixup,
        parent, direction, node, 0).location;
}

btree16h* btree16_aug_insertstp(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    btree16h* parent,
    btree_direction direction,
    btree16h* node,
    u32 stride)
{
    return btree_insertw(
        btreek_16, base, data, fixup,
        parent, direction, node, stride).location;
}

u32 btree32_insert(
    void* base,
    u32 parent,
    btree_direction direction,
    btree32h* node)
{
    return btree_generic_index(
        btree_context(btreek_32, base, 0, 0),
        btree_insertw(
            btreek_32, base, 0, 0,
            btree_generic_locate(btree_context(btreek_32, base, 0, 0), parent),
            direction, node, 0).location);
}

u32 btree32_insertst(
    void* base,
    u32 parent,
    btree_direction direction,
    btree32h* node,
    u32 stride)
{
    return btree_generic_index(
        btree_context(btreek_32, base, 0, stride),
        btree_insertw(
            btreek_32, base, 0, 0,
            btree_generic_locate(btree_context(btreek_32, base, 0, stride), parent),
            direction, node, stride).location);
}

btree32h* btree32_insertp(
    void* base,
    btree32h* parent,
    btree_direction direction,
    btree32h* node)
{
    return btree_insertw(
        btreek_32, base, 0, 0,
        parent, direction, node, 0).location;
}

btree32h* btree32_insertstp(
    void* base,
    btree32h* parent,
    btree_direction direction,
    btree32h* node,
    u32 stride)
{
    return btree_insertw(
        btreek_32, base, 0, 0,
        parent, direction, node, stride).location;
}

u32 btree32_aug_insert(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    u32 parent,
    btree_direction direction,
    btree32h* node)
{
    return btree_generic_index(
        btree_context(btreek_32, base, data, 0),
        btree_insertw(
            btreek_32, base, data, fixup,
            btree_generic_locate(btree_context(btreek_32, base, data, 0), parent),
            direction, node, 0).location);
}

u32 btree32_aug_insertst(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    u32 parent,
    btree_direction direction,
    btree32h* node,
    u32 stride)
{
    return btree_generic_index(
        btree_context(btreek_32, base, data, stride),
        btree_insertw(
            btreek_32, base, data, fixup,
            btree_generic_locate(btree_context(btreek_32, base, data, stride), parent),
            direction, node, stride).location);
}

btree32h* btree32_aug_insertp(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    btree32h* parent,
    btree_direction direction,
    btree32h* node)
{
    return btree_insertw(
        btreek_32, base, data, fixup,
        parent, direction, node, 0).location;
}

btree32h* btree32_aug_insertstp(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    btree32h* parent,
    btree_direction direction,
    btree32h* node,
    u32 stride)
{
    return btree_insertw(
        btreek_32, base, data, fixup,
        parent, direction, node, stride).location;
}

btreeh* btree_insert(
    btreeh* parent,
    btree_direction direction,
    btreeh* node)
{
    return btree_insertw(btreek_ptr, 0, 0, 0, parent, direction, node, 0).location;
}

btreeh* btree_aug_insert(
    void* data,
    btree_aug_fixup fixup,
    btreeh* parent,
    btree_direction direction,
    btreeh* node)
{
    return btree_insertw(btreek_ptr, 0, data, fixup, parent, direction, node, 0).location;
}

static always_inline btreeh_view btree_generic_delete(
    const btree_ctx ctx,
    btree_aug_fixup fixup,
    void* node)
{
    fixup = fixup ? fixup : btree_fixup_nop;

    struct { btreeh_view node, parent; } rm;
    rm.node = btree_generic_resolve(ctx, node);
    rm.parent = btree_generic_resolve(ctx, rm.node.parent);

    union
    {
        btreeh_view des[2];
        struct { btreeh_view pred; btreeh_view succ; } de;
    } si = {{ rm.node, rm.node }};

    u32 pdepth = 0;
    u32 sdepth = 0;

    {
        btreeh_view npred = btree_generic_resolve(ctx, rm.node.ch.ild.left);
        btreeh_view nsucc = btree_generic_resolve(ctx, rm.node.ch.ild.right);

        for (; npred.location || nsucc.location;)
        {
            pdepth += !!npred.location;
            sdepth += !!nsucc.location;

            si.de.pred = npred.location ? npred : si.de.pred;
            si.de.succ = nsucc.location ? nsucc : si.de.succ;
            npred = npred.location
                ? btree_generic_resolve(ctx, npred.ch.ild.right)
                : npred;
            nsucc = nsucc.location
                ? btree_generic_resolve(ctx, nsucc.ch.ild.left)
                : nsucc;
        }
    }

    struct btree_frame
    {
        btreeh_view current;
        btreeh_view parent;
        union
        {
            struct { btreeh_view left, right; } ild;
            btreeh_view ildren[2];
        } ch;
    } frame0, frame;

    btreeh_view transplant0, first0;
    btree_direction choice, shrink;
    void* first_ancestor;
    bool adjacent, same;
    btreeh_view reparented[3] = {0};
    u32 reparented_count = 0;

    {
        // Deeper nodes might produce slightly longer cascades
        i32 depth_bias = (sdepth < pdepth) - (pdepth < sdepth);
        // Childfree nodes are less immediately annoying
        i32 childfree_bias = (!si.de.succ.bf) - (!si.de.pred.bf);
        i32 bias = 4 * rm.node.bf + 2 * depth_bias + childfree_bias;
        choice = 0 < bias;

        frame0 = frame = (struct btree_frame){
            .current = btree_generic_resolve(
                ctx, si.des[choice].location),
        };

        frame0.parent = frame.parent =
            btree_generic_resolve(ctx, frame.current.parent);
        frame0.ch.ild.left = frame.ch.ild.left =
            btree_generic_resolve(ctx, frame.current.ch.ild.left);
        frame0.ch.ild.right = frame.ch.ild.right =
            btree_generic_resolve(ctx, frame.current.ch.ild.right);

        same = rm.node.location == frame0.current.location;
        adjacent = rm.node.location == frame.parent.location;
        shrink = same
                ? frame0.parent.location && frame0.parent.ch.ild.right == rm.node.location
                : !adjacent ^ choice;

        if (same && !frame0.parent.location)
        {
            static const btreeh_view empty = {0};
            fixup(ctx, &frame0.current, &empty);
            return empty;
        }

        transplant0 = frame0.current;
    }

    if (same)
    {
        first0 = frame0.parent;
        frame.parent = btree_generic_resolve(ctx, frame0.parent.location);
        frame.parent.ch.ildren[shrink] = 0;

        btree_generic_store(ctx, frame.parent);
        first_ancestor = frame.parent.location;
    }
    else
    {
        btreeh_view moved = rm.node;
        moved.location = frame0.current.location;

        btreeh_view cur_child = frame0.ch.ildren[choice];
        moved.ch.ildren[choice] = adjacent
                ? cur_child.location
                : moved.ch.ildren[choice];
        btree_generic_store(ctx, moved);

        for (btree_direction d = btree_d_left; d <= btree_d_right; ++d)
        {
            if (!moved.ch.ildren[d])
                continue;
            btreeh_view child =
                btree_generic_resolve(ctx, moved.ch.ildren[d]);
            if (child.parent != moved.location)
                reparented[reparented_count++] = child;
            child.parent = moved.location;
            btree_generic_store(ctx, child);
        }

        if (rm.parent.location)
        {
            btreeh_view parent = btree_generic_resolve(ctx, rm.parent.location);
            parent.ch.ildren[parent.ch.ild.right == rm.node.location] = moved.location;
            btree_generic_store(ctx, parent);
        }

        if (adjacent)
        {
            first0 = transplant0;
            first_ancestor = moved.location;
        }
        else
        {
            first0 = frame0.parent;
            btreeh_view ancestor = btree_generic_resolve(ctx, frame0.parent.location);
            ancestor.ch.ildren[shrink] = cur_child.location;
            btree_generic_store(ctx, ancestor);

            if (cur_child.location)
            {
                btreeh_view child = btree_generic_resolve(ctx, cur_child.location);
                if (child.parent != ancestor.location)
                    reparented[reparented_count++] = child;
                child.parent = ancestor.location;
                btree_generic_store(ctx, child);
            }

            first_ancestor = ancestor.location;
        }
    }

    static const btreeh_view empty = {0};
    fixup(ctx, &rm.node, &empty);

    // Report reparented nodes off the ancestor path first. Nodes on the path
    // are reported during the leaf-to-root walk below.
    for (u32 i = 0; i < reparented_count; ++i)
    {
        void* location = first_ancestor;
        while (location && location != reparented[i].location)
            location = btree_generic_resolve(ctx, location).parent;
        if (!location)
        {
            btreeh_view after = btree_generic_resolve(ctx, reparented[i].location);
            fixup(ctx, &reparented[i], &after);
        }
    }

    {
        bool first = true;
        for (void* location = first_ancestor; location; first = false)
        {
            btreeh_view before, after = before =
                btree_generic_resolve(ctx, location);

            if (first && first0.location == location)
                before = first0;
            else if (!same && transplant0.location == location)
                before = transplant0;
            else if (!same && rm.parent.location == location)
                before = rm.parent;
            else
                for (u32 i = 0; i < reparented_count; ++i)
                    if (reparented[i].location == location)
                        before = reparented[i];

            fixup(ctx, &before, &after);
            location = after.parent;
        }
    }

    void* current_addr = same ? rm.node.location : frame0.current.location;
    void* ancestor_addr = first_ancestor;

    for (bool first = true; ancestor_addr; first = false)
    {
        btreeh_view before, after = before =
            btree_generic_resolve(ctx, ancestor_addr);
        btree_direction d = first ? shrink : after.ch.ild.right == current_addr;

        after.bf += d ? -1 : 1;
        btree_generic_store(ctx, after);

        if (!after.bf)
        {
            current_addr = after.location;
            ancestor_addr = after.parent;
            fixup(ctx, &before, &after);
            continue;
        }

        const bool below = after.bf < -1;
        const bool above = 1 < after.bf;
        i8 coeff = above - below;

        if (!coeff)
        {
            fixup(ctx, &before, &after);
            break;
        }

        btreeh_view child = btree_generic_resolve(ctx, after.ch.ildren[above]);
        i8 child_bf = child.bf;
        if (coeff * child_bf < 0)
            btree_generic_rotate(ctx, fixup, child, above);

        after = btree_generic_resolve(ctx, after.location);
        btreeh_view new_root = btree_generic_rotate(ctx, fixup, after, below);

        if (!child_bf)
            break;

        current_addr = new_root.location;
        ancestor_addr = new_root.parent;
    }

    void* seed = same ? rm.parent.location : frame0.current.location;
    btreeh_view root = btree_generic_resolve(ctx, seed);
    for (; root.parent; root = btree_generic_resolve(ctx, root.parent))
        /* Seek root */;
    return root;
}

static always_inline btreeh_view btree_deletew(
    btree_kind kind,
    void* base,
    void* data,
    btree_aug_fixup fixup,
    void* node,
    u32 stride)
{
    return btree_generic_delete(btree_context(kind, base, data, stride), fixup, node);
}

u16 btree16_delete(
    void* base,
    btree16h* node)
{
    return btree_generic_index(
        btree_context(btreek_16, base, 0, 0),
        btree_deletew(btreek_16, base, 0, 0, node, 0).location);
}

u16 btree16_deletest(
    void* base,
    btree16h* node,
    u32 stride)
{
    return btree_generic_index(
        btree_context(btreek_16, base, 0, stride),
        btree_deletew(btreek_16, base, 0, 0, node, stride).location);
}

btree16h* btree16_deletep(
    void* base,
    btree16h* node)
{
    return btree_deletew(btreek_16, base, 0, 0, node, 0).location;
}

btree16h* btree16_deletestp(
    void* base,
    btree16h* node,
    u32 stride)
{
    return btree_deletew(btreek_16, base, 0, 0, node, stride).location;
}

u16 btree16_aug_delete(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    btree16h* node)
{
    return btree_generic_index(
        btree_context(btreek_16, base, data, 0),
        btree_deletew(btreek_16, base, data, fixup, node, 0).location);
}

u16 btree16_aug_deletest(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    btree16h* node,
    u32 stride)
{
    return btree_generic_index(
        btree_context(btreek_16, base, data, stride),
        btree_deletew(btreek_16, base, data, fixup, node, stride).location);
}

btree16h* btree16_aug_deletep(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    btree16h* node)
{
    return btree_deletew(btreek_16, base, data, fixup, node, 0).location;
}

btree16h* btree16_aug_deletestp(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    btree16h* node,
    u32 stride)
{
    return btree_deletew(btreek_16, base, data, fixup, node, stride).location;
}

u32 btree32_delete(
    void* base,
    btree32h* node)
{
    return btree_generic_index(
        btree_context(btreek_32, base, 0, 0),
        btree_deletew(btreek_32, base, 0, 0, node, 0).location);
}

u32 btree32_deletest(
    void* base,
    btree32h* node,
    u32 stride)
{
    return btree_generic_index(
        btree_context(btreek_32, base, 0, stride),
        btree_deletew(btreek_32, base, 0, 0, node, stride).location);
}

btree32h* btree32_deletep(
    void* base,
    btree32h* node)
{
    return btree_deletew(btreek_32, base, 0, 0, node, 0).location;
}

btree32h* btree32_deletestp(
    void* base,
    btree32h* node,
    u32 stride)
{
    return btree_deletew(btreek_32, base, 0, 0, node, stride).location;
}

u32 btree32_aug_delete(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    btree32h* node)
{
    return btree_generic_index(
        btree_context(btreek_32, base, data, 0),
        btree_deletew(btreek_32, base, data, fixup, node, 0).location);
}

u32 btree32_aug_deletest(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    btree32h* node,
    u32 stride)
{
    return btree_generic_index(
        btree_context(btreek_32, base, data, stride),
        btree_deletew(btreek_32, base, data, fixup, node, stride).location);
}

btree32h* btree32_aug_deletep(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    btree32h* node)
{
    return btree_deletew(btreek_32, base, data, fixup, node, 0).location;
}

btree32h* btree32_aug_deletestp(
    void* base,
    void* data,
    btree_aug_fixup fixup,
    btree32h* node,
    u32 stride)
{
    return btree_deletew(btreek_32, base, data, fixup, node, stride).location;
}

btreeh* btree_delete(btreeh* node)
{
    return btree_deletew(btreek_ptr, 0, 0, 0, node, 0).location;
}

btreeh* btree_aug_delete(
    void* data,
    btree_aug_fixup fixup,
    btreeh* node)
{
    return btree_deletew(btreek_ptr, 0, data, fixup, node, 0).location;
}

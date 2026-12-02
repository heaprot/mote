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

#ifndef mote_btree_h
#define mote_btree_h

#include "int.h"

/// Binary tree child direction.
typedef enum btree_direction
{
    /// Left child.
    btree_d_left  = 0,
    /// Right child.
    btree_d_right = 1,
} btree_direction;

/// Node header within a `u16`-indexed binary tree. 128 KiB - 2 B addressable
/// range. Keeping the payload beyond this range is fine as long as the header
/// sits within it.
///
typedef struct btree16h
{
    i8 bf;
    u16 parent;
    union
    {
        struct { u16 left; u16 right; } ild;
        u16 ildren[2];
    } ch;
} btree16h;

/// Node header within a `u32`-indexed binary tree. 16 GiB - 4 B addressable
/// range. Keeping the payload beyond this range is fine as long as the header
/// sits within it.
///
typedef struct btree32h
{
    i8 bf;
    u32 parent;
    union
    {
        struct { u32 left; u32 right; } ild;
        u32 ildren[2];
    } ch;
} btree32h;

/// Node header witin a pointer-indexed binary tree. Addressable range depends
/// on the target platform.
///
typedef struct btreeh btreeh;
struct btreeh
{
    i8 bf;
    btreeh* parent;
    union
    {
        struct { btreeh* left; btreeh* right; } ild;
        btreeh* ildren[2];
    } ch;
};

u16 btree16_index(
    const void* base,
    btree16h* h);

u32 btree32_index(
    const void* base,
    btree32h* h);

btree16h* btree16_locate(
    void* base,
    u16 index);

btree32h* btree32_locate(
    void* base,
    u32 index);

/// Find an index of a node in a `u16`-indexed binary tree with a `stride`.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (2).
///
u16 btree16_indexst(
    const void* base,
    btree16h* h,
    u32 stride);

/// Find an index of a node in a `u32`-indexed binary tree with a `stride`.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (4).
///
u32 btree32_indexst(
    const void* base,
    btree32h* h,
    u32 stride);

/// Find a node header by its index in a `u16`-indexed binary tree with a
/// `stride`.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (2).
///
btree16h* btree16_locatest(
    void* base,
    u16 index,
    u32 stride);

/// Find a node header by its index in a `u32`-indexed binary tree with a
/// `stride`.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (4).
///
btree32h* btree32_locatest(
    void* base,
    u32 index,
    u32 stride);

/// View into a binary tree node of unspecified size.
typedef struct btreeh_view
{
    void* location;

    i8 bf;
    void* parent;
    union
    {
        struct { void* left; void* right; } ild;
        void* ildren[2];
    } ch;
} btreeh_view;

typedef struct btree_ctx
{
    u32 stride;
    u8 kind;
    const void* base;
    void* data;
} btree_ctx;

/// Resolve an arbitrary tree node from within the Augmented API callback.
btreeh_view btree_aug_resolve(
    const btree_ctx ctx,
    void* location);

/// Handler firing after the updated node was stored. Won't always run
/// immediately on-store, calls are instead ordered from leaves and towards the
/// root: you could safely refer to children at that point in the lifecycle,
/// while accessing the parent might not be the brightest idea.
///
typedef void btree_aug_fixup(
    const btree_ctx ctx,
    const btreeh_view* before,
    const btreeh_view* after);

/// Insert a node into a `u16`-indexed binary tree. If the chosen direction is
/// already taken, its children will be walked to find the adjacent position in
/// the chosen direction.
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u16 btree16_insert(
    void* base,
    u16 parent,
    btree_direction,
    btree16h* node);

/// Insert a node into a `u16`-indexed binary tree with a `stride`. If the
/// chosen direction is already taken, its children will be walked to find the
/// adjacent position in the chosen direction.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (2).
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u16 btree16_insertst(
    void* base,
    u16 parent,
    btree_direction,
    btree16h* node,
    u32 stride);

/// Insert a node into a `u16`-indexed binary tree. If the chosen direction is
/// already taken, its children will be walked to find the adjacent position in
/// the chosen direction.
///
/// @return Pointer to the new root.
///
btree16h* btree16_insertp(
    void* base,
    btree16h* parent,
    btree_direction,
    btree16h* node);

/// Insert a node into a `u16`-indexed binary tree with a `stride`. If the
/// chosen direction is already taken, its children will be walked to find the
/// adjacent position in the chosen direction.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (2).
///
/// @return Pointer to the new root.
///
btree16h* btree16_insertstp(
    void* base,
    btree16h* parent,
    btree_direction,
    btree16h* node,
    u32 stride);

/// Insert a node into a `u16`-indexed binary tree, call `fixup` when topology
/// changes. If the chosen direction is already taken, its children will be
/// walked to find the adjacent position in the chosen direction.
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u16 btree16_aug_insert(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    u16 parent,
    btree_direction,
    btree16h* node);

/// Insert a node into a `u16`-indexed binary tree with a `stride`, call
/// `fixup` when topology changes. If the chosen direction is already taken,
/// its children will be walked to find the adjacent position in the chosen
/// direction.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (2).
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u16 btree16_aug_insertst(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    u16 parent,
    btree_direction,
    btree16h* node,
    u32 stride);

/// Insert a node into a `u16`-indexed binary tree, call `fixup` when topology
/// changes. If the chosen direction is already taken, its children will be
/// walked to find the adjacent position in the chosen direction.
///
/// @return New root pointer.
///
btree16h* btree16_aug_insertp(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    btree16h* parent,
    btree_direction,
    btree16h* node);

/// Insert a node into a `u16`-indexed binary tree with a `stride`, call
/// `fixup` when topology changes. If the chosen direction is already taken,
/// its children will be walked to find the adjacent position in the chosen
/// direction.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (2).
///
/// @return New root pointer.
///
btree16h* btree16_aug_insertstp(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    btree16h* parent,
    btree_direction,
    btree16h* node,
    u32 stride);

/// Insert a node into a `u32`-indexed binary tree. If the chosen direction is
/// already taken, its children will be walked to find the adjacent position in
/// the chosen direction.
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u32 btree32_insert(
    void* base,
    u32 parent,
    btree_direction,
    btree32h* node);

/// Insert a node into a `u32`-indexed binary tree with a `stride`. If the
/// chosen direction is already taken, its children will be walked to find the
/// adjacent position in the chosen direction.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (4).
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u32 btree32_insertst(
    void* base,
    u32 parent,
    btree_direction,
    btree32h* node,
    u32 stride);

/// Insert a node into a `u32`-indexed binary tree. If the chosen direction is
/// already taken, its children will be walked to find the adjacent position in
/// the chosen direction.
///
/// @return New root pointer.
///
btree32h* btree32_insertp(
    void* base,
    btree32h* parent,
    btree_direction,
    btree32h* node);

/// Insert a node into a `u32`-indexed binary tree with a `stride`. If the
/// chosen direction is already taken, its children will be walked to find the
/// adjacent position in the chosen direction.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (4).
///
/// @return New root pointer.
///
btree32h* btree32_insertstp(
    void* base,
    btree32h* parent,
    btree_direction,
    btree32h* node,
    u32 stride);

/// Insert a node into a `u32`-indexed binary tree, call `fixup` when topology
/// changes. If the chosen direction is already taken, its children will be
/// walked to find the adjacent position in the chosen direction.
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u32 btree32_aug_insert(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    u32 parent,
    btree_direction,
    btree32h* node);

/// Insert a node into a `u32`-indexed binary tree with a `stride`, call
/// `fixup` when topology changes. If the chosen direction is already taken,
/// its children will be walked to find the adjacent position in the chosen
/// direction.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (4).
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u32 btree32_aug_insertst(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    u32 parent,
    btree_direction,
    btree32h* node,
    u32 stride);

/// Insert a node into a `u32`-indexed binary tree, call `fixup` when topology
/// changes. If the chosen direction is already taken, its children will be
/// walked to find the adjacent position in the chosen direction.
///
/// @return New root pointer.
///
btree32h* btree32_aug_insertp(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    btree32h* parent,
    btree_direction,
    btree32h* node);

/// Insert a node into a `u32`-indexed binary tree with a `stride`, call
/// `fixup` when topology changes. If the chosen direction is already taken,
/// its children will be walked to find the adjacent position in the chosen
/// direction.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (4).
///
/// @return New root pointer.
///
btree32h* btree32_aug_insertstp(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    btree32h* parent,
    btree_direction,
    btree32h* node,
    u32 stride);

/// Insert a node into a binary tree. If the chosen direction is already taken,
/// its children will be walked to find the adjacent position in the chosen
/// direction.
///
/// @return Pointer to the new root.
///
btreeh* btree_insert(
    btreeh* parent,
    btree_direction,
    btreeh* node);

/// Insert a node into a binary tree. If the chosen direction is already taken,
/// its children will be walked to find the adjacent position in the chosen
/// direction.
///
/// @return Pointer to the new root.
///
btreeh* btree_aug_insert(
    void* ctx,
    btree_aug_fixup fixup,
    btreeh* parent,
    btree_direction,
    btreeh* node);

/// Delete the node from a `u16`-indexed binary tree.
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u16 btree16_delete(
    void* base,
    btree16h* node);

/// Delete the node from a `u16`-indexed binary tree with a `stride`.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (2).
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u16 btree16_deletest(
    void* base,
    btree16h* node,
    u32 stride);

/// Delete the node from a `u16`-indexed binary tree.
///
/// @return Pointer to the new root.
///
btree16h* btree16_deletep(
    void* base,
    btree16h* node);

/// Delete the node from a `u16`-indexed binary tree with a `stride`.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (2).
///
/// @return Pointer to the new root.
///
btree16h* btree16_deletestp(
    void* base,
    btree16h* node,
    u32 stride);

/// Delete the node from a `u16`-indexed binary tree. Call `fixup` when topology
/// changes.
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u16 btree16_aug_delete(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    btree16h* node);

/// Delete the node from a `u16`-indexed binary tree with a `stride`. Call
/// `fixup` when topology changes.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (2).
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u16 btree16_aug_deletest(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    btree16h* node,
    u32 stride);

/// Delete the node from a `u16`-indexed binary tree. Call `fixup` when topology
/// changes.
///
/// @return Pointer to the new root.
///
btree16h* btree16_aug_deletep(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    btree16h* node);

/// Delete the node from a `u16`-indexed binary tree with a `stride`. Call
/// `fixup` when topology changes.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (2).
///
/// @return Pointer to the new root.
///
btree16h* btree16_aug_deletestp(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    btree16h* node,
    u32 stride);

/// Delete the node from a `u32`-indexed binary tree.
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u32 btree32_delete(
    void* base,
    btree32h* node);

/// Delete the node from a `u32`-indexed binary tree with a `stride`.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (4).
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u32 btree32_deletest(
    void* base,
    btree32h* node,
    u32 stride);

/// Delete the node from a `u32`-indexed binary tree.
///
/// @return Pointer to the new root.
///
btree32h* btree32_deletep(
    void* base,
    btree32h* node);

/// Delete the node from a `u32`-indexed binary tree with a `stride`.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (4).
///
/// @return Pointer to the new root.
///
btree32h* btree32_deletestp(
    void* base,
    btree32h* node,
    u32 stride);

/// Delete the node from a `u32`-indexed binary tree. Call `fixup` when topology
/// changes.
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u32 btree32_aug_delete(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    btree32h* node);

/// Delete the node from a `u32`-indexed binary tree with a `stride`. Call
/// `fixup` when topology changes.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (4).
///
/// @return New root start index relative to the base. Node header is
///         index-aligned.
///
u32 btree32_aug_deletest(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    btree32h* node,
    u32 stride);

/// Delete the node from a `u32`-indexed binary tree. Call `fixup` when topology
/// changes.
///
/// @return Pointer to the new root.
///
btree32h* btree32_aug_deletep(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    btree32h* node);

/// Delete the node from a `u32`-indexed binary tree with a `stride`. Call
/// `fixup` when topology changes.
///
/// @param stride Should be a power of 2 `p`, `default` <= `p`, zero selects the
///               default (4).
///
/// @return Pointer to the new root.
///
btree32h* btree32_aug_deletestp(
    void* base,
    void* ctx,
    btree_aug_fixup fixup,
    btree32h* node,
    u32 stride);

/// Delete the node from a binary tree.
///
/// @return Pointer to the new root.
///
btreeh* btree_delete(btreeh* node);

/// Delete the node from a binary tree. Call `fixup` when topology changes.
///
/// @return Pointer to the new root.
///
btreeh* btree_aug_delete(
    void* ctx,
    btree_aug_fixup fixup,
    btreeh* node);

#endif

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

#ifndef mote_fs_h
#define mote_fs_h

#include "bool.h"
#include "int.h"
#include "list.h"
#include "reader.h"

/// Filesystem path node. Represents a single path segment, like `bar` in
/// `/gay/bar`.
///
typedef struct fspnode
{
    struct { dlisth segments; } in;
    const char* data;
    /// Data length. Negative if it was autodetected.
    i16 size;
} fspnode;

#define fspnode(...) fspnode_create( \
    (fspnode_create_options){ .size = 0, .data = __VA_ARGS__ })

typedef struct fspnode_create_options
{
    const char* data;
    /// Segment size in bytes. Pass a negative value to autodetect.
    u16 size;
} fspnode_create_options;

/// Create an fspath node.
///
/// @param data Segment content.
/// @param size Segment size in bytes. Pass a negative value to autodetect.
///
/// @return Newly created node.
/// @retval {0} if size is zero
///
fspnode fspnode_create(fspnode_create_options options);

/// Filesystem path, a list of path segments. Assumes your paths aren't crazy
/// big since walking the thing is a pointer chasing exercise. Pahtlen might be
/// crazy without any issues, though FS limits would obviously apply.
///
/// @note Doesn't automatically normalize due to symlinks being the weird case,
///       e.g. `/foo/bar/../baz` might mean some other location relative to the
///       directory pointed to by `bar`.
///
typedef struct fspath
{
    dlist segments;
    struct
    {
        usize segments;
        usize bytes;
    } size;
    bool absolute;
} fspath;

bool fspath_append(
    fspath*,
    fspnode*);

bool fspath_prepend(
    fspath*,
    fspnode*);

bool fspath_insert(
    fspath*,
    fspnode* prev,
    fspnode* insertee);

fspnode* fspath_excise(
    fspath*,
    fspnode*);

fspnode* fspath_unprepend(fspath*);

fspnode* fspath_unappend(fspath*);

void fspath_normalize(fspath*);

i32 fspath_open(
    const fspath *restrict,
    u32 flags,
    u32 mode);

i32 fspath_mkdir(
    const fspath *restrict,
    u32 mode);

i32 fspath_unlink(
    const fspath *restrict,
    u32 flags);

typedef struct fspath_it
{
    const fspath* path;
    fspnode* node;
} fspath_it;

fspath_it fspath_mkiter(const fspath*);

const iter* fspath_iter(void);

const reader* fspath_it_reader(void);

#endif

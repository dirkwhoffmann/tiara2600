// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// This FILE is dual-licensed. You are free to choose between:
//
//     - The GNU General Public License v3 (or any later version)
//     - The Mozilla Public License v2
//
// SPDX-License-Identifier: GPL-3.0-or-later OR MPL-2.0
// -----------------------------------------------------------------------------

#pragma once

#include "utl/abilities/Reflectable.h"
#include <sys/types.h>
#include <stdint.h>


//
// Integers
//

using utl::i8;
using utl::i16;
using utl::i32;
using utl::i64;
using utl::isize;
using utl::u8;
using utl::u16;
using utl::u32;
using utl::u64;
using utl::usize;


//
// Strings
//

#include <string>
#include <cstring>
using std::string;


//
// Optionals
//

#include <optional>
using std::optional;


//
// Filesystem
//

#include <filesystem>
namespace tiara { namespace fs = std::filesystem; }


//
// Enumerations
//

#define assert_enum(e,v) assert(e##Enum::isValid(v))

/* All enums that are visible to Swift are declared with the enum_long or
 * enum_i8 macro.
 */
#if defined(__SWIFT__)

#define new_enum_generic(_name, _type) \
enum __attribute__((enum_extensibility(open))) _name : _type
#define enum_long(_name) new_enum_generic(_name, long)
#define enum_i8(_name) new_enum_generic(_name, i8)

#else

#define new_enum_generic(_name, _type) \
enum _name : _type
#define enum_long(_name) new_enum_generic(_name, long)
#define enum_i8(_name) new_enum_generic(_name, i8)

#endif

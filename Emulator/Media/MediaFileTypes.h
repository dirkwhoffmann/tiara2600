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
/// @file

#pragma once

#include "BasicTypes.h"

namespace tiara {

//
// Enumerations
//

enum class FileType : long
{
    UNKNOWN,
    CART,
    SNAPSHOT,
    SCRIPT
};

struct FileTypeEnum : utl::Reflectable<FileTypeEnum, FileType> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = long(FileType::SCRIPT);

    static const char *prefix() { return "FILETYPE"; }
    static const char *_key(FileType value)
    {
        switch (value) {

            case FileType::UNKNOWN:    return "UNKNOWN";
            case FileType::CART:       return "CART";
            case FileType::SNAPSHOT:   return "SNAPSHOT";
            case FileType::SCRIPT:     return "SCRIPT";
        }
        return "???";
    }
};

enum class FileError : long
{
    FILE_OK,

    // General
    FILE_NOT_FOUND,
    INVALID_TYPE,
    CANT_READ,
    CANT_WRITE,
    OUT_OF_MEMORY,
    UNKNOWN,

    // Snapshots
    UNSUPPORTED_SNAPSHOT
};

}

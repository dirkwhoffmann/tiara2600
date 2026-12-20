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

#include "tiaraconfig.h"
#include "MediaFile.h"
#include "Tiara.h"
#include "utl/support/Strings.h"
#include "utl/abilities/Hashable.h"
#include "CartFile.h"
#include "Script.h"
#include "Snapshot.h"

namespace tiara {

FileType
MediaFile::type(const fs::path &path)
{
    Buffer<u8> buffer(path);
    if (buffer.empty()) return FileType::UNKNOWN;

    if (CartFile::isCompatible(path) &&
        CartFile::isCompatible(buffer)) { return FileType::CART; }

    if (Snapshot::isCompatible(path) &&
        Snapshot::isCompatible(buffer)) return FileType::SNAPSHOT;

    if (Script::isCompatible(path) &&
        Script::isCompatible(buffer)) return FileType::SCRIPT;

    return FileType::UNKNOWN;
}

MediaFile *
MediaFile::make(const fs::path &path)
{
    return make(path, type(path));
}

MediaFile *
MediaFile::make(const fs::path &path, FileType type)
{
    switch (type) {

        case FileType::CART:        return new CartFile(path);
        case FileType::SNAPSHOT:   return new Snapshot(path);
        case FileType::SCRIPT:     return new Script(path);

        default:
            return nullptr;
    }
}

MediaFile *
MediaFile::make(const u8 *buf, isize len, FileType type)
{
    switch (type) {
            
        // case FileType::CART:        return new CartFile(buf, len);
        case FileType::SNAPSHOT:   return new Snapshot(buf, len);
        case FileType::SCRIPT:     return new Script(buf, len);
            
        default:
            return nullptr;
    }
}

string
MediaFile::getSizeAsString() const
{
    return utl::byteCountAsString(getSize());
}

}

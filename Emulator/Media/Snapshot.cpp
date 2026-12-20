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
#include "Snapshot.h"
#include "Atari.h"
#include "utl/io.h"
#include "MediaError.h"

namespace tiara {

Thumbnail *
Thumbnail::makeWithC64(const Atari &c64, isize dx, isize dy)
{
    Thumbnail *screenshot = new Thumbnail();
    screenshot->take(c64, dx, dy);
    
    return screenshot;
}

void
Thumbnail::take(const Atari &c64, isize dx, isize dy)
{
    auto &traits = c64.tia.getTraits();

    isize xStart = traits.hblankWidth;
    isize yStart = traits.vblankHeight;
    
    width = i32(traits.visibleWidth / dx);
    height = i32(traits.visibleHeight / dy);

    u32 *target = screen;
    u32 *source = (u32 *)c64.videoPort.getTexture();
    source += xStart + yStart * Texture::width;

    for (isize y = 0; y < height; y++) {
        for (isize x = 0; x < width; x++) {
            target[x] = source[x * dx];
        }
        source += Texture::width * dy;
        target += width;
    }
    
    timestamp = time(nullptr);
}

bool
Snapshot::isCompatible(const fs::path &path)
{
    auto s = utl::uppercased(path.extension().string());
    return s == ".TIARA";
}

bool
Snapshot::isCompatible(const u8 *buf, isize len)
{
    if (len < isize(sizeof(SnapshotHeader))) return false;
    return utl::matchingBufferHeader(buf, string("VC64"));
}

bool
Snapshot::isCompatible(const Buffer<u8> &buf)
{
    return isCompatible(buf.ptr, buf.size);
}

Snapshot::Snapshot(isize capacity)
{
    init(capacity + sizeof(SnapshotHeader));

    SnapshotHeader *header = (SnapshotHeader *)data.ptr;

    header->magic[0] = 'V';
    header->magic[1] = 'C';
    header->magic[2] = '6';
    header->magic[3] = '4';
    header->major = SNP_MAJOR;
    header->minor = SNP_MINOR;
    header->subminor = SNP_SUBMINOR;
    header->beta = SNP_BETA;
    header->rawSize = i32(data.size);
    header->compressor = u8(utl::Compressor::NONE);
}

Snapshot::Snapshot(Atari &c64) : Snapshot(c64.size())
{
    takeScreenshot(c64);

    if CONSTEXPR (LOG_SNP != LOG_OFF) c64.dump(Category::State);
    c64.saveState(getSnapshotData());
}

void
Snapshot::finalizeRead()
{
    if (SNAP_TOO_OLD) throw MediaError(MediaError::SNAP_TOO_OLD);
    if (SNAP_TOO_NEW) throw MediaError(MediaError::SNAP_TOO_NEW);
    if (SNAP_IS_BETA) throw MediaError(MediaError::SNAP_IS_BETA);

    if (isTooOld()) throw MediaError(MediaError::SNAP_TOO_OLD);
    if (isTooNew()) throw MediaError(MediaError::SNAP_TOO_NEW);
    if (isBeta() && !betaRelease) throw MediaError(MediaError::SNAP_IS_BETA);
}

std::pair <isize,isize> 
Snapshot::previewImageSize() const
{
    return { getThumbnail().width, getThumbnail().height };
}

const u32 *
Snapshot::previewImageData() const
{
    return getThumbnail().screen;
}

time_t 
Snapshot::timestamp() const
{
    return getThumbnail().timestamp;
}

bool
Snapshot::isTooOld() const
{
    auto header = getHeader();
    
    return
    header->major != SNP_MAJOR ? header->major < SNP_MAJOR :
    header->minor != SNP_MINOR ? header->minor < SNP_MINOR :
    header->subminor < SNP_SUBMINOR;

    /*
    if (header->major < SNP_MAJOR) return true;
    if (header->major > SNP_MAJOR) return false;
    if (header->minor < SNP_MINOR) return true;
    if (header->minor > SNP_MINOR) return false;
    
    return header->subminor < SNP_SUBMINOR;
    */
}

bool
Snapshot::isTooNew() const
{
    auto header = getHeader();
    
    return
    header->major != SNP_MAJOR ? header->major > SNP_MAJOR :
    header->minor != SNP_MINOR ? header->minor > SNP_MINOR :
    header->subminor > SNP_SUBMINOR;

    /*
    if (header->major > SNP_MAJOR) return true;
    if (header->major < SNP_MAJOR) return false;
    if (header->minor > SNP_MINOR) return true;
    if (header->minor < SNP_MINOR) return false;

    return header->subminor > SNP_SUBMINOR;
    */
}

bool
Snapshot::isBeta() const
{
    return getHeader()->beta != 0;
}

void
Snapshot::takeScreenshot(Atari &c64)
{
    ((SnapshotHeader *)data.ptr)->screenshot.take(c64);
}

void 
Snapshot::compress(utl::Compressor method)
{
    if (!isCompressed() && method != utl::Compressor::NONE) {

        logmsg(LOG_SNP, "Compressing %ld bytes (hash: 0x%x)...\n", data.size, data.fnv32());

        data.compress(method, sizeof(SnapshotHeader));
        getHeader()->compressor = u8(method);

        logmsg(LOG_SNP, "Compressed size: %ld bytes\n", data.size);
    }
}
void 
Snapshot::uncompress()
{
    if (isCompressed()) {

        isize expectedSize = getHeader()->rawSize;

        logmsg(LOG_SNP, "Uncompressing %ld bytes...\n", data.size);

        data.uncompress(compressor(), sizeof(SnapshotHeader), expectedSize);
        getHeader()->compressor = u8(utl::Compressor::NONE);

        if (data.size != expectedSize) throw MediaError(MediaError::SNAP_CORRUPTED);

        logmsg(LOG_SNP, "Uncompressed size: %ld bytes (hash: 0x%x)\n", data.size, data.fnv32());
    }
}

}

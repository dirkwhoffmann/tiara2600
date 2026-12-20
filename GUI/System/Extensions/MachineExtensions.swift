// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

/* This file adapts the shared Swift helpers (swiftlib) to Tiara. */

extension URL {

    // Name of the application's folder in Application Support
    static let appName = "Tiara"

    // File types that are extracted from zip and gz archives
    // TODO: This is still the list of VirtualC64
    static let unpackableTypes = ["VC64", "CRT", "D64", "T64", "PRG", "P00", "G64", "TAP"]
}

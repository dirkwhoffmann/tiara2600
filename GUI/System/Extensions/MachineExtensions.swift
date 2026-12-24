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

    // File types that are extracted from gz archives
    static let unpackableTypes = ["A26", "BIN"]

    // Suffixes of the media files (the same as in Si2600)
    static let cartridgeSuffixes = ["a26", "bin"]
}

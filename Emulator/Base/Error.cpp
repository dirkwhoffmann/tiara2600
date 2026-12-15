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

#include "config.h"
#include "Error.h"
#include "utl/support/Bits.h"

namespace tiara {

Error::Error(ErrorCode code, const string &s)
{
    payload = code;
    
    switch (code) {
            
        case TIARA_ERROR_OK:
            fatalError;

        case TIARA_ERROR_LAUNCH:
            msg = s == "" ? "Launch error." : s;
            break;

        case TIARA_ERROR_POWERED_OFF:
            msg = "The emulator is powered off.";
            break;

        case TIARA_ERROR_POWERED_ON:
            msg = "The emulator is powered on.";
            break;

        case TIARA_ERROR_RUNNING:
            msg = "The emulator is running.";
            break;

        case TIARA_ERROR_OPT_UNSUPPORTED:
            msg = s == "" ? "This option is not supported yet." : s;
            break;
            
        case TIARA_ERROR_OPT_INV_ARG:
            msg = "Invalid argument. Expected: " + s;
            break;

        case TIARA_ERROR_OPT_INV_ID:
            msg = "Invalid component ID. Expected: " + s;
            break;

        case TIARA_ERROR_OPT_LOCKED:
            msg = "This option is locked because the C64 is powered on.";
            break;

        case TIARA_ERROR_INVALID_KEY:
            msg = "Invalid key: " + s;
            break;

        case TIARA_ERROR_SYNTAX:
            msg = "Syntax error in line " + s;
            break;

        case TIARA_ERROR_OUT_OF_MEMORY:
            msg = "Out of memory.";
            break;

        case TIARA_ERROR_GUARD_NOT_FOUND:
            msg = "Entry " + s + " not found.";
            break;

        case TIARA_ERROR_GUARD_ALREADY_SET:
            msg = "Target " + s + " is already observed.";
            break;

        case TIARA_ERROR_DIR_NOT_FOUND:
            if (s.empty()) {
                msg = "Folder not found.";
            } else {
                msg = "Folder \"" + s + "\" not found.";
            }
            break;

        case TIARA_ERROR_DIR_ACCESS_DENIED:
            if (s.empty()) {
                msg = "Unable to access folder. Permission denied.";
            } else {
                msg = "Unable to access folder \"" + s + "\". Permission denied.";
            }
            break;

        case TIARA_ERROR_DIR_CANT_CREATE:
            if (s.empty()) {
                msg = "Failed to create directory.";
            } else {
                msg = "Failed to create directory \"" + s + "\".";
            }
            break;

        case TIARA_ERROR_DIR_NOT_EMPTY:
            if (s.empty()) {
                msg = "Directory is not empty.";
            } else {
                msg = "Directory \"" + s + "\" is not empty.";
            }
            break;

        case TIARA_ERROR_FILE_NOT_FOUND:
            if (s.empty()) {
                msg = "File not found.";
            } else {
                msg = "File \"" + s + "\" not found.";
            }
            break;

        case TIARA_ERROR_FILE_EXISTS:
            if (s.empty()) {
                msg = "File already exists.";
            } else {
                msg = "File \"" + s + "\" already exists.";
            }
            break;

        case TIARA_ERROR_FILE_IS_DIRECTORY:
            if (s.empty()) {
                msg = "The selected file is a directory.";
            } else {
                msg = "File \"" + s + "\" is a directory.";
            }
            break;

        case TIARA_ERROR_FILE_ACCESS_DENIED:
            if (s.empty()) {
                msg = "Unable to access file. Permission denied.";
            } else {
                msg = "Unable to access file \"" + s + "\". Permission denied.";
            }
            break;

        case TIARA_ERROR_FILE_TYPE_MISMATCH:
            msg = "The file content and the file type do not match.";
            break;

        case TIARA_ERROR_FILE_CANT_READ:
            if (s.empty()) {
                msg = "Failed to read from file.";
            } else {
                msg = "Failed to read from file \"" + s + "\".";
            }
            break;

        case TIARA_ERROR_FILE_CANT_WRITE:
            if (s.empty()) {
                msg = "Failed to write to file.";
            } else {
                msg = "Failed to write to file \"" + s + "\".";
            }
            break;

        case TIARA_ERROR_FILE_CANT_CREATE:
            if (s.empty()) {
                msg = "Failed to create file.";
            } else {
                msg = "Failed to create file \"" + s + "\".";
            }
            break;

        case TIARA_ERROR_CART_MISSING:
            msg = "No cartridge attached.";
            break;

        case TIARA_ERROR_SNAP_TOO_OLD:
            msg = "The snapshot was created with an older version of Tiara";
            msg += " and is incompatible with this release.";
            break;

        case TIARA_ERROR_SNAP_TOO_NEW:
            msg = "The snapshot was created with a newer version of Tiara";
            msg += " and is incompatible with this release.";
            break;

        case TIARA_ERROR_SNAP_IS_BETA:
            msg = "The snapshot was created with a beta version of Tiara";
            msg += " and is incompatible with this release.";
            break;

        case TIARA_ERROR_SNAP_CORRUPTED:
            msg = "The snapshot data is corrupted and has put the";
            msg += " emulator into an inconsistent state.";
            break;

        case TIARA_ERROR_DRV_UNCONNECTED:
            msg = "Drive is unconnected.";
            break;

        case TIARA_ERROR_DRV_NO_DISK:
            msg = "No disk in drive.";
            break;

        case TIARA_ERROR_CRT_UNKNOWN:
            msg = "This cartridge is a type " + s + " cartridge which";
            msg += " is unknown to the emulator.";
            break;

        case TIARA_ERROR_CRT_UNSUPPORTED:
            msg = "Cartridges of type " + s + " are not yet supported.";
            break;

        case TIARA_ERROR_CRT_TOO_MANY_PACKETS:
            msg = "The packet counts exceeds the allowed limit.";
            break;

        case TIARA_ERROR_CRT_CORRUPTED_PACKET:
            msg = "Corrputed packet detected.";
            
        case TIARA_ERROR_FS_UNSUPPORTED:
            msg = "Unsupported file system.";
            break;
            
        case TIARA_ERROR_FS_WRONG_CAPACITY:
            msg = "Wrong file system capacity.";
            break;

        case TIARA_ERROR_FS_CORRUPTED:
            msg = "Corrupted file system.";
            break;

        case TIARA_ERROR_FS_HAS_NO_FILES:
            msg = "Directory is empty.";
            break;

        case TIARA_ERROR_FS_HAS_CYCLES:
            msg = "Cyclic reference chain detected.";
            break;
            
        case TIARA_ERROR_FS_CANT_IMPORT:
            msg = "Unable to import.";
            break;

        default:
            msg = "Error code " + std::to_string(code) + " (" + ErrorCodeEnum::key(code) + ").";
            break;
    }
}

}

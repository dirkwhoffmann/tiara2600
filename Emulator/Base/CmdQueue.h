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

#include "CmdQueueTypes.h"
#include "CoreObject.h"
#include "Synchronizable.h"
#include <atomic>
#include <deque>
#include <exception>
#include <functional>

namespace tiara {

/// Command queue
class CmdQueue final : CoreObject, Synchronizable {

public:

    /* Maximum number of pending commands. A queue only fills up when nobody
     * carries out commands for a long time (e.g., because a thread forgot to
     * resume a suspended emulator) or when no emulator thread has been
     * launched yet. A command that arrives at a full queue is dropped.
     */
    static constexpr isize CAPACITY = 65536;

    /* Completion handler of a command.
     *
     * Invoked on the emulator thread once the command has been carried out.
     * The argument is null on success and holds the exception otherwise. If
     * the command never makes it into the queue (the queue is full), the
     * handler is called with an exception right away, on the sender's thread.
     *
     * Handlers must be short and must not block or touch UI objects. Capture
     * shared ownership (e.g., a shared_ptr), not references: the handler runs
     * later and on another thread.
     */
    using Completion = std::function<void(std::exception_ptr)>;

private:

    /// A pending command together with its completion handler
    struct Entry {

        Command cmd;
        Completion completion;
    };

    /// All pending commands
    std::deque<Entry> entries;

public:

    /// Indicates if the queue is empty
    std::atomic<bool> empty = true;


    //
    // Methods
    //

private:

    const char *objectName() const override { return "CmdQueue"; }


    //
    // Managing the queue
    //

public:

    // Sends a command
    void put(const Command &cmd, Completion completion = nullptr);

    // Polls a command together with its completion handler (may be empty)
    bool poll(Command &cmd, Completion &completion);
};

}

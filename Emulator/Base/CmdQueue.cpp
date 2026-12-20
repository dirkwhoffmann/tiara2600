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
#include "CmdQueue.h"
#include <stdexcept>

namespace tiara {

void
CmdQueue::put(const Command &cmd, Completion completion)
{
    bool lost = false;

    {   SYNCHRONIZED

        debug(CMD_DEBUG, "%s [%llx]\n", CmdEnum::key(cmd.type), cmd.value);

        if (isize(entries.size()) < CAPACITY) {

            entries.push_back(Entry { cmd, std::move(completion) });

        } else {

            warn("Command lost: %s [%llx]\n", CmdEnum::key(cmd.type), cmd.value);
            lost = true;
        }

        empty = false;
    }

    // Don't leave a waiting sender hanging
    if (lost && completion) {
        completion(std::make_exception_ptr(std::runtime_error("Command queue is full")));
    }
}

bool
CmdQueue::poll(Command &cmd, Completion &completion)
{
    if (empty) return false;

    {   SYNCHRONIZED

        if (entries.empty()) { empty = true; return false; }

        cmd = entries.front().cmd;
        completion = std::move(entries.front().completion);
        entries.pop_front();

        empty = entries.empty();
        return true;
    }
}

}


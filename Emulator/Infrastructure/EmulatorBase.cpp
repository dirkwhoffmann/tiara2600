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
#include "Emulator.h"
#include "rvdebug.h"
#include "Option.h"
#include "utl/io.h"

namespace tiara {

void
Emulator::_dump(Category category, std::ostream& os) const
{
    if (category == Category::Debug) {

#ifndef NDEBUG
        for (const auto *table : { &logFlags, &retro::vault::logFlags }) {
            for (const auto &flag : *table) {

                os << tab(flag.name);
                os << dec(flag.get()) << std::endl;
            }
        }
        for (const auto *table : { &debugFlags, &retro::vault::debugFlags }) {
            for (const auto &flag : *table) {

                os << tab(flag.name);
                os << bol(flag.get()) << std::endl;
            }
        }
#endif
    }

    if (category == Category::Defaults) {

        defaults.dump(category, os);
    }

    if (category == Category::RunAhead) {

        os << "Primary instance:" << std::endl << std::endl;

        os << tab("Frame");
        os << dec(main.frame) << std::endl;
        os << tab("Beam");
        os << "(" << dec(main.tia.getY()) << "," << dec(main.tia.getX()) << ")" << std::endl;
        os << tab("Cycle");
        os << dec(main.cpu.clock) << std::endl << std::endl;

        os << "Run-ahead instance:" << std::endl << std::endl;

        os << tab("Clone nr");
        os << dec(clones) << std::endl;
        os << tab("Frame");
        os << dec(ahead.frame) << std::endl;
        os << tab("Beam");
        os << " (" << dec(ahead.tia.getY()) << "," << dec(ahead.tia.getX()) << ")" << std::endl;
        os << tab("Cycle");
        os << dec(ahead.cpu.clock) << std::endl;
    }

    if (category == Category::State) {

        os << tab("Execution state");
        os << ExecStateEnum::key(state) << std::endl;
        os << tab("Power");
        os << bol(isPoweredOn()) << std::endl;
        os << tab("Running");
        os << bol(isRunning()) << std::endl;
        os << tab("Suspended");
        os << bol(isSuspended()) << std::endl;
        os << tab("Warping");
        os << bol(isWarping()) << std::endl;
        os << tab("Tracking");
        os << bol(isTracking()) << std::endl;
        os << std::endl;
    }
}

void
Emulator::cacheInfo(EmulatorInfo &result) const
{
    {   SYNCHRONIZED
        
        result.state = state;
        result.powered = isPoweredOn();
        result.paused = isPaused();
        result.running = isRunning();
        result.suspended = isSuspended();
        result.warping = isWarping();
        result.tracking = isTracking();
    }
}

void
Emulator::cacheMetrics(EmulatorMetrics &result) const
{
    {   SYNCHRONIZED
        
        result.cpuLoad = cpuLoad;
        result.fps = fps;
        result.resyncs = resyncs;
    }

}

}

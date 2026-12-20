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
#include "Atari.h"
#include "Option.h"
#include "Emulator.h"
#include "utl/io.h"

namespace tiara {

Atari::Atari(class Emulator& ref, isize id) : CoreComponent(ref, id)
{    
    logmsg(LOG_RUN, "Creating virtual C64\n");

    subComponents = std::vector<CoreComponent *> {

        &host,
        &mem,
        &cpu,
        &pia,
        &cartPort,
        &audioPort,
        &videoPort,
        &port1,
        &port2,
        &monitor,
        &remoteManager,
        &logicAnalyzer,
        &retroShell,
        &tia
    };
}

Atari::~Atari()
{
    logmsg(LOG_RUN, "Destructing virtual C64\n");
}


//
// Methods from Dumpable
//

void
Atari::_dump(Category category, std::ostream& os) const
{
    auto append = [&](const string &s1, const string &s2) {
        return s1.empty() ? s2 : s1 + ", " + s2;
    };

    if (category == Category::Config) {

        dumpConfig(os);
    }

    if (category == Category::State) {

        os << tab("Power");
        os << bol(isPoweredOn()) << std::endl;
        os << tab("Running");
        os << bol(isRunning()) << std::endl;
        os << tab("Suspended");
        os << bol(emulator.isSuspended()) << std::endl;
        os << tab("Warping");
        os << bol(emulator.isWarping()) << std::endl;
        os << tab("Tracking");
        os << bol(emulator.isTracking()) << std::endl;
        os << std::endl;

        string str = "";
        if (flags & RL::WARP_ON)          str = append(str, "WARP_ON");
        if (flags & RL::WARP_OFF)         str = append(str, "WARP_OFF");
        if (flags & RL::BREAKPOINT)       str = append(str, "BREAKPOINT");
        if (flags & RL::WATCHPOINT)       str = append(str, "WATCHPOINT");
        if (flags & RL::CPU_JAM)          str = append(str, "CPU_JAM");
        if (flags & RL::STEP_CYCLE)       str = append(str, "STEP_CYCLE");
        if (flags & RL::STEP_INSTRUCTION) str = append(str, "STEP_INSTRUCTION");
        if (flags & RL::STEP_LINE)        str = append(str, "STEP_LINE");
        if (flags & RL::STEP_FRAME)       str = append(str, "STEP_FRAME");

        os << tab("Runloop flags");
        os << (str.empty() ? "-" : str) << std::endl;
        os << std::endl;

        os << tab("Frame");
        os << dec(frame) << std::endl;
        os << tab("CPU progress");
        os << dec(cpu.clock) << " Cycles" << std::endl;

        str = "";
        if (slider[isize(Slider::RESET)])   str = append(str, "RESET");
        if (slider[isize(Slider::SELECT)])  str = append(str, "SELECT");
        if (slider[isize(Slider::COLOR)])   str = append(str, "COLOR");
        if (slider[isize(Slider::DIFFA)])   str = append(str, "DIFFA");
        if (slider[isize(Slider::DIFFB)])   str = append(str, "DIFFB");
        os << std::endl;

        os << tab("Switches");
        os << (str.empty() ? "-" : str) << std::endl;
        os << std::endl;
    }

    if (category == Category::Summary) {

        auto tiaRev = (TIARevision)emulator.get(Opt::TIA_REVISION);

        os << tab("TIA");
        os << TIARevisionEnum::key(tiaRev) << std::endl;
    }

    if (category == Category::Checksums) {

        for (auto &c : subComponents) {

            os << tab(c->objectName());
            os << hex(c->checksum(false))  << "  " << dec(c->size()) << " bytes";
            os << std::endl;

            for (auto &cc : c->subComponents) {

                os << tab(cc->objectName());
                os << hex(cc->checksum(true)) << "  " << dec(cc->size()) << " bytes";
                os << std::endl;
            }
        }
    }

    if (category == Category::Current) {

        os << std::setfill('0') << std::uppercase << std::hex << std::left;
        os << " PC  SR AC XR YR SP  NV-BDIZC" << std::endl;
        os << std::setw(4) << isize(cpu.reg.pc0) << " ";
        os << std::setw(2) << isize(cpu.getP()) << " ";
        os << std::setw(2) << isize(cpu.reg.a) << " ";
        os << std::setw(2) << isize(cpu.reg.x) << " ";
        os << std::setw(2) << isize(cpu.reg.y) << " ";
        os << std::setw(2) << isize(cpu.reg.sp) << "  ";
        os << (cpu.getN() ? "1" : "0");
        os << (cpu.getV() ? "1" : "0");
        os << "1";
        os << (cpu.getB() ? "1" : "0");
        os << (cpu.getD() ? "1" : "0");
        os << (cpu.getI() ? "1" : "0");
        os << (cpu.getZ() ? "1" : "0");
        os << (cpu.getC() ? "1" : "0");
        os << std::endl;
    }
}


//
// Methods from Configurable
//

i64
Atari::getOption(Opt opt) const
{
    switch (opt) {

        case Opt::ATARI_WARP_MODE:       return (i64)config.warpMode;
        case Opt::ATARI_SPEED_BOOST:     return config.speedBoost;
        case Opt::ATARI_VSYNC:           return config.vsync;
        case Opt::ATARI_RUN_AHEAD:       return config.runAhead;
        case Opt::ATARI_FAST_PATHS:      return config.fastPaths;

        default:
            fatalError;
    }
}

void
Atari::checkOption(Opt opt, i64 value)
{
    switch (opt) {

        case Opt::ATARI_WARP_MODE:

            if (!WarpModeEnum::isValid(value)) {
                throw CoreError(CoreError::OPT_INV_ARG, WarpModeEnum::keyList());
            }
            return;

        case Opt::ATARI_SPEED_BOOST:

            if (value < 50 || value > 200) {
                throw CoreError(CoreError::OPT_INV_ARG, "50...200");
            }
            return;

        case Opt::ATARI_VSYNC:

            return;

        case Opt::ATARI_RUN_AHEAD:

            if (value < 0 || value > 12) {
                throw CoreError(CoreError::OPT_INV_ARG, "0...12");
            }
            return;

        case Opt::ATARI_FAST_PATHS:

            return;


        default:
            throw CoreError(CoreError::OPT_UNSUPPORTED);
    }
}

void
Atari::setOption(Opt opt, i64 value)
{
    checkOption(opt, value);

    switch (opt) {

        case Opt::ATARI_WARP_MODE:

            config.warpMode = Warp(value);
            return;

        case Opt::ATARI_VSYNC:

            config.vsync = bool(value);
            return;

        case Opt::ATARI_SPEED_BOOST:

            config.speedBoost = isize(value);
            updateClockFrequency();
            return;

        case Opt::ATARI_RUN_AHEAD:

            config.runAhead = isize(value);
            return;

        case Opt::ATARI_FAST_PATHS:

            config.fastPaths = bool(value);
            return;


        default:
            fatalError;
    }
}

void
Atari::_powerOn()
{
    logmsg(LOG_RUN, "_powerOn\n");

    hardReset();
    msgQueue.put(Msg::POWER, 1);
}

void
Atari::_powerOff()
{
    logmsg(LOG_RUN, "_powerOff\n");

    msgQueue.put(Msg::POWER, 0);
}

void
Atari::_run()
{
    logmsg(LOG_RUN, "_run\n");

    msgQueue.put(Msg::RUN);
}

void
Atari::_pause()
{
    logmsg(LOG_RUN, "_pause\n");

    // Clear pending runloop flags
    // flags = 0;

    msgQueue.put(Msg::PAUSE);
}

void
Atari::_halt()
{
    logmsg(LOG_RUN, "_halt\n");

    msgQueue.put(Msg::SHUTDOWN);
}

void
Atari::_warpOn()
{
    logmsg(LOG_RUN, "_warpOn\n");

    msgQueue.put(Msg::WARP, 1);
}

void
Atari::_warpOff()
{
    logmsg(LOG_RUN, "_warpOff\n");

    msgQueue.put(Msg::WARP, 0);
}

void
Atari::_trackOn()
{
    logmsg(LOG_RUN, "_trackOn\n");

    msgQueue.put(Msg::TRACK, 1);
}

void
Atari::_trackOff()
{
    logmsg(LOG_RUN, "_trackOff\n");

    msgQueue.put(Msg::TRACK, 0);
}

void
Atari::cacheInfo(AtariInfo &result) const
{
    {   SYNCHRONIZED

        result.cpuProgress = cpu.clock;
        result.frame = frame;
        result.flags = flags;
        for (isize i = 0; i < 5; i++) result.slider[i] = slider[i];

        auto cyclesPerLine = CPU_CYCLES_PER_LINE;
        auto cyclesPerFrame = tia.cpuCyclesPerFrame();

        for (isize i = 0; i < SLOT_COUNT; i++) {

            auto cycle = trigger[i];

            result.slotInfo[i].slot = EventSlot(i);
            result.slotInfo[i].eventId = eventid[i];
            result.slotInfo[i].trigger = cycle;
            result.slotInfo[i].triggerRel = cycle - cpu.clock;

            // Compute clock at pos (0,0)
            auto clock00 = cpu.clock - cyclesPerLine * tia.getY() - tia.getX();

            // Compute the number of elapsed cycles since then
            auto diff = cycle - clock00;

            // Split into frame / line / cycle
            result.slotInfo[i].frameRel = long(diff / cyclesPerFrame);
            diff = diff % cyclesPerFrame;
            result.slotInfo[i].vpos = long(diff / cyclesPerLine);
            result.slotInfo[i].hpos = long(diff % cyclesPerLine);

            result.slotInfo[i].eventName = eventName(EventSlot(i), eventid[i]);
        }
    }
}

}

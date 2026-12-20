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
#include "PeddleConfig.h"
#include "CPU.h"
#include "CartPort.h"
#include "Emulator.h"
#include "utl/io.h"
#include "Suspension.h"

namespace tiara {

CPU::CPU(Atari& ref) : SubComponent(ref),
breakpoints(emulator.main, debugger.breakpoints),
watchpoints(emulator.main, debugger.watchpoints)
{

}

CPU::CPU(CPUModel cpuModel, Atari& ref) : CPU(ref)
{
    setModel(cpuModel);
}

void
CPU::didHaltCPU()
{
    atari.signalJammed();
}

void
CPU::didReachBreakpoint(u16 addr)
{
    breakpointPC = addr;
    atari.signalBreakpoint();
}

void
CPU::didReachWatchpoint(u16 addr)
{
    watchpointPC = reg.pc0;
    atari.signalWatchpoint();
}

void
CPU::didReachSoftstop(u16 addr)
{
    atari.signalBreakpoint();
}

void
CPU::jump(u16 addr)
{
    {   SUSPENDED

        Peddle::jump(addr);
    }
    msgQueue.put(Msg::CPU_JUMPED, CpuMsg { .pc = addr } );
}

void 
CPU::processCommand(const Command &cmd)
{
    switch (cmd.type) {
            
        case Cmd::CPU_BRK:
            
            cpu.next = BRK;
            cpu.reg.pc0 = cpu.reg.pc - 1;
            break;
            
        case Cmd::CPU_NMI:
            
            if (cmd.value) {
                cpu.pullDownNmiLine(INTSRC_EXP);
            } else {
                cpu.releaseNmiLine(INTSRC_EXP);
            }
            break;

        default:
            fatalError;
    }
}


//
// Memory API
//

u8
CPU::read(u16 addr)
{
    return mem.peek(addr);
}

void
CPU::write(u16 addr, u8 val)
{
    mem.poke(addr, val);
}

u8
CPU::readDasm(u16 addr) const
{
    return mem.spy(addr);
}

}

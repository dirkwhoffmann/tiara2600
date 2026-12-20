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
#include "Memory.h"
#include "Emulator.h"
#include "utl/io.h"

#include <random>

namespace tiara {

Memory::Memory(Atari &ref) : SubComponent(ref)
{
    auto decode = [&](u16 addr) {

        if ((addr & TIA_MASK) == TIA_MATCH) return MemType::TIA;
        if ((addr & RAM_MASK) == RAM_MATCH) return MemType::RAM;
        if ((addr & PIA_MASK) == PIA_MATCH) return MemType::PIA;

        return MemType::CRT;
    };

    for (isize i = 0; i < 64; i++) {
        peekSrc[i] = pokeTarget[i] = decode(u16(i << 7));
    }
}

void
Memory::_didReset(bool hard)
{

}

void 
Memory::operator << (SerCounter &worker)
{
    serialize(worker);
}

void 
Memory::operator << (SerReader &worker)
{
    serialize(worker);
}

void 
Memory::operator << (SerWriter &worker)
{
    serialize(worker);
}

u8
Memory::peek(u16 addr, MemType source)
{
    // printf("Peek(%x) (%s)\n", addr, MemoryTypeEnum::key(source));

    assert(addr <= 0x1FFF);

    if (config.heatmap) stats.reads[addr]++;

    atari.addrBus = addr;

    u8 result;

    switch (source) {

        case MemType::TIA:     result = tia.peek(addr); break;
        case MemType::PIA:     result = pia.peekReg(addr); break;
        case MemType::RAM:     result = pia.peekRam(addr); break;
        case MemType::CRT:     result = cartPort.peek(addr); break;

        default:
            fatalError;
    }

    // The bus keeps this value until the next access (see TIA::spy)
    atari.dataBus = result;

    cartPort.snoop(addr, result, false);
    return result;
}

u8
Memory::spy(u16 addr, MemType source) const
{
    addr &= 0x1FFF;

    switch (source) {

        case MemType::TIA: return tia.spy(addr);
        case MemType::PIA: return pia.spyReg(addr);
        case MemType::RAM: return pia.spyRam(addr);
        case MemType::CRT: return cartPort.spy(addr);

        default:
            fatalError;
    }
}

void
Memory::poke(u16 addr, u8 val, MemType target)
{
    assert(addr <= 0x1FFF);

    if (config.heatmap) stats.writes[addr]++;

    atari.addrBus = addr;
    atari.dataBus = val;

    switch (target) {

        case MemType::TIA: tia.poke(TIARegister(addr & 0x3F), val); break;
        case MemType::PIA: pia.pokeReg(addr, val); break;
        case MemType::RAM: pia.pokeRam(addr, val); break;
        case MemType::CRT: cartPort.poke(addr, val); break;

        default:
            fatalError;
    }

    cartPort.snoop(addr, val, true);
}

string
Memory::memdump(u16 addr, isize num, bool hex, isize pads, MemType src) const
{
    char result[128];
    char *p = result;
    
    assert(num <= 16);
    
    if (src == MemType::NONE) {
        
        for (isize i = 0; i < num; i++) {

            for (isize j = 0; j < pads; j++) *p++ = ' ';
            *p++ = '-'; *p++ = '-';
        }
        *p = 0;
        
    } else {
        
        for (isize i = 0; i < num; i++) {

            for (isize j = 0; j < pads; j++) *p++ = ' ';

            if (hex) {
                snprintf(p, 3, "%02X", spy(addr++, src));
                p += 2;
            } else {
                snprintf(p, 4, "%03d", spy(addr++, src));
                p += 3;
            }
        }
    }
    
    return string(result);
}

string
Memory::hexdump(u16 addr, isize num, isize pads, MemType src) const
{
    return memdump(addr, num, true, pads, src);
}

string
Memory::decdump(u16 addr, isize num, isize pads, MemType src) const
{
    return memdump(addr, num, false, pads, src);
}

string
Memory::txtdump(u16 addr, isize num, MemType src) const
{
    char result[17];
    char *p = result;
    
    assert(num <= 16);
    
    if (src != MemType::NONE) {
        
        for (isize i = 0; i < num; i++) {
            
            u8 byte = spy(addr++, src);
            
            if (byte >= 65 && byte <= 90) { *p++ = byte; continue; }
            if (byte >= 32 && byte <= 57) { *p++ = byte; continue; }
            *p++ = '.';
        }
    }
    *p = 0;
    
    return string(result);
}

void
Memory::memDump(std::ostream& os, u16 addr, isize numLines, bool hex)
{
    addr &= ~0xF;

    os << std::setfill('0') << std::hex << std::uppercase << std::right;

    for (isize i = 0, count = 16; i < numLines; i++) {

        os << std::setw(4) << isize(addr);
        os << ": ";
        os << memdump(addr, count, hex);
        os << "  ";
        os << txtdump(addr, count);
        os << std::endl;

        U16_INC(addr, count);
    }
}

void 
Memory::endFrame()
{
    if (config.heatmap) {
        heatmap.update(*this);
    }
}


}

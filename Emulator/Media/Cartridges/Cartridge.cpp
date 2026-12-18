// -----------------------------------------------------------------------------
// This file is part of Tiara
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
#include "Cartridge.h"
#include "ActivisionCartridge.h"
#include "AtariCartridge.h"
#include "CommaVidCartridge.h"
#include "DPCCartridge.h"
#include "MegaboyCartridge.h"
#include "MNetworkCartridge.h"
#include "MultiCartridge.h"
#include "ParkerCartridge.h"
#include "PlainCartridge.h"
#include "TigervisionCartridge.h"
#include "UACartridge.h"

namespace tiara {

bool
Cartridge::isSupported(CartType type)
{
    return make(type) != nullptr;
}

std::unique_ptr<Cartridge>
Cartridge::make(CartType type)
{
    switch (type) {

        case CART_2K:     return std::make_unique<PlainCartridge<0x0800>>();
        case CART_4K:     return std::make_unique<PlainCartridge<0x1000>>();
        case CART_4KSC:   return std::make_unique<AtariCartridge<1, 0xFF8, 128>>();
        case CART_CV:     return std::make_unique<CommaVidCartridge>();
        case CART_DPC:    return std::make_unique<DPCCartridge>();
        case CART_F8:     return std::make_unique<AtariCartridge<2, 0xFF8>>();
        case CART_F8SC:   return std::make_unique<AtariCartridge<2, 0xFF8, 128>>();
        case CART_F6:     return std::make_unique<AtariCartridge<4, 0xFF6>>();
        case CART_F6SC:   return std::make_unique<AtariCartridge<4, 0xFF6, 128>>();
        case CART_F4:     return std::make_unique<AtariCartridge<8, 0xFF4>>();
        case CART_F4SC:   return std::make_unique<AtariCartridge<8, 0xFF4, 128>>();
        case CART_F0:     return std::make_unique<MegaboyCartridge>();
        case CART_EF:     return std::make_unique<AtariCartridge<16, 0xFE0>>();
        case CART_EFSC:   return std::make_unique<AtariCartridge<16, 0xFE0, 128>>();
        case CART_DF:     return std::make_unique<AtariCartridge<32, 0xFC0>>();
        case CART_DFSC:   return std::make_unique<AtariCartridge<32, 0xFC0, 128>>();
        case CART_BF:     return std::make_unique<AtariCartridge<64, 0xF80>>();
        case CART_BFSC:   return std::make_unique<AtariCartridge<64, 0xF80, 128>>();
        case CART_E0:     return std::make_unique<ParkerCartridge>();
        case CART_E7:     return std::make_unique<MNetworkCartridge>();
        case CART_FA:     return std::make_unique<AtariCartridge<3, 0xFF8, 256>>();
        case CART_FE:     return std::make_unique<ActivisionCartridge>();
        case CART_3F:     return std::make_unique<TigervisionCartridge<false>>();
        case CART_3E:     return std::make_unique<TigervisionCartridge<true>>();
        case CART_UA:     return std::make_unique<UACartridge<0x12E0, 0x0220, 0x0240, 0x02C0, 0x02A0>>();
        case CART_0840:   return std::make_unique<UACartridge<0x1840, 0x0800, 0x0840>>();
        case CART_32IN1:  return std::make_unique<MultiCartridge<32, 0x0800>>();

        default:
            return nullptr;
    }
}

std::unique_ptr<Cartridge>
Cartridge::make(CartType type, std::span<const u8> image)
{
    auto result = make(type);

    if (result) {

        // Image files may be a little too short or too long
        result->rom.init(result->romSize(isize(image.size())), 0);
        std::copy_n(image.begin(), std::min(isize(image.size()), result->rom.size), result->rom.ptr);

        result->ram.init(result->ramSize(), 0);
    }

    return result;
}

void
Cartridge::reset()
{
    std::fill_n(ram.ptr, ram.size, u8(0));
    for (auto &it : bank) it = 0;
}

isize
Cartridge::startBank() const
{
    const auto banks = rom.size / 0x1000;

    auto isUsable = [&](isize nr) {

        auto vector = LO_HI(readRom(nr, 0x1000, 0xFFC), readRom(nr, 0x1000, 0xFFD));
        return (vector & 0x1000) && vector != 0xFFFF;
    };

    if (banks == 2) return isUsable(1) || !isUsable(0) ? 1 : 0;

    for (isize i = 0; i < banks; i++) if (isUsable(i)) return i;
    return 0;
}

}

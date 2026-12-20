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
#include "CartPort.h"
#include "TIA.h"
#include "ControlPort.h"
#include "Atari.h"
#include "Carts/CartManager.h"
#include "TestCartridge.h"
#include "utl/io/IOError.h"

namespace tiara {

using retro::vault::CartManager;

CartPort::CartPort(Atari &ref) : SubComponent(ref)
{

};

CartPort&
CartPort::operator= (const CartPort& other)
{
    CLONE(config)

    // Avoid to copy the Rom if both instances have the same cartridge attached
    if (traits.cartType == other.traits.cartType && string(traits.sha1) == other.traits.sha1) {

        if (cartridge) cartridge->cloneState(*other.cartridge);

    } else {

        cartridge = other.cartridge ? other.cartridge->clone() : nullptr;
        image = other.image;
        traits = other.traits;
        predictedCartType = other.predictedCartType;
        video = other.video;
        controller = other.controller;
    }

    return *this;
}

void
CartPort::operator << (SerReader &worker)
{
    serialize(worker);

    cartridge = Cartridge::make(traits.cartType);
    if (cartridge) *cartridge << worker;

    lookupTraits();
}

void
CartPort::_didReset(bool hard)
{
    if (hard && cartridge) cartridge->reset();
}

void
CartPort::attachCartridge(const fs::path &path, bool reset)
{
    CartFile file(path);
    attachCartridge(file, reset);
}

void
CartPort::attachCartridge(const MediaFile &file, bool reset)
{
    try {

        const auto &romFile = dynamic_cast<const CartFile &>(file);

        image = romFile.data;
        cartridge = Cartridge::make(romFile.traits.cartType, { image.ptr, usize(image.size) });
        traits = romFile.traits;
        traits.supported = cartridge != nullptr;
        predictedCartType = romFile.traits.cartType;
        video = romFile.video;
        controller = romFile.controller;

        if CONSTEXPR (LOG_CRT != LOG_OFF) dump(Category::State);

        configureConsole();

        // Switching the console on resets it anyway
        if (reset && isPoweredOn()) hardReset();

    } catch (...) {

        throw IOError(IOError::FILE_TYPE_MISMATCH);
    }
}

void
CartPort::attachTestCartridge(bool reset)
{
    CartFile file(testbr_v1_0, isize(sizeof(testbr_v1_0)));
    attachCartridge(file, reset);
}

void
CartPort::configureConsole()
{
    /* The choice is preliminary if the standard is unknown. The video port
     * corrects it as soon as it has seen enough frames (see VideoPort::predict).
     */
    if (tia.getConfig().autoDetect) {

        auto revision =
        video == CartVideo::PAL ? TIARevision::PAL :
        video == CartVideo::SECAM ? TIARevision::SECAM : TIARevision::NTSC;

        tia.setOption(Opt::TIA_REVISION, i64(revision));
    }

    /* Connect paddles if the game is played with them. Otherwise, the device
     * is detected by the first input event (see Joystick::trigger).
     */
    for (auto *port : { &port1, &port2 }) {

        if (controller == CartController::PADDLE) {
            port->device = ControlPortDevice::PADDLE;
        } else if (port->device == ControlPortDevice::PADDLE) {
            port->device = ControlPortDevice::NONE;
        }
    }
}

void
CartPort::lookupTraits()
{
    traits.name = "";
    traits.manufacturer = "";
    traits.year = 0;
    traits.supported = cartridge != nullptr;

    // The database entry refers to static strings
    if (auto entry = CartManager::resolve(traits.sha1)) {

        traits.name = entry->title;
        traits.manufacturer = entry->vendor;
        traits.year = entry->year;
    }
}

void
CartPort::detachCartridge()
{
    cartridge = nullptr;
    image.dealloc();
    traits = { .cartType = CartType::NONE, .sha1 = "", .name = "", .manufacturer = "", .year = 0, .supported = false };
    predictedCartType = CartType::NONE;
    video = CartVideo::UNKNOWN;
    controller = CartController::UNKNOWN;
}

void
CartPort::revertCartType()
{
    setCartType(predictedCartType);
}

void
CartPort::setCartType(CartType newType)
{
    logmsg(LOG_CRT, "Setting cartridge type to %s\n", CartTypeEnum::key(newType));

    if (traits.cartType != newType) {

        // Create a new cartridge of the proper class from the image file
        cartridge = Cartridge::make(newType, { image.ptr, usize(image.size) });
        if (cartridge) cartridge->reset();

        traits.cartType = newType;
        traits.supported = cartridge != nullptr;
    }
}

u16
CartPort::resetVector() const
{
    return LO_HI(spy(0xFFFC), spy(0xFFFD));
}

u8
CartPort::peek(u16 addr)
{
    /* The value is undefined if no cartridge is present. 0 lets the CPU run in
     * circles (BRK), whereas a random value could jam it.
     */
    if (!cartridge) return 0;

    cartridge->setClock(cpu.clock, tia.getTraits().cpuFrequency);
    return cartridge->peek(addr, atari.dataBus);
}

void
CartPort::poke(u16 addr, u8 value)
{
    if (!cartridge) return;

    cartridge->setClock(cpu.clock, tia.getTraits().cpuFrequency);
    cartridge->poke(addr, value);
}

u8
CartPort::spy(u16 addr) const
{
    return cartridge ? cartridge->spy(addr) : 0;
}

}

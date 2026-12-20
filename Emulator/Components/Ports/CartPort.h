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

#pragma once

#include "CartPortTypes.h"
#include "SubComponent.h"
#include "Cartridge.h"
#include "CartFile.h"

namespace tiara {

class CartPort final : public SubComponent {

    Descriptions descriptions = {{

        .type           = Class::CartPort,
        .name           = "CartPort",
        .description    = "Cartridge Port",
        .shell          = "cart"
    }};

    Options options = {

        Opt::CART_TYPE
    };

    // Current configuration
    CartPortConfig config = { };

    // The attached cartridge (nullptr if none is attached or the type is unsupported)
    std::unique_ptr<Cartridge> cartridge;

    // The image file of the attached cartridge (needed to change the type)
    Buffer<u8> image;

public:

    // Describes the attached cartridge
    CartTraits traits = {

        .cartType       = CartType::NONE,
        .sha1           = "",
        .name           = "",
        .manufacturer   = "",
        .year           = 0,
        .supported      = false
    };

    // The predicted type (as provided by the CartFile)
    CartType predictedCartType = CartType::NONE;

    // Video standard and controller (as provided by the CartFile)
    CartVideo video = CartVideo::UNKNOWN;
    CartController controller = CartController::UNKNOWN;


    //
    // Methods
    //

public:

    CartPort(Atari &ref);
    const Descriptions &getDescriptions() const override { return descriptions; }

    CartPort& operator= (const CartPort& other);


    //
    // Methods from Serializable
    //

public:

    template <class T>
    void serialize(T& worker)
    {
        if (isResetter(worker)) return;

        worker

        << traits.cartType
        << traits.sha1
        << predictedCartType
        << video
        << controller
        << image;
    }

    void operator << (SerChecker &worker) override { serialize(worker); if (cartridge) *cartridge << worker; }
    void operator << (SerCounter &worker) override { serialize(worker); if (cartridge) *cartridge << worker; }
    void operator << (SerResetter &worker) override { serialize(worker); if (cartridge) *cartridge << worker; }
    void operator << (SerWriter &worker) override { serialize(worker); if (cartridge) *cartridge << worker; }
    void operator << (SerReader &worker) override;


    //
    // Methods from CoreComponent
    //

private:

    void _dump(Category category, std::ostream& os) const override;
    void _checkReady() const override;
    void _didReset(bool hard) override;


    //
    // Methods from Configurable
    //

public:

    const CartPortConfig &getConfig() const { return config; }
    const Options &getOptions() const override { return options; }
    i64 getOption(Opt opt) const override;
    void checkOption(Opt opt, i64 value) override;
    void setOption(Opt opt, i64 value) override;


    //
    // Attaching and detaching cartridges
    //

public:

    // Attaches a cartrige
    void attachCartridge(const fs::path &path, bool reset = true);
    void attachCartridge(const MediaFile &file, bool reset = true);

    // Attaches the built-in test cartridge (see TestCartridge.h)
    void attachTestCartridge(bool reset = true);

    // Detaches the current cartridge
    void detachCartridge();

private:

    // Adapts the video standard and the controllers to the attached cartridge
    void configureConsole();

    // Takes the name and the manufacturer from the cartridge database
    void lookupTraits();

public:

    // Reverts to the predicted cartridge type
    void revertCartType();

private:

    // Changed the current cartridge type
    void setCartType(CartType newType);


    //
    // Querying cartridge information
    //

public:
    
    // Reads the reset vector from the plugged-in cartridge
    u16 resetVector() const;


    //
    // Accessing
    //

public:

    // Returns the number of the selected bank
    isize getBank() const { return cartridge ? cartridge->getBank() : 0; }

    u8 peek(u16 addr);
    u8 spy(u16 addr) const;
    void poke(u16 addr, u8 value);

    // Lets the cartridge see all accesses, including the ones it is not part of
    void snoop(u16 addr, u8 value, bool write) { if (cartridge) cartridge->snoop(addr, value, write); }
};

}

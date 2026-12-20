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
#include "MediaError.h"

namespace tiara {

void
CartPort::_dump(Category category, std::ostream& os) const
{
    if (category == Category::Config) {

        dumpConfig(os);
    }

    if (category == Category::State) {

        os << tab("Cartridge type") << CartTypeEnum::key(traits.cartType);
        os << " (" << CartTypeEnum::key(predictedCartType) << ")" << std::endl;
        os << tab("Supported") << bol(traits.supported) << std::endl;
        os << tab("Selected bank") << dec(getBank()) << std::endl;
        os << tab("SHA-1") << traits.sha1 << std::endl;
        os << tab("Name") << traits.name << std::endl;
        os << tab("Manufacturer") << traits.manufacturer << std::endl;
        os << tab("Year") << dec(traits.year) << std::endl;
        os << tab("Video") << CartVideoEnum::key(video) << std::endl;
        os << tab("Controller") << CartControllerEnum::key(controller) << std::endl;
    }
}

void
CartPort::_checkReady() const
{
    if (traits.cartType == CartType::NONE) throw MediaError(MediaError::CRT_NO_CARTRIDGE);
}

i64
CartPort::getOption(Opt option) const
{
    switch (option) {

        case Opt::CART_TYPE: return (i64)traits.cartType;

        default:
            fatalError;
    }
}

void
CartPort::checkOption(Opt opt, i64 value)
{
    switch (opt) {

        case Opt::CART_TYPE:

            if (!CartTypeEnum::isValid(value)) {
                throw CoreError(CoreError::OPT_INV_ARG, CartTypeEnum::keyList());
            }
            return;

        default:
            throw CoreError(CoreError::OPT_UNSUPPORTED);
    }
}

void
CartPort::setOption(Opt opt, i64 value)
{
    checkOption(opt, value);

    switch (opt) {

        case Opt::CART_TYPE:

            setCartType(CartType(value));
            return;

        default:
            fatalError;
    }
}

}

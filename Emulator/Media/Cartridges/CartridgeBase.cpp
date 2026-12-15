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
#include "Cartridge.h"
#include "Atari.h"
#include "utl/io.h"

namespace tiara {

void
Cartridge::_dump(Category category, std::ostream& os) const
{
    // auto str = [&](const char *s) { return string("\"") + s + string("\""); };
    auto str = [&](const char *s) { return string(s); };

    if (category == Category::State) {

        os << tab("Cartridge type") << CartTypeEnum::key(traits.cartType);
        os << " (" << CartTypeEnum::key(predictedCartType) << ")" << std::endl;
        os << tab("Cartridge class") << objectName() << std::endl;
        os << tab("SHA-1") << str(traits.sha1) << std::endl;
        os << tab("Name") << str(traits.name) << std::endl;
        os << tab("Manufacturer") << str(traits.manufacturer) << std::endl;
        os << tab("Year") << dec(traits.year) << std::endl;
        os << tab("Video") << CartVideoEnum::key(video) << std::endl;
        os << tab("Controller") << CartControllerEnum::key(controller) << std::endl;
    }
}

}

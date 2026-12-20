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
#include "CartFile.h"
#include "Atari.h"
#include "utl/io.h"
#include "Carts/CartManager.h"
#include "utl/types/Literals.h"

namespace tiara {

using retro::vault::CartManager;

std::map<string, CartType>
CartFile::ext2type = {

    { ".BIN"   , CartType::UNKNOWN },
    { ".A26"   , CartType::UNKNOWN },

    { ".084"   , CartType::A26_0840   },
    { ".0840"  , CartType::A26_0840   },
    { ".0FA"   , CartType::A26_0FA0   },
    { ".0FA0"  , CartType::A26_0FA0   },
    { ".2N1"   , CartType::A26_2IN1   },
    { ".4N1"   , CartType::A26_4IN1   },
    { ".8N1"   , CartType::A26_8IN1   },
    { ".16N"   , CartType::A26_16IN1  },
    { ".16N1"  , CartType::A26_16IN1  },
    { ".32N"   , CartType::A26_32IN1  },
    { ".32N1"  , CartType::A26_32IN1  },
    { ".64N"   , CartType::A26_64IN1  },
    { ".64N1"  , CartType::A26_64IN1  },
    { ".128"   , CartType::A26_128IN1 },
    { ".128N1" , CartType::A26_128IN1 },
    { ".2K"    , CartType::A26_2K     },
    { ".3E"    , CartType::A26_3E     },
    { ".3EX"   , CartType::A26_3EX    },
    { ".3EP"   , CartType::A26_3EP    },
    { ".3E+"   , CartType::A26_3EP    },
    { ".3F"    , CartType::A26_3F     },
    { ".4A5"   , CartType::A26_4A50   },
    { ".4A50"  , CartType::A26_4A50   },
    { ".4K"    , CartType::A26_4K     },
    { ".4KS"   , CartType::A26_4KSC   },
    { ".4KSC"  , CartType::A26_4KSC   },
    { ".AR"    , CartType::A26_AR     },
    { ".BF"    , CartType::A26_BF     },
    { ".BFS"   , CartType::A26_BFSC   },
    { ".BFSC"  , CartType::A26_BFSC   },
    { ".BUS"   , CartType::A26_BUS    },
    { ".CDF"   , CartType::A26_CDF    },
    { ".CM"    , CartType::A26_CM     },
    { ".CTY"   , CartType::A26_CTY    },
    { ".CV"    , CartType::A26_CV     },
    { ".DF"    , CartType::A26_DF     },
    { ".DFS"   , CartType::A26_DFSC   },
    { ".DFSC"  , CartType::A26_DFSC   },
    { ".DPC"   , CartType::A26_DPC    },
    { ".DPP"   , CartType::A26_DPCP   },
    { ".DPCP"  , CartType::A26_DPCP   },
    { ".E0"    , CartType::A26_E0     },
    { ".E7"    , CartType::A26_E7     },
    { ".E78"   , CartType::A26_E7     },
    { ".E78K"  , CartType::A26_E7     },
    { ".EF"    , CartType::A26_EF     },
    { ".EFS"   , CartType::A26_EFSC   },
    { ".EFSC"  , CartType::A26_EFSC   },
    { ".F0"    , CartType::A26_F0     },
    { ".F4"    , CartType::A26_F4     },
    { ".F4S"   , CartType::A26_F4SC   },
    { ".F4SC"  , CartType::A26_F4SC   },
    { ".F6"    , CartType::A26_F6     },
    { ".F6S"   , CartType::A26_F6SC   },
    { ".F6SC"  , CartType::A26_F6SC   },
    { ".F8"    , CartType::A26_F8     },
    { ".F8S"   , CartType::A26_F8SC   },
    { ".F8SC"  , CartType::A26_F8SC   },
    { ".FA"    , CartType::A26_FA     },
    { ".FA2"   , CartType::A26_FA2    },
    { ".FC"    , CartType::A26_FC     },
    { ".FE"    , CartType::A26_FE     },
    { ".MDM"   , CartType::A26_MDM    },
    { ".MVC"   , CartType::A26_MVC    },
    { ".SB"    , CartType::A26_SB     },
    { ".TVB"   , CartType::A26_TVBOY  },
    { ".TVBOY" , CartType::A26_TVBOY  },
    { ".UA"    , CartType::A26_UA     },
    { ".UASW"  , CartType::A26_UASW   },
    { ".WD"    , CartType::A26_WD     },
    { ".WDSW"  , CartType::A26_WDSW   },
    { ".X07"   , CartType::A26_X07    }
};

bool
CartFile::isCompatible(const fs::path &path)
{
    return ext2type.contains(utl::uppercased(path.extension().string()));
}

bool
CartFile::isCompatible(const u8 *buf, isize len)
{
    return true;
}

bool
CartFile::isCompatible(const Buffer<u8> &buf)
{
    return isCompatible(buf.ptr, buf.size);
}

void
CartFile::finalizeRead()
{

}

void
CartFile::predictTraits()
{
    // Start from scratch
    traits = { .cartType = CartType::UNKNOWN, .sha1 = "", .name = "", .manufacturer = "", .year = 0 };

    // Look up the cartridge in the database or take what the file name offers
    if (auto info = CartManager::identify({ data.ptr, usize(data.size) }, path)) {

        info->sha1.copy(traits.sha1, 40);
        traits.cartType = convert(info->type);
        video = info->video;
        controller = info->controller;

        // The database entry refers to static strings
        if (auto entry = CartManager::resolve(info->sha1)) {

            traits.name = entry->title;
            traits.manufacturer = entry->vendor;
            traits.year = entry->year;
        }
    }
}

CartType
CartFile::convert(retro::vault::CartType type)
{
    // Both enumerations use the same names for the same types
    auto key = string(retro::vault::CartTypeEnum::key(type));

    for (auto i = CartTypeEnum::minVal; i <= CartTypeEnum::maxVal; i++) {
        if (key == CartTypeEnum::key(CartType(i))) return CartType(i);
    }
    return CartType::UNKNOWN;
}

}

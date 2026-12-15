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
#include "CartFile.h"
#include "Atari.h"
#include "utl/io.h"
#include "Carts/CartManager.h"
#include "utl/types/Literals.h"

namespace tiara {

using retro::vault::CartManager;

std::map<string, CartType>
CartFile::ext2type = {

    { ".BIN"   , CART_UNKNOWN },
    { ".A26"   , CART_UNKNOWN },

    { ".084"   , CART_0840   },
    { ".0840"  , CART_0840   },
    { ".0FA"   , CART_0FA0   },
    { ".0FA0"  , CART_0FA0   },
    { ".2N1"   , CART_2IN1   },
    { ".4N1"   , CART_4IN1   },
    { ".8N1"   , CART_8IN1   },
    { ".16N"   , CART_16IN1  },
    { ".16N1"  , CART_16IN1  },
    { ".32N"   , CART_32IN1  },
    { ".32N1"  , CART_32IN1  },
    { ".64N"   , CART_64IN1  },
    { ".64N1"  , CART_64IN1  },
    { ".128"   , CART_128IN1 },
    { ".128N1" , CART_128IN1 },
    { ".2K"    , CART_2K     },
    { ".3E"    , CART_3E     },
    { ".3EX"   , CART_3EX    },
    { ".3EP"   , CART_3EP    },
    { ".3E+"   , CART_3EP    },
    { ".3F"    , CART_3F     },
    { ".4A5"   , CART_4A50   },
    { ".4A50"  , CART_4A50   },
    { ".4K"    , CART_4K     },
    { ".4KS"   , CART_4KSC   },
    { ".4KSC"  , CART_4KSC   },
    { ".AR"    , CART_AR     },
    { ".BF"    , CART_BF     },
    { ".BFS"   , CART_BFSC   },
    { ".BFSC"  , CART_BFSC   },
    { ".BUS"   , CART_BUS    },
    { ".CDF"   , CART_CDF    },
    { ".CM"    , CART_CM     },
    { ".CTY"   , CART_CTY    },
    { ".CV"    , CART_CV     },
    { ".DF"    , CART_DF     },
    { ".DFS"   , CART_DFSC   },
    { ".DFSC"  , CART_DFSC   },
    { ".DPC"   , CART_DPC    },
    { ".DPP"   , CART_DPCP   },
    { ".DPCP"  , CART_DPCP   },
    { ".E0"    , CART_E0     },
    { ".E7"    , CART_E7     },
    { ".E78"   , CART_E7     },
    { ".E78K"  , CART_E7     },
    { ".EF"    , CART_EF     },
    { ".EFS"   , CART_EFSC   },
    { ".EFSC"  , CART_EFSC   },
    { ".F0"    , CART_F0     },
    { ".F4"    , CART_F4     },
    { ".F4S"   , CART_F4SC   },
    { ".F4SC"  , CART_F4SC   },
    { ".F6"    , CART_F6     },
    { ".F6S"   , CART_F6SC   },
    { ".F6SC"  , CART_F6SC   },
    { ".F8"    , CART_F8     },
    { ".F8S"   , CART_F8SC   },
    { ".F8SC"  , CART_F8SC   },
    { ".FA"    , CART_FA     },
    { ".FA2"   , CART_FA2    },
    { ".FC"    , CART_FC     },
    { ".FE"    , CART_FE     },
    { ".MDM"   , CART_MDM    },
    { ".MVC"   , CART_MVC    },
    { ".SB"    , CART_SB     },
    { ".TVB"   , CART_TVBOY  },
    { ".TVBOY" , CART_TVBOY  },
    { ".UA"    , CART_UA     },
    { ".UASW"  , CART_UASW   },
    { ".WD"    , CART_WD     },
    { ".WDSW"  , CART_WDSW   },
    { ".X07"   , CART_X07    }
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
    traits = { .cartType = CART_UNKNOWN, .sha1 = "", .name = "", .manufacturer = "", .year = 0 };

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
    return CART_UNKNOWN;
}

}

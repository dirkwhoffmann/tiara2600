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
/// @file

#pragma once

#include "AudioTypes.h"
// #include "BasicTypes.h"

namespace tiara {

//
// Enumerations
//

/// TIA chip revision
enum class TIARevision : long
{
    NTSC,       //! Native NTSC gaming console
    PAL,        //! Native PAL gaming console
    SECAM,      //! Native SECAM gaming console
    NTSC50,     //! Hybrid model (PAL console with NTSC colors)
    PAL60,      //! Hybrid model (NTSC console with PAL colors)
    SECAM60     //! Hybrid model (NTSC console with SECAM colors)
};

struct TIARevisionEnum : utl::Reflectable<TIARevisionEnum, TIARevision> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = long(TIARevision::SECAM60);

    static const char *prefix() { return "TIA"; }
    static const char *_key(TIARevision value)
    {
        switch (value) {

            case TIARevision::NTSC:      return "NTSC";
            case TIARevision::PAL:       return "PAL";
            case TIARevision::SECAM:     return "SECAM";
            case TIARevision::NTSC50:    return "NTSC50";
            case TIARevision::PAL60:     return "PAL60";
            case TIARevision::SECAM60:   return "SECAM60";
        }
        return "???";
    }

    static const char *help(TIARevision value) { return ""; }
};


/// TIA color palette
enum class TIAPalette : long
{
    NTSC,   //! NTSC color palette
    PAL,    //! PAL color palette
    SECAM   //! SECAM color palette
};

struct TIAPaletteEnum : utl::Reflectable<TIAPaletteEnum, TIAPalette> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = long(TIAPalette::SECAM);

    static const char *prefix() { return "TIA_PALETTE"; }
    static const char *_key(TIAPalette value)
    {
        switch (value) {

            case TIAPalette::NTSC:  return "NTSC";
            case TIAPalette::PAL:   return "PAL";
            case TIAPalette::SECAM: return "SECAM";
        }
        return "???";
    }
};


/// TIA registers
enum class TIARegister : long
{
    // Writable
    VSYNC,      ///< 00   ......1.   vertical sync set-clear
    VBLANK,     ///< 01   11....1.   vertical blank set-clear
    WSYNC,      ///< 02   <strobe>   wait for leading edge of horizontal blank
    RSYNC,      ///< 03   <strobe>   reset horizontal sync counter
    NUSIZ0,     ///< 04   ..111111   number-size player-missile 0
    NUSIZ1,     ///< 05   ..111111   number-size player-missile 1
    COLUP0,     ///< 06   1111111.   color-lum player 0 and missile 0
    COLUP1,     ///< 07   1111111.   color-lum player 1 and missile 1
    COLUPF,     ///< 08   1111111.   color-lum playfield and ball
    COLUBK,     ///< 09   1111111.   color-lum background
    CTRLPF,     ///< 0A   ..11.111   control playfield ball size & collisions
    REFP0,      ///< 0B   ....1...   reflect player 0
    REFP1,      ///< 0C   ....1...   reflect player 1
    PF0,        ///< 0D   1111....   playfield register byte 0
    PF1,        ///< 0E   11111111   playfield register byte 1
    PF2,        ///< 0F   11111111   playfield register byte 2
    RESP0,      ///< 10   <strobe>   reset player 0
    RESP1,      ///< 11   <strobe>   reset player 1
    RESM0,      ///< 12   <strobe>   reset missile 0
    RESM1,      ///< 13   <strobe>   reset missile 1
    RESBL,      ///< 14   <strobe>   reset ball
    AUDC0,      ///< 15   ....1111   audio control 0
    AUDC1,      ///< 16   ....1111   audio control 1
    AUDF0,      ///< 17   ...11111   audio frequency 0
    AUDF1,      ///< 18   ...11111   audio frequency 1
    AUDV0,      ///< 19   ....1111   audio volume 0
    AUDV1,      ///< 1A   ....1111   audio volume 1
    GRP0,       ///< 1B   11111111   graphics player 0
    GRP1,       ///< 1C   11111111   graphics player 1
    ENAM0,      ///< 1D   ......1.   graphics (enable) missile 0
    ENAM1,      ///< 1E   ......1.   graphics (enable) missile 1
    ENABL,      ///< 1F   ......1.   graphics (enable) ball
    HMP0,       ///< 20   1111....   horizontal motion player 0
    HMP1,       ///< 21   1111....   horizontal motion player 1
    HMM0,       ///< 22   1111....   horizontal motion missile 0
    HMM1,       ///< 23   1111....   horizontal motion missile 1
    HMBL,       ///< 24   1111....   horizontal motion ball
    VDELP0,     ///< 25   .......1   vertical delay player 0
    VDELP1,     ///< 26   .......1   vertical delay player 1
    VDELBL,     ///< 27   .......1   vertical delay ball
    RESMP0,     ///< 28   ......1.   reset missile 0 to player 0
    RESMP1,     ///< 29   ......1.   reset missile 1 to player 1
    HMOVE,      ///< 2A   <strobe>   apply horizontal motion
    HMCLR,      ///< 2B   <strobe>   clear horizontal motion registers
    CXCLR,      ///< 2C   <strobe>   clear collision latches

    // Unmapped
    UNUSED_2D,         ///< 2D   unused
    UNUSED_2E,         ///< 2E   unused
    UNUSED_2F,         ///< 2F   unused

    // Readable
    CXM0P,      ///< 30   11......   read collision M0-P1, M0-P0 (Bit 7,6
    CXM1P,      ///< 31   11......   read collision M1-P0, M1-P1
    CXP0FB,     ///< 32   11......   read collision P0-PF, P0-BL
    CXP1FB,     ///< 33   11......   read collision P1-PF, P1-BL
    CXM0FB,     ///< 34   11......   read collision M0-PF, M0-BL
    CXM1FB,     ///< 35   11......   read collision M1-PF, M1-BL
    CXBLPF,     ///< 36   1.......   read collision BL-PF, unused
    CXPPMM,     ///< 37   11......   read collision P0-P1, M0-M1
    INPT0,      ///< 38   1.......   read pot port
    INPT1,      ///< 39   1.......   read pot port
    INPT2,      ///< 3A   1.......   read pot port
    INPT3,      ///< 3B   1.......   read pot port
    INPT4,      ///< 3C   1.......   read input
    INPT5,      ///< 3D   1.......   read input

    // Unmapped
    UNUSED_3E,         ///< 3E  unused
    UNUSED_3F,         ///< 3F  unused

    // Placeholder
    VOID
};

struct TIARegisterEnum : utl::Reflectable<TIARegisterEnum, TIARegister> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = long(TIARegister::VOID);

    static const char *prefix() { return "TIA"; }
    static const char *_key(TIARegister value)
    {
        switch (value) {

            case TIARegister::VSYNC:     return "VSYNC";
            case TIARegister::VBLANK:    return "VBLANK";
            case TIARegister::WSYNC:     return "WSYNC";
            case TIARegister::RSYNC:     return "RSYNC";
            case TIARegister::NUSIZ0:    return "NUSIZ0";
            case TIARegister::NUSIZ1:    return "NUSIZ1";
            case TIARegister::COLUP0:    return "COLUP0";
            case TIARegister::COLUP1:    return "COLUP1";
            case TIARegister::COLUPF:    return "COLUPF";
            case TIARegister::COLUBK:    return "COLUBK";
            case TIARegister::CTRLPF:    return "CTRLPF";
            case TIARegister::REFP0:     return "REFP0";
            case TIARegister::REFP1:     return "REFP1";
            case TIARegister::PF0:       return "PF0";
            case TIARegister::PF1:       return "PF1";
            case TIARegister::PF2:       return "PF2";
            case TIARegister::RESP0:     return "RESP0";
            case TIARegister::RESP1:     return "RESP1";
            case TIARegister::RESM0:     return "RESM0";
            case TIARegister::RESM1:     return "RESM1";
            case TIARegister::RESBL:     return "RESBL";
            case TIARegister::AUDC0:     return "AUDC0";
            case TIARegister::AUDC1:     return "AUDC1";
            case TIARegister::AUDF0:     return "AUDF0";
            case TIARegister::AUDF1:     return "AUDF1";
            case TIARegister::AUDV0:     return "AUDV0";
            case TIARegister::AUDV1:     return "AUDV1";
            case TIARegister::GRP0:      return "GRP0";
            case TIARegister::GRP1:      return "GRP1";
            case TIARegister::ENAM0:     return "ENAM0";
            case TIARegister::ENAM1:     return "ENAM1";
            case TIARegister::ENABL:     return "ENABL";
            case TIARegister::HMP0:      return "HMP0";
            case TIARegister::HMP1:      return "HMP1";
            case TIARegister::HMM0:      return "HMM0";
            case TIARegister::HMM1:      return "HMM1";
            case TIARegister::HMBL:      return "HMBL";
            case TIARegister::VDELP0:    return "VDELP0";
            case TIARegister::VDELP1:    return "VDELP1";
            case TIARegister::VDELBL:    return "VDELBL";
            case TIARegister::RESMP0:    return "RESMP0";
            case TIARegister::RESMP1:    return "RESMP1";
            case TIARegister::HMOVE:     return "HMOVE";
            case TIARegister::HMCLR:     return "HMCLR";
            case TIARegister::CXCLR:     return "CXCLR";

            case TIARegister::UNUSED_2D:        return "2D";
            case TIARegister::UNUSED_2E:        return "2E";
            case TIARegister::UNUSED_2F:        return "2F";

            case TIARegister::CXM0P:     return "CXM0P";
            case TIARegister::CXM1P:     return "CXM1P";
            case TIARegister::CXP0FB:    return "CXP0FB";
            case TIARegister::CXP1FB:    return "CXP1FB";
            case TIARegister::CXM0FB:    return "CXM0FB";
            case TIARegister::CXM1FB:    return "CXM1FB";
            case TIARegister::CXBLPF:    return "CXBLPF";
            case TIARegister::CXPPMM:    return "CXPPMM";
            case TIARegister::INPT0:     return "INPT0";
            case TIARegister::INPT1:     return "INPT1";
            case TIARegister::INPT2:     return "INPT2";
            case TIARegister::INPT3:     return "INPT3";
            case TIARegister::INPT4:     return "INPT4";
            case TIARegister::INPT5:     return "INPT5";

            case TIARegister::UNUSED_3E:        return "3E";
            case TIARegister::UNUSED_3F:        return "3F";

            case TIARegister::VOID:      return "VOID";
        }
        return "???";
    }
};

enum class TIAObject : long
{
    PF,         ///< Playfield
    BL,         ///< Ball
    M0,         ///< First missile
    M1,         ///< Second missile
    P0,         ///< First player
    P1          ///< Second player
};

struct TIAObjectEnum : utl::Reflectable<TIAObjectEnum, TIAObject> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = long(TIAObject::P1);

    static const char *prefix() { return "TIA"; }
    static const char *_key(TIAObject value)
    {
        switch (value) {

            case TIAObject::PF:    return "PF";
            case TIAObject::BL:    return "BL";
            case TIAObject::M0:    return "M0";
            case TIAObject::M1:    return "M1";
            case TIAObject::P0:    return "P0";
            case TIAObject::P1:    return "P1";
        }
        return "???";
    }
};


enum class TIAColor : i8
{
    P0,   ///< Player 0 and Missile 0
    P1,   ///< Player 1 and Missile 1
    PF,   ///< Playfield
    BK    ///< Background
};

struct TIAColorEnum : utl::Reflectable<TIAColorEnum, TIAColor> {

    static constexpr long minVal = 0;
    static constexpr long maxVal = long(TIAColor::BK);

    static const char *prefix() { return "TIA_COLOR"; }
    static const char *_key(TIAColor value)
    {
        switch (value) {

            case TIAColor::P0:  return "P0";
            case TIAColor::P1:  return "P1";
            case TIAColor::PF:  return "PF";
            case TIAColor::BK:  return "BK";
        }
        return "???";
    }
};


//
// Structures
//

typedef struct
{
    // Chip revision and color palette
    TIARevision revision;
    TIAPalette palette;

    // Clock frequency and frame refresh rate
    isize cpuFrequency;
    isize cpuCyclesPerFrame;
    isize fps;

    // Total canvas size (including unvisible areas)
    isize width;
    isize height;

    // Dimensions of the HBLANK and VBLANK areas
    isize hblankWidth;
    isize vblankHeight;

    // Dimensions of the visible screen area
    isize visibleWidth;
    isize visibleHeight;
}
TIATraits;

typedef struct
{
    // Silicon
    TIARevision revision;
    bool autoDetect;

    // Collision checking mask
    u16 collMask;

    // Register protection mask
    u64 lockMask;

    // Register watch mask
    u64 watchMask;

}
TIAConfig;

typedef struct
{
    // Beam position
    isize posx;
    isize posy;

    // Registers
    u8 regs[64];

    // Audio units
    AudioInfo audio0;
    AudioInfo audio1;
}
TIAInfo;

typedef struct
{
    // Share of the CPU cycles of the last frame in which WSYNC held RDY low
    double wsyncHalt;
}
TIAMetrics;

}

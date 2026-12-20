// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

typealias CartType = tiara.CartType
typealias Compressor = utl.Compressor
typealias Cmd = tiara.Cmd
typealias ControlPortDevice = tiara.ControlPortDevice
typealias CoordCmd = tiara.CoordCmd
typealias ErrorCode = tiara.ErrorCode
typealias EventSlot = tiara.EventSlot
typealias EventSlotInfo = tiara.EventSlotInfo
typealias FileType = tiara.FileType
typealias GamePadAction = tiara.GamePadAction
typealias GamePadCmd = tiara.GamePadCmd
typealias MemType = tiara.MemType
typealias Message = tiara.Message
typealias Opt = tiara.Opt
typealias Palette = tiara.Palette
typealias PIARegister = tiara.PIARegister
typealias Probe = tiara.Probe
typealias TIAPalette = tiara.TIAPalette
typealias TIARegister = tiara.TIARegister
typealias TIARevision = tiara.TIARevision
typealias Slider = tiara.Slider
typealias SliderCmd = tiara.SliderCmd
typealias Warp = tiara.Warp

extension TIARegister: CustomStringConvertible {

    public var description: String {

        switch self {

        case .VSYNC:   return "VSYNC"
        case .VBLANK:  return "VBLANK"
        case .WSYNC:   return "WSYNC"
        case .RSYNC:   return "RSYNC"
        case .NUSIZ0:  return "NUSIZ0"
        case .NUSIZ1:  return "NUSIZ1"
        case .COLUP0:  return "COLUP0"
        case .COLUP1:  return "COLUP1"
        case .COLUPF:  return "COLUPF"
        case .COLUBK:  return "COLUBK"
        case .CTRLPF:  return "CTRLPF"
        case .REFP0:   return "REFP0"
        case .REFP1:   return "REFP1"
        case .PF0:     return "PF0"
        case .PF1:     return "PF1"
        case .PF2:     return "PF2"
        case .RESP0:   return "RESP0"
        case .RESP1:   return "RESP1"
        case .RESM0:   return "RESM0"
        case .RESM1:   return "RESM1"
        case .RESBL:   return "RESBL"
        case .AUDC0:   return "AUDC0"
        case .AUDC1:   return "AUDC1"
        case .AUDF0:   return "AUDF0"
        case .AUDF1:   return "AUDF1"
        case .AUDV0:   return "AUDV0"
        case .AUDV1:   return "AUDV1"
        case .GRP0:    return "GRP0"
        case .GRP1:    return "GRP1"
        case .ENAM0:   return "ENAM0"
        case .ENAM1:   return "ENAM1"
        case .ENABL:   return "ENABL"
        case .HMP0:    return "HMP0"
        case .HMP1:    return "HMP1"
        case .HMM0:    return "HMM0"
        case .HMM1:    return "HMM1"
        case .HMBL:    return "HMBL"
        case .VDELP0:  return "VDELP0"
        case .VDELP1:  return "VDELP1"
        case .VDELBL:  return "VDELBL"
        case .RESMP0:  return "RESMP0"
        case .RESMP1:  return "RESMP1"
        case .HMOVE:   return "HMOVE"
        case .HMCLR:   return "HMCLR"
        case .CXCLR:   return "CXCLR"

        case .UNUSED_2D:      return "TIA(2D)"
        case .UNUSED_2E:      return "TIA(2E)"
        case .UNUSED_2F:      return "TIA(2F)"

        case .CXM0P:   return "CXM0P"
        case .CXM1P:   return "CXM1P"
        case .CXP0FB:  return "CXP0FB"
        case .CXP1FB:  return "CXP1FB"
        case .CXM0FB:  return "CXM0FB"
        case .CXM1FB:  return "CXM1FB"
        case .CXBLPF:  return "CXBLPF"
        case .CXPPMM:  return "CXPPMM"
        case .INPT0:   return "INPT0"
        case .INPT1:   return "INPT1"
        case .INPT2:   return "INPT2"
        case .INPT3:   return "INPT3"
        case .INPT4:   return "INPT4"
        case .INPT5:   return "INPT5"

        case .UNUSED_3E:      return "TIA(3E)"
        case .UNUSED_3F:      return "TIA(3F)"

        default:
            return "???"
        }
    }

    static func isTIAAddr(addr: Int) -> Bool {

        return addr & 0b0001_0000_1000_0000 == 0b0000_0000_0000_0000
    }
}

extension PIARegister: CustomStringConvertible {

    public var description: String {

        switch self {

        case .SWCHA:     return "SWCHA"
        case .SWACNT:    return "SWACNT"
        case .SWCHB:     return "SWCHB"
        case .SWBCNT:    return "SWBCNT"
        case .INTIM:     return "INTIM"
        case .INSTAT:    return "INSTAT"

        case .UNUSED_06:        return "PIA(06)"
        case .UNUSED_07:        return "PIA(07)"
        case .UNUSED_08:        return "PIA(08)"
        case .UNUSED_09:        return "PIA(09)"
        case .UNUSED_0A:        return "PIA(0A)"
        case .UNUSED_0B:        return "PIA(0B)"
        case .UNUSED_0C:        return "PIA(0C)"
        case .UNUSED_0D:        return "PIA(0D)"
        case .UNUSED_0E:        return "PIA(0E)"
        case .UNUSED_0F:        return "PIA(0F)"
        case .UNUSED_10:        return "PIA(10)"
        case .UNUSED_11:        return "PIA(11)"
        case .UNUSED_12:        return "PIA(12)"
        case .UNUSED_13:        return "PIA(13)"

        case .TIM1T:     return "TIM1T"
        case .TIM8T:     return "TIM8T"
        case .TIM64T:    return "TIM64T"
        case .T1024T:    return "T1024T"

        case .UNUSED_18:        return "PIA(18)"
        case .UNUSED_19:        return "PIA(19)"
        case .UNUSED_1A:        return "PIA(1A)"
        case .UNUSED_1B:        return "PIA(1B)"
        case .UNUSED_1C:        return "PIA(1C)"
        case .UNUSED_1D:        return "PIA(1D)"
        case .UNUSED_1E:        return "PIA(1E)"
        case .UNUSED_1F:        return "PIA(1F)"

        default:
            return "???"
        }
    }

    static func isPIAAddr(addr: Int) -> Bool {

        return addr & 0b0001_0010_1000_0000 == 0b0000_0010_1000_0000
    }
}

extension EventSlot: CustomStringConvertible {

    public var description: String {

        switch self {

        case .PIA:     return "Interval Timer"
        case .SEC:     return "Next Secondary Event"

        case .TER:     return "Next Tertiary Event"

        case .RSH:     return "Retro Shell"
        case .SWI:     return "Console Switches"
        case .SRV:     return "Server Daemon"
        case .BTR:      return "Beam Traps"
        case .INS:     return "Inspector"

        case .COUNT:   return "???"

        default:        fatalError()
        }
    }
}

extension CartType {

    var description: String {

        switch self {

        case .NONE:        return "No Cartridge"
        case .UNKNOWN:     return "Unknown Cartride Type"

        case .A26_0840:        return "0840 (8K EconoBanking)"
        case .A26_0FA0:        return "0FA0 (8K Fotomania)"
        case .A26_2IN1:        return "2IN1 Multicart (4-64K)"
        case .A26_4IN1:        return "4IN1 Multicart (8-64K)"
        case .A26_8IN1:        return "8IN1 Multicart (16-64K)"
        case .A26_16IN1:       return "16IN1 Multicart (32-128K)"
        case .A26_32IN1:       return "32IN1 Multicart (64/128K)"
        case .A26_64IN1:       return "64IN1 Multicart (128/256K)"
        case .A26_128IN1:      return "128IN1 Multicart (256/512K)"
        case .A26_2K:          return "2K (32-2048 bytes Atari)"
        case .A26_3E:          return "3E (Tigervision, 32K RAM)"
        case .A26_3EX:         return "3EX (Tigervision, 256K RAM)"
        case .A26_3EP:         return "3E+ (TJ modified 3E)"
        case .A26_3F:          return "3F (512K Tigervision)"
        case .A26_4A50:        return "4A50 (64K 4A50 + RAM)"
        case .A26_4K:          return "4K (4K Atari)"
        case .A26_4KSC:        return "4KSC (CPUWIZ 4K + RAM)"
        case .A26_AR:          return "AR (Supercharger)"
        case .A26_BF:          return "BF (CPUWIZ 256K)"
        case .A26_BFSC:        return "BFSC (CPUWIZ 256K + RAM)"
        case .A26_BUS:         return "BUS (Experimental)"
        case .A26_CDF:         return "CDF (Chris, Darrell, Fred)"
        case .A26_CM:          return "CM (SpectraVideo CompuMate)"
        case .A26_CTY:         return "CTY (CDW - Chetiry)"
        case .A26_CV:          return "CV (Commavid extra RAM)"
        case .A26_DF:          return "DF (CPUWIZ 128K)"
        case .A26_DFSC:        return "DFSC (CPUWIZ 128K + RAM)"
        case .A26_DPC:         return "DPC (Pitfall II)"
        case .A26_DPCP:        return "DPC+ (Enhanced DPC)"
        case .A26_E0:          return "E0 (8K Parker Bros)"
        case .A26_E7:          return "E7 (8-16K M Network)"
        case .A26_EF:          return "EF (64K H. Runner)"
        case .A26_EFSC:        return "EFSC (64K H. Runner + RAM)"
        case .A26_F0:          return "F0 (Dynacom Megaboy)"
        case .A26_F4:          return "F4 (32K Atari)"
        case .A26_F4SC:        return "F4SC (32K Atari + RAM)"
        case .A26_F6:          return "F6 (16K Atari)"
        case .A26_F6SC:        return "F6SC (16K Atari + RAM)"
        case .A26_F8:          return "F8 (8K Atari)"
        case .A26_F8SC:        return "F8SC (8K Atari + RAM)"
        case .A26_FA:          return "FA (CBS RAM Plus)"
        case .A26_FA2:         return "FA2 (CBS RAM Plus 24/28K)"
        case .A26_FC:          return "FC (32K Amiga)"
        case .A26_FE:          return "FE (8K Activision)"
        case .A26_MDM:         return "MDM (Menu Driven Megacart)"
        case .A26_MVC:         return "MVC (Movie Cart)"
        case .A26_SB:          return "SB (128-256K SUPERbank)"
        case .A26_TVBOY:       return "TV Boy (512K)"
        case .A26_UA:          return "UA (8K UA Ltd.)"
        case .A26_UASW:        return "UASW (8K UA swapped banks)"
        case .A26_WD:          return "WD (Pink Panther)"
        case .A26_WDSW:        return "WDSW (Pink Panther, bad)"
        case .A26_X07:         return "X07 (64K AtariAge)"

        default:            return "Unknown (\(self.rawValue))"
        }
    }
}

extension FileType {

    init?(url: URL?) {
        self = url == nil ? .UNKNOWN : MediaFileProxy.type(of: url)
    }

    static var all: [FileType] {
        return [ .SNAPSHOT, .SCRIPT, .CART ]
    }

    static var draggable: [FileType] {
        return [ .SNAPSHOT, .SCRIPT, .CART ]
    }
}

extension ErrorCode {

    func description(expected exp: Int = 0) -> String {
        
        switch self {
        
        case .OK:
            return ""
        case .FS_EXPECTED_VAL:
            return String(format: "Expected $%02X", exp)
        case .FS_EXPECTED_MIN:
            return String(format: "Expected a value greater or equal %d", exp)
        case .FS_EXPECTED_MAX:
            return String(format: "Expected a value less or equal %d", exp)

        default:
            fatalError("\(self)")
        }
    }
}

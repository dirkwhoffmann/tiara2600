// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

//
// Type aliases
//

// 'utl' namespace
typealias Compressor = utl.Compressor

// 'tiara' namespace
typealias CartType = tiara.CartType
typealias Cmd = tiara.Cmd
typealias ControlPortDevice = tiara.ControlPortDevice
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
typealias RemoteServerInfo = tiara.RemoteServerInfo
typealias ServerType = tiara.ServerType
typealias SrvState = tiara.SrvState
typealias PanelSwitch = tiara.PanelSwitch
typealias TIAPalette = tiara.TIAPalette
typealias TIARegister = tiara.TIARegister
typealias TIARevision = tiara.TIARevision
typealias Warp = tiara.Warp

//
// Type extensions
//

extension TIARegister: CustomStringConvertible {

    public var description: String {

        let key: String = EnumNames.tiaRegister(self)
        return key.count == 2 ? "TIA(\(key))" : key
    }

    static func isTIAAddr(addr: Int) -> Bool {

        return addr & 0b0001_0000_1000_0000 == 0b0000_0000_0000_0000
    }
}

extension PIARegister: CustomStringConvertible {

    public var description: String {

        let key: String = EnumNames.piaRegister(self)
        return key.count == 2 ? "PIA(\(key))" : key
    }

    static func isPIAAddr(addr: Int) -> Bool {

        return addr & 0b0001_0010_1000_0000 == 0b0000_0010_1000_0000
    }
}

extension EventSlot: CustomStringConvertible {

    public var description: String {

        return EnumNames.eventSlot(self)
    }
}

extension CartType {

    var description: String {

        return EnumNames.cartType(self)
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

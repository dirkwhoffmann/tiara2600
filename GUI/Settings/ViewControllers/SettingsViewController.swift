// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

// Base class of all panes in the settings window
class SettingsViewController: NSViewController {

    var pref: Preferences { myAppDelegate.pref }

    // The emulator window the settings apply to
    var controller: MyController? { myAppDelegate.currentController }
    var emu: EmulatorProxy? { controller?.emu }
    var config: Configuration! { controller?.config }
    var gamePadManager: GamePadManager! { controller?.gamePadManager }

    // Called when the pane becomes visible
    func activate() { refresh() }

    func refresh() { }

    func refreshDeviceEvents(events: [GamePadAction]) { }
}

class SettingsView: NSView {

    override var acceptsFirstResponder: Bool { true }
}

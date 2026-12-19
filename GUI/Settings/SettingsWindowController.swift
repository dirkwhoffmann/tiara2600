// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

import Cocoa

class SettingsWindowController: NSWindowController, NSWindowDelegate {

    var splitViewController: SettingsSplitViewController? {
        contentViewController as? SettingsSplitViewController
    }
    var currentVC: SettingsViewController? { splitViewController?.current }

    // Opens the window and shows the specified pane
    func show(pane: String? = nil) {

        window?.level = .floating
        showWindow(nil)
        if let pane = pane { splitViewController?.select(pane: pane) }
        currentVC?.activate()
        window?.makeKeyAndOrderFront(nil)
        NSApp.activate(ignoringOtherApps: true)
    }

    func refresh() {

        if window?.isVisible == true { currentVC?.refresh() }
    }

    func refreshDeviceEvent(text: String) {

        if window?.isVisible == true { currentVC?.refreshDeviceEvent(text: text) }
    }

    func refreshDeviceEvents(events: [GamePadAction]) {

        if window?.isVisible == true { currentVC?.refreshDeviceEvents(events: events) }
    }

    func windowWillClose(_ notification: Notification) {

        currentVC?.viewWillDisappear()

        // Save the application-wide settings
        myAppDelegate.pref.saveGeneralUserDefaults()
        myAppDelegate.pref.saveControlsUserDefaults()
        myAppDelegate.pref.saveDevicesUserDefaults()
        myAppDelegate.gamepads.save()
    }
}

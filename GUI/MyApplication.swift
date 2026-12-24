// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

import Cocoa

@objc(MyApplication)
class MyApplication: NSApplication {

}

@NSApplicationMain
@objc public class MyAppDelegate: NSObject, NSApplicationDelegate {
           
    // Replace the old document controller by instantiating a custom controller
    let myDocumentController = MyDocumentController()

    // Indicates if the CapsLock key should control warp mode
    var mapCapsLockWarp = true

    // Preferences
    var pref: Preferences!
    var settingsController: SettingsWindowController?

    // The emulator window the settings window applies to
    weak var currentController: MyController? {
        didSet {
            if currentController !== oldValue { settingsController?.refresh() }
        }
    }
    
    // Game pad backend (shared by all windows)
    let gamepads = MainActor.assumeIsolated { GamepadBackend() }

    // Command line arguments
    var argv: [String] = []

    // User activity token obtained in applicationDidFinishLaunching()
    var token: NSObjectProtocol!

    // Activity token held while the Mac is kept from sleeping
    var sleepToken: NSObjectProtocol?

    override init() {
        
        super.init()
        pref = Preferences()
    }
    
    public func applicationDidFinishLaunching(_ aNotification: Notification) {
        
        loginfo(.lifetime)

        token = ProcessInfo.processInfo.beginActivity(options: [ .userInitiatedAllowingIdleSystemSleep ],
                                                      reason: "Running Tiara")

        argv = Array(CommandLine.arguments.dropFirst())
    }

    public func applicationShouldTerminate(_ sender: NSApplication) -> NSApplication.TerminateReply {

        loginfo(.shutdown, "Delay a bit to let audio fade out...")
        usleep(250000)
        loginfo(.shutdown, "OK...")

        return .terminateNow
    }

    public func applicationWillTerminate(_ aNotification: Notification) {
        
        loginfo(.lifetime)
        gamepads.shutDown()
        MediaFile.cleanUp()
        ProcessInfo.processInfo.endActivity(token)
    }
}

//
// Personal delegation methods
//

extension MyAppDelegate {
    
    var documents: [MyDocument] {
        return NSDocumentController.shared.documents as? [MyDocument] ?? []
    }
    var windows: [NSWindow] {
        return documents.compactMap({ $0.windowForSheet })
    }
    var controllers: [MyController] {
        return documents.compactMap({ $0.windowForSheet?.windowController as? MyController })
    }
    var proxies: [EmulatorProxy?] {
        return documents.map({ $0.emu })
    }
    
    func windowDidBecomeMain(_ window: NSWindow) {
        
        for c in controllers {
            
            if c.window == window {
                
                currentController = c
                c.emu?.putAsync(.FOCUS, value: 1)
                
            } else {
                
                c.emu?.putAsync(.FOCUS, value: 0)
            }
        }
    }
    
    // Keeps the Mac awake while an emulator is running, if the user wants that
    func updateSleepPrevention(closing: MyController? = nil) {

        let awake = pref.preventSleepWhileRunning && controllers.contains {
            $0 !== closing && $0.emu?.running == true
        }

        if awake && sleepToken == nil {

            sleepToken = ProcessInfo.processInfo.beginActivity(options: [ .idleSystemSleepDisabled ],
                                                               reason: "Running an emulator")

        } else if !awake, let token = sleepToken {

            ProcessInfo.processInfo.endActivity(token)
            sleepToken = nil
        }
    }

    // Called before an emulator window is closed
    func willClose(_ controller: MyController) {

        updateSleepPrevention(closing: controller)

        if currentController === controller {
            currentController = controllers.first { $0 !== controller }
        }

        // The settings window needs an emulator to operate on
        if currentController == nil { settingsController?.close() }
    }

    // Callen when a HID device has been added
    func deviceAdded() {
        settingsController?.refresh()
    }
    
    // Callen when a HID device has been removed
    func deviceRemoved() {
        settingsController?.refresh()
    }

    // Callen when a HID device has been pulled
    func devicePulled(events: [GamePadAction]) {
        settingsController?.refreshDeviceEvents(events: events)
    }
}

var myApp: MyApplication { return NSApp as! MyApplication }
var myAppDelegate: MyAppDelegate { return NSApp.delegate as! MyAppDelegate }

// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

import UniformTypeIdentifiers

extension MyController: NSMenuItemValidation {
    
    open func validateMenuItem(_ item: NSMenuItem) -> Bool {

        if let emu = emu {

            let info = emu.info
            let powered = info.powered
            let running = info.running

            func validateURLlist(_ list: [URL], image: NSImage) -> Bool {

                let slot = item.tag % 10

                if let url = MediaManager.getRecentlyUsedURL(slot, from: list) {
                    item.title = url.lastPathComponent
                    item.isHidden = false
                    item.image = image
                } else {
                    item.title = ""
                    item.isHidden = true
                    item.image = nil
                }

                return true
            }

            switch item.action {

                // Edit menu
            case #selector(MyController.grabMouseAction(_:)):
                // A disabled item ignores its hotkey
                item.keyEquivalent = pref.mouseHotkeyCharacter
                item.title = metal.gotMouse ? "Release Mouse" : "Capture Mouse"
                return metal.gotMouse ? pref.releaseMouseByPressing : pref.retainMouseByPressing

            case #selector(MyController.stopAndGoAction(_:)):
                item.title = running ? "Pause" : "Continue"
                return true

            case #selector(MyController.powerAction(_:)):
                item.title = powered ? "Power Off" : "Power On"
                return true

                // View menu
            case #selector(MyController.toggleStatusBarAction(_:)):
                item.title = statusBar ? "Hide Status Bar" : "Show Status Bar"
                return true

                // Switch menu
            case #selector(MyController.sliderAction(_:)):
                if let s = PanelSwitch(rawValue: item.tag) {
                    item.state = emu.getSwitch(s) ? .on : .off
                }
                return true

                // Cartridge menu
            case #selector(MyController.attachRecentCartridgeAction(_:)):
                return validateURLlist(MediaManager.attachedCartridges, image: smallCart)

            case #selector(MyController.detachCartridgeAction(_:)):
                return emu.cartPort.type != .UNKNOWN

            case #selector(MyController.addIncludedCartridgesAction(_:)):
                return mydocument.rvm?.isReadOnly == false

            case #selector(MyController.includedCartridgesDummyAction(_:)):
                return updateIncludedMedia(item, files: mediaFolder?.files(URL.cartridgeSuffixes) ?? [], image: smallCart,
                                           insert: #selector(MyController.insertIncludedCartridgeAction(_:)),
                                           add: #selector(MyController.addIncludedCartridgesAction(_:)))

            default:
                return true
            }
        }

        return true
    }

    func hideOrShowDriveMenus() {
        
    }
    
    //
    // Action methods (App menu)
    //
    
    func showSettings(pane: String? = nil) {

        if myAppDelegate.settingsController == nil {

            let storyboard = NSStoryboard(name: "Settings", bundle: nil)
            myAppDelegate.settingsController =
            storyboard.instantiateController(withIdentifier: "SettingsWindowController") as? SettingsWindowController
        }

        myAppDelegate.currentController = self
        myAppDelegate.settingsController?.show(pane: pane)
    }

    @IBAction func preferencesAction(_ sender: Any!) {

        showSettings()
    }
    
    @IBAction func factorySettingsAction(_ sender: Any!) {

        let defaults = EmulatorProxy.defaults!

        // Power off the emulator if the user doesn't object
        if !askToPowerOff() { return }

        // Reset settings
        defaults.removeAll()
        defaults.save()

        // Apply new settings
        config.applyUserDefaults()
        pref.applyUserDefaults()

        // Relaunch the emulator
        try? emu?.runAsync()
    }

    @IBAction func importScriptAction(_ sender: Any!) {

        let openPanel = NSOpenPanel()

        // Power off the emulator if the user doesn't object
        if !askToPowerOff() { return }

        // Show file panel
        openPanel.allowsMultipleSelection = false
        openPanel.canChooseDirectories = true
        openPanel.canCreateDirectories = false
        openPanel.canChooseFiles = true
        openPanel.prompt = "Import"
        openPanel.allowedContentTypes = [.retrosh]
        openPanel.beginSheetModal(for: window!, completionHandler: { result in

            if result == .OK, let url = openPanel.url {

                do {
                    try self.mm.addMedia(url: url, allowedTypes: [.SCRIPT])
                } catch {
                    self.showAlert(.cantOpen(url: url), error: error, async: true)
                }
            }
        })
    }

    //
    // Action methods (Machine menu)
    //
    
    @IBAction func inspectorAction(_ sender: Any!) {

        let tag = (sender as? NSMenuItem)?.tag ?? 0
        openInspector(panel: Inspector.Panel(rawValue: tag) ?? .cpu)
    }

    // Opens an inspector window or brings it to front if it is already open
    func openInspector(panel: Inspector.Panel) {

        if let inspector = inspectors.first(where: { $0.displayedPanel == panel }) {

            inspector.showWindow(self)
            return
        }

        if let inspector = panel.makeInspector(with: self) {

            inspectors.append(inspector)
            inspector.showWindow()
        }
    }
    
    @IBAction func monitorAction(_ sender: Any!) {
        
        if analyzer == nil {
            analyzer = LogicAnalyzer(with: self, nibName: "LogicAnalyzer")
        }
        analyzer?.showWindow(self)
    }
    
    func addDashboard(type: PanelType = .Combined) {

        // Allow 24 dashboards at a time
        if dashboards.count < 24 {

            let storyboard = NSStoryboard(name: "Dashboard", bundle: nil)

            if let dashboard = storyboard.instantiateController(withIdentifier: "MyWindowController") as? Dashboard {

                dashboards.append(dashboard)
                dashboard.setController(self)
                dashboard.showWindow(self)
                dashboard.viewController?.type = type
                return
            }
        }

        NSSound.beep()
    }

    @IBAction func dashboardAction(_ sender: Any!) {

        if dashboards.isEmpty {
            addDashboard()
        } else {
            dashboards[0].showWindow(self)
        }
    }

    @IBAction func consoleAction(_ sender: Any!) {
        
        if renderer.console.isVisible {
            renderer.console.close(delay: 0.25)
        } else {
            renderer.console.open(delay: 0.25)
        }
    }
    
    @IBAction func takeSnapshotAction(_ sender: Any!) {

        // The flash comes when the snapshot has been saved (see snapshotDidSave)
        mydocument.takeSnapshot()
    }
    
    @IBAction func restoreSnapshotAction(_ sender: Any!) {
        
        guard mydocument.checkRVM(writable: false, for: "snapshots") else { return }

        do {
            try restoreLatestSnapshot()
        } catch {
            showAlert(.cantRestore, error: error)
        }
    }
    
    @IBAction func browseSnapshotsAction(_ sender: Any!) {
        
        guard mydocument.checkRVM(writable: false, for: "snapshots") else { return }

        if snapshotBrowser == nil {
            snapshotBrowser = SnapshotViewer(with: self, nibName: "SnapshotViewer")
        }
        snapshotBrowser?.showSheet()
    }
    
    @IBAction func takeScreenshotAction(_ sender: Any!) {

        guard mydocument.checkRVM(writable: true, for: "screenshots") else { return }

        // Take screenshot
        guard let screen = renderer.canvas.screenshot(source: pref.screenshotSource,
                                                      cutout: pref.screenshotCutout,
                                                      width: pref.screenshotWidth,
                                                      height: pref.screenshotHeight) else {

            warn("Failed to create screenshot")
            return
        }

        // Convert to Screenshot object
        let screenshot = Screenshot(screen: screen, format: pref.screenshotFormat)

        // Save into the RVM
        do {
            try mydocument.saveScreenshot(screenshot)
        } catch {
            showAlert(.cantSaveScreenshot, error: error)
            return
        }

        // Create a visual effect
        renderer.flash()
    }
    
    @IBAction func browseScreenshotsAction(_ sender: Any!) {

        guard mydocument.checkRVM(writable: false, for: "screenshots") else { return }

        if screenshotBrowser == nil {
            screenshotBrowser = ScreenshotViewer(with: self, nibName: "ScreenshotViewer")
        }
        screenshotBrowser?.showSheet()
    }

    //
    // Action methods (Edit menu)
    //

    @IBAction func pauseAction(_ sender: Any!) {
        
        if let emu = emu {
            if emu.running { emu.pauseAsync() }
        }
    }

    @IBAction func continueAction(_ sender: Any!) {
        
        if let emu = emu {
            if emu.paused { try? emu.runAsync() }
        }
    }

    @IBAction func grabMouseAction(_ sender: Any!) {

        metal.gotMouse ? metal.releaseMouse() : metal.retainMouse()
    }

    @IBAction func stopAndGoAction(_ sender: Any!) {
        
        if let emu = emu {
            if emu.running { emu.pauseAsync() } else { try? emu.runAsync() }
        }
    }
    
    @IBAction func stepIntoAction(_ sender: Any!) {

        if let emu = emu {
            emu.stepInto()
        }
    }
    
    @IBAction func stepOverAction(_ sender: Any!) {
        
        if let emu = emu {
            emu.stepOver()
        }
    }

    @IBAction func finishLineAction(_ sender: Any!) {

        if let emu = emu {
            emu.finishLine()
        }
    }

    @IBAction func finishFrameAction(_ sender: Any!) {

        if let emu = emu {
            emu.finishFrame()
        }
    }
    
    @IBAction func resetAction(_ sender: Any!) {

        if let emu = emu {

            emu.hardResetAsync()
            try? emu.runAsync()
        }
    }

    @IBAction func softResetAction(_ sender: Any!) {

        if let emu = emu {
            emu.softResetAsync()
        }
    }

    @IBAction func powerAction(_ sender: Any!) {

        if let emu = emu {

            if emu.poweredOn {

                emu.powerOffAsync()

            } else {

                do {
                    try emu.runAsync()
                } catch {
                    showAlert(.cantRun, error: error)
                }
            }
        }
    }
     
    @IBAction func brkAction(_ sender: Any!) {

        if let emu = emu {
            emu.putAsync(.CPU_BRK)
        }
    }

    //
    // Action methods (View menu)
    //

    @IBAction func toggleStatusBarAction(_ sender: Any!) {
        
        undoManager?.registerUndo(withTarget: self) { targetSelf in
            targetSelf.toggleStatusBarAction(sender)
        }
        
        showStatusBar(!statusBar)
    }

    //
    // Action methods (Keyboard menu)
    //

    @IBAction func sliderAction(_ sender: NSMenuItem!) {

        let s = PanelSwitch(rawValue: sender.tag)!

        switch s {
        case .RESET, .SELECT:
            pressButton(s)
        case .COLOR, .DIFF_A, .DIFF_B:
            flipSwitch(s, value: sender.state == .off)
        default:
            fatalError()
        }
    }

    // Flips a console switch. The core sends no message for this.
    func flipSwitch(_ s: PanelSwitch, value: Bool) {

        emu?.setSwitchAsync(s, value: value)
        mydocument.noteChange()
    }

    // Presses a console button and releases it after a short while
    func pressButton(_ s: PanelSwitch, duration: Double = 0.2) {

        emu?.setSwitchAsync(s, value: true)
        DispatchQueue.main.asyncAfter(deadline: .now() + duration) {
            self.emu?.setSwitchAsync(s, value: false)
        }
    }

    //
    // Action methods (Cartridge menu)
    //

    @IBAction func attachCartridgeAction(_ sender: Any!) {
        
        let openPanel = NSOpenPanel()
        openPanel.allowsMultipleSelection = false
        openPanel.canChooseDirectories = false
        openPanel.canCreateDirectories = false
        openPanel.canChooseFiles = true
        openPanel.prompt = "Attach"
        let types = URL.cartridgeSuffixes.compactMap { UTType(filenameExtension: $0) }
        openPanel.allowedContentTypes = types + [.zip, .gzip]
        openPanel.beginSheetModal(for: window!, completionHandler: { result in
            if result == .OK, let url = openPanel.url {

                DispatchQueue.main.async { self.mm.open(cartridge: url) }
            }
        })
    }
    
    @IBAction func attachRecentCartridgeAction(_ sender: NSMenuItem!) {
        
        let slot  = sender.tag
        
        if let url = MediaManager.getRecentlyAtachedCartridgeURL(slot) {

            mm.open(cartridge: url)
        }
    }

    @IBAction func clearRecentlyAttachedCartridgesAction(_ sender: Any!) {

        MediaManager.attachedCartridges = []
    }

    @IBAction func detachCartridgeAction(_ sender: Any!) {

        if let emu = emu {

            emu.cartPort.detachCartridge()
            emu.hardResetAsync()
        }
    }

    //
    // Action methods (Included media)
    //

    // The media folder of the virtual machine (nil if the machine has not been saved yet)
    var mediaFolder: MediaFolder? { mydocument.rvm.map { MediaFolder(url: $0.mediaUrl) } }

    /* Updates one of the submenus listing the media that are kept in the virtual
     * machine. Returns false if there is nothing to offer: The machine has not
     * been saved yet, or it is write-protected and contains no media.
     */
    func updateIncludedMedia(_ item: NSMenuItem, files: [URL], image: NSImage, insert: Selector, add: Selector) -> Bool {

        item.submenu?.fill(media: files, tag: item.tag, image: image, insert: insert, add: add,
                           browse: #selector(MyController.browseIncludedMediaAction(_:)))

        return mydocument.rvm.map { !$0.isReadOnly || !files.isEmpty } ?? false
    }

    @IBAction func browseIncludedMediaAction(_ sender: NSMenuItem!) {

        guard let folder = mediaFolder else { return }

        do {
            if !FileManager.default.fileExists(atPath: folder.url.path) {

                try folder.create()
                mydocument.refreshRVM()
            }
            NSWorkspace.shared.open(folder.url)

        } catch {
            showAlert(.cantOpen(url: folder.url), error: error, async: true)
        }
    }

    // Lets the user choose media to be kept in the virtual machine
    func chooseIncludedMedia(_ suffixes: [String], proceed: @escaping ([URL]) -> Void) {

        let openPanel = MyOpenPanel()
        openPanel.configure(prompt: "Add")
        openPanel.allowedExtensions = suffixes + ["zip"]
        openPanel.panel.allowsMultipleSelection = true
        openPanel.open(for: window, { result in

            // Referring to the object keeps it alive. The panel doesn't own its delegate.
            let urls = openPanel.panel.urls
            if result == .OK { DispatchQueue.main.async { proceed(urls) } }
        })
    }

    func addIncludedMedia(_ suffixes: [String]) {

        guard let folder = mediaFolder else { return }

        chooseIncludedMedia(suffixes) { urls in

            do {
                for url in urls { try folder.add(url, suffixes: suffixes) }
            } catch {
                self.showAlert(.cantAddMedia, error: error, async: true)
            }

            // The folder may have been created
            self.mydocument.refreshRVM()
        }
    }

    @IBAction func includedCartridgesDummyAction(_ sender: NSMenuItem!) {}
    @IBAction func insertIncludedCartridgeAction(_ sender: NSMenuItem!) {

        // The media of the virtual machine are not added to the recently used lists
        if let url = sender.representedObject as? URL { mm.open(cartridge: url, options: []) }
    }

    @IBAction func addIncludedCartridgesAction(_ sender: NSMenuItem!) { addIncludedMedia(URL.cartridgeSuffixes) }

    //
    // Action methods (Window menu)
    //

    // Resizes the window such that every texture line hits a display line
    @IBAction func autoResizeWindow(_ sender: NSMenuItem!) {

        let height = renderer.canvas.visible.height * 2

        loginfo(.metal, "Old metal view: \(metal.frame)")
        loginfo(.metal, "Visible texture lines: \(height)")

        adjustWindowSize(height: height)

        loginfo(.metal, "New metal view: \(metal.frame)")
    }
}

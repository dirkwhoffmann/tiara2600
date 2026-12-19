// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

extension NSToolbarItem.Identifier {

    static let inspectors = NSToolbarItem.Identifier("Inspectors")
    static let snapshots = NSToolbarItem.Identifier("Snapshots")
    static let screenshots = NSToolbarItem.Identifier("Screenshots")
    static let port1 = NSToolbarItem.Identifier("Port1")
    static let port2 = NSToolbarItem.Identifier("Port2")
    static let switches = NSToolbarItem.Identifier("Switches")
    static let settings = NSToolbarItem.Identifier("Settings")
    static let controls = NSToolbarItem.Identifier("Controls")
}

class MyToolbar: NSToolbar, NSToolbarDelegate {

    var controller: MyController!
    var emu: EmulatorProxy? { controller.emu }

    // Toolbar items (nil if not part of the toolbar)
    var inspectors: MyToolbarItemGroup?
    var snapshots: MyToolbarItemGroup?
    var screenshots: MyToolbarItemGroup?
    var port1: MyToolbarMenuItem?
    var port2: MyToolbarMenuItem?
    var switches: MyToolbarItem?
    var settings: MyToolbarItem?
    var controls: MyToolbarItemGroup?

    override init(identifier: NSToolbar.Identifier) {

        super.init(identifier: identifier)
        self.delegate = self
        self.allowsUserCustomization = true
        self.displayMode = .iconAndLabel
    }

    convenience init(controller: MyController) {

        self.init(identifier: "MyToolbar")
        self.controller = controller
    }

    func toolbarAllowedItemIdentifiers(_ toolbar: NSToolbar) -> [NSToolbarItem.Identifier] {

        return [ .settings,
                 .inspectors,
                 .snapshots,
                 .screenshots,
                 .port1,
                 .port2,
                 .switches,
                 .controls,
                 .space,
                 .flexibleSpace ]
    }

    func toolbarDefaultItemIdentifiers(_ toolbar: NSToolbar) -> [NSToolbarItem.Identifier] {

        return [ .settings,
                 .inspectors,
                 .flexibleSpace,
                 .snapshots,
                 .flexibleSpace,
                 .port1,
                 .port2,
                 .flexibleSpace,
                 .switches,
                 .flexibleSpace,
                 .controls ]
    }

    func toolbar(_ toolbar: NSToolbar,
                 itemForItemIdentifier itemIdentifier: NSToolbarItem.Identifier,
                 willBeInsertedIntoToolbar flag: Bool) -> NSToolbarItem? {

        // The tags are the slot numbers used by the game pad manager
        let portItems = [ (Symbol.devNone, "None", InputDevice.none),
                          (Symbol.devPaddle, "Mouse", InputDevice.mouse),
                          (Symbol.devKeyset1, "Keyset 1", InputDevice.keyset1),
                          (Symbol.devKeyset2, "Keyset 2", InputDevice.keyset2),
                          (Symbol.devGamepad1, "USB Joystick 1", InputDevice.joystick1),
                          (Symbol.devGamepad2, "USB Joystick 2", InputDevice.joystick2) ]

        switch itemIdentifier {

        case .inspectors:

            let item = MyToolbarItemGroup(identifier: .inspectors,
                                          images: [.magnifyingglass, .gauge, .console],
                                          actions: [#selector(inspectorAction),
                                                    #selector(dashboardAction),
                                                    #selector(consoleAction)],
                                          target: self,
                                          label: "Inspectors")
            item.setToolTip("Open an inspector", forSegment: 0)
            item.setToolTip("Open the dashboard", forSegment: 1)
            item.setToolTip("Open the debug console", forSegment: 2)
            inspectors = item
            return item

        case .snapshots:

            let item = MyToolbarItemGroup(identifier: .snapshots,
                                          images: [.arrowDown, .arrowUp, .arrowClock],
                                          actions: [#selector(takeSnapshotAction),
                                                    #selector(restoreSnapshotAction),
                                                    #selector(browseSnapshotsAction)],
                                          target: self,
                                          label: "Snapshots")
            item.setToolTip("Take a snapshot", forSegment: 0)
            item.setToolTip("Revert to the most recent snapshot", forSegment: 1)
            item.setToolTip("Open the snapshot browser", forSegment: 2)
            snapshots = item
            return item

        case .screenshots:

            let item = MyToolbarItemGroup(identifier: .screenshots,
                                          images: [.camera, .gallery],
                                          actions: [#selector(takeScreenshotAction),
                                                    #selector(browseScreenshotsAction)],
                                          target: self,
                                          label: "Screenshots")
            item.setToolTip("Take a screenshot", forSegment: 0)
            item.setToolTip("Open the screenshot browser", forSegment: 1)
            screenshots = item
            return item

        case .port1:

            let item = MyToolbarMenuItem(identifier: .port1,
                                         menuItems: portItems,
                                         image: .devNone,
                                         action: #selector(port1Action(_:)),
                                         target: self,
                                         label: "Port 1")
            item.button.toolTip = "Joystick port 1"
            port1 = item
            return item

        case .port2:

            let item = MyToolbarMenuItem(identifier: .port2,
                                         menuItems: portItems,
                                         image: .devNone,
                                         action: #selector(port2Action(_:)),
                                         target: self,
                                         label: "Port 2")
            item.button.toolTip = "Joystick port 2"
            port2 = item
            return item

        case .switches:

            let item = MyToolbarItem(identifier: .switches,
                                     image: .switches,
                                     action: #selector(switchesAction),
                                     target: self,
                                     label: "Switches")
            switches = item
            return item

        case .settings:

            let item = MyToolbarItem(identifier: .settings,
                                     image: .gear,
                                     action: #selector(settingsAction),
                                     target: self,
                                     label: "Settings")
            item.button.toolTip = "Open the settings window"
            settings = item
            return item

        case .controls:

            let item = MyToolbarItemGroup(identifier: .controls,
                                          images: [.pause, .reset, .power],
                                          actions: [#selector(runAction),
                                                    #selector(resetAction),
                                                    #selector(powerAction)],
                                          target: self,
                                          label: "Controls")
            item.setToolTip("Pause or run", forSegment: 0)
            item.setToolTip("Perform a hard reset", forSegment: 1)
            item.setToolTip("Power on or off", forSegment: 2)
            controls = item
            updateToolbar()
            return item

        default:
            return nil
        }
    }

    override func validateVisibleItems() {

        // AppKit calls this function, too, possibly before the window is set up
        guard let manager = controller?.gamePadManager, let config = controller.config else { return }

        // Update input devices
        for (item, device) in [(port1, config.gameDevice1),
                               (port2, config.gameDevice2)] {

            if let item = item {

                manager.refresh(menu: item.menu)
                item.selectItem(withTag: device)
            }
        }

        // Remove the text-only representations (shown in overflow menus)
        for item in items { item.menuFormRepresentation = nil }
    }

    func updateToolbar() {

        guard let emu = emu, let controls = controls else { return }

        if emu.poweredOn {

            controls.setEnabled(true, forSegment: 0) // Pause
            controls.setEnabled(true, forSegment: 1) // Reset
            controls.setToolTip("Power off", forSegment: 2) // Power

        } else {

            controls.setEnabled(false, forSegment: 0) // Pause
            controls.setEnabled(false, forSegment: 1) // Reset
            controls.setToolTip("Power on", forSegment: 2) // Power
        }

        if emu.running {

            controls.setToolTip("Pause", forSegment: 0)
            controls.setImage(Symbol.get(.pause), forSegment: 0)

        } else {

            controls.setToolTip("Run", forSegment: 0)
            controls.setImage(Symbol.get(.play), forSegment: 0)
        }
    }

    //
    // Action methods
    //

    // Menu of the inspector button (the tags are the panel numbers)
    private lazy var inspectorMenu: NSMenu = {

        let menu = NSMenu()
        let panels: [(Symbol, Inspector.Panel)] = [ (.chip, .cpu),
                                                    (.chip, .memory),
                                                    (.chip, .pia),
                                                    (.chip, .tia),
                                                    (.chip, .audio),
                                                    (.alarm, .events) ]
        for (image, panel) in panels {

            let item = menu.addItem(withTitle: panel.title,
                                    action: #selector(openInspectorAction(_:)), keyEquivalent: "")
            item.tag = panel.rawValue
            item.image = Symbol.get(image)
            item.target = self
        }
        menu.addItem(.separator())
        let item = menu.addItem(withTitle: "Logic Analyzer",
                                action: #selector(monitorAction), keyEquivalent: "")
        item.image = Symbol.get(.waveform)
        item.target = self
        let xray = menu.addItem(withTitle: Inspector.Panel.xray.title,
                                action: #selector(openInspectorAction(_:)), keyEquivalent: "")
        xray.tag = Inspector.Panel.xray.rawValue
        xray.image = Symbol.get(.xray)
        xray.target = self
        return menu
    }()

    @objc private func inspectorAction() {

        if let button = inspectors?.button(at: 0) {

            let point = NSPoint(x: 0, y: button.bounds.height)
            inspectorMenu.popUp(positioning: nil, at: point, in: button)
        }
    }

    @objc private func openInspectorAction(_ sender: NSMenuItem) {

        controller.openInspector(panel: Inspector.Panel(rawValue: sender.tag) ?? .cpu)
    }

    @objc private func monitorAction() {

        controller.monitorAction(self)
    }

    @objc private func dashboardAction() {

        controller.dashboardAction(self)
    }

    @objc private func consoleAction() {

        controller.consoleAction(self)
    }

    @objc private func takeSnapshotAction() {

        controller.takeSnapshotAction(self)
    }

    @objc private func restoreSnapshotAction() {

        controller.restoreSnapshotAction(self)
    }

    @objc private func browseSnapshotsAction() {

        controller.browseSnapshotsAction(self)
    }

    @objc private func takeScreenshotAction() {

        controller.takeScreenshotAction(self)
    }

    @objc private func browseScreenshotsAction() {

        controller.browseScreenshotsAction(self)
    }

    @objc private func port1Action(_ sender: NSMenuItem) {

        controller.config.gameDevice1 = sender.tag
    }

    @objc private func port2Action(_ sender: NSMenuItem) {

        controller.config.gameDevice2 = sender.tag
    }

    @objc private func switchesAction() {

        if controller.renderer.dropZone.isVisible {
            print("Closing drop zone...")
            controller.renderer.dropZone.close()
        } else {
            print("Opening drop zone...")
            controller.renderer.dropZone.open(type: .CART, delay: 0.25)
        }
    }

    @objc private func settingsAction() {

        controller.preferencesAction(self)
    }

    @objc private func runAction() {

        controller.stopAndGoAction(self)
    }

    @objc private func resetAction() {

        controller.resetAction(self)
    }

    @objc private func powerAction() {

        controller.powerAction(self)
    }
}

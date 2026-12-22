// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

extension NSToolbarItem.Identifier {

    static let dashboardPanel = NSToolbarItem.Identifier("Dashboard.Progress")
    static let newDashboard = NSToolbarItem.Identifier("Dashboard.New")
}

@MainActor
class DashboardToolbar: NSToolbar, NSToolbarDelegate {

    var dashboard: DashboardViewController!
    var panel: MyToolbarMenuItem!
    var newDashboard: MyToolbarItem!

    // Set to true to gray out all toolbar items
    var globalDisable = false

    init() {

        super.init(identifier: "DashboardToolbar")
        self.delegate = self
        self.allowsUserCustomization = false
        self.displayMode = .iconOnly
    }

    override init(identifier: NSToolbar.Identifier) {

        super.init(identifier: identifier)
        self.delegate = self
        self.allowsUserCustomization = false
        self.displayMode = .iconOnly
    }

    convenience init(dashboard: DashboardViewController) {

        self.init(identifier: "DashboardToolbar")
        self.dashboard = dashboard
    }

    func toolbarAllowedItemIdentifiers(_ toolbar: NSToolbar) -> [NSToolbarItem.Identifier] {

        return [ .dashboardPanel,
                 .newDashboard,
                 .flexibleSpace ]
    }

    func toolbarDefaultItemIdentifiers(_ toolbar: NSToolbar) -> [NSToolbarItem.Identifier] {

        return [ .dashboardPanel,
                 .newDashboard,
                 .flexibleSpace ]
    }

    func toolbar(_ toolbar: NSToolbar,
                 itemForItemIdentifier itemIdentifier: NSToolbarItem.Identifier,
                 willBeInsertedIntoToolbar flag: Bool) -> NSToolbarItem? {

        switch itemIdentifier {

        case .dashboardPanel:

            let menuItems = [ (Symbol.magnifyingglass3, "Overview", PanelType.Combined.rawValue),
                              (Symbol.magnifyingglass3, "Atari Clock Frequency", PanelType.AtariMhz.rawValue),
                              (Symbol.magnifyingglass3, "Atari Refresh Rate", PanelType.AtariFps.rawValue),
                              (Symbol.magnifyingglass3, "WSYNC CPU Halts", PanelType.Wsync.rawValue),
                              (Symbol.magnifyingglass3, "Host CPU Load", PanelType.HostLoad.rawValue),
                              (Symbol.magnifyingglass3, "Host Refresh Rate", PanelType.HostFps.rawValue),
                              (Symbol.magnifyingglass3, "Audio Buffer Fill Level", PanelType.AudioFillLevel.rawValue),
                              (Symbol.magnifyingglass3, "Waveform", PanelType.Waveform.rawValue) ]

            panel = MyToolbarMenuItem(identifier: .dashboardPanel,
                                      menuItems: menuItems,
                                      image: .magnifyingglass2,
                                      action: #selector(panelAction(_:)),
                                      target: self,
                                      label: "Panel")
            return panel

        case .newDashboard:

            newDashboard = MyToolbarItem(identifier: .newDashboard,
                                         image: .plus,
                                         action: #selector(plusAction),
                                         target: self,
                                         label: "New")
            return newDashboard

        default:
            return nil
        }
    }

    override func validateVisibleItems() {

    }

    func updateToolbar(full: Bool) {

        if full {

            // Take care of the global disable flag
            for item in items { item.isEnabled = !globalDisable }
        }
    }

    //
    // Action methods
    //

    @objc private func panelAction(_ sender: NSMenuItem) {

        dashboard.type = PanelType(rawValue: sender.tag)
    }

    @objc private func plusAction(_ sender: NSButton) {

        var next = PanelType.Combined
        if let type = dashboard.type?.rawValue {
            next = PanelType(rawValue: type + 1) ?? PanelType.Combined
        }

        dashboard.myController?.addDashboard(type: next)
    }
}

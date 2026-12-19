// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

@MainActor
class Dashboard: DialogController {

    var toolbar: DashboardToolbar? { return window?.toolbar as? DashboardToolbar }
    var viewController: DashboardViewController? { return contentViewController as? DashboardViewController }

    override func windowDidLoad() {

        super.windowDidLoad()

        // Register as delegate
        window?.delegate = self

        if let viewController = contentViewController as? DashboardViewController {

            // Create toolbar
            window!.toolbar = DashboardToolbar(dashboard: viewController)

            // Switch to the default panel
            viewController.type = .Combined
        }
    }

    override func windowWillClose(_ notification: Notification) {

        super.windowWillClose(notification)

        // Unregister the dashboard
        if let index = parent.dashboards.firstIndex(where: { $0 === self }) {
            parent.dashboards.remove(at: index)
        }
    }

    func setController(_ controller: MyController) {

        parent = controller

        // The lock is released when the window closes (see DialogController)
        lock.lock()

        if let viewController = contentViewController as? DashboardViewController {
            viewController.myController = controller
            viewController.emu = emu
            viewController.emuFpsPanel.model.range = 0...Double(2 * emu!.tia.traits.fps)
            viewController.waveformLPanel.audioPort = emu?.audioPort
        }
    }

    func windowDidResize(_ notification: Notification) {

        if let window = notification.object as? NSWindow {
            window.titleVisibility = window.frame.size.width < 300 ? .hidden : .visible
        }
    }

    func continuousRefresh() {

        viewController?.continuousRefresh()
    }
}

// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

import Cocoa

class SettingsSplitViewController: NSSplitViewController {

    private var sidebarVC: SidebarViewController? {
        splitViewItems.first?.viewController as? SidebarViewController
    }

    // Panes that have been created so far
    private var panes: [String: SettingsViewController] = [:]

    var current: SettingsViewController?

    override func viewDidLoad() {

        super.viewDidLoad()
        sidebarVC?.selectionHandler = { [weak self] item in
            self?.showContent(title: item.title)
        }
        splitView.delegate = self
    }

    override func splitView(_ splitView: NSSplitView,
                            canCollapseSubview subview: NSView) -> Bool {
        return false
    }

    override func splitView(_ splitView: NSSplitView,
                            constrainSplitPosition proposedPosition: CGFloat,
                            ofSubviewAt dividerIndex: Int) -> CGFloat {

        return splitView.subviews[dividerIndex].frame.size.width
    }

    func select(pane: String) {

        sidebarVC?.select(title: pane)
    }

    func showContent(title: String) {

        if panes[title] == nil {

            let storyboard = NSStoryboard(name: "Settings", bundle: nil)
            panes[title] = storyboard.instantiateController(withIdentifier: title) as? SettingsViewController
        }
        guard let pane = panes[title] else { return }
        current = pane

        // Replace the old content pane
        removeSplitViewItem(splitViewItems[1])
        addSplitViewItem(NSSplitViewItem(viewController: pane))
        pane.activate()
    }
}

// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

extension NSToolbarItem.Identifier {

    static let progress = NSToolbarItem.Identifier("Inspector.Progress")
    static let execution = NSToolbarItem.Identifier("Inspector.Execution")
    static let format = NSToolbarItem.Identifier("Inspector.Format")
}

/* Toolbar of an inspector window. In contrast to VirtualC64, there is no item
 * for selecting the displayed panel. The panel is chosen when the inspector is
 * opened (see MyController.openInspector).
 */
@MainActor
class InspectorToolbar: NSToolbar, NSToolbarDelegate {

    var inspector: Inspector!
    var emu: EmulatorProxy? { inspector.emu }

    var progress: MyToolbarItem!
    var execution: MyToolbarItemGroup!
    var format: MyToolbarMenuItem!

    override init(identifier: NSToolbar.Identifier) {

        super.init(identifier: identifier)
        self.delegate = self
        self.allowsUserCustomization = true
        self.displayMode = .iconOnly
    }

    convenience init(inspector: Inspector) {

        self.init(identifier: "InspectorToolbar")
        self.inspector = inspector
    }

    func toolbarAllowedItemIdentifiers(_ toolbar: NSToolbar) -> [NSToolbarItem.Identifier] {

        return [ .progress,
                 .execution,
                 .format,
                 .flexibleSpace ]
    }

    func toolbarDefaultItemIdentifiers(_ toolbar: NSToolbar) -> [NSToolbarItem.Identifier] {

        return [ .progress,
                 .flexibleSpace,
                 .execution,
                 .flexibleSpace,
                 .format ]
    }

    func toolbar(_ toolbar: NSToolbar,
                 itemForItemIdentifier itemIdentifier: NSToolbarItem.Identifier,
                 willBeInsertedIntoToolbar flag: Bool) -> NSToolbarItem? {

        switch itemIdentifier {

        case .progress:

            progress = MyToolbarItem(identifier: .progress,
                                     image: nil,
                                     action: nil,
                                     target: self,
                                     size: CGSize(width: 128, height: 24),
                                     label: "Progress")
            progress.button.toolTip = "Frame : Line : Cycle"
            return progress

        case .execution:

            let images: [Symbol] = [

                .pause,
                .stepInto,
                .stepOver,
                .stepCycle,
                .stepLine,
                .stepFrame
            ]

            let actions: [Selector] = [

                #selector(pauseAction),
                #selector(stepIntoAction),
                #selector(stepOverAction),
                #selector(stepCycleAction),
                #selector(finishLineAction),
                #selector(finishFrameAction)
            ]

            execution = MyToolbarItemGroup(identifier: .execution,
                                           images: images,
                                           actions: actions,
                                           target: self,
                                           label: "Execution")
            execution.setToolTip("Step into", forSegment: 1)
            execution.setToolTip("Step over", forSegment: 2)
            execution.setToolTip("Step one cycle", forSegment: 3)
            execution.setToolTip("Finish line", forSegment: 4)
            execution.setToolTip("Finish frame", forSegment: 5)
            return execution

        case .format:

            let menuItems = [ (Symbol.bulletlist, "Hexadecimal", 0),
                              (Symbol.bulletlist, "Decimal", 1) ]

            format = MyToolbarMenuItem(identifier: .format,
                                       menuItems: menuItems,
                                       image: .bulletlist,
                                       action: #selector(formatAction(_:)),
                                       target: self,
                                       label: "Format")
            format.button.toolTip = "Number format"
            return format

        default:
            return nil
        }
    }

    override func validateVisibleItems() {

        // Remove the text-only representations (shown in overflow menus)
        for item in items { item.menuFormRepresentation = nil }
    }

    func updateToolbar(full: Bool) {

        guard let emu = emu else { return }

        if full {

            progress.button.font = NSFont.monospacedSystemFont(ofSize: 14, weight: .regular)
            format.selectItem(withTag: inspector.hex ? 0 : 1)
            format.button.image = Symbol.get(.bulletlist)

            let running = emu.running

            execution.setToolTip(running ? "Pause" : "Run", forSegment: 0)
            execution.setImage(Symbol.get(running ? .pause : .play), forSegment: 0)
            for segment in 1...5 { execution.setEnabled(!running, forSegment: segment) }
        }

        let frame = emu.atari.info.frame
        let tiaInfo = emu.tia.info
        let fmt = inspector.hex ? "%X:%03X:%03X" : "%d:%03d:%03d"
        progress.button.title = String(format: fmt, frame, tiaInfo.posy, tiaInfo.posx)
    }

    //
    // Action methods
    //

    @objc private func pauseAction() {

        guard let emu = emu else { return }
        if emu.running { emu.pauseAsync() } else { try? emu.runAsync() }
    }

    @objc private func stepIntoAction() {

        emu?.stepInto()
    }

    @objc private func stepOverAction() {

        emu?.stepOver()
    }

    @objc private func stepCycleAction() {

        emu?.stepCycle()
    }

    @objc private func finishLineAction() {

        emu?.finishLine()
    }

    @objc private func finishFrameAction() {

        emu?.finishFrame()
    }

    @objc private func formatAction(_ sender: NSMenuItem) {

        inspector.hex = sender.tag == 0
        inspector.fullRefresh()
    }
}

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
 *
 * The layout follows Si2600: the execution controls on the left, the beam
 * position and the number format on the right. The window title is hidden,
 * because a compact toolbar places all items right of a visible title.
 */
/* A window that shows an inspector toolbar (an inspector or the logic analyzer)
 */
@MainActor
protocol InspectorToolbarHost: AnyObject {

    var emu: EmulatorProxy? { get }

    // Indicates if numbers are shown in hexadecimal format
    var hex: Bool { get set }

    func fullRefresh()
}

@MainActor
class InspectorToolbar: NSToolbar, NSToolbarDelegate {

    weak var host: InspectorToolbarHost?
    var emu: EmulatorProxy? { host?.emu }

    // Color of the beam position (nil = default color)
    var progressColor: NSColor? { didSet { updateToolbar(full: false) } }

    var progress: MyToolbarItem!
    var execution: MyToolbarItemGroup!
    var format: MyToolbarMenuItem!

    override init(identifier: NSToolbar.Identifier) {

        super.init(identifier: identifier)
        self.delegate = self
        self.allowsUserCustomization = false
        self.displayMode = .iconOnly
    }

    convenience init(host: InspectorToolbarHost) {

        self.init(identifier: "InspectorToolbar")
        self.host = host
    }

    func toolbarAllowedItemIdentifiers(_ toolbar: NSToolbar) -> [NSToolbarItem.Identifier] {

        return toolbarDefaultItemIdentifiers(toolbar)
    }

    func toolbarDefaultItemIdentifiers(_ toolbar: NSToolbar) -> [NSToolbarItem.Identifier] {

        // The space keeps macOS from merging the counter and the format button
        return [ .execution,
                 .flexibleSpace,
                 .progress,
                 .space,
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
                                     size: CGSize(width: 128, height: 26),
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

        guard let emu = emu, let host = host, progress != nil else { return }

        if full {

            progress.button.font = NSFont.monospacedSystemFont(ofSize: 14, weight: .regular)
            format.selectItem(withTag: host.hex ? 0 : 1)
            format.button.image = Symbol.get(.bulletlist)

            let running = emu.running

            execution.setToolTip(running ? "Pause" : "Run", forSegment: 0)
            execution.setImage(Symbol.get(running ? .pause : .play), forSegment: 0)
            for segment in 1...5 { execution.setEnabled(!running, forSegment: segment) }
        }

        let frame = emu.atari.info.frame
        let tiaInfo = emu.tia.info
        let fmt = host.hex ? "%X:%03X:%03X" : "%d:%03d:%03d"
        let title = String(format: fmt, frame, tiaInfo.posy, tiaInfo.posx)

        if let color = progressColor {

            let style = NSMutableParagraphStyle()
            style.alignment = .center
            progress.button.attributedTitle = NSAttributedString(string: title, attributes: [
                .font: progress.button.font ?? NSFont.monospacedSystemFont(ofSize: 14, weight: .regular),
                .foregroundColor: color,
                .paragraphStyle: style
            ])

        } else {

            progress.button.title = title
        }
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

        host?.hex = sender.tag == 0
        host?.fullRefresh()
    }
}

extension NSWindow {

    // Adds the toolbar without changing the size of the content view
    func addInspectorToolbar(_ toolbar: NSToolbar) {

        guard let size = contentView?.frame.size else { return }
        let top = frame.maxY

        // Choose the style first, or the window grows for a tall toolbar
        titleVisibility = .hidden
        toolbarStyle = .unifiedCompact
        self.toolbar = toolbar

        // Restore the content size and keep the title bar in place
        setContentSize(size)
        setFrameTopLeftPoint(NSPoint(x: frame.minX, y: top))
    }
}

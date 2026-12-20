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
    static let info = NSToolbarItem.Identifier("Inspector.Info")
}

/* Toolbar of an inspector window. In contrast to VirtualC64, there is no item
 * for selecting the displayed panel. The panel is chosen when the inspector is
 * opened (see MyController.openInspector).
 *
 * The layout follows Si2600: the execution controls on the left, a line of
 * panel-specific information in the middle (see 'info'), and the beam
 * position and the number format on the right.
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
    var infoItem: NSToolbarItem!

    // A line of text shown right of the execution controls (empty if unused)
    let infoField: NSTextField = {

        let field = NSTextField(labelWithString: "")
        field.font = NSFont.monospacedSystemFont(ofSize: 12, weight: .regular)
        field.textColor = .secondaryLabelColor
        field.lineBreakMode = .byTruncatingTail
        field.translatesAutoresizingMaskIntoConstraints = false
        field.setContentCompressionResistancePriority(.defaultLow, for: .horizontal)
        return field
    }()

    var info: String {
        get { infoField.stringValue }
        set { if infoField.stringValue != newValue { infoField.stringValue = newValue } }
    }

    override init(identifier: NSToolbar.Identifier) {

        super.init(identifier: identifier)
        self.delegate = self
        self.allowsUserCustomization = true
        self.displayMode = .iconOnly
    }

    convenience init(host: InspectorToolbarHost) {

        self.init(identifier: "InspectorToolbar")
        self.host = host
    }

    func toolbarAllowedItemIdentifiers(_ toolbar: NSToolbar) -> [NSToolbarItem.Identifier] {

        return [ .execution,
                 .info,
                 .progress,
                 .format,
                 .space,
                 .flexibleSpace ]
    }

    func toolbarDefaultItemIdentifiers(_ toolbar: NSToolbar) -> [NSToolbarItem.Identifier] {

        // The spaces keep macOS from merging the items into a single group
        return [ .execution,
                 .space,
                 .info,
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

        case .info:

            // The field has a fixed preferred width and shrinks in narrow windows
            let container = NSView()
            container.translatesAutoresizingMaskIntoConstraints = false
            container.addSubview(infoField)

            let preferred = container.widthAnchor.constraint(equalToConstant: 320)
            preferred.priority = .defaultHigh

            NSLayoutConstraint.activate([

                infoField.leadingAnchor.constraint(equalTo: container.leadingAnchor, constant: 8),
                infoField.trailingAnchor.constraint(equalTo: container.trailingAnchor, constant: -8),
                infoField.centerYAnchor.constraint(equalTo: container.centerYAnchor),
                container.heightAnchor.constraint(equalToConstant: 24),
                container.widthAnchor.constraint(greaterThanOrEqualToConstant: 80),
                preferred
            ])

            infoItem = NSToolbarItem(itemIdentifier: .info)
            infoItem.view = container
            infoItem.label = "Info"
            infoItem.paletteLabel = "Info"
            infoItem.visibilityPriority = .low
            return infoItem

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

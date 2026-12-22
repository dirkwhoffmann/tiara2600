// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

class LogicAnalyzer: DialogController, InspectorToolbarHost {
    
    var config: Configuration { return parent.config }

    // Logic Analyzer
    @IBOutlet weak var laProbe0: NSPopUpButton!
    @IBOutlet weak var laProbe1: NSPopUpButton!
    @IBOutlet weak var laProbe2: NSPopUpButton!
    @IBOutlet weak var laProbe3: NSPopUpButton!

    @IBOutlet weak var laAddr0: NSTextField!
    @IBOutlet weak var laAddr1: NSTextField!
    @IBOutlet weak var laAddr2: NSTextField!
    @IBOutlet weak var laAddr3: NSTextField!

    @IBOutlet weak var laScrollView: NSScrollView!
    @IBOutlet weak var laLogicView: LogicView!
    @IBOutlet weak var laZoomSlider: NSSlider!

    @IBOutlet weak var laEnable: NSButton!
    @IBOutlet weak var laSymButtom: NSButton!

    @IBOutlet weak var laBeamTrap: NSButton!
    @IBOutlet weak var laInfo: NSTextField!
    @IBOutlet weak var laX: NSTextField!
    @IBOutlet weak var laY: NSTextField!

    // The toolbar with the execution controls and the beam position
    var toolbar: InspectorToolbar? { return window?.toolbar as? InspectorToolbar }

    // Indicates if numbers are shown in hexadecimal format
    var hex: Bool {
        get { laLogicView.formatter.hex }
        set { laLogicView.formatter.hex = newValue }
    }

    // Indicates if the panel needs to be updated
    var isDirty = false

    // The trace always ends at the same beam position while the machine runs.
    // Moving the diagram by up to three samples shows that it is alive.
    private let jitter: CGFloat = 3

    // The signals that can be selected in a probe channel (nil = separator)
    private static let presets: [(name: String, probe: Probe, addr: Int)?] = [

        ("None", .NONE, -1),
        ("Memory", .MEMORY, -1),
        nil,
        ("PHI1", .PHI1, -1),
        ("PHI2", .PHI2, -1),
        ("RDY", .RDY, -1),
        ("SEC", .SEC, -1),
        ("SEC latch", .SECL, -1),
        ("HMC", .HMC, -1),
        ("HBLANK", .HBLANK, -1),
        ("VBLANK", .VBLANK, -1),
        ("VSYNC", .VSYNC, -1),
        nil,
        ("Playfield", .PF, -1),
        ("Ball", .BL, -1),
        ("Missile 0", .M0, -1),
        ("Missile 1", .M1, -1),
        ("Player 0", .P0, -1),
        ("Player 1", .P1, -1),
        nil,
        ("CXM0P", .MEMORY, 0x00),
        ("CXM1P", .MEMORY, 0x01),
        ("CXP0FB", .MEMORY, 0x02),
        ("CXP1FB", .MEMORY, 0x03),
        ("CXM0FB", .MEMORY, 0x04),
        ("CXM1FB", .MEMORY, 0x05),
        ("CXBLPF", .MEMORY, 0x06),
        ("CXPPMM", .MEMORY, 0x07),
        ("INPT0", .MEMORY, 0x08),
        ("INPT1", .MEMORY, 0x09),
        ("INPT2", .MEMORY, 0x0A),
        ("INPT3", .MEMORY, 0x0B),
        ("INPT4", .MEMORY, 0x0C),
        ("INPT5", .MEMORY, 0x0D),
        nil,
        ("SWCHA", .MEMORY, 0x280),
        ("SWCHB", .MEMORY, 0x282),
        ("INTIM", .MEMORY, 0x284),
        ("INSTAT", .MEMORY, 0x285)
    ]

    private var popups: [NSPopUpButton] { return [ laProbe0, laProbe1, laProbe2, laProbe3 ] }
    private var addressFields: [NSTextField] { return [ laAddr0, laAddr1, laAddr2, laAddr3 ] }

    // Zoom level
    var zoom = 1.0 {
        didSet {
            zoom = min(max(zoom, laZoomSlider.minValue), laZoomSlider.maxValue)
            laZoomSlider.doubleValue = zoom

            // Keep the center of the visible section in place
            let visible = laScrollView.contentSize
            let origin = laScrollView.contentView.bounds.origin
            let center = (origin.x + visible.width / 2) / max(laLogicView.frame.width, 1)

            laLogicView.setFrameSize(NSSize(width: visible.width * CGFloat(zoom), height: visible.height))
            scroll(to: center * laLogicView.frame.width - visible.width / 2)
        }
    }

    override func awakeFromNib() {

        super.awakeFromNib()

        // The scroller is always visible and does not cover the diagram
        laScrollView.scrollerStyle = .legacy
        laScrollView.autohidesScrollers = false

        zoom = 15

        // Initialize the probe selectors
        for popup in popups {

            popup.removeAllItems()
            for (nr, preset) in LogicAnalyzer.presets.enumerated() {

                if let preset = preset {
                    popup.menu?.addItem(withTitle: preset.name, action: nil, keyEquivalent: "")
                    popup.lastItem!.tag = nr
                } else {
                    popup.menu?.addItem(.separator())
                }
            }
        }

        // Assign styles
        laInfo.font = NSFont.monospacedSystemFont(ofSize: 12, weight: .regular)
        laInfo.stringValue = ""
    }

    override func showWindow(_ sender: Any?) {

        super.showWindow(self)

        if window?.toolbar == nil {

            window?.toolbar = InspectorToolbar(host: self)
            window?.toolbarStyle = .unifiedCompact
            window?.titleVisibility = .hidden
        }

        // Record samples while the panel is open
        emu?.setAsync(.LA_CONNECT, enable: true)

        fullRefresh()
        scrollToLatest()
    }

    override func unregister() {

        super.unregister()
        emu?.setAsync(.LA_CONNECT, enable: false)
    }

    //
    // Probes
    //

    // Returns the signal recorded in a channel
    func probe(_ c: Int) -> Probe {

        return Probe(rawValue: emu?.get(Opt(rawValue: Opt.LA_PROBE0.rawValue + c)!) ?? 0) ?? .NONE
    }

    // Returns the probed memory address of a channel
    private func address(_ c: Int) -> Int {

        return emu?.get(Opt(rawValue: Opt.LA_ADDR0.rawValue + c)!) ?? 0
    }

    // Tells the core which signal to record in a channel
    private func connect(channel c: Int, probe: Probe, addr: Int = -1) {

        if addr >= 0 { emu?.setAsync(Opt(rawValue: Opt.LA_ADDR0.rawValue + c)!, value: addr) }
        emu?.setAsync(Opt(rawValue: Opt.LA_PROBE0.rawValue + c)!, value: probe.rawValue)
    }

    // Updates the selectors of all probe channels
    private func refreshProbes() {

        let presets = LogicAnalyzer.presets

        for c in 0...3 {

            let probe = probe(c)
            var index = presets.firstIndex { $0?.probe == probe && $0?.addr == address(c) }

            // Fall back to the entry for arbitrary addresses
            if probe != .MEMORY || index == nil {
                index = presets.firstIndex { $0?.probe == probe && $0?.addr == -1 }
            }
            popups[c].selectItem(withTag: index ?? 0)

            let field = addressFields[c]
            field.isHidden = probe != .NONE && probe != .MEMORY
            if field.currentEditor() == nil {
                field.stringValue = probe == .MEMORY ? String(format: "%04X", address(c)) : ""
            }
        }
    }

    //
    // Refreshing
    //

    func fullRefresh() {

        refresh(full: true)
    }

    func continuousRefresh() {

        if isDirty { refresh() }
        if emu?.running == true { isDirty = true }
    }

    func refresh(full: Bool = false) {

        if window?.isVisible == false { return }
        guard let emu = emu else { return }

        refreshProbes()

        // Bottom bar
        laEnable.state = emu.get(.LA_CONNECT) != 0 ? .on : .off
        laX.isEnabled = laBeamTrap.state == .on
        laY.isEnabled = laBeamTrap.state == .on
        laSymButtom.state = laLogicView.symbolic ? .on : .off

        // Show the latest samples. A paused machine can be browsed, so the
        // diagram only moves if something has been added
        if laLogicView.update() {

            let column = laLogicView.bounds.width / CGFloat(LogicView.columns)
            let distance = emu.running ? CGFloat.random(in: 0...jitter) * column : 0
            scroll(to: laLogicView.bounds.width - laScrollView.contentSize.width - distance)
        }

        toolbar?.updateToolbar(full: full)
        updateInfo()

        isDirty = false
    }

    // Scrolls to a horizontal position
    private func scroll(to x: CGFloat) {

        let limit = max(laLogicView.frame.width - laScrollView.contentSize.width, 0)

        laScrollView.contentView.setBoundsOrigin(NSPoint(x: min(max(x, 0), limit), y: 0))
        laScrollView.reflectScrolledClipView(laScrollView.contentView)
    }

    // Scrolls to the newest sample
    func scrollToLatest() {

        scroll(to: laLogicView.frame.width)
    }

    // Shows the sample below the mouse pointer in the bottom row
    func updateInfo() {

        guard let hovered = laLogicView.hoveredSample,
              let sample = laLogicView.sample(hovered.column) else { laInfo.stringValue = ""; return }

        let fmt = hex ? "%X:%03X:%03X" : "%d:%03d:%03d"
        var result = String(format: fmt, sample.frame, sample.vpos, sample.hpos)

        let row = hovered.row
        if row > 0, laLogicView.bits[row] > 0, laLogicView.value(row: row, column: hovered.column) >= 0 {
            result += "   Value: " + laLogicView.string(row: row, column: hovered.column)
        }
        if laInfo.stringValue != result { laInfo.stringValue = result }
    }

    //
    // Delegation calls
    //

    func powerOn() {

        fullRefresh()
    }

    func powerOff() {

        fullRefresh()
    }

    func run() {

        toolbar?.progressColor = nil
        fullRefresh()
    }

    func pause() {

        fullRefresh()
        scrollToLatest()
    }

    func step() {

        toolbar?.progressColor = nil
        fullRefresh()
        scrollToLatest()
    }

    func reset() {

        fullRefresh()
    }

    func signalBeamtrap() {

        toolbar?.progressColor = .warning
    }

    //
    // Action methods
    //

    @IBAction func probeAction(_ sender: NSPopUpButton!) {

        let c = sender.tag
        guard (0...3).contains(c), let preset = LogicAnalyzer.presets[sender.selectedTag()] else { return }

        connect(channel: c, probe: preset.probe, addr: preset.addr)
    }

    @IBAction func addressAction(_ sender: NSTextField!) {

        let c = sender.tag
        guard (0...3).contains(c) else { return }

        // Leaving the field without a change must not connect a probe
        let current = probe(c) == .MEMORY ? String(format: "%04X", address(c)) : ""
        if sender.stringValue.uppercased() != current,
           let addr = UInt16(sender.stringValue, radix: 16) {

            connect(channel: c, probe: .MEMORY, addr: Int(addr))
        }
        refresh()
    }

    @IBAction func laEnableAction(_ sender: NSButton!) {

        emu?.setAsync(.LA_CONNECT, enable: sender.state == .on)
    }

    @IBAction func zoomInAction(_ sender: NSButton!) {

        zoom *= 1.5
    }

    @IBAction func zoomOutAction(_ sender: NSButton!) {

        zoom /= 1.5
    }

    @IBAction func zoomSliderAction(_ sender: NSSlider!) {

        zoom = sender.doubleValue
    }

    @IBAction func scrollLeftAction(_ sender: NSButton!) {

        scroll(to: 0)
    }

    @IBAction func scrollRightAction(_ sender: NSButton!) {

        scrollToLatest()
    }

    @IBAction func beamtrapAction(_ sender: NSButton!) {

        if sender.state == .on {

            if emu?.beamtraps.count == 0 {

                let pos = laY.integerValue << 16 | laX.integerValue
                try? emu?.beamtraps.set(at: pos)
            }
            try? emu?.beamtraps.enable(nr: 0)

        } else {

            try? emu?.beamtraps.disable(nr: 0)
        }
    }

    @IBAction func beamtrapYAction(_ sender: NSTextField!) {

        let pos = emu?.beamtraps.addr(0) ?? 0
        let x = pos & 0xFFFF
        let y = sender.integerValue

        try? emu?.beamtraps.replace(nr: 0, addr: y << 16 | x)
    }

    @IBAction func beamtrapXAction(_ sender: NSTextField!) {

        let pos = emu?.beamtraps.addr(0) ?? 0
        let x = sender.integerValue
        let y = (pos >> 16) & 0xFFFF

        try? emu?.beamtraps.replace(nr: 0, addr: y << 16 | x)
    }

    @IBAction func symAction(_ sender: NSButton!) {

        laLogicView.symbolic = sender.state == .on
        fullRefresh()
    }
}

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
    @IBOutlet weak var laLineField: NSTextField!
    @IBOutlet weak var laLinkButton: NSButton!
    @IBOutlet weak var laLineStepper: NSStepper!

    @IBOutlet weak var laProbe0: NSPopUpButton!
    @IBOutlet weak var laProbe1: NSPopUpButton!
    @IBOutlet weak var laProbe2: NSPopUpButton!
    @IBOutlet weak var laProbe3: NSPopUpButton!

    @IBOutlet weak var laColor0: NSColorWell!
    @IBOutlet weak var laColor1: NSColorWell!
    @IBOutlet weak var laColor2: NSColorWell!
    @IBOutlet weak var laColor3: NSColorWell!

    @IBOutlet weak var laScrollView: NSScrollView!
    @IBOutlet weak var laLogicView: LogicView!
    @IBOutlet weak var laRecordBox: NSBox!
    @IBOutlet weak var laSpinIcon: NSProgressIndicator!

    @IBOutlet weak var laSymButtom: NSButton!
    @IBOutlet weak var laHexButtom: NSButton!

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

    // The displayed scanline
    var line = 0 {
        didSet {
            laLineField.integerValue = line
            laLineStepper.integerValue = line
        }
    }

    // Indicates if the emulator is currently running or paused
    var running = 0

    // Indicates if the displayed scanline is always the current line
    var linked: Bool { return laLinkButton.state == .on }

    // Zoom level
    var zoom = 1.0 {
        didSet {
            let w = laScrollView.frame.size.width * CGFloat(zoom)
            let h = laScrollView.frame.size.height
            laLogicView.setFrameSize(NSSize(width: w, height: h))
        }
    }

    override func awakeFromNib() {

        func initPopup(button: NSPopUpButton) {

            func add(_ title: String, _ probe: LogicProbe) {

                button.addItem(withTitle: title)
                button.lastItem!.tag = probe.tag
            }

            button.removeAllItems()
            add("None", .core(.NONE))
            add("Address Bus", .addrBus)
            add("Data Bus", .dataBus)
            add("PHI1", .core(.PHI1))
            add("PHI2", .core(.PHI2))
            add("RDY", .core(.RDY))
            add("SEC", .core(.SEC))
            add("SECL", .core(.SECL))
            add("HMC", .core(.HMC))
            add("VSYNC", .core(.VSYNC))
            add("VBLANK", .core(.VBLANK))
            add("HBLANK", .core(.HBLANK))
            add("INTIM", .intim)
            add("PF", .core(.PF))
            add("BL", .core(.BL))
            add("M0", .core(.M0))
            add("M1", .core(.M1))
            add("P0", .core(.P0))
            add("P1", .core(.P1))
        }

        super.awakeFromNib()

        zoom = 15

        // Initialize colors
        let palette: [NSColor] = [

            NSColor.blue,
            NSColor.red,
            NSColor.green,
            NSColor.yellow
        ]
        laColor0.color = palette[0]; laLogicView.signalColor[0] = palette[0]
        laColor1.color = palette[1]; laLogicView.signalColor[1] = palette[1]
        laColor2.color = palette[2]; laLogicView.signalColor[2] = palette[2]
        laColor3.color = palette[3]; laLogicView.signalColor[3] = palette[3]

        // Initialize PopUpButtons
        initPopup(button: laProbe0)
        initPopup(button: laProbe1)
        initPopup(button: laProbe2)
        initPopup(button: laProbe3)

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
        for c in 0...3 { setCoreProbe(channel: c) }

        fullRefresh()
    }

    override func unregister() {

        super.unregister()
        emu?.setAsync(.LA_CONNECT, enable: false)
    }

    // Tells the core which signal to record in a channel
    func setCoreProbe(channel c: Int) {

        let probe = laLogicView.probe[c].coreProbe.rawValue

        switch c {
        case 0:  emu?.setAsync(.LA_PROBE0, value: probe)
        case 1:  emu?.setAsync(.LA_PROBE1, value: probe)
        case 2:  emu?.setAsync(.LA_PROBE2, value: probe)
        case 3:  emu?.setAsync(.LA_PROBE3, value: probe)
        default: break
        }
    }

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

        let info = emu.tia.info
        if emu.running { running += 1 } else { running = 0 }

        // Probes
        if linked { line = info.posy }
        laLineField.integerValue = line
        laLineField.isEnabled = !linked
        laLineStepper.isEnabled = !linked

        laProbe0.selectItem(withTag: laLogicView.probe[0].tag)
        laProbe1.selectItem(withTag: laLogicView.probe[1].tag)
        laProbe2.selectItem(withTag: laLogicView.probe[2].tag)
        laProbe3.selectItem(withTag: laLogicView.probe[3].tag)

        // Bottom bar
        laX.isEnabled = laBeamTrap.state == .on
        laY.isEnabled = laBeamTrap.state == .on
        laSymButtom.state = laLogicView.formatter.symbolic ? .on : .off
        laHexButtom.state = laLogicView.formatter.hex ? .on : .off

        // Trace view
        if running > 1 {

            laLogicView.visible = false
            laRecordBox.isHidden = false
            laSpinIcon.startAnimation(self)
        }

        if running == 0 {

            laLogicView.visible = true
            laRecordBox.isHidden = true
            laSpinIcon.stopAnimation(self)
        }

        if linked && running == 0 {

            let pos = (laLogicView.bounds.width / CGFloat(228)) * CGFloat(info.posx + 1)
            let newx = pos - (laScrollView.bounds.width / 2)
            NSAnimationContext.runAnimationGroup({ context in
                context.duration = 0.5
                laScrollView.contentView.animator().setBoundsOrigin(NSPoint(x: newx, y: 0))
            }, completionHandler: nil)
        }

        laLogicView.update()
        toolbar?.updateToolbar(full: full)
        updateInfo()

        isDirty = false
    }

    // Shows the sample below the mouse pointer in the bottom row
    func updateInfo() {

        guard let emu = emu, laLogicView.visible,
              let sample = laLogicView.hoveredSample else { laInfo.stringValue = ""; return }

        let frame = laLogicView.traceFrame ?? Int(emu.atari.info.frame)
        let fmt = hex ? "%X:%03X:%03X" : "%d:%03d:%03d"
        var result = String(format: fmt, frame, line, sample.hpos)

        if let channel = sample.channel, laLogicView.probe[channel] != .core(.NONE),
           let value = laLogicView.getData(x: sample.hpos, channel: channel) {

            let text = laLogicView.formatter.string(from: value, bitWidth: laLogicView.bitWidth[channel])
            result += "   Value: " + text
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
    }

    func step() {

        toolbar?.progressColor = nil
        fullRefresh()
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

    @IBAction func lineAction(_ sender: NSTextField!) {

        line = sender.integerValue
        refresh()
    }

    @IBAction func lineStepperAction(_ sender: NSStepper!) {

        line = sender.integerValue
        refresh()
    }

    @IBAction func autoLineAction(_ sender: NSButton!) {

        line = Int(emu?.tia.info.posy ?? 0)
        refresh()
    }

    @IBAction func probeAction(_ sender: NSPopUpButton!) {

        let channel = sender.tag
        guard (0...3).contains(channel) else { return }

        laLogicView.probe[channel] = LogicProbe(tag: sender.selectedTag())
        setCoreProbe(channel: channel)
        refresh()
    }

    @IBAction func colorAction(_ sender: NSColorWell!) {

        laLogicView.signalColor[sender.tag] = sender.color
    }

    @IBAction func zoomInAction(_ sender: NSButton!) {

        if zoom < 21 { zoom += 1 }
    }

    @IBAction func zoomOutAction(_ sender: NSButton!) {

        if zoom > 1 { zoom -= 1 }
    }

    @IBAction func zoomSliderAction(_ sender: NSSlider!) {

        zoom = sender.doubleValue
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

        laLogicView.formatter.symbolic = sender.state == .on
        fullRefresh()
    }

    @IBAction func hexAction(_ sender: NSButton!) {

        laLogicView.formatter.hex = sender.state == .on
        fullRefresh()
    }
}

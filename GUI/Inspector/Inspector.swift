// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

// Number formatters
let fmt8b  = MyFormatter(radix: 2, min: 0, max: 0xFF)

let fmt3d  = MyFormatter(radix: 10, min: 0, max: 0x7)
let fmt4d  = MyFormatter(radix: 10, min: 0, max: 0xF)
let fmt6d  = MyFormatter(radix: 10, min: 0, max: 0x3F)
let fmt8d  = MyFormatter(radix: 10, min: 0, max: 0xFF)
let fmt9d  = MyFormatter(radix: 10, min: 0, max: 0x1FF)
let fmt10d = MyFormatter(radix: 10, min: 0, max: 0x3FF)
let fmt12d = MyFormatter(radix: 10, min: 0, max: 0xFFF)
let fmt16d = MyFormatter(radix: 10, min: 0, max: 0xFFFF)

let fmt3x  = MyFormatter(radix: 16, min: 0, max: 0x7)
let fmt4x  = MyFormatter(radix: 16, min: 0, max: 0xF)
let fmt6x  = MyFormatter(radix: 16, min: 0, max: 0x3F)
let fmt8x  = MyFormatter(radix: 16, min: 0, max: 0xFF)
let fmt9x  = MyFormatter(radix: 16, min: 0, max: 0x1FF)
let fmt10x = MyFormatter(radix: 16, min: 0, max: 0x3FF)
let fmt12x = MyFormatter(radix: 16, min: 0, max: 0xFFF)
let fmt16x = MyFormatter(radix: 16, min: 0, max: 0xFFFF)

// Base class of all inspector windows. Each panel is implemented by a subclass
// that is backed by its own XIB file.
class Inspector: DialogController, InspectorToolbarHost {
    
    // The available inspector panels
    enum Panel: Int, CaseIterable {

        // The raw values are the tags of the menu items
        case cpu, memory, tia, pia, audio, events, xray

        var title: String {
            switch self {
            case .cpu:      return "CPU"
            case .memory:   return "Memory"
            case .tia:      return "TIA"
            case .pia:      return "PIA"
            case .audio:    return "Audio"
            case .events:   return "Events"
            case .xray:     return "XRay"
            }
        }

        // Creates an inspector window showing this panel
        @MainActor func makeInspector(with controller: MyController) -> Inspector? {

            switch self {
            case .cpu:      return CPUInspector(with: controller, nibName: "CPUInspector")
            case .memory:   return MemoryInspector(with: controller, nibName: "MemoryInspector")
            case .tia:      return TIAInspector(with: controller, nibName: "TIAInspector")
            case .pia:      return PIAInspector(with: controller, nibName: "PIAInspector")
            case .audio:    return AudioInspector(with: controller, nibName: "AudioInspector")
            case .events:   return EventInspector(with: controller, nibName: "EventInspector")
            case .xray:     return XRayInspector(with: controller, nibName: "XRayInspector")
            }
        }
    }

    // The panel shown in this window (overridden by each subclass)
    var displayedPanel: Panel { fatalError("Subclass must override displayedPanel") }

    var toolbar: InspectorToolbar? { return window?.toolbar as? InspectorToolbar }

    var isRunning = true

    // Cached TIA state (used by the TIA and the audio panel)
    var tiaInfo: tiara.TIAInfo!
    
    // Number format selection (hexadecimal or decimal)
    var hex = true
    var fmt3: MyFormatter { return hex ? fmt3x : fmt3d }
    var fmt4: MyFormatter { return hex ? fmt4x : fmt4d }
    var fmt6: MyFormatter { return hex ? fmt6x : fmt6d }
    var fmt8: MyFormatter { return hex ? fmt8x : fmt8d }
    var fmt9: MyFormatter { return hex ? fmt9x : fmt9d }
    var fmt10: MyFormatter { return hex ? fmt10x : fmt10d }
    var fmt12: MyFormatter { return hex ? fmt12x : fmt12d }
    var fmt16: MyFormatter { return hex ? fmt16x : fmt16d }

    // Refresh counter
    var refreshCnt = 0
        
    override func sheetWillShow() {

        super.sheetWillShow()

        // Enter debug mode (stays on until the last inspector is closed)
        emu?.trackOnAsync()
        emu?.setAsync(.MEM_HEATMAP, enable: true)
        atari?.autoInspectionMask = Int.max
    }

    override func sheetDidShow() {

        super.sheetDidShow()

        if window?.toolbar == nil {

            window?.toolbar = InspectorToolbar(host: self)
            window?.toolbarStyle = .unifiedCompact
            window?.titleVisibility = .hidden
        }
        window?.title = displayedPanel.title
        fullRefresh()
    }
        
    func fullRefresh() {
        
        refresh(full: true)
    }
    
    func continuousRefresh() {
        
        if isRunning { refresh(count: refreshCnt) }
        isRunning = emu?.running ?? false
        refreshCnt += 1
    }
    
    func refresh(count: Int = 0, full: Bool = false) {
        
        if window?.isVisible == false { return }

        refreshPanel(count: count, full: full)
        toolbar?.updateToolbar(full: full)
    }

    // Refreshes the panel contents (overridden by each subclass)
    func refreshPanel(count: Int, full: Bool) { }

    func cacheTIA() {

        if let emu = emu {

            tiaInfo = emu.paused ? emu.tia.info : emu.tia.cachedInfo
        }
    }
    
    //
    // Emulator events (subclasses override the ones they react to)
    //

    func powerOn() {

        fullRefresh()
    }

    func powerOff() {

        fullRefresh()
    }

    func run() {

        fullRefresh()
    }
    
    func pause() {
        
        fullRefresh()
    }

    func step() {

        fullRefresh()
    }
    
    func reset() {
        
        fullRefresh()
    }

    func signalBreakPoint(pc: Int) { }

    func signalWatchPoint(pc: Int) { }

    func signalGoto(pc: Int) {

        if isRunning { return }
        fullRefresh()
    }

    @IBAction func refreshAction(_ sender: NSButton!) {

        refresh()
    }
}

extension Inspector {
    
    override func windowWillClose(_ notification: Notification) {
                
        super.windowWillClose(notification)

        // Unregister the inspector
        parent.inspectors.removeAll { $0 === self }

        // Leave debug mode if no more inspectors are open
        if parent.inspectors.isEmpty, let emu = emu {

            emu.trackOffAsync()
            emu.setAsync(.MEM_HEATMAP, enable: false)
            emu.atari.autoInspectionMask = 0
        }
    }
}

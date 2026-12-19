// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

class CPUInspector: Inspector {

    // Outlets
    @IBOutlet weak var cpuInstrView: InstrTableView!
    @IBOutlet weak var cpuTraceView: TraceTableView!
    @IBOutlet weak var cpuBreakView: BreakTableView!
    @IBOutlet weak var cpuWatchView: WatchTableView!
    @IBOutlet weak var cpuPc: NSTextField!
    @IBOutlet weak var cpuPcWarning: NSTextField!
    @IBOutlet weak var cpuSp: NSTextField!
    @IBOutlet weak var cpuA: NSTextField!
    @IBOutlet weak var cpuX: NSTextField!
    @IBOutlet weak var cpuY: NSTextField!
    @IBOutlet weak var cpuN: NSButton!
    @IBOutlet weak var cpuZ: NSButton!
    @IBOutlet weak var cpuC: NSButton!
    @IBOutlet weak var cpuI: NSButton!
    @IBOutlet weak var cpuB: NSButton!
    @IBOutlet weak var cpuD: NSButton!
    @IBOutlet weak var cpuV: NSButton!
    @IBOutlet weak var cpuPortReg: NSTextField!
    @IBOutlet weak var cpuPortDir: NSTextField!
    @IBOutlet weak var cpuRdy: NSButton!
    @IBOutlet weak var cpuJam: NSButton!

    // Cached state
    var cpuInfo: tiara.CPUInfo!

    override var displayedPanel: Panel { return .cpu }

    override func refreshPanel(count: Int, full: Bool) {

        refreshCPU(count: count, full: full)
    }

    override func run() {

        cpuInstrView.alertAddr = nil
        super.run()
    }

    override func step() {

        cpuInstrView.alertAddr = nil
        super.step()
        scrollToPC()
    }

    override func reset() {

        cpuInstrView.alertAddr = nil
        super.reset()
    }

    override func signalBreakPoint(pc: Int) {

        cpuInstrView.alertAddr = nil
        scrollToPC(pc: pc)
    }

    override func signalWatchPoint(pc: Int) {

        cpuInstrView.alertAddr = pc
        scrollToPC(pc: pc)
    }

    override func signalGoto(pc: Int) {

        if isRunning { return }
        super.signalGoto(pc: pc)
        scrollToPC()
    }

    func scrollToPC() {

        if cpuInfo != nil {
            scrollToPC(pc: Int(cpuInfo.pc0))
        }
    }

    func scrollToPC(pc: Int) {

        cpuInstrView.jumpTo(addr: pc)
    }
    
    private func cacheCPU() {

        if let emu = emu {

            cpuInfo = emu.paused ? emu.cpu.info : emu.cpu.cachedInfo
        }
    }

    func refreshCPU(count: Int = 0, full: Bool = false) {
        
        if let emu = emu {

            cacheCPU()

            if full {

                if hex { emu.cpu.setHex() } else { emu.cpu.setDec() }
                cpuPc.assignFormatter(fmt16)
                cpuSp.assignFormatter(fmt8)
                cpuA.assignFormatter(fmt8)
                cpuX.assignFormatter(fmt8)
                cpuY.assignFormatter(fmt8)
                cpuPortReg.assignFormatter(fmt8)
                cpuPortDir.assignFormatter(fmt8)
            }

            cpuPcWarning.isHidden = cpuInfo.next == 0 || emu.running
            cpuPc.integerValue = Int(cpuInfo.pc)
            cpuSp.integerValue = Int(cpuInfo.sp)
            cpuA.integerValue = Int(cpuInfo.a)
            cpuX.integerValue = Int(cpuInfo.x)
            cpuY.integerValue = Int(cpuInfo.y)

            cpuN.state = (cpuInfo.sr & 0x80) != 0 ? .on : .off
            cpuV.state = (cpuInfo.sr & 0x40) != 0 ? .on : .off
            cpuB.state = (cpuInfo.sr & 0x10) != 0 ? .on : .off
            cpuD.state = (cpuInfo.sr & 0x08) != 0 ? .on : .off
            cpuI.state = (cpuInfo.sr & 0x04) != 0 ? .on : .off
            cpuZ.state = (cpuInfo.sr & 0x02) != 0 ? .on : .off
            cpuC.state = (cpuInfo.sr & 0x01) != 0 ? .on : .off

            cpuRdy.state = cpuInfo.rdy ? .on : .off
            cpuJam.state = cpuInfo.jam ? .on : .off

            cpuPortReg.integerValue = Int(cpuInfo.processorPort)
            cpuPortDir.integerValue = Int(cpuInfo.processorPortDir)

            cpuInstrView.refresh(count: count, full: full, addr: Int(cpuInfo.pc0))
            cpuTraceView.refresh(count: count, full: full)
            cpuBreakView.refresh(count: count, full: full)
            cpuWatchView.refresh(count: count, full: full)
        }
    }
    
    @IBAction func cpuClearTraceBufferAction(_ sender: NSButton!) {

        emu?.cpu.clearLog()
        refreshCPU(full: true)
    }
    
    @IBAction func cpuGotoAction(_ sender: NSSearchField!) {

        if sender.stringValue == "" {
            cpuInstrView.jumpTo(addr: Int(cpuInfo.pc0))
        } else if let addr = Int(sender.stringValue, radix: 16) {
            cpuInstrView.jumpTo(addr: addr)
        } else {
            sender.stringValue = ""
        }
    }
}

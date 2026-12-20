// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

class AudioInspector: Inspector {

    // Outlets
    @IBOutlet weak var aud0AUDV: NSTextField!
    @IBOutlet weak var aud0AUDF: NSTextField!
    @IBOutlet weak var aud0AUDC: NSTextField!
    @IBOutlet weak var aud0Poly40: NSTextField!
    @IBOutlet weak var aud0Poly41: NSTextField!
    @IBOutlet weak var aud0Poly42: NSTextField!
    @IBOutlet weak var aud0Poly43: NSTextField!
    @IBOutlet weak var aud0Poly50: NSTextField!
    @IBOutlet weak var aud0Poly51: NSTextField!
    @IBOutlet weak var aud0Poly52: NSTextField!
    @IBOutlet weak var aud0Poly53: NSTextField!
    @IBOutlet weak var aud0Poly54: NSTextField!

    @IBOutlet weak var aud1AUDV: NSTextField!
    @IBOutlet weak var aud1AUDF: NSTextField!
    @IBOutlet weak var aud1AUDC: NSTextField!
    @IBOutlet weak var aud1Poly40: NSTextField!
    @IBOutlet weak var aud1Poly41: NSTextField!
    @IBOutlet weak var aud1Poly42: NSTextField!
    @IBOutlet weak var aud1Poly43: NSTextField!
    @IBOutlet weak var aud1Poly50: NSTextField!
    @IBOutlet weak var aud1Poly51: NSTextField!
    @IBOutlet weak var aud1Poly52: NSTextField!
    @IBOutlet weak var aud1Poly53: NSTextField!
    @IBOutlet weak var aud1Poly54: NSTextField!

    @IBOutlet weak var aud0WaveformView: WaveformView!
    @IBOutlet weak var aud1WaveformView: WaveformView!

    @IBOutlet weak var sidWaveformSource: NSPopUpButton!
    @IBOutlet weak var sidAudioBufferLevel: NSLevelIndicator!
    @IBOutlet weak var sidAudioBufferLevelText: NSTextField!
    @IBOutlet weak var sidBufferUnderflows: NSTextField!
    @IBOutlet weak var sidBufferOverflows: NSTextField!

    override var displayedPanel: Panel { return .audio }

    override func refreshPanel(count: Int, full: Bool) {

        refreshSID(count: count, full: full)
    }

    func refreshSID(count: Int = 0, full: Bool = false) {

        if let emu = emu {

            cacheTIA()

            var info = tiaInfo!
            let regs = withUnsafeBytes(of: &info.regs) { Array($0) }
            let poly4 = [Int(info.poly4.0), Int(info.poly4.1)]
            let poly5 = [Int(info.poly5.0), Int(info.poly5.1)]

            func audc(_ ch: Int) -> Int { return Int(regs[0x15 + ch] & 0x0F) }
            func audf(_ ch: Int) -> Int { return Int(regs[0x17 + ch] & 0x1F) }
            func audv(_ ch: Int) -> Int { return Int(regs[0x19 + ch] & 0x0F) }
            func bit(_ value: Int, _ nr: Int) -> Int { return (value & (1 << nr)) != 0 ? 1 : 0 }

            // Audio unit 0
            aud0AUDV.integerValue = audv(0)
            aud0AUDF.integerValue = audf(0)
            aud0AUDC.integerValue = audc(0)
            aud0Poly40.integerValue = bit(poly4[0], 0)
            aud0Poly41.integerValue = bit(poly4[0], 1)
            aud0Poly42.integerValue = bit(poly4[0], 2)
            aud0Poly43.integerValue = bit(poly4[0], 3)
            aud0Poly50.integerValue = bit(poly5[0], 0)
            aud0Poly51.integerValue = bit(poly5[0], 1)
            aud0Poly52.integerValue = bit(poly5[0], 2)
            aud0Poly53.integerValue = bit(poly5[0], 3)
            aud0Poly54.integerValue = bit(poly5[0], 4)

            // Audio unit 1
            aud1AUDV.integerValue = audv(1)
            aud1AUDF.integerValue = audf(1)
            aud1AUDC.integerValue = audc(1)
            aud1Poly40.integerValue = bit(poly4[1], 0)
            aud1Poly41.integerValue = bit(poly4[1], 1)
            aud1Poly42.integerValue = bit(poly4[1], 2)
            aud1Poly43.integerValue = bit(poly4[1], 3)
            aud1Poly50.integerValue = bit(poly5[1], 0)
            aud1Poly51.integerValue = bit(poly5[1], 1)
            aud1Poly52.integerValue = bit(poly5[1], 2)
            aud1Poly53.integerValue = bit(poly5[1], 3)
            aud1Poly54.integerValue = bit(poly5[1], 4)

            // Waveforms
            aud0WaveformView.update()
            aud1WaveformView.update()

            // Audio buffer
            let stats = emu.audioPort.stats
            let fillLevel = Int32(stats.fillLevel * 100)
            sidAudioBufferLevel.intValue = fillLevel
            sidAudioBufferLevelText.stringValue = "\(fillLevel) %"
            sidBufferUnderflows.intValue = Int32(stats.bufferUnderflows)
            sidBufferOverflows.intValue = Int32(stats.bufferOverflows)

        }
    }

    /*
    func refresh(waveform: UInt8, waveformPopup popup: NSPopUpButton) {

        popup.item(at: 0)?.state = (waveform == 0) ? .on : .off
        popup.item(at: 1)?.state = (waveform & 0x10 != 0) ? .on : .off
        popup.item(at: 2)?.state = (waveform & 0x20 != 0) ? .on : .off
        popup.item(at: 3)?.state = (waveform & 0x40 != 0) ? .on : .off
        popup.item(at: 4)?.state = (waveform & 0x80 != 0) ? .on : .off
    }

    @IBAction func selectSIDAction(_ sender: Any!) {

        fullRefresh()
    }
    */
}

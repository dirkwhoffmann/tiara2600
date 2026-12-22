// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

/* The timing diagram of the logic analyzer. It shows the most recent samples of
 * the trace, one per column, with the newest one at the right end. A sample
 * belongs to a color clock cycle. Three of them make up a CPU cycle.
 *
 * The rows show the color clock (with the action of the CPU), the address bus,
 * the data bus, and four probes that can be selected by the user.
 */
class LogicView: NSView {

    // A recorded color clock cycle
    struct Sample {

        let frame: Int
        let vpos: Int
        let hpos: Int
        let cycle: Int
        let read: Bool
        let rdy: Bool
        let reg: Int            // Written TIA register (-1 = none)
        let channel: Int        // X-Ray channel of that write (-1 = none)
        let values: [Int]       // Address bus, data bus, and the probes (-1 = none)
    }

    // Reference to the logic analyzer this view is embedded in
    @IBOutlet weak var analyzer: LogicAnalyzer!

    // Reference to the emulator
    var emu: EmulatorProxy? { return analyzer.emu }

    // Number of columns (a bit more than a line)
    static let columns = 256

    // Number of rows: the header, address bus, data bus, and the probes
    static let rows = 7

    // The samples to show. If there are too few of them, the first columns
    // stay empty.
    var samples: [Sample] = []

    // Number of bits in each row (0 = nothing to show, the header is unused)
    var bits = [Int](repeating: 0, count: LogicView.rows)

    // Colors of the register writes
    var xrayColors: [NSColor] = []

    // Display options
    let formatter = LogicViewFormatter()
    var symbolic = false

    // Background colors of the probe rows
    let signalColor = [ NSColor.blue, NSColor.red, NSColor.green, NSColor.yellow ]

    let font = NSFont.monospacedSystemFont(ofSize: 10, weight: .regular)
    let headerFont = NSFont.systemFont(ofSize: 12)

    // The sample below the mouse pointer (nil if the pointer is outside)
    var hoveredSample: (column: Int, row: Int)?
    private var trackingArea: NSTrackingArea?

    private var columnWidth: CGFloat { return bounds.width / CGFloat(LogicView.columns) }
    private var rowHeight: CGFloat { return bounds.height / CGFloat(LogicView.rows) }

    override var isFlipped: Bool { return true }

    //
    // Tracking the mouse
    //

    override func updateTrackingAreas() {

        super.updateTrackingAreas()

        if let area = trackingArea { removeTrackingArea(area) }
        trackingArea = NSTrackingArea(rect: .zero,
                                      options: [.mouseMoved, .mouseEnteredAndExited,
                                                .activeAlways, .inVisibleRect],
                                      owner: self, userInfo: nil)
        addTrackingArea(trackingArea!)
    }

    override func mouseMoved(with event: NSEvent) {

        let point = convert(event.locationInWindow, from: nil)

        if bounds.contains(point) {
            hoveredSample = (min(Int(point.x / columnWidth), LogicView.columns - 1),
                             min(Int(point.y / rowHeight), LogicView.rows - 1))
        } else {
            hoveredSample = nil
        }
        analyzer.updateInfo()
    }

    override func mouseExited(with event: NSEvent) {

        hoveredSample = nil
        analyzer.updateInfo()
    }

    //
    // Managing the data source
    //

    // Reads the trace. Returns true if there are new samples
    @discardableResult
    func update() -> Bool {

        guard let emu = emu, let la = emu.logicAnalyzer else { return false }
        let latest = samples.last?.cycle ?? -1

        // Fetch the recorded samples (one per color clock, oldest first)
        let count = la.fetchTrace()

        samples = (max(0, count - LogicView.columns)..<count).map { nr -> Sample in

            var values = [ la.addrBus(nr), la.dataBus(nr) ]
            for c in 0..<4 { values.append(la.value(nr, channel: c)) }

            return Sample(frame: la.frame(nr),
                   vpos: la.vpos(nr),
                   hpos: la.hpos(nr),
                   cycle: la.cycle(nr),
                   read: la.read(nr),
                   rdy: la.rdy(nr),
                   reg: la.reg(nr),
                   channel: la.xrayChannel(nr),
                   values: values)
        }

        // The CPU has 13 address lines
        bits[1] = 13
        bits[2] = 8
        for c in 0..<4 {
            switch analyzer.probe(c) {
            case .NONE: bits[3 + c] = 0
            case .MEMORY: bits[3 + c] = 8
            case .HMC: bits[3 + c] = 4
            default: bits[3 + c] = 1
            }
        }

        xrayColors = (0..<9).map { nr in

            // The core provides ABGR
            let abgr = emu.get(Opt(rawValue: Opt.XRAY_COLOR0.rawValue + nr)!)
            return NSColor(red: CGFloat(abgr & 0xFF) / 255,
                           green: CGFloat((abgr >> 8) & 0xFF) / 255,
                           blue: CGFloat((abgr >> 16) & 0xFF) / 255,
                           alpha: 1.0)
        }

        needsDisplay = true
        return !samples.isEmpty && samples.last!.cycle != latest
    }

    // Returns the sample of a column (nil if there is none)
    func sample(_ column: Int) -> Sample? {

        let index = column - (LogicView.columns - samples.count)
        return index >= 0 && index < samples.count ? samples[index] : nil
    }

    // Returns the value of a row in a certain column (-1 if there is none)
    func value(row: Int, column: Int) -> Int {

        return sample(column)?.values[row - 1] ?? -1
    }

    // Returns the formatted value of a row in a certain column
    func string(row: Int, column: Int) -> String {

        let value = value(row: row, column: column)

        if row == 1, symbolic, let s = sample(column), let la = emu?.logicAnalyzer {
            return la.symbolize(value, read: s.read)
        }
        return formatter.string(from: value, bitWidth: bits[row])
    }

    // Checks if two columns belong to the same CPU cycle
    private func sameCycle(_ column1: Int, _ column2: Int) -> Bool {

        guard let s1 = sample(column1), let s2 = sample(column2) else { return false }
        return s1.cycle == s2.cycle
    }

    // Checks if the CPU waited in the cycle that starts in a certain column
    private func isWaiting(_ column: Int) -> Bool {

        /* The CPU runs first in a cycle, so it is the previous sample that tells
         * what it has seen on the RDY line. A register write is always carried
         * out, because the 6507 only stops in read cycles.
         */
        let previous = column > 0 && sample(column - 1) != nil ? column - 1 : column
        guard let s = sample(previous) else { return false }
        return !s.rdy && sample(column)?.reg == -1
    }

    // Returns the first column behind a range of columns that form a unit
    private func end(of column: Int, while belongs: (Int) -> Bool) -> Int {

        var result = column + 1
        while result < LogicView.columns && belongs(result) { result += 1 }
        return result
    }

    //
    // Drawing
    //

    override func draw(_ dirtyRect: NSRect) {

        NSColor.textBackgroundColor.setFill()
        dirtyRect.fill()

        let dx = columnWidth
        if dx <= 0 { return }

        // Determine the columns to draw
        var first = max(0, min(Int(dirtyRect.minX / dx), LogicView.columns - 1))
        let last = max(0, min(Int(dirtyRect.maxX / dx), LogicView.columns - 1))

        // Don't start inside a CPU cycle
        while first > 0 && sameCycle(first - 1, first) { first -= 1 }

        drawBackground(dirtyRect)
        drawGrid(first, last)
        drawHeader(first, last)

        for row in 1..<LogicView.rows {

            if bits[row] == 1 { drawSignal(row, first, last) }
            if bits[row] > 1 { drawBus(row, first, last) }
        }
    }

    private func drawBackground(_ rect: NSRect) {

        for c in 0..<4 where bits[3 + c] > 0 {

            signalColor[c].withAlphaComponent(0.15).setFill()
            NSRect(x: rect.minX, y: CGFloat(3 + c) * rowHeight,
                   width: rect.width, height: rowHeight).fill(using: .sourceOver)
        }
    }

    private func drawGrid(_ first: Int, _ last: Int) {

        let dx = columnWidth
        let path = NSBezierPath()

        for i in max(first, 1)...max(last, 1) {

            // Only separate the CPU cycles if there is little space
            if dx < 8 && sameCycle(i - 1, i) { continue }
            path.move(to: NSPoint(x: CGFloat(i) * dx, y: 0))
            path.line(to: NSPoint(x: CGFloat(i) * dx, y: bounds.height))
        }
        NSColor.tertiaryLabelColor.setStroke()
        path.lineWidth = 0.5
        path.stroke()
    }

    // Draws the header in the style of the DMA cycle row of vAmiga: the position
    // on top, a colored bar in the middle, and the CPU activity below
    private func drawHeader(_ first: Int, _ last: Int) {

        let dx = columnWidth
        let dy = rowHeight

        // Only number the CPU cycles if there is no space for three digits
        let narrow = dx < ("000" as NSString).size(withAttributes: [.font: headerFont]).width

        var i = first
        while i <= last {

            let next = end(of: i) { narrow && sameCycle(i, $0) }

            if let s = sample(i) {
                drawText(formatter.string(from: s.hpos, bitWidth: 8),
                         in: NSRect(x: CGFloat(i) * dx, y: 0, width: CGFloat(next - i) * dx, height: dy / 2 - 2),
                         font: headerFont)
            }
            i = next
        }

        i = first
        while i <= last {

            let next = end(of: i) { sameCycle(i, $0) }

            if let s = sample(i) {

                // Show what the CPU does. Register writes appear in the X-Ray colors
                var text = s.read ? "READ" : "WRITE"
                var color = NSColor.systemGray

                if s.reg >= 0 {

                    text = EnumNames.tiaRegister(TIARegister(rawValue: s.reg))
                    if s.channel >= 0 && s.channel < xrayColors.count { color = xrayColors[s.channel] }

                } else if isWaiting(i) {

                    let wait = Int(tiara.XRayChannel.WAIT.rawValue)
                    text = "WAIT"
                    if wait < xrayColors.count { color = xrayColors[wait] }
                }

                let x = CGFloat(i) * dx
                let width = CGFloat(next - i) * dx

                color.setFill()
                NSRect(x: x, y: dy / 2 - 2, width: width, height: 4).fill()
                drawText(text, in: NSRect(x: x, y: dy / 2 + 2, width: width, height: dy / 2 - 2),
                         font: headerFont)
            }
            i = next
        }
    }

    private func drawBus(_ row: Int, _ first: Int, _ last: Int) {

        let dx = columnWidth
        let dy = rowHeight
        let margin = max(0, (dy - 24) / 2)

        var i = first
        while i <= last {

            let curr = value(row: row, column: i)

            // Draw equal values once per CPU cycle
            let next = end(of: i) { sameCycle(i, $0) && value(row: row, column: $0) == curr }

            let r = NSRect(x: CGFloat(i) * dx, y: CGFloat(row) * dy + margin,
                           width: CGFloat(next - i) * dx, height: dy - 2 * margin)
            let path = NSBezierPath()
            path.lineWidth = 1.5

            if curr < 0 {

                path.move(to: NSPoint(x: r.minX, y: r.midY))
                path.line(to: NSPoint(x: r.maxX, y: r.midY))

            } else {

                // Draw an open hexagon. Cells with the same value are joined
                let joinL = i > 0 && value(row: row, column: i - 1) == curr
                let joinR = next < LogicView.columns && value(row: row, column: next) == curr
                let notch = min(4, 0.2 * r.width)

                for edge in [r.minY, r.maxY] {

                    path.move(to: NSPoint(x: r.minX, y: joinL ? edge : r.midY))
                    path.line(to: NSPoint(x: r.minX + notch, y: edge))
                    path.line(to: NSPoint(x: r.maxX - notch, y: edge))
                    path.line(to: NSPoint(x: r.maxX, y: joinR ? edge : r.midY))
                }
            }

            NSColor.labelColor.setStroke()
            path.stroke()

            if curr >= 0 { drawText(string(row: row, column: i), in: r) }
            i = next
        }
    }

    private func drawSignal(_ row: Int, _ first: Int, _ last: Int) {

        let dx = columnWidth
        let dy = rowHeight
        let margin = max(2, (dy - 16) / 2)
        let top = CGFloat(row) * dy + margin
        let bottom = CGFloat(row + 1) * dy - margin

        func level(_ v: Int) -> CGFloat { return v < 0 ? (top + bottom) / 2 : v > 0 ? top : bottom }

        let path = NSBezierPath()
        path.lineWidth = 1.5

        var i = first
        while i <= last {

            let curr = value(row: row, column: i)
            let next = end(of: i) { value(row: row, column: $0) == curr }
            let y = level(curr)

            path.move(to: NSPoint(x: CGFloat(i) * dx, y: y))
            path.line(to: NSPoint(x: CGFloat(next) * dx, y: y))
            if next < LogicView.columns {
                path.line(to: NSPoint(x: CGFloat(next) * dx, y: level(value(row: row, column: next))))
            }
            i = next
        }

        NSColor.labelColor.setStroke()
        path.stroke()
    }

    // Draws a centered string. Text that does not fit is cut off
    private func drawText(_ text: String, in rect: NSRect, font: NSFont? = nil) {

        if rect.width < 16 { return }

        let style = NSMutableParagraphStyle()
        style.alignment = .center
        style.lineBreakMode = .byTruncatingTail

        let attributes: [NSAttributedString.Key: Any] = [
            .font: font ?? self.font, .foregroundColor: NSColor.labelColor, .paragraphStyle: style
        ]
        let height = (text as NSString).size(withAttributes: attributes).height

        (text as NSString).draw(in: NSRect(x: rect.minX + 2, y: rect.midY - height / 2,
                                           width: rect.width - 4, height: height),
                                withAttributes: attributes)
    }
}

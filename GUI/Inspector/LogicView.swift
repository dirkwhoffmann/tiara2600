// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

// A signal shown in a channel of the logic analyzer
enum LogicProbe: Equatable {

    // A signal probed by the core's logic analyzer
    case core(Probe)

    // Signals taken from the recorded machine state
    case addrBus, dataBus, intim

    init(tag: Int) {

        switch tag {
        case LogicProbe.addrBusTag: self = .addrBus
        case LogicProbe.dataBusTag: self = .dataBus
        case LogicProbe.intimTag: self = .intim
        default: self = .core(Probe(rawValue: tag) ?? .NONE)
        }
    }

    static let addrBusTag = 100
    static let dataBusTag = 101
    static let intimTag = 102

    var tag: Int {

        switch self {
        case .core(let probe): return probe.rawValue
        case .addrBus: return LogicProbe.addrBusTag
        case .dataBus: return LogicProbe.dataBusTag
        case .intim: return LogicProbe.intimTag
        }
    }

    // The probe the core needs to record for this signal
    var coreProbe: Probe {

        if case .core(let probe) = self { return probe }
        return .NONE
    }

    var bitWidth: Int {

        switch self {
        case .addrBus: return 16
        case .dataBus, .intim, .core(.MEMORY): return 8
        case .core(.HMC): return 4
        default: return 1
        }
    }
}

class LogicView: NSView {

    // Reference to the logic analyzer this view is embedded in
    @IBOutlet weak var analyzer: LogicAnalyzer!

    // Reference to the emulator
    var emu: EmulatorProxy? { return analyzer.emu }

    // Indicates if anything should be drawn
    var visible = false

    // The visualized rasterline
    var line: Int { return analyzer.line }

    // The probed signals
    var probe: [LogicProbe] = [ .addrBus, .dataBus, .core(.PHI1), .core(.PHI2) ]

    // Bit-width of the probed signals (e.g., 8 for data bus, 1 for RDY)
    var bitWidth: [Int] { return probe.map { $0.bitWidth } }

    // The recorded data (nil if no sample has been recorded)
    var data = Array(repeating: [Int?](repeating: nil, count: 228), count: 4)

    // The frame the displayed data belongs to
    var traceFrame: Int?

    // Number formatter
    let formatter = LogicViewFormatter()

    // The graphics context used for drawing
    var context: CGContext!
    var gradient: [CGGradient?] = [nil, nil, nil, nil]

    // Fonts and colors
    let box = NSBox()
    var signalColor = [ NSColor.white, NSColor.white, NSColor.white, NSColor.white ] {
        didSet {

            bgColor[0] = signalColor[0].adjust(brightness: 1.0, saturation: 0.2)
            bgColor[1] = signalColor[1].adjust(brightness: 1.0, saturation: 0.2)
            bgColor[2] = signalColor[2].adjust(brightness: 1.0, saturation: 0.2)
            bgColor[3] = signalColor[3].adjust(brightness: 1.0, saturation: 0.2)

            needsDisplay = true
        }
    }
    var bgColor = [ NSColor.white, NSColor.white, NSColor.white, NSColor.white ]

    let mono = NSFont.monospacedSystemFont(ofSize: 10, weight: .regular)
    let system = NSFont.systemFont(ofSize: 12)

    // The sample below the mouse pointer (nil if the pointer is outside)
    var hoveredSample: (hpos: Int, channel: Int?)?
    private var trackingArea: NSTrackingArea?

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

        hoveredSample = sample(at: convert(event.locationInWindow, from: nil))
        analyzer.updateInfo()
    }

    override func mouseExited(with event: NSEvent) {

        hoveredSample = nil
        analyzer.updateInfo()
    }

    // Returns the horizontal position and the channel at a point in the view
    func sample(at point: NSPoint) -> (hpos: Int, channel: Int?)? {

        if !visible || !bounds.contains(point) { return nil }

        let hpos = min(Int(point.x / (bounds.width / 228)), 227)

        // Each channel occupies a 36 pixel high row below the marker row
        let row = Int((bounds.maxY - 6 - point.y) / 36) - 1
        return (hpos, (0...3).contains(row) ? row : nil)
    }

    func update() {

        updateData()
        needsDisplay = true
    }

    //
    // Managing the data source
    //

    func updateData() {

        guard let la = emu?.logicAnalyzer else { return }

        for c in 0...3 { for i in 0..<228 { data[c][i] = nil } }
        traceFrame = nil

        // Fetch the recorded samples (one per color clock)
        let count = la.fetchTrace()

        // Find the latest frame in which the displayed line has been recorded
        for nr in stride(from: count - 1, through: 0, by: -1) where la.vpos(nr) == line {
            traceFrame = la.frame(nr)
            break
        }
        guard let frame = traceFrame else { return }

        for nr in 0..<count where la.vpos(nr) == line && la.frame(nr) == frame {

            let hpos = la.hpos(nr)
            if hpos < 0 || hpos >= 228 { continue }

            for c in 0...3 {

                var value: Int

                switch probe[c] {
                case .addrBus: value = la.addrBus(nr)
                case .dataBus: value = la.dataBus(nr)
                case .intim: value = la.intim(nr)
                case .core(.NONE): value = -1
                case .core: value = la.value(nr, channel: c)
                }
                data[c][hpos] = value >= 0 ? value : nil
            }
        }
    }

    func getData(x pos: Int, channel: Int) -> Int? {

        return pos >= 0 && pos < 228 ? data[channel][pos] : nil
    }

    //
    // Drawing
    //

    func clear() {

        box.fillColor.setFill()
        bounds.fill()
    }

    func drawMarkers(in rect: NSRect) {

        let path = CGMutablePath()
        let dx = bounds.width / 228

        for i in 0...3 {

            let rect = NSRect(x: bounds.minX,
                              y: bounds.maxY - CGFloat(i + 2) * 36 - 6,
                              width: bounds.width,
                              height: 36)

            bgColor[i].setFill()
            rect.fill()
        }

        for i in 1...227 {

            path.move(to: CGPoint(x: CGFloat(i) * dx, y: bounds.minY))
            path.addLine(to: CGPoint(x: CGFloat(i) * dx, y: bounds.maxY))
        }
        context.setLineWidth(0.5)
        context.setStrokeColor(NSColor.secondaryLabelColor.cgColor)

        context.addPath(path)
        context.drawPath(using: .stroke)

        for i in 0..<228 {

            drawText(text: "\(i)",
                     in: NSRect(x: CGFloat(i) * dx, y: rect.minY, width: dx, height: rect.height),
                     font: system,
                     color: NSColor.labelColor)
        }
    }

    func drawMarkers() {

        drawMarkers(in: bounds)
    }

    override func draw(_ dirtyRect: NSRect) {

        super.draw(dirtyRect)

        context = NSGraphicsContext.current?.cgContext
        let dy = CGFloat(36)

        clear()

        if !visible { return }

        drawMarkers(in: NSRect(x: bounds.minX,
                               y: bounds.maxY - dy,
                               width: bounds.width,
                               height: 24))

        for i in 0...3 {

            let rect = NSRect(x: bounds.minX,
                              y: bounds.maxY - CGFloat(i + 2) * dy,
                              width: bounds.width,
                              height: 24)

            if probe[i] != .core(.NONE) { drawSignalTrace(in: rect, channel: i) }
        }
    }

    func drawSignalTrace(in rect: NSRect, channel: Int) {

        let w = rect.size.width / 228

        var prev: Int?
        var curr: Int? = getData(x: 0, channel: channel)
        var next: Int? = getData(x: 1, channel: channel)

        for i in 0..<228 {

            if curr == nil {

                prev = curr
                curr = next
                next = getData(x: i+2, channel: channel)
                continue
            }

            let r = CGRect(x: CGFloat(i) * w,
                           y: rect.minY,
                           width: w,
                           height: rect.height)

            if bitWidth[channel] == 1 {
                drawLineSegment(in: r, v: [prev, curr, next], color: .black)
            } else {
                drawDataSegment(in: r, v: [prev, curr, next], color: .black)
            }
            drawText(text: formatter.string(from: curr!, bitWidth: bitWidth[channel]),
                     in: r,
                     font: mono,
                     color: NSColor.labelColor)

            prev = curr
            curr = next
            next = getData(x: i+2, channel: channel)
        }
    }

    func drawText(text: String, in rect: NSRect, font: NSFont, color: NSColor) {

        // Save the current graphics state
        context?.saveGState()

        // Set up the attributes
        let attributes: [NSAttributedString.Key: Any] = [ .font: font, .foregroundColor: color ]

        // Create the attributed string
        let attributedString = NSAttributedString(string: text, attributes: attributes)
        let size = attributedString.size()

        // Check if the string fits into the drawing area
        if size.width <= rect.width && size.height <= rect.height {

            // Draw the string
            let p = CGPoint(x: rect.midX - size.width / 2, y: rect.midY - size.height / 2)
            attributedString.draw(at: p)
        }

        // Restore the graphics state
        context?.restoreGState()
    }

    var rectangle: CGRect {

        let margin = CGFloat(10)
        let width = bounds.size.width - 2 * margin
        let height = bounds.size.height - 2 * margin
        let rect = CGRect(x: margin, y: margin, width: width, height: height)
        return rect
    }

    func drawLineSegment(in rect: CGRect, v: [Int?], color: NSColor) {

        if v[1] == nil { return }

        let path = CGMutablePath()

        let x1 = rect.minX
        let y1 = rect.minY
        let x2 = rect.maxX
        let y2 = rect.maxY

        /*          p2                  p3
         *          .-------------------.
         *          |                   |
         *          |                   |
         *          p1                  p4
         */

        let p2 = CGPoint(x: x1, y: v[1] == 1 ? y2 : y1)
        let p1 = v[0] != nil ? CGPoint(x: x1, y: v[0] == 1 ? y2 : y1) : p2
        let p3 = CGPoint(x: x2, y: v[1] == 1 ? y2 : y1)
        let p4 = v[2] != nil ? CGPoint(x: x2, y: v[2] == 1 ? y2 : y1) : p3

        path.move(to: p1)
        path.addLine(to: p2)
        path.addLine(to: p3)
        path.addLine(to: p4)

        context.setLineWidth(1.5)
        context.setStrokeColor(color.cgColor)

        context.addPath(path)
        context.drawPath(using: .stroke)
    }

    func drawDataSegment(in rect: CGRect, v: [Int?], color: NSColor) {

        if v[1] == nil { return }

        let path = CGMutablePath()

        let x1 = rect.minX
        let y1 = rect.minY
        let x2 = rect.maxX
        let y2 = rect.maxY

        /*           p2               p3
         *           /-----------------\
         *          /                   \
         *   p1/p8 .                     . p4/p5
         *          \                   /
         *           \-----------------/
         *           p7               p6
         */

        let m = 0.1 * rect.width
        let p1 = CGPoint(x: x1, y: (v[0] == nil || v[0] == v[1]) ? y1 : rect.midY)
        let p2 = CGPoint(x: x1 + m, y: y1)
        let p3 = CGPoint(x: x2 - m, y: y1)
        let p4 = CGPoint(x: x2, y: (v[2] == nil || v[1] == v[2]) ? y1 : rect.midY)
        let p5 = CGPoint(x: x2, y: (v[2] == nil || v[1] == v[2]) ? y2 : rect.midY)
        let p6 = CGPoint(x: x2 - m, y: y2)
        let p7 = CGPoint(x: x1 + m, y: y2)
        let p8 = CGPoint(x: x1, y: (v[0] == nil || v[0] == v[1]) ? y2 : rect.midY)

        path.move(to: p1)
        path.addLine(to: p2)
        path.addLine(to: p3)
        path.addLine(to: p4)
        path.move(to: p5)
        path.addLine(to: p6)
        path.addLine(to: p7)
        path.addLine(to: p8)

        context.setLineWidth(1.5)
        context.setStrokeColor(color.cgColor)

        context.addPath(path)
        context.drawPath(using: .stroke)
    }

}

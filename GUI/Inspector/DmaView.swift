// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

/* Shows the most recent X-Ray texture. Black texels are not affected by
 * X-Ray. They are drawn as they are.
 */
class DmaView: NSImageView {

    @IBOutlet weak var inspector: Inspector!

    // Texture size
    let size = NSSize(width: Constants.texWidth, height: Constants.texHeight)
    var wordCount: Int { return Int(size.width) * Int(size.height) }

    // Copy of the texture
    var buffer: UnsafeMutablePointer<UInt32>!

    required init?(coder decoder: NSCoder) {

        super.init(coder: decoder)
        commonInit()
    }

    required override init(frame frameRect: NSRect) {

        super.init(frame: frameRect)
        commonInit()
    }

    func commonInit() {

        buffer = UnsafeMutablePointer<UInt32>.allocate(capacity: wordCount)
        buffer.initialize(repeating: 0xFF000000, count: wordCount)
    }

    func update() {

        needsDisplay = true
    }

    override func draw(_ dirtyRect: NSRect) {

        if let texture = inspector?.emu?.videoPort.xrayTexture {
            buffer.update(from: texture, count: wordCount)
        }

        image = NSImage.make(data: buffer, rect: CGSize(width: size.width, height: size.height))
        super.draw(dirtyRect)
    }
}

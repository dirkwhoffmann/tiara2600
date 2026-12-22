// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

import AppKit

/* Images used in the toolbar. Each symbol lists one or more names, which are
 * tried in order. A name is first looked up in the asset catalog (custom
 * images) and then in the SF Symbols library. Later names are fallbacks for
 * symbols that older macOS versions do not provide.
 */
@MainActor
enum Symbol {

    // Actions
    case pause
    case play
    case power
    case reset
    case stepInto
    case stepOver
    case stepCycle
    case stepLine
    case stepFrame

    // Pictograms
    case alarm
    case bulletlist
    case camera
    case chip
    case gallery
    case gauge
    case gear
    case magnifyingglass
    case magnifyingglass2
    case magnifyingglass3
    case plus
    case sliders
    case switches
    case waveform
    case xray

    // Status
    case serverOff
    case serverListening
    case serverConnected
    case serverFailed

    // Devices
    case console
    case devNone
    case devMouse
    case devPaddle
    case devKeyset1
    case devKeyset2
    case devGamepad1
    case devGamepad2

    // Indicators
    case arrowClock
    case arrowUp
    case arrowDown

    var systemNames: [String] {

        switch self {

            // Actions
        case .pause:            return [ "pause.circle" ]
        case .play:             return [ "play.circle" ]
        case .power:            return [ "power" ]
        case .reset:            return [ "arrow.counterclockwise.circle" ]
        case .stepInto:         return [ "stepIntoTemplate" ]
        case .stepOver:         return [ "stepOverTemplate" ]
        case .stepCycle:        return [ "execCycleTemplate" ]
        case .stepLine:         return [ "execLineTemplate" ]
        case .stepFrame:        return [ "execFrameTemplate" ]

            // Pictograms
        case .alarm:            return [ "alarm" ]
        case .bulletlist:       return [ "list.bullet" ]
        case .camera:           return [ "camera" ]
        case .chip:             return [ "memorychip" ]
        case .gallery:          return [ "photo.on.rectangle" ]
        case .gauge:            return [ "gauge.with.needle", "gauge.chart.lefthalf.righthalf" ]
        case .gear:             return [ "gear" ]
        case .magnifyingglass:  return [ "magnifyingglass" ]
        case .magnifyingglass2: return [ "waveform.badge.magnifyingglass", "magnifyingglass" ]
        case .magnifyingglass3: return [ "waveform.path.ecg.magnifyingglass", "magnifyingglass" ]
        case .plus:             return [ "plus.app" ]
        case .sliders:          return [ "slider.horizontal.3" ]
        case .switches:         return [ "slider.vertical.3" ]
        case .waveform:         return [ "waveform.path.ecg" ]
        case .xray:             return [ "waveform.path.ecg.magnifyingglass", "waveform.path.ecg" ]

            // Status
        case .serverOff:        return [ "wifi.slash" ]
        case .serverListening:  return [ "wifi" ]
        case .serverConnected:  return [ "wifi" ]
        case .serverFailed:     return [ "wifi.exclamationmark" ]

            // Devices
        case .console:          return [ "fossil.shell", "text.justify.left", "text.alignleft" ]
        case .devNone:          return [ "devNoneTemplate" ]
        case .devMouse:         return [ "devMouseTemplate" ]
        case .devPaddle:        return [ "devPaddleTemplate" ]
        case .devKeyset1:       return [ "devKeyset1Template" ]
        case .devKeyset2:       return [ "devKeyset2Template" ]
        case .devGamepad1:      return [ "devGamepad1Template" ]
        case .devGamepad2:      return [ "devGamepad2Template" ]

            // Indicators
        case .arrowClock:       return [ "clock.arrow.trianglehead.counterclockwise.rotate.90",
                                         "clock.arrow.circlepath" ]
        case .arrowUp:          return [ "arrow.up.circle" ]
        case .arrowDown:        return [ "arrow.down.circle" ]
        }
    }

    private struct CacheKey: Hashable {

        let symbol: Symbol
        let size: CGFloat
    }

    private static var imageCache = [CacheKey: NSImage]()

    static func get(_ symbol: Symbol, size: CGFloat = 25, description: String? = nil) -> NSImage {

        let key = CacheKey(symbol: symbol, size: size)

        // Return cached image if available
        if let cached = imageCache[key] { return cached }

        let config = NSImage.SymbolConfiguration(pointSize: size, weight: .light, scale: .small)
        let border = CGFloat(4)

        for name in symbol.systemNames {

            // Look up the image in the assets folder (custom images)
            if let img = get(name: name, size: size - border) {
                img.isTemplate = true
                imageCache[key] = img
                return img
            }

            // Look up the image in the system SF library
            if let img = NSImage(systemSymbolName: name, accessibilityDescription: description) {
                if let result = img.withSymbolConfiguration(config) {
                    imageCache[key] = result
                    return result
                }
            }
        }

        // No image found
        return NSImage(systemSymbolName: "questionmark.circle", accessibilityDescription: description)!
    }

    static func get(name: String, size: CGFloat = 25) -> NSImage? {

        guard let img = NSImage(named: name) else { return nil }
        return img.resize(size: CGSize(width: size, height: size))
    }
}

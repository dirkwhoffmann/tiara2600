// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

/* This file adapts the shared Metal renderer (mtlib) to the Atari 2600. The
 * renderer calls the functions and types defined here for everything that
 * depends on the emulated machine.
 */

enum ScreenshotSource: Int {

    case visible = 0
    case visibleUpscaled = 1
    case entire = 2
    case entireUpscaled = 3
}

struct TextureSize {

    static let background = MTLSizeMake(512, 512, 0)
    static let original = MTLSizeMake(Constants.texWidth, Constants.texHeight, 0)
    static let upscaled = MTLSizeMake(4 * Constants.texWidth, 4 * Constants.texHeight, 0)
}

//
// Machine-specific kernels
//

@MainActor
class MachineKernels {

    // Merges the X-ray texture into the emulator texture
    var xrayOverlay: ComputeKernel!

    init(device: MTLDevice, library: MTLLibrary) {

        let oc = (TextureSize.original.width, TextureSize.original.height)
        xrayOverlay = XrayOverlay(device: device, library: library, cutout: oc)
    }
}

//
// Renderer hooks
//

@MainActor
extension Renderer {

    // Name of the render pipeline
    static let pipelineLabel = "Tiara Metal pipeline"

    // Part of the background image shown by the splash screen
    static let splashCutout = NSRect(x: 0.01, y: 0.01, width: 0.98, height: 0.98)

    // Processes all pending messages (unused, messages arrive via a callback)
    func processMessages() { }

    // Checks if a monitor option changes the visible texture area
    func affectsTextureRect(_ option: Opt) -> Bool {

        switch option {
        case .MON_HCENTER, .MON_VCENTER, .MON_HZOOM, .MON_VZOOM:
            return true
        default:
            return false
        }
    }

    /* Applies all machine-specific shader options. Tiara's settings scale
     * the shader parameters differently than the shared renderer does (see
     * Configuration), so the values are reapplied with Tiara's scaling.
     */
    func updateMachineShaderOptions() {

        shaderOptions.blurRadius = Float(config.blurRadius) / 1000.0
        shaderOptions.bloomRadius = Float(config.bloomRadius) / 1000.0
        shaderOptions.bloomBrightness = Float(config.bloomBrightness) / 1000.0
        shaderOptions.bloomWeight = Float(config.bloomWeight) / 1000.0
        shaderOptions.dotMaskBrightness = Float(config.dotMaskBrightness) / 1000.0
        shaderOptions.scanlineBrightness = Float(config.scanlineBrightness) / 1000.0
        shaderOptions.scanlineWeight = Float(config.scanlineWeight) / 1000.0
        shaderOptions.disalignmentH = Float(config.disalignmentH) / 1000000.0
        shaderOptions.disalignmentV = Float(config.disalignmentV) / 1000000.0
    }

    // Applies a shader option the shared renderer doesn't know about
    func updateMachineShaderOption(_ option: Opt, value: Int64) { }

    // Called at the end of each draw cycle
    func didDraw() { }
}

// -----------------------------------------------------------------------------
// This file is part of Tiara2600
//
// Copyright (C) Dirk W. Hoffmann. www.dirkwhoffmann.de
// Licensed under the GNU General Public License v3
//
// See https://www.gnu.org for license information
// -----------------------------------------------------------------------------

import MetalPerformanceShaders

@MainActor
class Canvas: Layer {
    
    var bloomFilter: ComputeKernel! { return ressourceManager.bloomFilter }
    var upscaler: ComputeKernel! { return ressourceManager.upscaler }
    var scanlineFilter: ComputeKernel! { return ressourceManager.scanlineFilter }

    // Used to determine if the GPU texture needs to be updated
    var prevBuffer: UnsafePointer<UInt32>?

    //
    // Textures
    //
    
    /* Emulator texture as provided by the emulator. The C64 screen is 428
     * pixels wide and 284 high and covers the upper left part of the emulator
     * texture. The emulator texture is updated in function updateTexture()
     * which is called periodically in drawRect().
     */
    var emulatorTexture: MTLTexture! = nil

    /* X-ray textures. The X-ray texture is provided by the emulator. It is
     * merged into the emulator texture on the GPU if the emulator is told to
     * leave this to the GPU (XRAY_COMPOSITOR). The result is stored in the
     * merged texture.
     */
    var xrayTexture: MTLTexture! = nil
    var mergedTexture: MTLTexture! = nil

    // Indicates if the X-ray texture is merged by the GPU
    var xrayMerge = false

    // Blending weights for the X-ray overlay kernel
    var xrayUniforms = XrayUniforms(fgWeight: 0.0, bgWeight: 0.0)

    /* Bloom textures. To emulate a bloom effect, the emulator texture is first
     * split into it's R, G, and B parts. Each texture is then run through a
     * Gaussian blur filter with a large radius. These blurred textures are
     * passed into the fragment shader as a secondary textures where they are
     * recomposed with the upscaled primary texture.
     */
    var bloomTextureR: MTLTexture! = nil
    var bloomTextureG: MTLTexture! = nil
    var bloomTextureB: MTLTexture! = nil

    /* Upscaled emulator texture. In the first texture processing stage, the
     * emulator texture is bumped up by a factor of 4. The user can choose
     * between bypass upscaling which simply replaces each pixel by a 4x4 quad
     * or more sophisticated upscaling algorithms such as xBr.
     */
    var upscaledTexture: MTLTexture! = nil
    
    /* Upscaled texture with scanlines. In the second texture processing stage,
     * a scanline effect is applied to the upscaled texture.
     */
    var scanlineTexture: MTLTexture! = nil
    
    // Indicates if the entire texture is shown, including the blank areas
    var zoomedOut = false

    // Part of the texture that is currently visible
    var textureRect = CGRect.zero { didSet { buildVertexBuffers() } }

    //
    // Buffers and Uniforms
    //
    
    var quad2D: Node?
    
    var vertexUniforms2D = VertexUniforms(mvp: matrix_identity_float4x4)
    var fragmentUniforms = FragmentUniforms(alpha: 1.0,
                                            white: 0.0,
                                            dotMaskWidth: 0,
                                            dotMaskHeight: 0,
                                            scanlineDistance: 0)

    //
    // Initializing
    //
    
    override init(renderer: Renderer) {

        super.init(renderer: renderer)
        buildVertexBuffers()
        buildTextures()
        
        /* We start with a negative alpha value to give it some time until
         * it becomes greater than 0. During this time, the splash screen will
         * be fully visible. */
        alpha.set(-1.5)
    }
    
    func buildVertexBuffers() {

        quad2D = Node(device: device,
                      x: -1.0, y: -1.0, z: 0.0, w: 2.0, h: 2.0,
                      t: textureRect)
    }

    func buildTextures() {
                
        // Texture usages
        let r: MTLTextureUsage = [ .shaderRead ]
        let rwt: MTLTextureUsage = [ .shaderRead, .shaderWrite, .renderTarget ]
        let rwtp: MTLTextureUsage = [ .shaderRead, .shaderWrite, .renderTarget, .pixelFormatView ]
                
        // Emulator texture
        emulatorTexture = device.makeTexture(size: TextureSize.original, usage: r)
        renderer.metalAssert(emulatorTexture != nil,
                             "Failed to create emulatorTexture.")

        // X-ray textures
        xrayTexture = device.makeTexture(size: TextureSize.original, usage: r)
        mergedTexture = device.makeTexture(size: TextureSize.original, usage: [ .shaderRead, .shaderWrite ])
        renderer.metalAssert(xrayTexture != nil, "Failed to create xrayTexture.")
        renderer.metalAssert(mergedTexture != nil, "Failed to create mergedTexture.")

        // Build bloom textures
        bloomTextureR = device.makeTexture(size: TextureSize.original, usage: rwt)
        bloomTextureG = device.makeTexture(size: TextureSize.original, usage: rwt)
        bloomTextureB = device.makeTexture(size: TextureSize.original, usage: rwt)
        renderer.metalAssert(bloomTextureR != nil,
                             "The bloom texture (R channel) could not be allocated.")
        renderer.metalAssert(bloomTextureG != nil,
                             "The bloom texture (G channel) could not be allocated.")
        renderer.metalAssert(bloomTextureB != nil,
                             "The bloom texture (B channel) could not be allocated.")

        // Upscaled texture
        upscaledTexture = device.makeTexture(size: TextureSize.upscaled, usage: rwtp)
        scanlineTexture = device.makeTexture(size: TextureSize.upscaled, usage: rwtp)
        renderer.metalAssert(upscaledTexture != nil,
                             "The upscaling texture could not be allocated.")
        renderer.metalAssert(scanlineTexture != nil,
                             "The scanline texture could not be allocated.")
    }
    
    //
    // Updating
    //
        
    override func update(frames: Int64) {
            
        super.update(frames: frames)

        // Grab the current texture
        updateTexture()

        // Let the emulator compute the next frame
        emu?.wakeUp()
    }
    
    func updateTexture() {
                
        precondition(scanlineTexture != nil)
        precondition(emulatorTexture != nil)
        
        guard let emu = emu else { return }

        // Get a pointer to most recent texture
        if let buffer = emu.videoPort.texture {

            // Only proceed if the emulator delivers a new texture
            // TODO: THE FOLLOWING LINE DOES NO LONGER WORK WITH RUNAHEAD
            // if prevBuffer == buffer { return }
            prevBuffer = buffer

            // Update the GPU texture
            upload(buffer, to: emulatorTexture)
        }

        // Check if the GPU has to merge the X-ray texture into the picture
        xrayMerge = emu.get(.XRAY_MODE) != tiara.XRayMode.NONE.rawValue
            && emu.get(.XRAY_OVERLAY) != 0
            && emu.get(.XRAY_COMPOSITOR) == tiara.XRayCompositor.GPU.rawValue

        if xrayMerge, let xray = emu.videoPort.xrayTexture {

            // The weights are those of XRay::computeOverlay()
            let opacity = Float(emu.get(.XRAY_OVERLAY_OPACITY)) / 255.0
            switch emu.get(.XRAY_OVERLAY_STYLE) {
            case 0:  xrayUniforms = XrayUniforms(fgWeight: 1.0 - opacity, bgWeight: 0.0)
            case 1:  xrayUniforms = XrayUniforms(fgWeight: 0.0, bgWeight: 1.0 - opacity)
            default: xrayUniforms = XrayUniforms(fgWeight: 1.0 - opacity, bgWeight: opacity)
            }

            upload(xray, to: xrayTexture)
        }
    }

    /* Copies an emulator texture into a GPU texture. A line of the TIA starts
     * with 68 texels of horizontal blank and ends with the last visible texel.
     * On a TV, the black border on the right is the horizontal blank of the
     * next line. Hence, the GPU texture starts each line 34 texels late and
     * ends it with the first 34 texels of the next line. This puts the 160
     * visible texels in the middle of the line.
     */
    func upload(_ buffer: UnsafePointer<UInt32>, to texture: MTLTexture) {

        let w = Constants.texWidth
        let h = Constants.texHeight
        let o = Canvas.texOffset
        let bpr = 4 * w

        texture.replace(region: MTLRegionMake2D(0, 0, w, h - 1), mipmapLevel: 0,
                        withBytes: buffer + o, bytesPerRow: bpr)
        texture.replace(region: MTLRegionMake2D(0, h - 1, w - o, 1), mipmapLevel: 0,
                        withBytes: buffer + (h - 1) * w + o, bytesPerRow: bpr)

        // The last line continues with black texels
        texture.replace(region: MTLRegionMake2D(w - o, h - 1, o, 1), mipmapLevel: 0,
                        withBytes: Canvas.blackTexels, bytesPerRow: 4 * o)
    }

    // Number of texels the lines are shifted to the left (see updateTexture)
    static let texOffset = 34
    static let blackTexels = [UInt32](repeating: 0xFF000000, count: texOffset)
    
    //
    // Rendering
    //
    
    func makeCommandBuffer(buffer: MTLCommandBuffer) {
        
        func applyGauss(_ texture: inout MTLTexture, radius: Float) {
            
            if #available(OSX 10.13, *) {
                let gauss = MPSImageGaussianBlur(device: device, sigma: radius)
                gauss.encode(commandBuffer: buffer,
                             inPlaceTexture: &texture, fallbackCopyAllocator: nil)
            }
        }
                
        // Merge the X-ray texture into the picture (if requested)
        var picture: MTLTexture = emulatorTexture
        if xrayMerge, let overlay = ressourceManager.machineKernels.xrayOverlay {

            overlay.apply(commandBuffer: buffer,
                          textures: [emulatorTexture, xrayTexture, mergedTexture],
                          options: &xrayUniforms,
                          length: MemoryLayout<XrayUniforms>.stride)
            picture = mergedTexture
        }

        // Compute the bloom textures
        if renderer.shaderOptions.bloom != 0 {
            
            bloomFilter.apply(commandBuffer: buffer,
                              textures: [picture,
                                         bloomTextureR,
                                         bloomTextureG,
                                         bloomTextureB],
                              options: &renderer.shaderOptions,
                              length: MemoryLayout<ShaderOptions>.stride)
            
            applyGauss(&bloomTextureR, radius: renderer.shaderOptions.bloomRadius)
            applyGauss(&bloomTextureG, radius: renderer.shaderOptions.bloomRadius)
            applyGauss(&bloomTextureB, radius: renderer.shaderOptions.bloomRadius)
        }
        
        // Compute the upscaled texture
        upscaler.apply(commandBuffer: buffer,
                       source: picture,
                       target: upscaledTexture,
                       options: nil,
                       length: 0)
        
        // Blur the upscaled texture
        if renderer.shaderOptions.blur > 0 {
            
            applyGauss(&upscaledTexture, radius: renderer.shaderOptions.blurRadius)
        }
        
        // Add scanlines
        scanlineFilter.apply(commandBuffer: buffer,
                             source: upscaledTexture,
                             target: scanlineTexture,
                             options: &renderer.shaderOptions,
                             length: MemoryLayout<ShaderOptions>.stride)
    }
    
    func setupFragmentShader(encoder: MTLRenderCommandEncoder) {
        
        // Setup textures
        encoder.setFragmentTexture(upscaledTexture, index: 0)
        // encoder.setFragmentTexture(scanlineTexture, index: 0)
        encoder.setFragmentTexture(bloomTextureR, index: 1)
        encoder.setFragmentTexture(bloomTextureG, index: 2)
        encoder.setFragmentTexture(bloomTextureB, index: 3)
        encoder.setFragmentTexture(ressourceManager.dotMask, index: 4)

        // Select the texture sampler
        if renderer.shaderOptions.blur > 0 {
            encoder.setFragmentSamplerState(ressourceManager.samplerLinear, index: 0)
        } else {
            encoder.setFragmentSamplerState(ressourceManager.samplerNearest, index: 0)
        }
        
        // Setup uniforms
        fragmentUniforms.alpha = alpha.current
        fragmentUniforms.white = renderer.white.current
        fragmentUniforms.dotMaskHeight = Int32(ressourceManager.dotMask.height)
        fragmentUniforms.dotMaskWidth = Int32(ressourceManager.dotMask.width)
        fragmentUniforms.scanlineDistance = Int32(renderer.size.height / 256)
        encoder.setFragmentBytes(&renderer.shaderOptions,
                                 length: MemoryLayout<ShaderOptions>.stride,
                                 index: 0)
        encoder.setFragmentBytes(&fragmentUniforms,
                                 length: MemoryLayout<FragmentUniforms>.stride,
                                 index: 1)
    }
    
    func render(_ encoder: MTLRenderCommandEncoder) {

        // Configure the vertex shader
        encoder.setVertexBytes(&vertexUniforms2D,
                               length: MemoryLayout<VertexUniforms>.stride,
                               index: 1)
        
        // Configure the fragment shader
        setupFragmentShader(encoder: encoder)

        // Draw rectangle
        quad2D!.drawPrimitives(encoder)
    }
}

//
// Screenshots
//

extension Canvas {

    func screenshot(source: ScreenshotSource, cutout: ScreenshotCutout,
                    width: Int, height: Int) -> NSImage? {

        switch source {

        case .framebuffer: return framebuffer
        case .emulator: return screenshot(texture: emulatorTexture, cutout: cutout, width: width, height: height)
        case .upscaler: return screenshot(texture: upscaledTexture, cutout: cutout, width: width, height: height)
        }
    }

    // Returns the area showing the picture (no horizontal or vertical blank)
    private var pictureNormalized: CGRect {

        return normalize(CGRect(x: Constants.firstVisiblePixel - Canvas.texOffset,
                                y: emu?.tia.traits.firstVisibleLine ?? 0,
                                width: Constants.visiblePixels,
                                height: emu?.tia.traits.visibleHeight ?? 0))
    }

    private func screenshot(texture: MTLTexture, cutout: ScreenshotCutout,
                            width: Int, height: Int) -> NSImage? {

        // Translates a normalized rectangle into texture coordinates
        func region(_ rect: CGRect) -> MTLRegion {

            let w = CGFloat(texture.width)
            let h = CGFloat(texture.height)

            let origin = MTLOrigin(x: Int(rect.minX * w), y: Int(rect.minY * h), z: 0)
            let size = MTLSize(width: Int(rect.width * w), height: Int(rect.height * h), depth: 1)
            return MTLRegion(origin: origin, size: size)
        }

        // A region of the requested size around the center of the picture
        func customRegion() -> MTLRegion {

            let picture = region(pictureNormalized)
            let w = min(max(width, 1), texture.width)
            let h = min(max(height, 1), texture.height)
            let x = picture.origin.x + (picture.size.width - w) / 2
            let y = picture.origin.y + (picture.size.height - h) / 2

            let origin = MTLOrigin(x: min(max(x, 0), texture.width - w),
                                   y: min(max(y, 0), texture.height - h), z: 0)
            return MTLRegion(origin: origin, size: MTLSize(width: w, height: h, depth: 1))
        }

        let area: MTLRegion

        switch cutout {

        case .visible:   area = region(visibleNormalized)
        case .entire:    area = region(largestVisibleNormalized)
        case .automatic: area = region(pictureNormalized)
        case .custom:    area = customRegion()
        }

        texture.blit()
        return NSImage.make(texture: texture, region: area)
    }

    private var framebuffer: NSImage? {
        
        guard let drawable = renderer.metalLayer.nextDrawable() else { return nil }
        
        // Create target texture
        let texture = device.makeTexture(size: drawable.texture.size, usage: [.shaderRead, .shaderWrite])!
        
        // Use the blitter to copy the framebuffer back from the GPU
        let queue = renderer.device.makeCommandQueue()!
        let commandBuffer = queue.makeCommandBuffer()!
        let blitEncoder = commandBuffer.makeBlitCommandEncoder()!
        blitEncoder.copy(from: drawable.texture,
                         sourceSlice: 0,
                         sourceLevel: 0,
                         sourceOrigin: MTLOrigin(x: 0, y: 0, z: 0),
                         sourceSize: MTLSize(width: texture.width,
                                             height: texture.height,
                                             depth: 1),
                         to: texture,
                         destinationSlice: 0,
                         destinationLevel: 0,
                         destinationOrigin: MTLOrigin(x: 0, y: 0, z: 0))
        blitEncoder.endEncoding()
        commandBuffer.commit()
        commandBuffer.waitUntilCompleted()
        
        // Convert the texture into an NSImage
        let alpha = CGImageAlphaInfo.premultipliedFirst.rawValue
        let leEn32 = CGBitmapInfo.byteOrder32Little.rawValue
        let bitmapInfo =  CGBitmapInfo(rawValue: alpha | leEn32)
        
        return NSImage.make(texture: texture, bitmapInfo: bitmapInfo)
    }
}

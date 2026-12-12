import Metal
import QuartzCore
import UIKit

final class PSOMetalView: UIView {
    override class var layerClass: AnyClass {
        CAMetalLayer.self
    }

    var metalLayer: CAMetalLayer {
        layer as! CAMetalLayer
    }

    var onDrawableResize: ((Int, Int) -> Void)?

    private var lastPixelSize: (Int, Int) = (0, 0)

    override init(frame: CGRect) {
        super.init(frame: frame)
        configureLayer()
    }

    required init?(coder: NSCoder) {
        super.init(coder: coder)
        configureLayer()
    }

    private func configureLayer() {
        backgroundColor = .black
        isOpaque = true
        metalLayer.isOpaque = true
        metalLayer.device = MTLCreateSystemDefaultDevice()
        metalLayer.pixelFormat = .bgra8Unorm
        metalLayer.framebufferOnly = true
        metalLayer.contentsScale = UIScreen.main.scale
    }

    override func layoutSubviews() {
        super.layoutSubviews()
        let scale = window?.screen.scale ?? UIScreen.main.scale
        if metalLayer.contentsScale != scale {
            metalLayer.contentsScale = scale
        }
        let pw = max(1, Int((bounds.width * scale).rounded()))
        let ph = max(1, Int((bounds.height * scale).rounded()))
        metalLayer.drawableSize = CGSize(width: pw, height: ph)
        if (pw, ph) != lastPixelSize {
            lastPixelSize = (pw, ph)
            onDrawableResize?(pw, ph)
        }
    }

    var currentPixelSize: (Int, Int) {
        let scale = window?.screen.scale ?? UIScreen.main.scale
        let pw = max(1, Int((bounds.width * scale).rounded()))
        let ph = max(1, Int((bounds.height * scale).rounded()))
        return (pw, ph)
    }
}

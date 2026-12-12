import OpenGLES
import QuartzCore
import UIKit

final class PSOEAGLView: UIView {
    override class var layerClass: AnyClass {
        CAEAGLLayer.self
    }

    var eaglLayer: CAEAGLLayer {
        layer as! CAEAGLLayer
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
        eaglLayer.isOpaque = true
        eaglLayer.contentsScale = UIScreen.main.scale
        eaglLayer.drawableProperties = [
            kEAGLDrawablePropertyRetainedBacking: false,
            kEAGLDrawablePropertyColorFormat: kEAGLColorFormatRGBA8,
        ]
    }

    override func layoutSubviews() {
        super.layoutSubviews()
        let scale = window?.screen.scale ?? UIScreen.main.scale
        if eaglLayer.contentsScale != scale {
            eaglLayer.contentsScale = scale
        }
        let pw = max(1, Int((bounds.width * scale).rounded()))
        let ph = max(1, Int((bounds.height * scale).rounded()))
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

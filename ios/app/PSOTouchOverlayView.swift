import UIKit

struct PSOPadInputState {
    var buttons: UInt16 = 0
    var stickX: UInt8 = 0x80
    var stickY: UInt8 = 0x80
    var cstickX: UInt8 = 0x80
    var cstickY: UInt8 = 0x80
    var trigL: UInt8 = 0
    var trigR: UInt8 = 0
}

final class PSOTouchOverlayView: UIView {
    var onInputChanged: ((PSOPadInputState) -> Void)?
    var onOpenSettings: (() -> Void)?

    var overlayOpacity: CGFloat = 0.72 {
        didSet { updateAppearance() }
    }
    var controlScale: CGFloat = 1.0 {
        didSet { setNeedsLayout() }
    }
    var showDPad: Bool = true {
        didSet { updateVisibility() }
    }
    var showCStickHint: Bool = true {
        didSet { updateVisibility() }
    }
    var hapticsEnabled: Bool = true

    private var camLocked = false {
        didSet { updateLatchStyles() }
    }
    private var rShiftLocked = false {
        didSet { updateLatchStyles() }
    }

    private enum ControlTarget: Equatable {
        case stick
        case cstickDrag(origin: CGPoint)
        case button(UInt16, isTriggerL: Bool, isTriggerR: Bool)
        case toggleCamLock
        case toggleRShift
        case openSettings
    }

    private final class ButtonVisual: UIView {
        let bit: UInt16
        let label = UILabel()
        let subLabel = UILabel()
        let iconView = UIImageView()
        let accent: UIColor
        var isPressed = false {
            didSet {
                if oldValue != isPressed { updateStyle() }
            }
        }
        var isLatched = false {
            didSet {
                if oldValue != isLatched { updateStyle() }
            }
        }

        init(title: String, subtitle: String? = nil, systemImage: String? = nil, bit: UInt16 = 0, accent: UIColor) {
            self.bit = bit
            self.accent = accent
            super.init(frame: .zero)
            isUserInteractionEnabled = false
            layer.borderWidth = 1.5
            layer.shadowColor = UIColor.black.cgColor
            layer.shadowOpacity = 0.45
            layer.shadowRadius = 4
            layer.shadowOffset = CGSize(width: 0, height: 2)

            if let systemImage, let img = UIImage(systemName: systemImage) {
                iconView.image = img
                iconView.tintColor = .white
                iconView.contentMode = .scaleAspectFit
                addSubview(iconView)
            } else {
                label.text = title
                label.textAlignment = .center
                label.font = .systemFont(ofSize: 16, weight: .bold)
                label.textColor = .white
                addSubview(label)
            }

            if let subtitle {
                subLabel.text = subtitle
                subLabel.textAlignment = .center
                subLabel.font = .systemFont(ofSize: 8.5, weight: .semibold)
                subLabel.textColor = UIColor.white.withAlphaComponent(0.78)
                addSubview(subLabel)
            }
            updateStyle()
        }

        required init?(coder: NSCoder) { fatalError() }

        override func layoutSubviews() {
            super.layoutSubviews()
            layer.cornerRadius = min(bounds.width, bounds.height) * 0.5
            if iconView.image != nil {
                iconView.frame = bounds.insetBy(dx: 7, dy: 7)
            } else if subLabel.text != nil {
                label.frame = CGRect(x: 2, y: bounds.height * 0.16, width: bounds.width - 4, height: bounds.height * 0.44)
                subLabel.frame = CGRect(x: 2, y: bounds.height * 0.56, width: bounds.width - 4, height: bounds.height * 0.28)
            } else {
                label.frame = bounds
            }
        }

        func updateStyle() {
            let active = isPressed || isLatched
            backgroundColor = active
                ? accent.withAlphaComponent(0.65)
                : UIColor(white: 0.08, alpha: 0.52)
            layer.borderColor = (active ? accent : accent.withAlphaComponent(0.85)).cgColor
            transform = isPressed ? CGAffineTransform(scaleX: 0.92, y: 0.92) : .identity
        }
    }

    // Left stick visuals
    private let stickBase = UIView()
    private let stickRing = UIView()
    private let stickKnob = UIView()
    private var stickCenter = CGPoint.zero
    private var stickRadius: CGFloat = 52
    private var stickVec = CGPoint.zero // -1..1

    // Optional viewport C-stick drag indicator
    private var cstickVec = CGPoint.zero // -1..1
    private let cstickHint = UILabel()

    // Top bar pills
    private let menuBtn = ButtonVisual(title: "MENU", bit: UInt16(PSO_PAD_START), accent: UIColor(red: 0.78, green: 0.84, blue: 0.95, alpha: 1))
    private let camLockTopBtn = ButtonVisual(title: "CAM LOCK", accent: UIColor(red: 0.18, green: 0.85, blue: 0.98, alpha: 1))
    private let rShiftTopBtn = ButtonVisual(title: "R-SHIFT", accent: UIColor(red: 0.98, green: 0.58, blue: 0.18, alpha: 1))
    private let settingsBtn = ButtonVisual(title: "SET", systemImage: "gearshape.fill", accent: UIColor(white: 0.85, alpha: 1))
    private let fpsBadge = UILabel()

    // Left shoulder & D-pad
    private let lBtn = ButtonVisual(title: "L", subtitle: "CAM", bit: UInt16(PSO_PAD_L), accent: UIColor(red: 0.20, green: 0.82, blue: 0.98, alpha: 1))
    private let dpadUp = ButtonVisual(title: "▲", bit: UInt16(PSO_PAD_UP), accent: UIColor(white: 0.82, alpha: 1))
    private let dpadDown = ButtonVisual(title: "▼", bit: UInt16(PSO_PAD_DOWN), accent: UIColor(white: 0.82, alpha: 1))
    private let dpadLeft = ButtonVisual(title: "◀", bit: UInt16(PSO_PAD_LEFT), accent: UIColor(white: 0.82, alpha: 1))
    private let dpadRight = ButtonVisual(title: "▶", bit: UInt16(PSO_PAD_RIGHT), accent: UIColor(white: 0.82, alpha: 1))

    // Lower-right GameCube / PSO action palette
    private let aBtn = ButtonVisual(title: "A", subtitle: "ACT 2", bit: UInt16(PSO_PAD_A), accent: UIColor(red: 0.18, green: 0.86, blue: 0.45, alpha: 1))
    private let bBtn = ButtonVisual(title: "B", subtitle: "ACT 1", bit: UInt16(PSO_PAD_B), accent: UIColor(red: 0.95, green: 0.25, blue: 0.28, alpha: 1))
    private let xBtn = ButtonVisual(title: "X", subtitle: "ACT 3", bit: UInt16(PSO_PAD_X), accent: UIColor(red: 0.62, green: 0.78, blue: 0.96, alpha: 1))
    private let yBtn = ButtonVisual(title: "Y", subtitle: "CHAT", bit: UInt16(PSO_PAD_Y), accent: UIColor(red: 0.96, green: 0.78, blue: 0.22, alpha: 1))
    private let rBtn = ButtonVisual(title: "R", subtitle: "PAL 4-6", bit: UInt16(PSO_PAD_R), accent: UIColor(red: 0.98, green: 0.56, blue: 0.16, alpha: 1))
    private let zBtn = ButtonVisual(title: "Z", subtitle: "MAP", bit: UInt16(PSO_PAD_Z), accent: UIColor(red: 0.64, green: 0.42, blue: 0.98, alpha: 1))

    private var allButtons: [ButtonVisual] {
        [menuBtn, camLockTopBtn, rShiftTopBtn, settingsBtn,
         lBtn, dpadUp, dpadDown, dpadLeft, dpadRight,
         aBtn, bBtn, xBtn, yBtn, rBtn, zBtn]
    }

    private var activeTouches: [ObjectIdentifier: ControlTarget] = [:]
    private let lightHaptic = UIImpactFeedbackGenerator(style: .light)
    private let mediumHaptic = UIImpactFeedbackGenerator(style: .medium)

    override init(frame: CGRect) {
        super.init(frame: frame)
        isMultipleTouchEnabled = true
        backgroundColor = .clear
        setupViews()
    }

    required init?(coder: NSCoder) { fatalError() }

    private func setupViews() {
        stickBase.isUserInteractionEnabled = false
        stickBase.backgroundColor = UIColor(white: 0.05, alpha: 0.38)
        stickBase.layer.borderColor = UIColor.white.withAlphaComponent(0.35).cgColor
        stickBase.layer.borderWidth = 1.5
        addSubview(stickBase)

        stickRing.isUserInteractionEnabled = false
        stickRing.backgroundColor = .clear
        stickRing.layer.borderColor = UIColor.white.withAlphaComponent(0.18).cgColor
        stickRing.layer.borderWidth = 1
        addSubview(stickRing)

        stickKnob.isUserInteractionEnabled = false
        stickKnob.backgroundColor = UIColor.white.withAlphaComponent(0.55)
        stickKnob.layer.borderColor = UIColor.white.cgColor
        stickKnob.layer.borderWidth = 1.5
        stickKnob.layer.shadowColor = UIColor.black.cgColor
        stickKnob.layer.shadowOpacity = 0.5
        stickKnob.layer.shadowRadius = 4
        addSubview(stickKnob)

        for b in allButtons {
            addSubview(b)
        }

        menuBtn.label.font = .systemFont(ofSize: 12, weight: .bold)
        camLockTopBtn.label.font = .systemFont(ofSize: 11, weight: .bold)
        rShiftTopBtn.label.font = .systemFont(ofSize: 11, weight: .bold)
        settingsBtn.label.font = .systemFont(ofSize: 16, weight: .bold)
        for d in [dpadUp, dpadDown, dpadLeft, dpadRight] {
            d.label.font = .systemFont(ofSize: 12, weight: .bold)
        }

        fpsBadge.font = .monospacedDigitSystemFont(ofSize: 11, weight: .semibold)
        fpsBadge.textColor = UIColor.white.withAlphaComponent(0.82)
        fpsBadge.backgroundColor = UIColor(white: 0.06, alpha: 0.45)
        fpsBadge.textAlignment = .center
        fpsBadge.layer.cornerRadius = 10
        fpsBadge.layer.masksToBounds = true
        fpsBadge.text = "PSO"
        addSubview(fpsBadge)

        cstickHint.font = .systemFont(ofSize: 10, weight: .medium)
        cstickHint.textColor = UIColor.white.withAlphaComponent(0.32)
        cstickHint.textAlignment = .center
        cstickHint.text = "DRAG VIEW TO ORBIT CAMERA"
        addSubview(cstickHint)

        updateAppearance()
        updateVisibility()
    }

    func updateStats(frames: UInt32, fps: Float) {
        if fps > 0 {
            fpsBadge.text = String(format: "%.0f FPS", fps)
        } else {
            fpsBadge.text = "F \(frames)"
        }
    }

    private func updateAppearance() {
        for b in allButtons {
            b.alpha = overlayOpacity
        }
        stickBase.alpha = overlayOpacity
        stickRing.alpha = overlayOpacity
        stickKnob.alpha = min(1.0, overlayOpacity + 0.15)
    }

    private func updateVisibility() {
        for d in [dpadUp, dpadDown, dpadLeft, dpadRight] {
            d.isHidden = !showDPad
        }
        cstickHint.isHidden = !showCStickHint
    }

    private func updateLatchStyles() {
        camLockTopBtn.isLatched = camLocked
        lBtn.isLatched = camLocked
        rShiftTopBtn.isLatched = rShiftLocked
        rBtn.isLatched = rShiftLocked
    }

    override func layoutSubviews() {
        super.layoutSubviews()
        let safe = safeAreaInsets
        let w = bounds.width
        let h = bounds.height
        let minDim = min(w, h)
        let isPortraitOrFold = w < h * 1.15
        let baseUnit = max(46.0, min(68.0, minDim * (isPortraitOrFold ? 0.135 : 0.15))) * controlScale

        // Top translucent bar
        let topY = max(safe.top + 8, 12)
        let pillH: CGFloat = 32
        let sidePad = max(safe.left, safe.right, 14)

        menuBtn.frame = CGRect(x: sidePad, y: topY, width: 76, height: pillH)
        camLockTopBtn.frame = CGRect(x: menuBtn.frame.maxX + 8, y: topY, width: 84, height: pillH)
        rShiftTopBtn.frame = CGRect(x: camLockTopBtn.frame.maxX + 8, y: topY, width: 76, height: pillH)

        settingsBtn.frame = CGRect(x: w - sidePad - 36, y: topY, width: 36, height: pillH)
        fpsBadge.frame = CGRect(x: settingsBtn.frame.minX - 72, y: topY, width: 64, height: pillH)
        fpsBadge.layer.cornerRadius = pillH * 0.5

        cstickHint.frame = CGRect(x: w * 0.25, y: topY + pillH + 6, width: w * 0.5, height: 14)

        let bottomY = h - max(safe.bottom + 14, 18)

        // Lower-left: Virtual Analog Stick + L/CAM + optional D-Pad
        stickRadius = baseUnit * 0.92
        let stickX = max(safe.left + 18, 22) + stickRadius
        let stickY = bottomY - stickRadius - (isPortraitOrFold ? 10 : 4)
        stickCenter = CGPoint(x: stickX, y: stickY)
        stickBase.frame = CGRect(x: stickX - stickRadius, y: stickY - stickRadius, width: stickRadius * 2, height: stickRadius * 2)
        stickBase.layer.cornerRadius = stickRadius
        let ringR = stickRadius * 0.62
        stickRing.frame = CGRect(x: stickX - ringR, y: stickY - ringR, width: ringR * 2, height: ringR * 2)
        stickRing.layer.cornerRadius = ringR
        updateStickKnob()

        // L / CAM trigger above left stick
        let trigW = baseUnit * 1.15
        let trigH = baseUnit * 0.64
        lBtn.frame = CGRect(x: stickX - trigW * 0.5, y: stickBase.frame.minY - trigH - 12, width: trigW, height: trigH)

        // D-Pad beside stick (or slightly inboard)
        let dBtnSz = baseUnit * 0.52
        let dCenterX = stickBase.frame.maxX + dBtnSz * 1.35 + 8
        let dCenterY = bottomY - dBtnSz * 1.45
        dpadUp.frame = CGRect(x: dCenterX - dBtnSz * 0.5, y: dCenterY - dBtnSz * 1.45, width: dBtnSz, height: dBtnSz)
        dpadDown.frame = CGRect(x: dCenterX - dBtnSz * 0.5, y: dCenterY + dBtnSz * 0.45, width: dBtnSz, height: dBtnSz)
        dpadLeft.frame = CGRect(x: dCenterX - dBtnSz * 1.45, y: dCenterY - dBtnSz * 0.5, width: dBtnSz, height: dBtnSz)
        dpadRight.frame = CGRect(x: dCenterX + dBtnSz * 0.45, y: dCenterY - dBtnSz * 0.5, width: dBtnSz, height: dBtnSz)

        // Lower-right: GameCube / PSO Action Cluster (A center, B lower-left, X upper-right, Y upper-left, R & Z above)
        let rightEdge = w - max(safe.right + 18, 22)
        let aSize = baseUnit * 1.18
        let bSize = baseUnit * 0.88
        let xySize = baseUnit * 0.82

        let aCenter = CGPoint(x: rightEdge - aSize * 0.92, y: bottomY - aSize * 0.92)
        aBtn.frame = CGRect(x: aCenter.x - aSize * 0.5, y: aCenter.y - aSize * 0.5, width: aSize, height: aSize)

        let bCenter = CGPoint(x: aCenter.x - aSize * 0.88, y: aCenter.y + aSize * 0.24)
        bBtn.frame = CGRect(x: bCenter.x - bSize * 0.5, y: bCenter.y - bSize * 0.5, width: bSize, height: bSize)

        let xCenter = CGPoint(x: aCenter.x + aSize * 0.62, y: aCenter.y - aSize * 0.72)
        xBtn.frame = CGRect(x: xCenter.x - xySize * 0.5, y: xCenter.y - xySize * 0.5, width: xySize, height: xySize)

        let yCenter = CGPoint(x: aCenter.x - aSize * 0.45, y: aCenter.y - aSize * 0.92)
        yBtn.frame = CGRect(x: yCenter.x - xySize * 0.5, y: yCenter.y - xySize * 0.5, width: xySize, height: xySize)

        // R (Palette Shift 4-6) & Z (Map) tucked ergonomically above X/Y
        rBtn.frame = CGRect(x: rightEdge - trigW, y: xBtn.frame.minY - trigH - 12, width: trigW, height: trigH)
        let zW = baseUnit * 0.95
        zBtn.frame = CGRect(x: rBtn.frame.minX - zW - 10, y: rBtn.frame.minY, width: zW, height: trigH)
    }

    private func updateStickKnob() {
        let knobR = stickRadius * 0.44
        let kx = stickCenter.x + stickVec.x * (stickRadius * 0.78)
        let ky = stickCenter.y + stickVec.y * (stickRadius * 0.78)
        stickKnob.frame = CGRect(x: kx - knobR, y: ky - knobR, width: knobR * 2, height: knobR * 2)
        stickKnob.layer.cornerRadius = knobR
    }

    private func hitTarget(at pt: CGPoint) -> ControlTarget {
        if settingsBtn.frame.insetBy(dx: -8, dy: -8).contains(pt) { return .openSettings }
        if camLockTopBtn.frame.insetBy(dx: -6, dy: -6).contains(pt) { return .toggleCamLock }
        if rShiftTopBtn.frame.insetBy(dx: -6, dy: -6).contains(pt) { return .toggleRShift }
        if menuBtn.frame.insetBy(dx: -6, dy: -6).contains(pt) {
            return .button(menuBtn.bit, isTriggerL: false, isTriggerR: false)
        }

        // Action cluster & shoulders
        let buttonList: [(ButtonVisual, Bool, Bool)] = [
            (aBtn, false, false), (bBtn, false, false), (xBtn, false, false), (yBtn, false, false),
            (rBtn, false, true), (zBtn, false, false), (lBtn, true, false),
        ]
        for (btn, isL, isR) in buttonList {
            if btn.frame.insetBy(dx: -8, dy: -8).contains(pt) {
                return .button(btn.bit, isTriggerL: isL, isTriggerR: isR)
            }
        }
        if showDPad {
            for d in [dpadUp, dpadDown, dpadLeft, dpadRight] {
                if d.frame.insetBy(dx: -6, dy: -6).contains(pt) {
                    return .button(d.bit, isTriggerL: false, isTriggerR: false)
                }
            }
        }

        // Left movement zone (stick)
        let stickDist = hypot(pt.x - stickCenter.x, pt.y - stickCenter.y)
        if stickDist <= stickRadius * 1.45 || (pt.x < bounds.width * 0.38 && pt.y > bounds.height * 0.45) {
            return .stick
        }

        // Open viewport drag -> virtual C-stick camera orbit
        return .cstickDrag(origin: pt)
    }

    override func touchesBegan(_ touches: Set<UITouch>, with event: UIEvent?) {
        for touch in touches {
            let pt = touch.location(in: self)
            let target = hitTarget(at: pt)
            let id = ObjectIdentifier(touch)
            activeTouches[id] = target

            switch target {
            case .stick:
                updateStick(to: pt)
                if hapticsEnabled { lightHaptic.impactOccurred() }
            case .cstickDrag:
                cstickVec = .zero
            case .button(_, let isL, let isR):
                if hapticsEnabled {
                    if isL || isR { mediumHaptic.impactOccurred() }
                    else { lightHaptic.impactOccurred() }
                }
            case .toggleCamLock:
                camLocked.toggle()
                if hapticsEnabled { mediumHaptic.impactOccurred() }
            case .toggleRShift:
                rShiftLocked.toggle()
                if hapticsEnabled { mediumHaptic.impactOccurred() }
            case .openSettings:
                if hapticsEnabled { lightHaptic.impactOccurred() }
                onOpenSettings?()
            }
        }
        recomputeAndEmit()
    }

    override func touchesMoved(_ touches: Set<UITouch>, with event: UIEvent?) {
        var changed = false
        for touch in touches {
            let id = ObjectIdentifier(touch)
            guard let target = activeTouches[id] else { continue }
            let pt = touch.location(in: self)
            switch target {
            case .stick:
                updateStick(to: pt)
                changed = true
            case .cstickDrag(let origin):
                let dx = pt.x - origin.x
                let dy = pt.y - origin.y
                let maxSpan: CGFloat = 70
                let len = hypot(dx, dy)
                if len < 4 {
                    cstickVec = .zero
                } else {
                    let cl = min(1.0, len / maxSpan)
                    cstickVec = CGPoint(x: (dx / len) * cl, y: (dy / len) * cl)
                }
                changed = true
            default:
                break
            }
        }
        if changed { recomputeAndEmit() }
    }

    override func touchesEnded(_ touches: Set<UITouch>, with event: UIEvent?) {
        endTouches(touches)
    }

    override func touchesCancelled(_ touches: Set<UITouch>, with event: UIEvent?) {
        endTouches(touches)
    }

    private func endTouches(_ touches: Set<UITouch>) {
        for touch in touches {
            let id = ObjectIdentifier(touch)
            guard let target = activeTouches.removeValue(forKey: id) else { continue }
            switch target {
            case .stick:
                stickVec = .zero
                updateStickKnob()
            case .cstickDrag:
                cstickVec = .zero
            default:
                break
            }
        }
        recomputeAndEmit()
    }

    private func updateStick(to pt: CGPoint) {
        let dx = pt.x - stickCenter.x
        let dy = pt.y - stickCenter.y
        let len = hypot(dx, dy)
        if len < 2 {
            stickVec = .zero
        } else {
            let clamped = min(1.0, len / stickRadius)
            stickVec = CGPoint(x: (dx / len) * clamped, y: (dy / len) * clamped)
        }
        updateStickKnob()
    }

    private func recomputeAndEmit() {
        var buttons: UInt16 = 0
        var trigL: UInt8 = 0
        var trigR: UInt8 = 0

        for b in allButtons where b.bit != 0 {
            b.isPressed = false
        }

        for target in activeTouches.values {
            if case .button(let bit, let isL, let isR) = target {
                buttons |= bit
                if isL { trigL = 255 }
                if isR { trigR = 255 }
                for b in allButtons where b.bit == bit {
                    b.isPressed = true
                }
            }
        }

        if camLocked {
            buttons |= UInt16(PSO_PAD_L)
            trigL = 255
        }
        if rShiftLocked {
            buttons |= UInt16(PSO_PAD_R)
            trigR = 255
        }

        // GameCube Y axis is +127 UP, -127 DOWN (opposite UIKit Y)
        let sx = UInt8(max(0, min(255, Int((128.0 + stickVec.x * 127.0).rounded()))))
        let sy = UInt8(max(0, min(255, Int((128.0 - stickVec.y * 127.0).rounded()))))
        let cx = UInt8(max(0, min(255, Int((128.0 + cstickVec.x * 127.0).rounded()))))
        let cy = UInt8(max(0, min(255, Int((128.0 - cstickVec.y * 127.0).rounded()))))

        onInputChanged?(PSOPadInputState(
            buttons: buttons,
            stickX: sx,
            stickY: sy,
            cstickX: cx,
            cstickY: cy,
            trigL: trigL,
            trigR: trigR
        ))
    }
}

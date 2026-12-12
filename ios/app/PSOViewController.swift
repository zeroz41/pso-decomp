import GameController
import UIKit
import UniformTypeIdentifiers

final class PSOViewController: UIViewController, UIDocumentPickerDelegate {
    private static weak var activeInstance: PSOViewController?
    private let metalView = PSOMetalView()
    private let touchOverlay = PSOTouchOverlayView()
    private var emptyStateView: UIView?

    private var touchPad = PSOPadInputState()
    private var activeGamepad: GCController?
    private var statsTimer: Timer?
    private var bootStarted = false
    private var aspectMode = 0 // 0 = Full-Screen Adaptive, 1 = Stretch, 2 = 4:3

    override var prefersStatusBarHidden: Bool { true }
    override var prefersHomeIndicatorAutoHidden: Bool { true }
    override var preferredScreenEdgesDeferringSystemGestures: UIRectEdge { .all }
    override var supportedInterfaceOrientations: UIInterfaceOrientationMask { .all }

    override func viewDidLoad() {
        super.viewDidLoad()
        PSOViewController.activeInstance = self
        pso_ios_set_reset_callback { kind, code in
            DispatchQueue.main.async {
                PSOViewController.activeInstance?.handleGuestReset(kind: kind, code: code)
            }
        }
        view.backgroundColor = .black

        metalView.frame = view.bounds
        metalView.autoresizingMask = [.flexibleWidth, .flexibleHeight]
        metalView.onDrawableResize = { pw, ph in
            pso_ios_resize(Int32(pw), Int32(ph))
        }
        view.addSubview(metalView)

        touchOverlay.frame = view.bounds
        touchOverlay.autoresizingMask = [.flexibleWidth, .flexibleHeight]
        touchOverlay.onInputChanged = { [weak self] pad in
            self?.touchPad = pad
            self?.pushCombinedPadState()
        }
        touchOverlay.onOpenSettings = { [weak self] in
            self?.presentSettingsSheet()
        }
        view.addSubview(touchOverlay)

        setupGameControllers()
        setupLifecycleObservers()

        statsTimer = Timer.scheduledTimer(withTimeInterval: 0.4, repeats: true) { [weak self] _ in
            guard let self else { return }
            var frames: UInt32 = 0
            var fps: Float = 0
            pso_ios_get_stats(&frames, &fps)
            self.touchOverlay.updateStats(frames: frames, fps: fps)
            self.pushCombinedPadState()
        }
    }

    override func viewDidAppear(_ animated: Bool) {
        super.viewDidAppear(animated)
        tryStartGame()
    }

    private func tryStartGame() {
        guard !bootStarted else { return }
        let isoPtr = pso_ios_find_iso()
        let isoPath = isoPtr.map { String(cString: $0) } ?? ""
        if isoPath.isEmpty {
            showMissingIsoPrompt()
            return
        }
        emptyStateView?.removeFromSuperview()
        emptyStateView = nil

        let (pw, ph) = metalView.currentPixelSize
        bootStarted = pso_ios_start(isoPath, metalView.metalLayer, Int32(pw), Int32(ph))
    }

    private func showMissingIsoPrompt() {
        guard emptyStateView == nil else { return }
        let card = UIView()
        card.backgroundColor = UIColor(white: 0.1, alpha: 0.92)
        card.layer.cornerRadius = 16
        card.layer.borderWidth = 1
        card.layer.borderColor = UIColor.cyan.withAlphaComponent(0.5).cgColor
        card.translatesAutoresizingMaskIntoConstraints = false

        let title = UILabel()
        title.text = "Phantasy Star Online Episode I & II Plus"
        title.font = .systemFont(ofSize: 18, weight: .bold)
        title.textColor = .white
        title.textAlignment = .center
        title.numberOfLines = 0

        let body = UILabel()
        body.text = "Copy your GPOE8P .ciso or .iso disc image into Files -> PSO iOS, or import it now."
        body.font = .systemFont(ofSize: 14)
        body.textColor = UIColor(white: 0.82, alpha: 1)
        body.textAlignment = .center
        body.numberOfLines = 0

        let btn = UIButton(type: .system)
        btn.setTitle("Import Disc Image (.ciso / .iso)", for: .normal)
        btn.titleLabel?.font = .systemFont(ofSize: 15, weight: .semibold)
        btn.backgroundColor = UIColor.systemCyan.withAlphaComponent(0.28)
        btn.tintColor = .white
        btn.layer.cornerRadius = 10
        btn.addTarget(self, action: #selector(pickIsoFile), for: .touchUpInside)

        let stack = UIStackView(arrangedSubviews: [title, body, btn])
        stack.axis = .vertical
        stack.spacing = 14
        stack.translatesAutoresizingMaskIntoConstraints = false
        card.addSubview(stack)
        view.addSubview(card)

        NSLayoutConstraint.activate([
            card.centerXAnchor.constraint(equalTo: view.centerXAnchor),
            card.centerYAnchor.constraint(equalTo: view.centerYAnchor),
            card.widthAnchor.constraint(lessThanOrEqualToConstant: 360),
            card.leadingAnchor.constraint(greaterThanOrEqualTo: view.leadingAnchor, constant: 24),
            stack.topAnchor.constraint(equalTo: card.topAnchor, constant: 22),
            stack.bottomAnchor.constraint(equalTo: card.bottomAnchor, constant: -22),
            stack.leadingAnchor.constraint(equalTo: card.leadingAnchor, constant: 20),
            stack.trailingAnchor.constraint(equalTo: card.trailingAnchor, constant: -20),
            btn.heightAnchor.constraint(equalToConstant: 44),
        ])
        emptyStateView = card
    }

    @objc private func pickIsoFile() {
        let picker = UIDocumentPickerViewController(forOpeningContentTypes: [.data, .item], asCopy: true)
        picker.delegate = self
        present(picker, animated: true)
    }

    func documentPicker(_ controller: UIDocumentPickerViewController, didPickDocumentsAt urls: [URL]) {
        guard let src = urls.first, let docsPtr = pso_ios_documents_dir() else { return }
        let docs = URL(fileURLWithPath: String(cString: docsPtr), isDirectory: true)
        let dst = docs.appendingPathComponent(src.lastPathComponent)
        try? FileManager.default.removeItem(at: dst)
        try? FileManager.default.copyItem(at: src, to: dst)
        tryStartGame()
    }

    private func setupGameControllers() {
        NotificationCenter.default.addObserver(
            forName: .GCControllerDidConnect, object: nil, queue: .main
        ) { [weak self] _ in
            self?.activeGamepad = GCController.controllers().first
        }
        NotificationCenter.default.addObserver(
            forName: .GCControllerDidDisconnect, object: nil, queue: .main
        ) { [weak self] _ in
            self?.activeGamepad = GCController.controllers().first
        }
        activeGamepad = GCController.controllers().first
    }

    private func setupLifecycleObservers() {
        NotificationCenter.default.addObserver(
            forName: UIApplication.willResignActiveNotification, object: nil, queue: .main
        ) { _ in
            pso_ios_set_paused(true)
        }
        NotificationCenter.default.addObserver(
            forName: UIApplication.didEnterBackgroundNotification, object: nil, queue: .main
        ) { _ in
            pso_ios_set_paused(true)
        }
        NotificationCenter.default.addObserver(
            forName: UIApplication.didBecomeActiveNotification, object: nil, queue: .main
        ) { _ in
            pso_ios_set_paused(false)
        }
    }

    private func pushCombinedPadState() {
        var buttons = touchPad.buttons
        var sx = touchPad.stickX
        var sy = touchPad.stickY
        var cx = touchPad.cstickX
        var cy = touchPad.cstickY
        var tl = touchPad.trigL
        var tr = touchPad.trigR

        if let gp = activeGamepad?.extendedGamepad {
            if gp.buttonA.isPressed { buttons |= UInt16(PSO_PAD_A) }
            if gp.buttonB.isPressed { buttons |= UInt16(PSO_PAD_B) }
            if gp.buttonX.isPressed { buttons |= UInt16(PSO_PAD_X) }
            if gp.buttonY.isPressed { buttons |= UInt16(PSO_PAD_Y) }
            if gp.leftShoulder.isPressed { buttons |= UInt16(PSO_PAD_L); tl = 255 }
            if gp.rightShoulder.isPressed { buttons |= UInt16(PSO_PAD_R); tr = 255 }
            if gp.leftTrigger.value > 0.35 { buttons |= UInt16(PSO_PAD_L) }
            if gp.rightTrigger.value > 0.35 { buttons |= UInt16(PSO_PAD_R) }
            tl = max(tl, UInt8(min(255, Int(gp.leftTrigger.value * 255))))
            tr = max(tr, UInt8(min(255, Int(gp.rightTrigger.value * 255))))
            if gp.buttonMenu.isPressed { buttons |= UInt16(PSO_PAD_START) }
            if gp.buttonOptions?.isPressed == true { buttons |= UInt16(PSO_PAD_Z) }
            if gp.dpad.up.isPressed { buttons |= UInt16(PSO_PAD_UP) }
            if gp.dpad.down.isPressed { buttons |= UInt16(PSO_PAD_DOWN) }
            if gp.dpad.left.isPressed { buttons |= UInt16(PSO_PAD_LEFT) }
            if gp.dpad.right.isPressed { buttons |= UInt16(PSO_PAD_RIGHT) }

            let lx = gp.leftThumbstick.xAxis.value
            let ly = gp.leftThumbstick.yAxis.value
            if abs(lx) > 0.08 || abs(ly) > 0.08 {
                sx = UInt8(max(0, min(255, Int((128.0 + lx * 127.0).rounded()))))
                sy = UInt8(max(0, min(255, Int((128.0 + ly * 127.0).rounded()))))
            }
            let rx = gp.rightThumbstick.xAxis.value
            let ry = gp.rightThumbstick.yAxis.value
            if abs(rx) > 0.08 || abs(ry) > 0.08 {
                cx = UInt8(max(0, min(255, Int((128.0 + rx * 127.0).rounded()))))
                cy = UInt8(max(0, min(255, Int((128.0 + ry * 127.0).rounded()))))
            }
        }

        pso_ios_set_pad(buttons, sx, sy, cx, cy, tl, tr)
    }

    private func presentSettingsSheet() {
        let alert = UIAlertController(title: "PSO iOS Controls & Display", message: nil, preferredStyle: .actionSheet)
        let aspectNames = ["Full-Screen Adaptive (Default)", "Full-Screen Stretch", "Classic 4:3"]
        for (idx, name) in aspectNames.enumerated() {
            let prefix = idx == aspectMode ? "✓ " : ""
            alert.addAction(UIAlertAction(title: prefix + name, style: .default) { [weak self] _ in
                self?.aspectMode = idx
                pso_ios_set_aspect_mode(Int32(idx))
            })
        }
        alert.addAction(UIAlertAction(title: touchOverlay.showDPad ? "Hide D-Pad" : "Show D-Pad", style: .default) { [weak self] _ in
            self?.touchOverlay.showDPad.toggle()
        })
        alert.addAction(UIAlertAction(title: touchOverlay.hapticsEnabled ? "Disable Haptics" : "Enable Haptics", style: .default) { [weak self] _ in
            self?.touchOverlay.hapticsEnabled.toggle()
        })
        alert.addAction(UIAlertAction(title: "Opacity: Low (40%)", style: .default) { [weak self] _ in
            self?.touchOverlay.overlayOpacity = 0.40
        })
        alert.addAction(UIAlertAction(title: "Opacity: Default (72%)", style: .default) { [weak self] _ in
            self?.touchOverlay.overlayOpacity = 0.72
        })
        alert.addAction(UIAlertAction(title: "Close", style: .cancel))

        if let pop = alert.popoverPresentationController {
            pop.sourceView = view
            pop.sourceRect = CGRect(x: view.bounds.width - 40, y: 40, width: 1, height: 1)
        }
        present(alert, animated: true)
    }

    private func handleGuestReset(kind: UInt32, code: UInt32) {
        let alert = UIAlertController(
            title: "GameCube Reset",
            message: "Phantasy Star Online requested a console reset (for example, License Declined or Quit Game). Tap Exit App and reopen PSO iOS to restart.",
            preferredStyle: .alert
        )
        alert.addAction(UIAlertAction(title: "Exit App", style: .destructive) { _ in
            pso_ios_confirm_exit()
        })
        present(alert, animated: true)
    }
}

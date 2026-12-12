#include "PSOBridge.h"

#include "runtime.h"
#include "platform.h"
#include "input_script.h"
#include "hw/pad.h"
#include "gx/render.h"
#include "gx/render_gl.h"

#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <QuartzCore/QuartzCore.h>
#include <os/log.h>

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <pthread.h>
#include <string>
#include <unistd.h>

uint32_t boot_load(const char *iso_path);
bool audio_open();

namespace {

std::string docs_dir() {
    NSArray *dirs = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
    return dirs.count ? std::string([dirs[0] UTF8String]) : std::string("/tmp");
}

FILE *g_log_file = nullptr;
void *log_pump(void *arg) {
    const int fd = (int)(intptr_t)arg;
    static os_log_t log = os_log_create("com.psodecomp.psoios", "game");
    char buf[1024];
    std::string line;
    ssize_t n;
    while ((n = read(fd, buf, sizeof(buf))) > 0) {
        if (g_log_file) {
            fwrite(buf, 1, (size_t)n, g_log_file);
            fflush(g_log_file);
        }
        for (ssize_t i = 0; i < n; i++) {
            if (buf[i] == '\n') {
                os_log(log, "%{public}s", line.c_str());
                line.clear();
            } else {
                line += buf[i];
            }
        }
    }
    return nullptr;
}

void start_log(const std::string &dir) {
    static bool started = false;
    if (started) return;
    started = true;
    g_log_file = fopen((dir + "/log.txt").c_str(), "w");
    int fds[2];
    if (pipe(fds) != 0) return;
    dup2(fds[1], STDOUT_FILENO);
    dup2(fds[1], STDERR_FILENO);
    setvbuf(stdout, nullptr, _IOLBF, 0);
    setvbuf(stderr, nullptr, _IONBF, 0);
    pthread_t t;
    pthread_create(&t, nullptr, log_pump, (void *)(intptr_t)fds[0]);
    pthread_detach(t);
}

std::atomic<bool> g_started{false};
std::atomic<bool> g_paused{false};
std::atomic<bool> g_needs_resize{false};
std::atomic<int> g_pending_w{0}, g_pending_h{0};
std::atomic<uint32_t> g_frames_presented{0};
std::atomic<float> g_current_fps{0.0f};

std::mutex g_pad_mutex;
std::mutex g_render_exec_mutex;
PadState g_pad_state;

CAMetalLayer *g_layer = nil;
std::string g_iso_path;
PSOResetCallback g_reset_callback = nullptr;
dispatch_semaphore_t g_reset_sem = nil;

void on_ios_fault(const void *addr, int sig) {
    const uintptr_t uaddr = (uintptr_t)addr;
    const uintptr_t ubase = (uintptr_t)g_mem;
    if (g_mem && uaddr >= ubase && uaddr - ubase < 0x100000000ULL) {
        fprintf(stderr, "[ios] FAULT sig=%d host=%p guest=0x%08llX\n",
                sig, addr, (unsigned long long)(uaddr - ubase));
    } else {
        fprintf(stderr, "[ios] FAULT sig=%d addr=%p\n", sig, addr);
    }
    plat_backtrace_print();
    fflush(stderr);
    if (g_log_file) fflush(g_log_file);
    signal(sig, SIG_DFL);
    raise(sig);
}

void *render_thread_main(void *) {
    @autoreleasepool {
        plat_thread_role(ThreadRole::RenderMain, "PSO Render");

        if (const char *l = getenv("GCN_LOG")) log_enable_list(l);
        input_script_init();

        const int initW = g_pending_w.load();
        const int initH = g_pending_h.load();
        gx::render_set_metal_layer((__bridge void *)g_layer);
        gx::render_set_window_size(initW, initH);
        gx::render_set_aspect_mode(0);  // Full-Screen Adaptive Widescreen by default

        const std::string dir = docs_dir();
        static std::string save_dir = dir;
        g_save_dir = save_dir.c_str();

        gx::render_init(2);

        mem_init();
        plat_install_crash_handlers(nullptr, on_ios_fault);
        timing_init();
        if (!audio_open()) {
            fprintf(stderr, "[ios] audio unavailable; continuing without sound\n");
        }

        set_reset_handler([](uint32_t kind, uint32_t code) {
            fprintf(stderr, "[ios] guest requested console reset (kind=%u, code=%u)\n", kind, code);
            fflush(stderr);
            if (g_log_file) fflush(g_log_file);
            usleep(50000);
            if (g_reset_callback && getenv("GCN_INPUT") == nullptr) {
                g_reset_sem = dispatch_semaphore_create(0);
                g_reset_callback(kind, code);
                dispatch_semaphore_wait(g_reset_sem, DISPATCH_TIME_FOREVER);
            }
        });

        uint32_t entry = boot_load(g_iso_path.c_str());
        threads_start_boot(entry);
        fprintf(stderr, "[ios] PSO guest started on Metal (entry=0x%08X, window=%dx%d)\n", entry, initW, initH);

        auto fps_t0 = std::chrono::steady_clock::now();
        uint32_t fps_frames = 0;

        for (;;) {
            if (g_paused.load(std::memory_order_acquire)) {
                usleep(16000);
                continue;
            }
            if (g_needs_resize.exchange(false)) {
                gx::render_set_window_size(g_pending_w.load(), g_pending_h.load());
            }

            {
                std::lock_guard<std::mutex> lk(g_pad_mutex);
                PadState pad = g_pad_state;
                input_script_apply(pad);
                pad_set_state(0, pad);
            }

            auto batch = gx::take_batch(16);
            if (!batch) continue;

            bool presented = false;
            {
                std::lock_guard<std::mutex> lk(g_render_exec_mutex);
                if (!g_paused.load(std::memory_order_acquire)) {
                    presented = gx::render_execute(*batch);
                }
            }
            if (presented) {
                uint32_t total = ++g_frames_presented;
                fps_frames++;
                auto now = std::chrono::steady_clock::now();
                double dt = std::chrono::duration<double>(now - fps_t0).count();
                if (dt >= 0.5) {
                    g_current_fps.store((float)(fps_frames / dt), std::memory_order_relaxed);
                    fps_frames = 0;
                    fps_t0 = now;
                }
                if (total == 1 || total % 120 == 0) {
                    fprintf(stderr, "[ios] presented Metal frame %u (%.1f fps)\n", total, g_current_fps.load());
                }
            }
        }
    }
    return nullptr;
}

}  // namespace

extern "C" {

const char *pso_ios_documents_dir(void) {
    static std::string dir = docs_dir();
    return dir.c_str();
}

const char *pso_ios_find_iso(void) {
    static std::string found;
    NSString *envPath = NSProcessInfo.processInfo.environment[@"PSO_ISO_PATH"];
    if (envPath.length > 0 && [[NSFileManager defaultManager] isReadableFileAtPath:envPath]) {
        found = [envPath UTF8String];
        return found.c_str();
    }
    const std::string dir = docs_dir();
    found = plat_find_file(dir.c_str(), ".ciso");
    if (found.empty()) found = plat_find_file(dir.c_str(), ".iso");
    if (!found.empty()) return found.c_str();

    NSString *bundlePath = [[NSBundle mainBundle] resourcePath];
    if (bundlePath.length > 0) {
        std::string bdir([bundlePath UTF8String]);
        found = plat_find_file(bdir.c_str(), ".ciso");
        if (found.empty()) found = plat_find_file(bdir.c_str(), ".iso");
        if (!found.empty()) return found.c_str();
    }
    return "";
}

bool pso_ios_start(const char *isoPath, CAMetalLayer *layer, int pixelWidth, int pixelHeight) {
    if (g_started.exchange(true)) return true;
    const std::string dir = docs_dir();
    start_log(dir);
    fprintf(stderr, "[ios] pso_ios_start iso=%s size=%dx%d docs=%s\n",
            isoPath ? isoPath : "(null)", pixelWidth, pixelHeight, dir.c_str());

    if (!isoPath || !*isoPath || !layer) {
        g_started = false;
        return false;
    }

    g_iso_path = isoPath;
    g_layer = layer;
    g_pending_w = pixelWidth > 0 ? pixelWidth : 640;
    g_pending_h = pixelHeight > 0 ? pixelHeight : 480;

    {
        std::lock_guard<std::mutex> lk(g_pad_mutex);
        g_pad_state = PadState{};
        g_pad_state.connected = true;
    }

    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setstacksize(&attr, 4 * 1024 * 1024);
    pthread_t th;
    int rc = pthread_create(&th, &attr, render_thread_main, nullptr);
    pthread_attr_destroy(&attr);
    if (rc == 0) {
        pthread_detach(th);
        return true;
    }
    g_started = false;
    return false;
}

void pso_ios_resize(int pixelWidth, int pixelHeight) {
    if (pixelWidth <= 0 || pixelHeight <= 0) return;
    g_pending_w.store(pixelWidth, std::memory_order_relaxed);
    g_pending_h.store(pixelHeight, std::memory_order_relaxed);
    g_needs_resize.store(true, std::memory_order_release);
}

void pso_ios_set_pad(uint16_t buttons, uint8_t stickX, uint8_t stickY,
                     uint8_t cstickX, uint8_t cstickY, uint8_t trigL, uint8_t trigR) {
    std::lock_guard<std::mutex> lk(g_pad_mutex);
    g_pad_state.connected = true;
    g_pad_state.buttons = buttons;
    g_pad_state.stick_x = stickX;
    g_pad_state.stick_y = stickY;
    g_pad_state.cstick_x = cstickX;
    g_pad_state.cstick_y = cstickY;
    g_pad_state.trig_l = trigL;
    g_pad_state.trig_r = trigR;
}

void pso_ios_set_aspect_mode(int mode) {
    gx::render_set_aspect_mode(mode);
}

void pso_ios_get_stats(uint32_t *outFrames, float *outFps) {
    if (outFrames) *outFrames = g_frames_presented.load(std::memory_order_relaxed);
    if (outFps) *outFps = g_current_fps.load(std::memory_order_relaxed);
}

void pso_ios_set_reset_callback(PSOResetCallback callback) {
    g_reset_callback = callback;
}

void pso_ios_confirm_exit(void) {
    if (g_reset_sem) {
        dispatch_semaphore_signal(g_reset_sem);
    }
}

void pso_ios_set_paused(bool paused) {
    const bool prev = g_paused.exchange(paused, std::memory_order_acq_rel);
    if (paused && !prev && g_started.load(std::memory_order_acquire)) {
        std::lock_guard<std::mutex> lk(g_render_exec_mutex);
        gx::render_wait_idle();
    }
}

}  // extern "C"

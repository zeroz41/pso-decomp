#include "PSOBridge.h"

#include "runtime.h"
#include "platform.h"
#include "hw/pad.h"
#include "gx/render.h"
#include "gx/render_gl.h"
#include "gx/gl.h"

#import <Foundation/Foundation.h>
#import <OpenGLES/EAGL.h>
#import <OpenGLES/EAGLDrawable.h>
#import <QuartzCore/QuartzCore.h>
#include <os/log.h>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <dlfcn.h>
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

void *ios_gl_proc(const char *name) {
    return dlsym(RTLD_DEFAULT, name);
}

std::atomic<bool> g_started{false};
std::atomic<bool> g_needs_resize{false};
std::atomic<int> g_pending_w{0}, g_pending_h{0};
std::atomic<uint32_t> g_frames_presented{0};
std::atomic<float> g_current_fps{0.0f};

std::mutex g_pad_mutex;
PadState g_pad_state;

CAEAGLLayer *g_layer = nil;
EAGLContext *g_ctx = nil;
GLuint g_display_fbo = 0;
GLuint g_display_color_rb = 0;
std::string g_iso_path;

void allocate_drawable_storage(int fallbackW, int fallbackH) {
    glBindFramebuffer(GL_FRAMEBUFFER, g_display_fbo);
    glBindRenderbuffer(GL_RENDERBUFFER, g_display_color_rb);
    [g_ctx renderbufferStorage:GL_RENDERBUFFER fromDrawable:g_layer];
    GLint rw = 0, rh = 0;
    glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_WIDTH, &rw);
    glGetRenderbufferParameteriv(GL_RENDERBUFFER, GL_RENDERBUFFER_HEIGHT, &rh);
    if (rw <= 0) rw = fallbackW;
    if (rh <= 0) rh = fallbackH;
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_RENDERBUFFER, g_display_color_rb);
    GLenum st = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (st != GL_FRAMEBUFFER_COMPLETE) {
        fprintf(stderr, "[ios] display FBO incomplete: 0x%X (%dx%d)\n", st, rw, rh);
    } else {
        fprintf(stderr, "[ios] display surface %dx%d\n", rw, rh);
    }
    gx::render_set_window_size(rw, rh);
}

void *render_thread_main(void *) {
    @autoreleasepool {
        plat_thread_role(ThreadRole::RenderMain, "PSO Render");

        g_ctx = [[EAGLContext alloc] initWithAPI:kEAGLRenderingAPIOpenGLES3];
        if (!g_ctx || ![EAGLContext setCurrentContext:g_ctx]) {
            fprintf(stderr, "[ios] FATAL: failed to create EAGLContext OpenGL ES 3.0\n");
            return nullptr;
        }

        const int glver = gl_load_with(ios_gl_proc);
        fprintf(stderr, "[ios] GL loaded version=%d (min=%d) %s / %s\n",
                glver, GCN_GL_VERSION_MIN,
                (const char *)glGetString(GL_VERSION),
                (const char *)glGetString(GL_RENDERER));

        glGenFramebuffers(1, &g_display_fbo);
        glGenRenderbuffers(1, &g_display_color_rb);
        allocate_drawable_storage(g_pending_w.load(), g_pending_h.load());

        glBindFramebuffer(GL_FRAMEBUFFER, g_display_fbo);
        glClearColor(0.02f, 0.04f, 0.08f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glBindRenderbuffer(GL_RENDERBUFFER, g_display_color_rb);
        [g_ctx presentRenderbuffer:GL_RENDERBUFFER];

        const std::string dir = docs_dir();
        static std::string save_dir = dir;
        g_save_dir = save_dir.c_str();

        const char *glRenderer = (const char *)glGetString(GL_RENDERER);
        const int internalScale = (glRenderer && strstr(glRenderer, "Software")) ? 1 : 2;
        static std::string shader_cache = dir + "/shaders.bin";
        gx::render_set_shader_cache(shader_cache.c_str());
        gx::render_set_output_fbo(g_display_fbo);
        gx::render_set_aspect_mode(0);  // Full-Screen Adaptive Widescreen by default
        gx::render_init(internalScale);

        mem_init();
        timing_init();
        if (!audio_open()) {
            fprintf(stderr, "[ios] audio unavailable; continuing without sound\n");
        }

        uint32_t entry = boot_load(g_iso_path.c_str());
        threads_start_boot(entry);
        fprintf(stderr, "[ios] PSO guest started (entry=0x%08X)\n", entry);

        auto fps_t0 = std::chrono::steady_clock::now();
        uint32_t fps_frames = 0;

        for (;;) {
            if (g_needs_resize.exchange(false)) {
                allocate_drawable_storage(g_pending_w.load(), g_pending_h.load());
            }

            {
                std::lock_guard<std::mutex> lk(g_pad_mutex);
                pad_set_state(0, g_pad_state);
            }

            auto batch = gx::take_batch(16);
            if (!batch) continue;

            if (gx::render_execute(*batch)) {
                glBindRenderbuffer(GL_RENDERBUFFER, g_display_color_rb);
                [g_ctx presentRenderbuffer:GL_RENDERBUFFER];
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
                    fprintf(stderr, "[ios] presented frame %u (%.1f fps)\n", total, g_current_fps.load());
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

bool pso_ios_start(const char *isoPath, CAEAGLLayer *layer, int pixelWidth, int pixelHeight) {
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

}  // extern "C"

// Video Interface: retrace interrupts and framebuffer registers.
#include "../runtime.h"
#include "../gx/render.h"
#include <algorithm>
#include <atomic>
#include <unordered_map>
#include <vector>

static uint16_t g_vi[0x80];
static uint64_t g_frame_start;
static constexpr uint64_t FIELD_TICKS = (uint64_t)(TB_FREQ / 59.94);
std::atomic<uint32_t> g_vi_retrace_count{0};
std::atomic<uint32_t> g_vi_xfb_addr{0};

static void vi_update_irq() {
    bool any = false;
    for (int i = 0; i < 4; i++) {
        uint16_t hi = g_vi[(0x30 + 4 * i) >> 1];
        if ((hi & 0x8000) && (hi & 0x1000)) any = true;
    }
    pi_set_interrupt(INT_VI, any);
}

// Which field of an interlaced frame is being scanned out: 0 the first, 1 the second.
static int g_field;

static bool vi_progressive() { return (g_vi[0x02 >> 1] >> 2) & 1; }

static void vi_retrace() {
    g_frame_start = now_ticks();
    g_field = vi_progressive() ? 0 : g_field ^ 1;
    g_vi_retrace_count++;
    uint32_t tfbl = ((uint32_t)g_vi[0x1C >> 1] << 16) | g_vi[0x1E >> 1];
    uint32_t xfb_addr = (tfbl & 0x10000000) ? ((tfbl & 0xFFFFFF) << 5) : (tfbl & 0xFFFFFF);
    g_vi_xfb_addr = xfb_addr;
    // Raise display interrupts 0 and 1 if enabled.
    for (int i = 0; i < 2; i++) {
        uint16_t& hi = g_vi[(0x30 + 4 * i) >> 1];
        if (hi & 0x1000) hi |= 0x8000;
    }
    vi_update_irq();

    // Direct CPU XFB scanout fallback (used by movie players that pack YUYV into XFB RAM
    // via VISetNextFrameBuffer/VIFlush rather than GXCopyDisp).
    const uint32_t retrace = g_vi_retrace_count.load(std::memory_order_relaxed);
    const uint32_t last_gx = gx::g_last_gx_present_retrace.load(std::memory_order_relaxed);
    static std::unordered_map<uint32_t, uint64_t> g_xfb_sigs;
    static uint32_t g_last_xfb_gx_retrace = ~0u;
    static bool g_xfb_movie_active = false;
    constexpr uint32_t kW = 640, kH = 480;
    auto compute_xfb_sig = [&](uint32_t addr, bool& non_zero) -> uint64_t {
        non_zero = false;
        const uint32_t phys = addr & 0x01FFFFFFu;
        if (!addr || phys + kW * kH * 2u > RAM_SIZE) return 0;
        const uint8_t* src = phys_ptr(phys);
        uint64_t h = 14695981039346656037ULL;
        for (uint32_t off = 0; off < kW * kH * 2u; off += 2048u) {
            uint32_t w;
            memcpy(&w, src + off, 4);
            if (w != 0) non_zero = true;
            h ^= w;
            h *= 1099511628211ULL;
        }
        return h;
    };
    if (last_gx != g_last_xfb_gx_retrace) {
        bool dummy = false;
        if (g_xfb_movie_active) {
            g_xfb_movie_active = false;
            for (auto& kv : g_xfb_sigs) kv.second = compute_xfb_sig(kv.first, dummy);
        }
        if (xfb_addr != 0) g_xfb_sigs[xfb_addr] = compute_xfb_sig(xfb_addr, dummy);
        g_last_xfb_gx_retrace = last_gx;
    }
    const uint32_t disp_h = vi_display_height();
    const bool show_field = vi_progressive() || (g_field == 0);
    if (show_field && (retrace - last_gx) >= 6 && disp_h >= 240 && xfb_addr != 0) {
        const uint32_t phys = xfb_addr & 0x01FFFFFFu;
        if (phys + kW * kH * 2u <= RAM_SIZE) {
            bool non_zero = false;
            const uint64_t sig = compute_xfb_sig(xfb_addr, non_zero);
            auto it = g_xfb_sigs.find(xfb_addr);
            if (it == g_xfb_sigs.end()) {
                g_xfb_sigs[xfb_addr] = sig;
            } else if (non_zero && (g_xfb_movie_active || sig != it->second)) {
                g_xfb_movie_active = true;
                it->second = sig;
                const uint8_t* src = phys_ptr(phys);
                std::vector<uint32_t> rgba((size_t)kW * kH);
                uint32_t* dst = rgba.data();
                const uint32_t n_pairs = (kW * kH) / 2;
                for (uint32_t i = 0; i < n_pairs; i++) {
                    const uint8_t y0 = src[0];
                    const uint8_t u  = src[1];
                    const uint8_t y1 = src[2];
                    const uint8_t v  = src[3];
                    src += 4;
                    const int d = (int)u - 128;
                    const int e = (int)v - 128;
                    const int r_uv = 409 * e + 128;
                    const int g_uv = -100 * d - 208 * e + 128;
                    const int b_uv = 516 * d + 128;
                    auto clamp8 = [](int val) -> uint32_t {
                        return (uint32_t)(val < 0 ? 0 : (val > 255 ? 255 : val));
                    };
                    const int c0 = 298 * ((int)y0 - 16);
                    dst[0] = clamp8((c0 + r_uv) >> 8) | (clamp8((c0 + g_uv) >> 8) << 8) |
                             (clamp8((c0 + b_uv) >> 8) << 16) | 0xFF000000u;
                    const int c1 = 298 * ((int)y1 - 16);
                    dst[1] = clamp8((c1 + r_uv) >> 8) | (clamp8((c1 + g_uv) >> 8) << 8) |
                             (clamp8((c1 + b_uv) >> 8) << 16) | 0xFF000000u;
                    dst += 2;
                }
                const uint32_t xfb_cnt = gx::g_xfb_frames_submitted.load(std::memory_order_relaxed) + 1;
                if (xfb_cnt == 1 || (xfb_cnt % 60) == 0) {
                    fprintf(stderr, "[vi] XFB direct scanout frame #%u (addr=0x%08X)\n", xfb_cnt, xfb_addr);
                }
                gx::submit_xfb_frame(std::move(rgba), kW, kH);
            }
        }
    }

    event_schedule(g_frame_start + FIELD_TICKS, vi_retrace);
}

void vi_init() {
    event_schedule_in(FIELD_TICKS, vi_retrace);
}

// The lines the VI scans out: ACV per field, two fields unless progressive (DCR.NIN).
uint32_t vi_display_height() {
    uint32_t acv = (g_vi[0x00 >> 1] >> 4) & 0x3FF;
    return vi_progressive() ? acv : acv * 2;
}

// Where the beam is, as the VI counts it: (vertical << 16) | horizontal, both from 1. A
// line is two half-lines of HLW (HTR0) horizontal counts each, and a field is 525 half-lines
// (524 progressive). An interlaced frame counts its lines through both fields, 1..525, so
// the second field starts half way along line 263 -- where the SDK puts the display
// interrupt that marks it, and how VIGetNextField tells the fields apart. Counting each
// field from line 1 with the horizontal count fixed at 1 made every field the first, and
// a movie player that waits for the second to start never did.
static uint32_t beam_position() {
    uint32_t hlw = g_vi[0x06 >> 1] & 0x1FF;
    if (!hlw) hlw = 429;
    uint64_t per_field = (uint64_t)(vi_progressive() ? 524 : 525) * hlw;
    uint64_t t = std::min<uint64_t>(now_ticks() - g_frame_start, FIELD_TICKS - 1);
    uint64_t pos = g_field * per_field + t * per_field / FIELD_TICKS;
    return (uint32_t)((pos / (2 * hlw) + 1) << 16 | (pos % (2 * hlw) + 1));
}

uint16_t vi_read16(uint32_t off) {
    off &= 0xFF;
    switch (off) {
    case 0x2C: return (uint16_t)(beam_position() >> 16);  // DPV: vertical count, 1-based
    case 0x2E: return (uint16_t)beam_position();          // DPH: horizontal count, 1-based
    case 0x6E: return 0;  // DTV status: no component cable
    default: return g_vi[off >> 1];
    }
}

void vi_write16(uint32_t off, uint16_t v) {
    off &= 0xFF;
    if (getenv("GCN_VILOG") && off < 0x40 && g_vi[off >> 1] != v) fprintf(stderr, "[vi] reg %02X = %04X\n", off, v);
    g_vi[off >> 1] = v;
    if (off >= 0x30 && off < 0x40) vi_update_irq();
}

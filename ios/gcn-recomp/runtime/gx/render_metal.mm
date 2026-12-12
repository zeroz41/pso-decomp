// Native Metal back end for the GX pixel pipeline (iOS). Runs on the render thread.
#include "../runtime.h"
#include "render.h"
#include "render_gl.h"
#include "shadergen_metal.h"

#import <Foundation/Foundation.h>
#import <Metal/Metal.h>
#import <QuartzCore/CAMetalLayer.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <dispatch/dispatch.h>
#include <unordered_map>
#include <vector>

namespace gx {

bool g_cull_swap = false;
const char* g_dump_dir = nullptr;
int g_dump_every = 0;

static constexpr int EFB_W = 640, EFB_H = 528;
static constexpr int kVertexRing = 3;

static CAMetalLayer* g_metal_layer = nil;
static id<MTLDevice> g_device = nil;
static id<MTLCommandQueue> g_queue = nil;
static id<MTLCommandBuffer> g_last_cmd_buf = nil;
static dispatch_semaphore_t g_ring_sem = nil;
static int g_ring_idx = 0;

static std::atomic<int> g_win_w{640}, g_win_h{480};
static std::atomic<int> g_aspect_mode{0};  // 0 = Adaptive Widescreen, 1 = Stretch, 2 = Classic 4:3
static int g_scale = 2;
static uint32_t g_render_frame = 0;
static uint32_t g_present_count = 0;

static id<MTLTexture> g_efb_color = nil;
static id<MTLTexture> g_efb_depth = nil;
static id<MTLTexture> g_dummy_tex = nil;
static id<MTLSamplerState> g_dummy_sampler = nil;
static id<MTLSamplerState> g_linear_clamp_sampler = nil;
static id<MTLSamplerState> g_nearest_clamp_sampler = nil;

static id<MTLTexture> g_movie_tex = nil;
static uint32_t g_movie_w = 0, g_movie_h = 0;

static id<MTLBuffer> g_vbuf[kVertexRing] = {nil, nil, nil};
static size_t g_vbuf_cap[kVertexRing] = {};
static id<MTLBuffer> g_ibuf[kVertexRing] = {nil, nil, nil};
static size_t g_ibuf_cap[kVertexRing] = {};

static MTLVertexDescriptor* g_vdesc[9] = {};
static id<MTLFunction> g_vs_funcs[9] = {};
static id<MTLRenderPipelineState> g_copy_pipe = nil;
static id<MTLRenderPipelineState> g_blit_pipe = nil;
static id<MTLRenderPipelineState> g_clear_pipes[2][2] = {};
static id<MTLDepthStencilState> g_depth_disabled = nil;
static id<MTLDepthStencilState> g_clear_depth_write_state = nil;
static id<MTLDepthStencilState> g_clear_depth_nowrite_state = nil;

struct MtlTex {
    id<MTLTexture> tex = nil;
    uint32_t w = 0, h = 0, levels = 0;
    bool efb = false;
    bool depth = false;
    uint64_t hash = 0;
    uint32_t last_used = 0;
};

static std::unordered_map<uint32_t, MtlTex> g_textures;
static std::vector<uint32_t> g_dead_pending;
static std::unordered_map<uint32_t, id<MTLSamplerState>> g_samplers;
static std::unordered_map<ShaderKey, id<MTLFunction>, ShaderKeyHash> g_frag_funcs;

struct PipelineKey {
    ShaderKey shader;
    uint32_t blend_bits;
    uint8_t color_mask;
    uint8_t ntex;
    uint8_t _pad[2];
    bool operator==(const PipelineKey& o) const {
        return blend_bits == o.blend_bits && color_mask == o.color_mask &&
               ntex == o.ntex && shader == o.shader;
    }
};

struct PipelineKeyHash {
    size_t operator()(const PipelineKey& k) const {
        size_t h = ShaderKeyHash{}(k.shader);
        h = (h ^ k.blend_bits) * 1099511628211ull;
        h = (h ^ ((size_t)k.color_mask | ((size_t)k.ntex << 8))) * 1099511628211ull;
        return h;
    }
};

static std::unordered_map<PipelineKey, id<MTLRenderPipelineState>, PipelineKeyHash> g_pipelines;
static std::unordered_map<uint32_t, id<MTLDepthStencilState>> g_depth_states;

struct Xfb {
    uint32_t base = 0, stride = 0, h = 0;
    id<MTLTexture> tex = nil;
    std::vector<uint8_t> written;
    uint32_t written_rows = 0;
};
static std::vector<Xfb> g_xfbs;

static float g_zplane[4] = {};

static inline int32_t sx11(uint32_t v) { return (int32_t)(v << 21) >> 21; }

static float fog_float(uint32_t v) {
    uint32_t mant = v & 0x7FF, exp = (v >> 11) & 0xFF, sign = (v >> 19) & 1;
    uint32_t bits = (sign << 31) | (exp << 23) | (mant << 12);
    float f;
    memcpy(&f, &bits, 4);
    return f;
}

static float vp_far(const float* vp) { return std::min(vp[5], 16777215.0f); }

static void scissor_offset(const uint32_t* bp, int& xoff, int& yoff) {
    xoff = (int)(bp[0x59] & 0x3FF) * 2;
    yoff = (int)((bp[0x59] >> 10) & 0x3FF) * 2;
}

static id<MTLLibrary> compile_msl(const std::string& src, const char* label) {
    NSError* err = nil;
    NSString* nsSrc = [[NSString alloc] initWithBytes:src.data() length:src.size() encoding:NSUTF8StringEncoding];
    MTLCompileOptions* opts = [[MTLCompileOptions alloc] init];
    id<MTLLibrary> lib = [g_device newLibraryWithSource:nsSrc options:opts error:&err];
    if (!lib) {
        fprintf(stderr, "---- Metal compile failure (%s) ----\n%s\n", label, src.c_str());
        fatal("[metal] compile failed (%s): %s", label, err ? [[err localizedDescription] UTF8String] : "unknown");
    }
    return lib;
}

static void alloc_efb_targets() {
    MTLTextureDescriptor* cd = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                                  width:(NSUInteger)(EFB_W * g_scale)
                                                                                 height:(NSUInteger)(EFB_H * g_scale)
                                                                              mipmapped:NO];
    cd.usage = MTLTextureUsageRenderTarget | MTLTextureUsageShaderRead;
    cd.storageMode = MTLStorageModePrivate;
    g_efb_color = [g_device newTextureWithDescriptor:cd];

    MTLTextureDescriptor* dd = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatDepth32Float
                                                                                  width:(NSUInteger)(EFB_W * g_scale)
                                                                                 height:(NSUInteger)(EFB_H * g_scale)
                                                                              mipmapped:NO];
    dd.usage = MTLTextureUsageRenderTarget | MTLTextureUsageShaderRead;
    dd.storageMode = MTLStorageModePrivate;
    g_efb_depth = [g_device newTextureWithDescriptor:dd];

    id<MTLCommandBuffer> cb = [g_queue commandBuffer];
    MTLRenderPassDescriptor* rp = [MTLRenderPassDescriptor renderPassDescriptor];
    rp.colorAttachments[0].texture = g_efb_color;
    rp.colorAttachments[0].loadAction = MTLLoadActionClear;
    rp.colorAttachments[0].storeAction = MTLStoreActionStore;
    rp.colorAttachments[0].clearColor = MTLClearColorMake(0, 0, 0, 1);
    rp.depthAttachment.texture = g_efb_depth;
    rp.depthAttachment.loadAction = MTLLoadActionClear;
    rp.depthAttachment.storeAction = MTLStoreActionStore;
    rp.depthAttachment.clearDepth = 1.0;
    id<MTLRenderCommandEncoder> enc = [cb renderCommandEncoderWithDescriptor:rp];
    [enc endEncoding];
    [cb commit];
    [cb waitUntilCompleted];
}

void render_set_metal_layer(void* layer) {
    g_metal_layer = (__bridge CAMetalLayer*)layer;
}

void render_init(int internal_scale) {
    @autoreleasepool {
        g_scale = internal_scale < 1 ? 1 : (internal_scale > kMaxInternalScale ? kMaxInternalScale : internal_scale);
        g_device = g_metal_layer ? g_metal_layer.device : nil;
        if (!g_device) g_device = MTLCreateSystemDefaultDevice();
        if (!g_device) fatal("[metal] MTLCreateSystemDefaultDevice() returned nil");
        if (g_metal_layer && !g_metal_layer.device) g_metal_layer.device = g_device;

        fprintf(stderr, "[metal] device: %s (scale=%d)\n", [[g_device name] UTF8String], g_scale);
        g_dual_source = true;
        g_renderer_writes_back = true;

        g_queue = [g_device newCommandQueue];
        g_ring_sem = dispatch_semaphore_create(kVertexRing);

        // Compile 9 vertex functions (gx_vs_0 .. gx_vs_8) and build vertex descriptors.
        id<MTLLibrary> vsLib = compile_msl(gen_metal_vertex_shaders(), "gx_vs");
        for (uint32_t n = 0; n <= 8; n++) {
            char name[32];
            snprintf(name, sizeof(name), "gx_vs_%u", n);
            g_vs_funcs[n] = [vsLib newFunctionWithName:[NSString stringWithUTF8String:name]];
            if (!g_vs_funcs[n]) fatal("[metal] missing vertex function %s", name);

            MTLVertexDescriptor* vd = [[MTLVertexDescriptor alloc] init];
            const NSUInteger stride = (NSUInteger)packed_stride(n);
            vd.layouts[0].stride = stride;
            vd.layouts[0].stepFunction = MTLVertexStepFunctionPerVertex;

            vd.attributes[0].format = MTLVertexFormatFloat3;
            vd.attributes[0].offset = offsetof(GpuVertex, pos);
            vd.attributes[0].bufferIndex = 0;

            vd.attributes[1].format = MTLVertexFormatUChar4Normalized;
            vd.attributes[1].offset = offsetof(GpuVertex, col[0]);
            vd.attributes[1].bufferIndex = 0;

            vd.attributes[2].format = MTLVertexFormatUChar4Normalized;
            vd.attributes[2].offset = offsetof(GpuVertex, col[1]);
            vd.attributes[2].bufferIndex = 0;

            for (uint32_t i = 0; i < n; i++) {
                vd.attributes[3 + i].format = MTLVertexFormatFloat3;
                vd.attributes[3 + i].offset = offsetof(GpuVertex, tex) + i * 12;
                vd.attributes[3 + i].bufferIndex = 0;
            }
            g_vdesc[n] = vd;
        }

        // Utility pipelines: copy, blit, clear.
        id<MTLLibrary> utilLib = compile_msl(gen_metal_utility_shaders(), "gx_util");
        id<MTLFunction> quadVS = [utilLib newFunctionWithName:@"quad_vs"];
        id<MTLFunction> copyFS = [utilLib newFunctionWithName:@"copy_fs"];
        id<MTLFunction> blitFS = [utilLib newFunctionWithName:@"blit_fs"];
        id<MTLFunction> clearVS = [utilLib newFunctionWithName:@"clear_vs"];
        id<MTLFunction> clearFS = [utilLib newFunctionWithName:@"clear_fs"];

        NSError* err = nil;
        {
            MTLRenderPipelineDescriptor* pd = [[MTLRenderPipelineDescriptor alloc] init];
            pd.vertexFunction = quadVS;
            pd.fragmentFunction = copyFS;
            pd.colorAttachments[0].pixelFormat = MTLPixelFormatRGBA8Unorm;
            g_copy_pipe = [g_device newRenderPipelineStateWithDescriptor:pd error:&err];
            if (!g_copy_pipe) fatal("[metal] copy pipeline failed: %s", [[err localizedDescription] UTF8String]);
        }
        {
            MTLRenderPipelineDescriptor* pd = [[MTLRenderPipelineDescriptor alloc] init];
            pd.vertexFunction = quadVS;
            pd.fragmentFunction = blitFS;
            pd.colorAttachments[0].pixelFormat = g_metal_layer ? g_metal_layer.pixelFormat : MTLPixelFormatBGRA8Unorm;
            g_blit_pipe = [g_device newRenderPipelineStateWithDescriptor:pd error:&err];
            if (!g_blit_pipe) fatal("[metal] blit pipeline failed: %s", [[err localizedDescription] UTF8String]);
        }
        for (int cc = 0; cc < 2; cc++) {
            for (int ca = 0; ca < 2; ca++) {
                MTLRenderPipelineDescriptor* pd = [[MTLRenderPipelineDescriptor alloc] init];
                pd.vertexFunction = clearVS;
                pd.fragmentFunction = clearFS;
                pd.colorAttachments[0].pixelFormat = MTLPixelFormatRGBA8Unorm;
                pd.colorAttachments[0].writeMask =
                    (cc ? (MTLColorWriteMaskRed | MTLColorWriteMaskGreen | MTLColorWriteMaskBlue) : 0) |
                    (ca ? MTLColorWriteMaskAlpha : 0);
                pd.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;
                g_clear_pipes[cc][ca] = [g_device newRenderPipelineStateWithDescriptor:pd error:&err];
                if (!g_clear_pipes[cc][ca])
                    fatal("[metal] clear pipeline failed: %s", [[err localizedDescription] UTF8String]);
            }
        }

        {
            MTLDepthStencilDescriptor* ds = [[MTLDepthStencilDescriptor alloc] init];
            ds.depthCompareFunction = MTLCompareFunctionAlways;
            ds.depthWriteEnabled = NO;
            g_depth_disabled = [g_device newDepthStencilStateWithDescriptor:ds];
            g_clear_depth_nowrite_state = g_depth_disabled;

            ds.depthWriteEnabled = YES;
            g_clear_depth_write_state = [g_device newDepthStencilStateWithDescriptor:ds];
        }

        // 1x1 black/transparent dummy texture + default samplers.
        {
            MTLTextureDescriptor* td = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                                          width:1
                                                                                         height:1
                                                                                      mipmapped:NO];
            td.usage = MTLTextureUsageShaderRead;
            td.storageMode = MTLStorageModeShared;
            g_dummy_tex = [g_device newTextureWithDescriptor:td];
            uint32_t zero = 0;
            [g_dummy_tex replaceRegion:MTLRegionMake2D(0, 0, 1, 1) mipmapLevel:0 withBytes:&zero bytesPerRow:4];

            MTLSamplerDescriptor* sd = [[MTLSamplerDescriptor alloc] init];
            sd.minFilter = MTLSamplerMinMagFilterNearest;
            sd.magFilter = MTLSamplerMinMagFilterNearest;
            sd.mipFilter = MTLSamplerMipFilterNotMipmapped;
            sd.sAddressMode = MTLSamplerAddressModeClampToEdge;
            sd.tAddressMode = MTLSamplerAddressModeClampToEdge;
            g_nearest_clamp_sampler = [g_device newSamplerStateWithDescriptor:sd];
            g_dummy_sampler = g_nearest_clamp_sampler;

            sd.minFilter = MTLSamplerMinMagFilterLinear;
            sd.magFilter = MTLSamplerMinMagFilterLinear;
            g_linear_clamp_sampler = [g_device newSamplerStateWithDescriptor:sd];
        }

        alloc_efb_targets();
    }
}

void render_set_window_size(int w, int h) {
    g_win_w.store(w, std::memory_order_relaxed);
    g_win_h.store(h, std::memory_order_relaxed);
}
void render_set_aspect_mode(int mode) { g_aspect_mode.store(mode, std::memory_order_relaxed); }
void render_set_output_fbo(unsigned) {}
uint32_t present_count() { return g_present_count; }

void render_set_internal_scale(int scale) {
    if (scale < 1) scale = 1;
    if (scale > kMaxInternalScale) scale = kMaxInternalScale;
    if (scale == g_scale) return;
    g_scale = scale;
    g_xfbs.clear();
    alloc_efb_targets();
}

void render_set_shader_cache(const char*) {}
void render_set_shader_cache_deferred(bool) {}
bool render_shader_cache_step(double, int* done, int* total) {
    if (done) *done = 0;
    if (total) *total = 0;
    return true;
}
void render_set_async_shaders(bool) {}
void render_set_shader_keys(const void*, size_t) {}
bool render_shader_cache_compiling() { return false; }

uint64_t render_texture_hash(uint32_t id) {
    auto it = g_textures.find(id);
    return it == g_textures.end() ? 0 : it->second.hash;
}

static void upload_texture(const TexData& t) {
    if (t.width == 0 || t.height == 0 || t.levels.empty()) return;
    uint32_t max_levels = 1;
    for (uint32_t d = t.width > t.height ? t.width : t.height; d > 1; d /= 2) max_levels++;
    const size_t nlevels = t.levels.size() < max_levels ? t.levels.size() : max_levels;

    MTLTextureDescriptor* td = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                                  width:t.width
                                                                                 height:t.height
                                                                              mipmapped:(nlevels > 1)];
    td.mipmapLevelCount = nlevels;
    td.usage = MTLTextureUsageShaderRead;
    td.storageMode = MTLStorageModeShared;

    MtlTex mt;
    mt.tex = [g_device newTextureWithDescriptor:td];
    mt.w = t.width;
    mt.h = t.height;
    mt.levels = (uint32_t)nlevels;
    mt.hash = t.hash;
    mt.last_used = g_render_frame;

    uint32_t lw = t.width, lh = t.height;
    for (size_t l = 0; l < nlevels; l++) {
        if (t.levels[l].size() < (size_t)lw * lh) break;
        [mt.tex replaceRegion:MTLRegionMake2D(0, 0, lw, lh)
                  mipmapLevel:l
                    withBytes:t.levels[l].data()
                  bytesPerRow:lw * 4];
        lw = lw > 1 ? lw / 2 : 1;
        lh = lh > 1 ? lh / 2 : 1;
    }
    g_textures[t.id] = mt;
}

static id<MTLSamplerState> get_sampler(uint32_t mode0, uint32_t mode1, uint32_t levels) {
    const uint32_t key = (mode0 & 0x3FFFFF) ^ (mode1 << 22) ^ (levels << 30);
    auto it = g_samplers.find(key);
    if (it != g_samplers.end()) return it->second;

    static const MTLSamplerAddressMode kWrap[4] = {
        MTLSamplerAddressModeClampToEdge,
        MTLSamplerAddressModeRepeat,
        MTLSamplerAddressModeMirrorRepeat,
        MTLSamplerAddressModeRepeat,
    };
    MTLSamplerDescriptor* sd = [[MTLSamplerDescriptor alloc] init];
    sd.sAddressMode = kWrap[mode0 & 3];
    sd.tAddressMode = kWrap[(mode0 >> 2) & 3];
    const bool mag_lin = (mode0 >> 4) & 1;
    const uint32_t minf = (mode0 >> 5) & 7;
    const bool min_lin = minf & 4;
    const uint32_t mip = minf & 3;
    sd.magFilter = mag_lin ? MTLSamplerMinMagFilterLinear : MTLSamplerMinMagFilterNearest;
    sd.minFilter = min_lin ? MTLSamplerMinMagFilterLinear : MTLSamplerMinMagFilterNearest;
    if (!mip || levels <= 1) {
        sd.mipFilter = MTLSamplerMipFilterNotMipmapped;
    } else if (mip == 1) {
        sd.mipFilter = MTLSamplerMipFilterNearest;
    } else {
        sd.mipFilter = MTLSamplerMipFilterLinear;
    }
    sd.lodMinClamp = (mode1 & 0xFF) / 16.0f;
    float max_lod = ((mode1 >> 8) & 0xFF) / 16.0f;
    if (max_lod < sd.lodMinClamp) max_lod = sd.lodMinClamp;
    sd.lodMaxClamp = max_lod;
    id<MTLSamplerState> s = [g_device newSamplerStateWithDescriptor:sd];
    g_samplers[key] = s;
    return s;
}

static id<MTLFunction> get_frag_func(const ShaderKey& key) {
    auto it = g_frag_funcs.find(key);
    if (it != g_frag_funcs.end()) return it->second;
    const std::string src = gen_metal_pixel_shader(key);
    id<MTLLibrary> lib = compile_msl(src, "gx_fs");
    id<MTLFunction> fn = [lib newFunctionWithName:@"gx_fs"];
    if (!fn) fatal("[metal] gx_fs entry point missing");
    g_frag_funcs.emplace(key, fn);
    return fn;
}

static const MTLBlendFactor kMtlBlendSrc[8] = {
    MTLBlendFactorZero, MTLBlendFactorOne,
    MTLBlendFactorDestinationColor, MTLBlendFactorOneMinusDestinationColor,
    MTLBlendFactorSourceAlpha, MTLBlendFactorOneMinusSourceAlpha,
    MTLBlendFactorDestinationAlpha, MTLBlendFactorOneMinusDestinationAlpha,
};
static const MTLBlendFactor kMtlBlendDst[8] = {
    MTLBlendFactorZero, MTLBlendFactorOne,
    MTLBlendFactorSourceColor, MTLBlendFactorOneMinusSourceColor,
    MTLBlendFactorSourceAlpha, MTLBlendFactorOneMinusSourceAlpha,
    MTLBlendFactorDestinationAlpha, MTLBlendFactorOneMinusDestinationAlpha,
};

static id<MTLRenderPipelineState> get_pipeline(const PixelState& st, const ShaderKey& skey, uint32_t ntex) {
    const uint32_t bm = st.bp[0x41];
    const bool blend = bm & 1;
    const bool sub = (bm >> 11) & 1;
    const bool has_alpha = (st.bp[0x43] & 7) == 1;
    const bool cw = (bm >> 3) & 1;
    const bool aw = ((bm >> 4) & 1) && has_alpha;
    const uint8_t col_mask = (uint8_t)((cw ? (MTLColorWriteMaskRed | MTLColorWriteMaskGreen | MTLColorWriteMaskBlue) : 0) |
                                       (aw ? MTLColorWriteMaskAlpha : 0));
    const uint32_t blend_bits = sub ? (0x800u) : blend ? (bm & 0x7E1u) : 0u;

    PipelineKey pk{skey, blend_bits, col_mask, (uint8_t)ntex, {0, 0}};
    auto it = g_pipelines.find(pk);
    if (it != g_pipelines.end()) return it->second;

    MTLRenderPipelineDescriptor* pd = [[MTLRenderPipelineDescriptor alloc] init];
    pd.vertexFunction = g_vs_funcs[ntex];
    pd.fragmentFunction = get_frag_func(skey);
    pd.vertexDescriptor = g_vdesc[ntex];
    pd.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float;

    MTLRenderPipelineColorAttachmentDescriptor* ca = pd.colorAttachments[0];
    ca.pixelFormat = MTLPixelFormatRGBA8Unorm;
    ca.writeMask = (MTLColorWriteMask)col_mask;
    const uint32_t dst_alpha = skey.dst_alpha;
    if (sub) {
        ca.blendingEnabled = YES;
        ca.rgbBlendOperation = MTLBlendOperationReverseSubtract;
        ca.sourceRGBBlendFactor = MTLBlendFactorOne;
        ca.destinationRGBBlendFactor = MTLBlendFactorOne;
        if (dst_alpha) {
            ca.alphaBlendOperation = MTLBlendOperationAdd;
            ca.sourceAlphaBlendFactor = MTLBlendFactorOne;
            ca.destinationAlphaBlendFactor = MTLBlendFactorZero;
        } else {
            ca.alphaBlendOperation = MTLBlendOperationReverseSubtract;
            ca.sourceAlphaBlendFactor = MTLBlendFactorOne;
            ca.destinationAlphaBlendFactor = MTLBlendFactorOne;
        }
    } else if (blend) {
        ca.blendingEnabled = YES;
        ca.rgbBlendOperation = MTLBlendOperationAdd;
        ca.alphaBlendOperation = MTLBlendOperationAdd;
        MTLBlendFactor sf = kMtlBlendSrc[(bm >> 8) & 7];
        MTLBlendFactor df = kMtlBlendDst[(bm >> 5) & 7];
        if (dst_alpha == 2) {
            auto src1 = [](MTLBlendFactor f) {
                return f == MTLBlendFactorSourceAlpha ? MTLBlendFactorSource1Alpha
                     : f == MTLBlendFactorOneMinusSourceAlpha ? MTLBlendFactorOneMinusSource1Alpha : f;
            };
            ca.sourceRGBBlendFactor = src1(sf);
            ca.destinationRGBBlendFactor = src1(df);
            ca.sourceAlphaBlendFactor = MTLBlendFactorOne;
            ca.destinationAlphaBlendFactor = MTLBlendFactorZero;
        } else if (dst_alpha == 1) {
            ca.sourceRGBBlendFactor = sf;
            ca.destinationRGBBlendFactor = df;
            ca.sourceAlphaBlendFactor = MTLBlendFactorOne;
            ca.destinationAlphaBlendFactor = MTLBlendFactorZero;
        } else {
            ca.sourceRGBBlendFactor = sf;
            ca.destinationRGBBlendFactor = df;
            ca.sourceAlphaBlendFactor = sf;
            ca.destinationAlphaBlendFactor = df;
        }
    } else {
        ca.blendingEnabled = NO;
    }

    NSError* err = nil;
    id<MTLRenderPipelineState> pso = [g_device newRenderPipelineStateWithDescriptor:pd error:&err];
    if (!pso) fatal("[metal] pipeline creation failed: %s", [[err localizedDescription] UTF8String]);
    g_pipelines.emplace(pk, pso);
    return pso;
}

static id<MTLDepthStencilState> get_depth_state(uint32_t zm) {
    const uint32_t key = zm & 0x1F;
    auto it = g_depth_states.find(key);
    if (it != g_depth_states.end()) return it->second;

    static const MTLCompareFunction kMtlDepthFunc[8] = {
        MTLCompareFunctionNever, MTLCompareFunctionLess, MTLCompareFunctionEqual, MTLCompareFunctionLessEqual,
        MTLCompareFunctionGreater, MTLCompareFunctionNotEqual, MTLCompareFunctionGreaterEqual, MTLCompareFunctionAlways,
    };
    MTLDepthStencilDescriptor* ds = [[MTLDepthStencilDescriptor alloc] init];
    if (zm & 1) {
        ds.depthCompareFunction = kMtlDepthFunc[(zm >> 1) & 7];
        ds.depthWriteEnabled = ((zm >> 4) & 1) != 0;
    } else {
        ds.depthCompareFunction = MTLCompareFunctionAlways;
        ds.depthWriteEnabled = NO;
    }
    id<MTLDepthStencilState> dss = [g_device newDepthStencilStateWithDescriptor:ds];
    g_depth_states[key] = dss;
    return dss;
}

static void adaptive_scales(int ww, int wh, float& sx, float& sy) {
    sx = sy = 1.0f;
    if (g_aspect_mode.load(std::memory_order_relaxed) != 0 || ww <= 0 || wh <= 0) return;
    const float base = 4.0f / 3.0f;
    const float win_aspect = (float)ww / (float)wh;
    if (win_aspect > base) {
        sx = std::clamp(base / win_aspect, 0.4f, 1.0f);
    } else {
        sy = std::clamp(win_aspect / base, 0.30f, 1.0f);
    }
}

static bool is_full_vp(const PixelState& st) {
    return fabsf(st.viewport[0]) >= 250.0f && fabsf(st.viewport[1]) >= 180.0f;
}

static bool is_fullscreen_ortho_fade(const Batch& b, const Cmd& c, const PixelState& st) {
    if ((int)st.proj[6] == 0) return false;
    if ((st.bp[0x28] & 0x40) != 0 || c.count == 0 || c.count > 6) return false;
    const float* p = st.proj;
    float min_x = 1e9f, max_x = -1e9f, min_y = 1e9f, max_y = -1e9f;
    for (uint32_t k = 0; k < c.count; k++) {
        const float* v = b.verts[b.indices[c.first + k]].pos;
        const float x = p[0] * v[0] + p[1];
        const float y = p[2] * v[1] + p[3];
        min_x = std::min(min_x, x);
        max_x = std::max(max_x, x);
        min_y = std::min(min_y, y);
        max_y = std::max(max_y, y);
    }
    return min_x <= -0.98f && max_x >= 0.98f && min_y <= -0.98f && max_y >= 0.98f;
}

static bool zfreeze_plane(const Batch& b, const Cmd& c, bool scale_ortho, float out[4]) {
    if (c.prim != 0 || c.count < 3) return false;
    const PixelState& st = b.states[c.state];
    const float* p = st.proj;
    const float* vp = st.viewport;
    const bool perspective = (int)p[6] == 0;
    float sx = 1.0f, sy = 1.0f;
    if (is_full_vp(st) && (perspective || scale_ortho)) {
        adaptive_scales(g_win_w.load(std::memory_order_relaxed), g_win_h.load(std::memory_order_relaxed), sx, sy);
    }
    int xoff, yoff;
    scissor_offset(st.bp, xoff, yoff);
    const float vpa[4] = {2.0f * (vp[3] - xoff) / EFB_W - 1.0f, 2.0f * vp[0] / EFB_W,
                          2.0f * (vp[4] - yoff) / EFB_H - 1.0f, 2.0f * vp[1] / EFB_H};
    const float vpb[2] = {vp_far(vp) / 16777215.0f, vp[2] / 16777215.0f};
    double X[3], Y[3], Z[3];
    for (int i = 0; i < 3; i++) {
        const float* v = b.verts[b.indices[c.first + c.count - 3 + i]].pos;
        float cx, cy, cz, cw;
        if (perspective) {
            cx = (p[0] * sx) * v[0] + (p[1] * sx) * v[2];
            cy = (p[2] * sy) * v[1] + (p[3] * sy) * v[2];
            cw = -v[2];
        } else {
            cx = (p[0] * sx) * v[0] + (p[1] * sx);
            cy = (p[2] * sy) * v[1] + (p[3] * sy);
            cw = 1.0f;
        }
        cz = (p[4] * v[2] + p[5]) * (1.0f - 1e-7f);
        if (cw <= 0.0f) return false;
        const float px = vpa[0] * cw + vpa[1] * cx;
        const float py = vpa[2] * cw + vpa[3] * cy;
        const float pz = vpb[0] * cw + vpb[1] * cz;
        X[i] = (px / cw + 1.0) * 0.5 * EFB_W * g_scale;
        Y[i] = (py / cw + 1.0) * 0.5 * EFB_H * g_scale;
        Z[i] = pz / cw;
    }
    const double ux = X[1] - X[0], uy = Y[1] - Y[0], uz = Z[1] - Z[0];
    const double wx = X[2] - X[0], wy = Y[2] - Y[0], wz = Z[2] - Z[0];
    const double det = ux * wy - uy * wx;
    if (fabs(det) < 1e-9) return false;
    const double a = (uz * wy - uy * wz) / det, bb = (ux * wz - uz * wx) / det;
    out[0] = (float)a;
    out[1] = (float)bb;
    out[2] = (float)(Z[0] - a * X[0] - bb * Y[0]);
    out[3] = 1.0f;
    return true;
}

static const float kPointTexOffset[8] = {0.0f, 1.0f / 16, 1.0f / 8, 1.0f / 4, 1.0f / 2, 1.0f, 1.0f, 1.0f};
static uint32_t point_tex_key(const PixelState& st) {
    if (kPointTexOffset[(st.bp[0x22] >> 19) & 7] == 0.0f) return 0;
    uint32_t mask = 0;
    for (uint32_t t = 0; t < st.num_texgens && t < 8; t++)
        if ((st.bp[0x30 + 2 * t] >> 19) & 1) mask |= 1u << t;
    return mask ? (mask | 0x100u | (((st.bp[0x22] >> 19) & 7) << 9)) : 0;
}

static void fill_uniforms(const PixelState& st, int prim, bool scale_ortho, GxUniforms& u) {
    memset(&u, 0, sizeof(u));
    const uint32_t* bp = st.bp;
    const float* p = st.proj;
    const bool perspective = (int)p[6] == 0;

    if (perspective) {
        u.proj[0] = p[0]; u.proj[8] = p[1]; u.proj[5] = p[2]; u.proj[9] = p[3];
        u.proj[10] = p[4]; u.proj[14] = p[5]; u.proj[11] = -1.0f;
    } else {
        u.proj[0] = p[0]; u.proj[12] = p[1]; u.proj[5] = p[2]; u.proj[13] = p[3];
        u.proj[10] = p[4]; u.proj[14] = p[5]; u.proj[15] = 1.0f;
    }

    if (is_full_vp(st) && (perspective || scale_ortho)) {
        float sx = 1.0f, sy = 1.0f;
        adaptive_scales(g_win_w.load(std::memory_order_relaxed), g_win_h.load(std::memory_order_relaxed), sx, sy);
        if (perspective) {
            u.proj[0] *= sx; u.proj[8] *= sx;
            u.proj[5] *= sy; u.proj[9] *= sy;
        } else {
            u.proj[0] *= sx; u.proj[12] *= sx;
            u.proj[5] *= sy; u.proj[13] *= sy;
        }
    }

    int xoff, yoff;
    scissor_offset(bp, xoff, yoff);
    const float* vp = st.viewport;
    u.vp_a[0] = 2.0f * (vp[3] - xoff) / EFB_W - 1.0f;
    u.vp_a[1] = 2.0f * vp[0] / EFB_W;
    u.vp_a[2] = 2.0f * (vp[4] - yoff) / EFB_H - 1.0f;
    u.vp_a[3] = 2.0f * vp[1] / EFB_H;

    u.vp_b[0] = vp_far(vp) / 16777215.0f;
    u.vp_b[1] = vp[2] / 16777215.0f;

    u.zproj[0] = p[4];
    u.zproj[1] = p[5];
    u.zproj[2] = perspective ? -1.0f : 0.0f;
    u.zproj[3] = perspective ? 0.0f : 1.0f;

    float psize = ((bp[0x22] >> 8) & 0xFF) / 6.0f * g_scale;
    u.point_size = psize < 1.0f ? 1.0f : psize;
    u.clip_disable = st.clip_disable ? 1 : 0;

    if (prim == 2) {
        const uint32_t pk = point_tex_key(st);
        u.points = pk != 0 ? 1 : 0;
        if (pk) {
            const float range = kPointTexOffset[(bp[0x22] >> 19) & 7];
            for (int t = 0; t < 8; t++)
                if ((pk >> t) & 1) u.point_off[t] = range;
        }
    }

    int kon[16];
    for (int r = 0; r < 4; r++) {
        uint32_t ra = st.tev_reg[r][0], bg = st.tev_reg[r][1];
        u.reg[r][0] = sx11(ra);
        u.reg[r][3] = sx11(ra >> 12);
        u.reg[r][2] = sx11(bg);
        u.reg[r][1] = sx11(bg >> 12);
        uint32_t ka = st.tev_konst[r][0], kb = st.tev_konst[r][1];
        kon[r * 4 + 0] = ka & 0xFF;
        kon[r * 4 + 3] = (ka >> 12) & 0xFF;
        kon[r * 4 + 2] = kb & 0xFF;
        kon[r * 4 + 1] = (kb >> 12) & 0xFF;
    }
    stage_konsts(bp, kon, &u.kstage[0][0]);

    u.alpharef[0] = (int32_t)(bp[0xF3] & 0xFF);
    u.alpharef[1] = (int32_t)((bp[0xF3] >> 8) & 0xFF);
    u.zbias = (int32_t)(bp[0xF4] & 0xFFFFFF);
    u.dstalpha = (float)(bp[0x42] & 0xFF) / 255.0f;
    memcpy(u.zplane, g_zplane, sizeof(u.zplane));

    for (int m = 0; m < 3; m++) {
        uint32_t r0 = bp[0x06 + 3 * m], r1 = bp[0x07 + 3 * m], r2 = bp[0x08 + 3 * m];
        u.indmtx[m * 2 + 0][0] = sx11(r0);
        u.indmtx[m * 2 + 0][1] = sx11(r1);
        u.indmtx[m * 2 + 0][2] = sx11(r2);
        u.indmtx[m * 2 + 1][0] = sx11(r0 >> 11);
        u.indmtx[m * 2 + 1][1] = sx11(r1 >> 11);
        u.indmtx[m * 2 + 1][2] = sx11(r2 >> 11);
        u.indscale[m] = (int)(((r0 >> 22) & 3) | (((r1 >> 22) & 3) << 2) | (((r2 >> 22) & 3) << 4)) - 17;
    }
    for (int i = 0; i < 4; i++) {
        uint32_t ss = bp[0x25 + i / 2] >> ((i & 1) * 8);
        u.indcoordscale[i][0] = 1.0f / (float)(1u << (ss & 15));
        u.indcoordscale[i][1] = 1.0f / (float)(1u << ((ss >> 4) & 15));
    }

    u.fog[0] = fog_float(bp[0xEE]);
    u.fog[1] = fog_float(bp[0xF1]);
    u.fog[2] = (float)(bp[0xEF] & 0xFFFFFF);
    u.fog[3] = (float)(bp[0xF0] & 0x1F);
    u.fogmode = (int)(((bp[0xF1] >> 21) & 7) | (((bp[0xF1] >> 20) & 1) << 3));
    u.fogcolor[0] = ((bp[0xF2] >> 16) & 0xFF) / 255.0f;
    u.fogcolor[1] = ((bp[0xF2] >> 8) & 0xFF) / 255.0f;
    u.fogcolor[2] = (bp[0xF2] & 0xFF) / 255.0f;
}

static void copy_writeback(const EfbCopyCmd& c, id<MTLTexture> tex) {
    const uint32_t fmt = c.format & 0xF, w = c.dst_w, h = c.dst_h, s = (uint32_t)g_scale;
    const bool one_byte = fmt == 1 || (fmt >= 7 && fmt <= 10);
    const bool two_byte = fmt == 3 || fmt == 11 || fmt == 12;
    const bool colour = fmt == 4 || fmt == 5 || fmt == 6;
    const uint32_t tw = one_byte ? 8 : 4;
    const uint32_t bw = (w + tw - 1) / tw, bh = (h + 3) / 4;
    const uint32_t bytes = fmt == 6 ? bw * bh * 64 : bw * bh * 32;
    const bool known = one_byte || two_byte || (colour && !c.depth);
    if (!known || (c.dest & 0x01FFFFFF) + bytes > RAM_SIZE) {
        copy_writeback_done(c.writeback_ticket, {});
        return;
    }
    const NSUInteger pw = (NSUInteger)(w * s), ph = (NSUInteger)(h * s);
    std::vector<uint8_t> px(pw * ph * 4);
    [tex getBytes:px.data() bytesPerRow:pw * 4 fromRegion:MTLRegionMake2D(0, 0, pw, ph) mipmapLevel:0];
    auto at = [&](uint32_t x, uint32_t y) {
        x = std::min(x, w - 1);
        y = std::min(y, h - 1);
        return &px[(((size_t)y * s + s / 2) * w * s + (size_t)x * s + s / 2) * 4];
    };
    std::vector<uint8_t> encoded(bytes);
    uint8_t* out = encoded.data();
    for (uint32_t by = 0; by < bh; by++)
        for (uint32_t bx = 0; bx < bw; bx++) {
            uint8_t* blk = out + ((size_t)by * bw + bx) * (fmt == 6 ? 64 : 32);
            if (one_byte) {
                for (uint32_t i = 0; i < 32; i++) blk[i] = at(bx * 8 + i % 8, by * 4 + i / 8)[0];
                continue;
            }
            for (uint32_t i = 0; i < 16; i++) {
                const uint8_t* p = at(bx * 4 + i % 4, by * 4 + i / 4);
                uint16_t v;
                if (two_byte) {
                    blk[2 * i] = p[3]; blk[2 * i + 1] = p[0];
                    continue;
                }
                if (fmt == 6) {
                    blk[2 * i] = p[3]; blk[2 * i + 1] = p[0];
                    blk[32 + 2 * i] = p[1]; blk[32 + 2 * i + 1] = p[2];
                    continue;
                }
                if (fmt == 4) v = (uint16_t)(((p[0] >> 3) << 11) | ((p[1] >> 2) << 5) | (p[2] >> 3));
                else if (p[3] >= 0xE0) v = (uint16_t)(0x8000 | ((p[0] >> 3) << 10) | ((p[1] >> 3) << 5) | (p[2] >> 3));
                else v = (uint16_t)(((p[3] >> 5) << 12) | ((p[0] >> 4) << 8) | ((p[1] >> 4) << 4) | (p[2] >> 4));
                blk[2 * i] = (uint8_t)(v >> 8);
                blk[2 * i + 1] = (uint8_t)v;
            }
        }
    copy_writeback_done(c.writeback_ticket, std::move(encoded));
}

struct CopyUniformsHost {
    float rect[4];
    int32_t mode;
    int32_t _pad[3];
};

struct ClearUniformsHost {
    float color[4];
    float depth;
    float _pad[3];
};

static void encode_efb_copy(const EfbCopyCmd& c, __strong id<MTLCommandBuffer>& cmdBuf) {
    if (!c.to_xfb && c.tex_id && c.dst_w > 0 && c.dst_h > 0) {
        MtlTex mt{};
        auto old = g_textures.find(c.tex_id);
        const bool reuse = old != g_textures.end() && old->second.efb &&
                           old->second.w == c.dst_w && old->second.h == c.dst_h;
        if (reuse) {
            mt = old->second;
        } else {
            MTLTextureDescriptor* td = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                                          width:(NSUInteger)(c.dst_w * g_scale)
                                                                                         height:(NSUInteger)(c.dst_h * g_scale)
                                                                                      mipmapped:NO];
            td.usage = MTLTextureUsageRenderTarget | MTLTextureUsageShaderRead;
            td.storageMode = MTLStorageModeShared;
            mt.tex = [g_device newTextureWithDescriptor:td];
            mt.w = c.dst_w;
            mt.h = c.dst_h;
            mt.levels = 1;
            mt.efb = true;
        }
        mt.last_used = g_render_frame;
        mt.depth = c.depth;
        g_textures[c.tex_id] = mt;

        MTLRenderPassDescriptor* rp = [MTLRenderPassDescriptor renderPassDescriptor];
        rp.colorAttachments[0].texture = mt.tex;
        rp.colorAttachments[0].loadAction = MTLLoadActionDontCare;
        rp.colorAttachments[0].storeAction = MTLStoreActionStore;
        id<MTLRenderCommandEncoder> enc = [cmdBuf renderCommandEncoderWithDescriptor:rp];
        [enc setViewport:(MTLViewport){0, 0, (double)(c.dst_w * g_scale), (double)(c.dst_h * g_scale), 0, 1}];
        [enc setRenderPipelineState:g_copy_pipe];
        CopyUniformsHost cu{};
        cu.rect[0] = (float)c.src_x / EFB_W;
        cu.rect[1] = (float)c.src_y / EFB_H;
        cu.rect[2] = (float)(c.src_x + c.src_w) / EFB_W;
        cu.rect[3] = (float)(c.src_y + c.src_h) / EFB_H;
        cu.mode = (int32_t)(c.format | (c.depth ? 32 : 0));
        [enc setVertexBytes:&cu length:sizeof(cu) atIndex:1];
        [enc setFragmentBytes:&cu length:sizeof(cu) atIndex:1];
        [enc setFragmentTexture:g_efb_color atIndex:0];
        [enc setFragmentTexture:g_efb_depth atIndex:1];
        [enc setFragmentSamplerState:g_linear_clamp_sampler atIndex:0];
        [enc setFragmentSamplerState:g_nearest_clamp_sampler atIndex:1];
        [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
        [enc endEncoding];

        if (c.writeback) {
            [cmdBuf commit];
            [cmdBuf waitUntilCompleted];
            copy_writeback(c, mt.tex);
            cmdBuf = [g_queue commandBuffer];
        }
    }

    if (c.clear && (c.clear_color || c.clear_alpha || c.clear_z)) {
        const float r = ((c.clear_rgba >> 24) & 0xFF) / 255.0f;
        const float g = ((c.clear_rgba >> 16) & 0xFF) / 255.0f;
        const float b = ((c.clear_rgba >> 8) & 0xFF) / 255.0f;
        const float a = (c.clear_rgba & 0xFF) / 255.0f;
        const float z = c.clear_z_value / 16777215.0f;
        const bool full = c.src_x == 0 && c.src_y == 0 && c.src_w == EFB_W && c.src_h == EFB_H &&
                          c.clear_color && c.clear_alpha;
        if (full) {
            MTLRenderPassDescriptor* rp = [MTLRenderPassDescriptor renderPassDescriptor];
            rp.colorAttachments[0].texture = g_efb_color;
            rp.colorAttachments[0].loadAction = MTLLoadActionClear;
            rp.colorAttachments[0].storeAction = MTLStoreActionStore;
            rp.colorAttachments[0].clearColor = MTLClearColorMake(r, g, b, a);
            rp.depthAttachment.texture = g_efb_depth;
            rp.depthAttachment.loadAction = c.clear_z ? MTLLoadActionClear : MTLLoadActionLoad;
            rp.depthAttachment.storeAction = MTLStoreActionStore;
            rp.depthAttachment.clearDepth = z;
            id<MTLRenderCommandEncoder> enc = [cmdBuf renderCommandEncoderWithDescriptor:rp];
            [enc endEncoding];
        } else {
            MTLRenderPassDescriptor* rp = [MTLRenderPassDescriptor renderPassDescriptor];
            rp.colorAttachments[0].texture = g_efb_color;
            rp.colorAttachments[0].loadAction = MTLLoadActionLoad;
            rp.colorAttachments[0].storeAction = MTLStoreActionStore;
            rp.depthAttachment.texture = g_efb_depth;
            rp.depthAttachment.loadAction = MTLLoadActionLoad;
            rp.depthAttachment.storeAction = MTLStoreActionStore;
            id<MTLRenderCommandEncoder> enc = [cmdBuf renderCommandEncoderWithDescriptor:rp];
            [enc setViewport:(MTLViewport){0, 0, (double)(EFB_W * g_scale), (double)(EFB_H * g_scale), 0, 1}];
            const uint32_t sx = std::min(c.src_x, (uint32_t)EFB_W);
            const uint32_t sy = std::min(c.src_y, (uint32_t)EFB_H);
            const uint32_t sw = std::min(c.src_w, (uint32_t)EFB_W - sx);
            const uint32_t sh = std::min(c.src_h, (uint32_t)EFB_H - sy);
            if (sw > 0 && sh > 0) {
                [enc setScissorRect:(MTLScissorRect){(NSUInteger)(sx * g_scale), (NSUInteger)(sy * g_scale),
                                                     (NSUInteger)(sw * g_scale), (NSUInteger)(sh * g_scale)}];
                [enc setRenderPipelineState:g_clear_pipes[c.clear_color ? 1 : 0][c.clear_alpha ? 1 : 0]];
                [enc setDepthStencilState:c.clear_z ? g_clear_depth_write_state : g_clear_depth_nowrite_state];
                ClearUniformsHost clu{{r, g, b, a}, z, {0, 0, 0}};
                [enc setFragmentBytes:&clu length:sizeof(clu) atIndex:1];
                [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
            }
            [enc endEncoding];
        }
    }
}

static Xfb& xfb_for(uint32_t dest, uint32_t w, uint32_t stride, uint32_t h) {
    for (auto& x : g_xfbs)
        if (x.stride == stride && x.h == h && dest >= x.base && dest < x.base + stride * h) return x;
    Xfb x{};
    x.base = dest;
    x.stride = stride;
    x.h = h;
    MTLTextureDescriptor* td = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                                  width:(NSUInteger)(w * g_scale)
                                                                                 height:(NSUInteger)(h * g_scale)
                                                                              mipmapped:NO];
    td.usage = MTLTextureUsageShaderRead | MTLTextureUsageRenderTarget;
    td.storageMode = MTLStorageModePrivate;
    x.tex = [g_device newTextureWithDescriptor:td];
    x.written.assign(h, 0);
    g_xfbs.push_back(x);
    if (g_xfbs.size() > 8) g_xfbs.erase(g_xfbs.begin());
    return g_xfbs.back();
}

static Xfb* xfb_write(const EfbCopyCmd& c, id<MTLCommandBuffer> cmdBuf) {
    uint32_t h = vi_display_height();
    if (!h || c.dst_w == 0 || c.dst_h == 0 || c.dst_h >= h) return nullptr;
    uint32_t stride = c.dst_w * 2;
    Xfb& x = xfb_for(c.dest, c.dst_w, stride, h);
    uint32_t row0 = (c.dest - x.base) / stride;
    if (row0 >= h) return nullptr;
    uint32_t src_x = std::min(c.src_x, (uint32_t)EFB_W);
    uint32_t src_y = std::min(c.src_y, (uint32_t)EFB_H);
    uint32_t copy_w = std::min({c.src_w, (uint32_t)EFB_W - src_x, (uint32_t)(x.tex.width / g_scale)});
    uint32_t rows = std::min({c.dst_h, h - row0, (uint32_t)EFB_H - src_y, (uint32_t)(x.tex.height / g_scale) - row0});
    if (copy_w == 0 || rows == 0) return nullptr;
    id<MTLBlitCommandEncoder> blit = [cmdBuf blitCommandEncoder];
    [blit copyFromTexture:g_efb_color
              sourceSlice:0
              sourceLevel:0
             sourceOrigin:MTLOriginMake(src_x * g_scale, src_y * g_scale, 0)
               sourceSize:MTLSizeMake(copy_w * g_scale, rows * g_scale, 1)
                toTexture:x.tex
         destinationSlice:0
         destinationLevel:0
        destinationOrigin:MTLOriginMake(0, row0 * g_scale, 0)];
    [blit endEncoding];
    for (uint32_t r = row0; r < row0 + rows; r++)
        if (!x.written[r]) { x.written[r] = 1; x.written_rows++; }
    if (x.written_rows < h) return nullptr;
    std::fill(x.written.begin(), x.written.end(), 0);
    x.written_rows = 0;
    return &x;
}

static void encode_blit_to_drawable(id<MTLTexture> srcTex, uint32_t texW, uint32_t texH,
                                    uint32_t rx, uint32_t ry, uint32_t rw, uint32_t rh,
                                    bool preserve_aspect, id<MTLCommandBuffer> cmdBuf) {
    if (!g_metal_layer) return;
    id<CAMetalDrawable> drawable = [g_metal_layer nextDrawable];
    if (!drawable) return;

    const NSUInteger dw = drawable.texture.width;
    const NSUInteger dh = drawable.texture.height;
    MTLRenderPassDescriptor* rp = [MTLRenderPassDescriptor renderPassDescriptor];
    rp.colorAttachments[0].texture = drawable.texture;
    rp.colorAttachments[0].loadAction = MTLLoadActionClear;
    rp.colorAttachments[0].storeAction = MTLStoreActionStore;
    rp.colorAttachments[0].clearColor = MTLClearColorMake(0, 0, 0, 1);
    id<MTLRenderCommandEncoder> enc = [cmdBuf renderCommandEncoderWithDescriptor:rp];

    MTLViewport vp{0, 0, (double)dw, (double)dh, 0, 1};
    if (preserve_aspect && dw > 0 && dh > 0 && rw > 0 && rh > 0) {
        const double src_aspect = (double)rw / (double)rh;
        double vw = (double)dw, vh = vw / src_aspect;
        if (vh > (double)dh) { vh = (double)dh; vw = vh * src_aspect; }
        vp.originX = ((double)dw - vw) * 0.5;
        vp.originY = ((double)dh - vh) * 0.5;
        vp.width = vw;
        vp.height = vh;
    }
    [enc setViewport:vp];
    [enc setRenderPipelineState:g_blit_pipe];
    CopyUniformsHost cu{};
    cu.rect[0] = (float)rx / texW;
    cu.rect[1] = (float)ry / texH;
    cu.rect[2] = (float)(rx + rw) / texW;
    cu.rect[3] = (float)(ry + rh) / texH;
    [enc setVertexBytes:&cu length:sizeof(cu) atIndex:1];
    [enc setFragmentTexture:srcTex atIndex:0];
    [enc setFragmentSamplerState:g_linear_clamp_sampler atIndex:0];
    [enc drawPrimitives:MTLPrimitiveTypeTriangleStrip vertexStart:0 vertexCount:4];
    [enc endEncoding];
    [cmdBuf presentDrawable:drawable];
}

static bool present_efb(const EfbCopyCmd& c, id<MTLCommandBuffer> cmdBuf) {
    const bool keep_aspect = (g_aspect_mode.load(std::memory_order_relaxed) == 2);
    uint32_t h = vi_display_height();
    if (h && c.dst_h < h) {
        Xfb* xfb = xfb_write(c, cmdBuf);
        if (!xfb) return false;
        g_present_count++;
        encode_blit_to_drawable(xfb->tex, c.dst_w, xfb->h, 0, 0, c.dst_w, xfb->h, keep_aspect, cmdBuf);
        return true;
    }
    g_present_count++;
    encode_blit_to_drawable(g_efb_color, EFB_W, EFB_H, c.src_x, c.src_y, c.src_w, c.src_h, keep_aspect, cmdBuf);
    return true;
}

bool render_execute(Batch& b) {
    @autoreleasepool {
        if (b.cmds.empty()) return false;
        dispatch_semaphore_wait(g_ring_sem, DISPATCH_TIME_FOREVER);
        const int r = g_ring_idx;
        g_ring_idx = (g_ring_idx + 1) % kVertexRing;
        g_render_frame++;

        for (uint32_t id : g_dead_pending) {
            auto it = g_textures.find(id);
            if (it != g_textures.end()) g_textures.erase(it);
        }
        g_dead_pending = b.dead_textures;

        for (auto& t : b.new_textures) upload_texture(*t);

        // Upload vertices into shared ring buffer.
        if (!b.packed.empty()) {
            if (!g_vbuf[r] || g_vbuf_cap[r] < b.packed.size()) {
                size_t cap = std::max(b.packed.size(), (size_t)(256u << 10));
                g_vbuf[r] = [g_device newBufferWithLength:cap options:MTLResourceStorageModeShared];
                g_vbuf_cap[r] = cap;
            }
            memcpy([g_vbuf[r] contents], b.packed.data(), b.packed.size());
        }

        // Rebase draw indices with base_vertex so baseVertex is always 0 on Metal.
        static std::vector<uint32_t> rebased_idx;
        static std::vector<uint32_t> cmd_first_idx;
        rebased_idx.clear();
        cmd_first_idx.resize(b.cmds.size());
        for (size_t ci = 0; ci < b.cmds.size(); ci++) {
            const Cmd& c = b.cmds[ci];
            if (c.type != CmdType::Draw || !c.count) continue;
            cmd_first_idx[ci] = (uint32_t)rebased_idx.size();
            const size_t base = rebased_idx.size();
            rebased_idx.resize(base + c.count);
            const uint32_t* src = b.indices.data() + c.first;
            uint32_t* dst = rebased_idx.data() + base;
            const int32_t bv = c.base_vertex;
            for (uint32_t k = 0; k < c.count; k++) {
                dst[k] = (uint32_t)((int64_t)src[k] + bv);
            }
        }
        if (!rebased_idx.empty()) {
            const size_t need = rebased_idx.size() * sizeof(uint32_t);
            if (!g_ibuf[r] || g_ibuf_cap[r] < need) {
                size_t cap = std::max(need, (size_t)(256u << 10));
                g_ibuf[r] = [g_device newBufferWithLength:cap options:MTLResourceStorageModeShared];
                g_ibuf_cap[r] = cap;
            }
            memcpy([g_ibuf[r] contents], rebased_idx.data(), need);
        }

        memset(g_zplane, 0, sizeof(g_zplane));
        id<MTLCommandBuffer> cmdBuf = [g_queue commandBuffer];
        id<MTLRenderCommandEncoder> efbEnc = nil;

        auto ensure_efb = [&]() {
            if (efbEnc) return;
            MTLRenderPassDescriptor* rp = [MTLRenderPassDescriptor renderPassDescriptor];
            rp.colorAttachments[0].texture = g_efb_color;
            rp.colorAttachments[0].loadAction = MTLLoadActionLoad;
            rp.colorAttachments[0].storeAction = MTLStoreActionStore;
            rp.depthAttachment.texture = g_efb_depth;
            rp.depthAttachment.loadAction = MTLLoadActionLoad;
            rp.depthAttachment.storeAction = MTLStoreActionStore;
            efbEnc = [cmdBuf renderCommandEncoderWithDescriptor:rp];
            [efbEnc setViewport:(MTLViewport){0, 0, (double)(EFB_W * g_scale), (double)(EFB_H * g_scale), 0.0, 1.0}];
            [efbEnc setFrontFacingWinding:MTLWindingCounterClockwise];
            if (g_vbuf[r]) [efbEnc setVertexBuffer:g_vbuf[r] offset:0 atIndex:0];
        };

        auto end_efb = [&]() {
            if (efbEnc) {
                [efbEnc endEncoding];
                efbEnc = nil;
            }
        };

        bool presented = false;
        for (size_t ci = 0; ci < b.cmds.size(); ci++) {
            const Cmd& c = b.cmds[ci];
            switch (c.type) {
            case CmdType::Draw: {
                if (!c.count) break;
                const PixelState& st = b.states[c.state];
                const bool perspective = (int)st.proj[6] == 0;
                const bool scale_ortho = !perspective && !is_fullscreen_ortho_fade(b, c, st);
                const bool zfreeze = (st.bp[0x00] >> 19) & 1;
                if (!zfreeze) zfreeze_plane(b, c, scale_ortho, g_zplane);

                const uint32_t cull = (st.bp[0x00] >> 14) & 3;
                const int want_cull = (c.prim != 0 || cull == 0) ? 0
                                    : cull == 3 ? 3 : ((cull == 2) != g_cull_swap ? 2 : 1);
                if (want_cull == 3) break;

                int xoff, yoff;
                scissor_offset(st.bp, xoff, yoff);
                int x0 = (int)(st.bp[0x20] >> 12 & 0x7FF) - xoff;
                int y0 = (int)(st.bp[0x20] & 0x7FF) - yoff;
                int x1 = (int)(st.bp[0x21] >> 12 & 0x7FF) - xoff + 1;
                int y1 = (int)(st.bp[0x21] & 0x7FF) - yoff + 1;
                if (scale_ortho && is_full_vp(st)) {
                    float sx = 1.0f, sy = 1.0f;
                    adaptive_scales(g_win_w.load(std::memory_order_relaxed), g_win_h.load(std::memory_order_relaxed), sx, sy);
                    if (sx < 1.0f && (x0 > 0 || x1 < EFB_W)) {
                        x0 = (int)floorf(320.0f + (x0 - 320.0f) * sx) - 1;
                        x1 = (int)ceilf(320.0f + (x1 - 320.0f) * sx) + 1;
                    }
                    if (sy < 1.0f && (y0 > 0 || y1 < 480)) {
                        y0 = (int)floorf(240.0f + (y0 - 240.0f) * sy) - 1;
                        y1 = (int)ceilf(240.0f + (y1 - 240.0f) * sy) + 1;
                    }
                }
                x0 = std::max(0, x0);
                y0 = std::max(0, y0);
                x1 = std::min(EFB_W, x1);
                y1 = std::min(EFB_H, y1);
                if (x1 <= x0 || y1 <= y0) break;

                ensure_efb();
                const uint32_t ntex = draw_ntex(st);
                const ShaderKey skey = make_shader_key(st);
                id<MTLRenderPipelineState> pso = get_pipeline(st, skey, ntex);
                [efbEnc setRenderPipelineState:pso];
                [efbEnc setDepthStencilState:get_depth_state(st.bp[0x40])];
                [efbEnc setDepthClipMode:st.clip_disable ? MTLDepthClipModeClamp : MTLDepthClipModeClip];
                [efbEnc setCullMode:want_cull == 0 ? MTLCullModeNone : want_cull == 2 ? MTLCullModeBack : MTLCullModeFront];
                [efbEnc setScissorRect:(MTLScissorRect){(NSUInteger)(x0 * g_scale), (NSUInteger)(y0 * g_scale),
                                                        (NSUInteger)((x1 - x0) * g_scale), (NSUInteger)((y1 - y0) * g_scale)}];

                GxUniforms u;
                fill_uniforms(st, c.prim, scale_ortho, u);
                for (int m = 0; m < 8; m++) {
                    u.texsize[m][0] = u.texsize[m][1] = 1.0f;
                    const uint32_t texId = st.tex_id[m];
                    id<MTLTexture> mtex = g_dummy_tex;
                    id<MTLSamplerState> msamp = g_dummy_sampler;
                    if (texId) {
                        auto it = g_textures.find(texId);
                        if (it != g_textures.end()) {
                            MtlTex& gt = it->second;
                            gt.last_used = g_render_frame;
                            const uint32_t base = m < 4 ? 0x80 + m : 0xA0 + (m - 4);
                            const uint32_t img0 = st.bp[base + 8];
                            u.texsize[m][0] = (float)((img0 & 0x3FF) + 1);
                            u.texsize[m][1] = (float)(((img0 >> 10) & 0x3FF) + 1);
                            const uint32_t mode0 = gt.depth ? (st.bp[base] & ~0xF0u) : st.bp[base];
                            if (gt.depth) u.texsnap |= 1 << m;
                            mtex = gt.tex;
                            msamp = get_sampler(mode0, st.bp[base + 4], gt.efb ? 1 : gt.levels);
                        }
                    }
                    [efbEnc setFragmentTexture:mtex atIndex:(NSUInteger)m];
                    [efbEnc setFragmentSamplerState:msamp atIndex:(NSUInteger)m];
                }
                if (skey.efb_pal_mask) {
                    for (int m = 0; m < 8; m++) {
                        const uint32_t palId = st.tex_is_efb[m] ? st.tex_pal[m] : 0;
                        id<MTLTexture> ptex = g_dummy_tex;
                        if (palId) {
                            auto it = g_textures.find(palId);
                            if (it != g_textures.end()) {
                                it->second.last_used = g_render_frame;
                                ptex = it->second.tex;
                            }
                        }
                        [efbEnc setFragmentTexture:ptex atIndex:(NSUInteger)(8 + m)];
                    }
                }
                [efbEnc setVertexBytes:&u length:sizeof(u) atIndex:1];
                [efbEnc setFragmentBytes:&u length:sizeof(u) atIndex:1];

                if (!g_vbuf[r] || !g_ibuf[r]) break;
                const MTLPrimitiveType ptype = c.prim == 1 ? MTLPrimitiveTypeLine
                                           : c.prim == 2 ? MTLPrimitiveTypePoint : MTLPrimitiveTypeTriangle;
                [efbEnc drawIndexedPrimitives:ptype
                                   indexCount:c.count
                                    indexType:MTLIndexTypeUInt32
                                  indexBuffer:g_ibuf[r]
                            indexBufferOffset:(NSUInteger)cmd_first_idx[ci] * sizeof(uint32_t)
                                instanceCount:1
                                   baseVertex:0
                                 baseInstance:0];
                break;
            }
            case CmdType::EfbCopy: {
                end_efb();
                encode_efb_copy(c.copy, cmdBuf);
                break;
            }
            case CmdType::Present: {
                end_efb();
                if (present_efb(c.copy, cmdBuf)) presented = true;
                break;
            }
            case CmdType::PresentXfb: {
                end_efb();
                if (!b.xfb_rgba.empty() && b.xfb_w && b.xfb_h) {
                    if (!g_movie_tex || g_movie_w != b.xfb_w || g_movie_h != b.xfb_h) {
                        MTLTextureDescriptor* td = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                                                      width:b.xfb_w
                                                                                                     height:b.xfb_h
                                                                                                  mipmapped:NO];
                        td.usage = MTLTextureUsageShaderRead;
                        td.storageMode = MTLStorageModeShared;
                        g_movie_tex = [g_device newTextureWithDescriptor:td];
                        g_movie_w = b.xfb_w;
                        g_movie_h = b.xfb_h;
                    }
                    [g_movie_tex replaceRegion:MTLRegionMake2D(0, 0, b.xfb_w, b.xfb_h)
                                   mipmapLevel:0
                                     withBytes:b.xfb_rgba.data()
                                   bytesPerRow:b.xfb_w * 4];
                    g_present_count++;
                    const bool keep_aspect = (g_aspect_mode.load(std::memory_order_relaxed) != 1);
                    encode_blit_to_drawable(g_movie_tex, b.xfb_w, b.xfb_h, 0, 0, b.xfb_w, b.xfb_h, keep_aspect, cmdBuf);
                    presented = true;
                }
                break;
            }
            }
        }
        end_efb();
        dispatch_semaphore_t sem = g_ring_sem;
        [cmdBuf addCompletedHandler:^(id<MTLCommandBuffer>) {
            dispatch_semaphore_signal(sem);
        }];
        g_last_cmd_buf = cmdBuf;
        [cmdBuf commit];
        return presented;
    }
}

void render_wait_idle() {
    if (g_last_cmd_buf) {
        [g_last_cmd_buf waitUntilCompleted];
        g_last_cmd_buf = nil;
    }
}

// VR API stubs (unused on iOS flat Metal target).
void render_set_vr_eye(const float[16], const float[16], const float[16]) {}
void render_hud_frame(float, float, float, float, float, float out[16]) { memset(out, 0, 64); }
void render_set_vr_morph(float, const float[16]) {}
void render_set_world_pitch(float) {}
void render_set_world_pitch_hook(WorldPitchHook) {}
void render_set_depth_layers(float, float, float, float, float) {}
void render_set_hud_push(float, float) {}
void render_set_push_out(float) {}
void render_set_view_space_world(bool) {}
void render_set_eye_filter(EyeFilter) {}
void render_set_eye_hook(EyeHook) {}
void render_set_first_person(bool) {}
bool render_first_person() { return false; }
void render_set_frame_hook(FrameHook) {}
bool render_execute_eye(Batch&, unsigned, int, int, bool) { return false; }
void render_report_frame(const char*, double) {}
bool render_execute_stereo_pair(Batch&, unsigned, unsigned, float, float) { return false; }
void render_set_panel_band(float) {}

}  // namespace gx

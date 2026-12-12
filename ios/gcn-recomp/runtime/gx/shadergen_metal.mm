// Generates Metal Shading Language (MSL) shaders for the GX vertex and TEV pixel pipeline.
#include "shadergen_metal.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace gx {

#include "shadergen_common.inc"

static const char* kMtlUniformDecl = R"(
struct GxUniforms {
    float4x4 proj;
    float4 vp_a;
    float4 vp_b;
    float4 zproj;
    int4 reg[4];
    int4 kstage[16];
    float2 texsize[8];
    int4 indmtx[6];
    int4 indscale;
    float2 indcoordscale[4];
    float4 fog;
    float4 fogcolor;
    float4 zplane;
    float point_off[8];
    int2 alpharef;
    int fogmode;
    int zbias;
    int points;
    int texsnap;
    int clip_disable;
    int _pad0;
    float point_size;
    float dstalpha;
    float _pad1_0;
    float _pad1_1;
};
)";

static const char* kMtlStageInOut = R"(
struct GxVarying {
    float4 pos [[position]];
    float4 col0;
    float4 col1;
    float3 tex0;
    float3 tex1;
    float3 tex2;
    float3 tex3;
    float3 tex4;
    float3 tex5;
    float3 tex6;
    float3 tex7;
    float2 fogz;
};
)";

static const char* kMtlColorIn[16] = {
    "prev.rgb", "prev.aaa", "c0.rgb", "c0.aaa", "c1.rgb", "c1.aaa", "c2.rgb", "c2.aaa",
    "tex.rgb", "tex.aaa", "ras.rgb", "ras.aaa", "int3(255)", "int3(128)", "konst.rgb", "int3(0)"};
static const char* kMtlAlphaIn[8] = {"prev.a", "c0.a", "c1.a", "c2.a", "tex.a", "ras.a", "konst.a", "0"};
static const char* kMtlDest[4] = {"prev", "c0", "c1", "c2"};
static const char* kMtlCompare[8] = {"false", "(%s < %s)", "(%s == %s)", "(%s <= %s)", "(%s > %s)", "(%s != %s)", "(%s >= %s)", "true"};

std::string gen_metal_vertex_shaders() {
    std::string s = "#include <metal_stdlib>\nusing namespace metal;\n";
    s += kMtlUniformDecl;
    s += R"(
struct GxVsOut {
    float4 pos [[position]];
    float4 col0;
    float4 col1;
    float3 tex0;
    float3 tex1;
    float3 tex2;
    float3 tex3;
    float3 tex4;
    float3 tex5;
    float3 tex6;
    float3 tex7;
    float2 fogz;
    float point_size [[point_size]];
};
)";
    char buf[2048];
    for (int n = 0; n <= 8; n++) {
        snprintf(buf, sizeof(buf), "struct GxVsIn_%d {\n"
                 "    float3 a_pos [[attribute(0)]];\n"
                 "    float4 a_col0 [[attribute(1)]];\n"
                 "    float4 a_col1 [[attribute(2)]];\n", n);
        s += buf;
        for (int i = 0; i < n; i++) {
            snprintf(buf, sizeof(buf), "    float3 a_tex%d [[attribute(%d)]];\n", i, 3 + i);
            s += buf;
        }
        s += "};\n\n";
        snprintf(buf, sizeof(buf),
                 "vertex GxVsOut gx_vs_%d(GxVsIn_%d in [[stage_in]], constant GxUniforms& u [[buffer(1)]]) {\n"
                 "    GxVsOut out;\n"
                 "    float gz = u.zproj.x * in.a_pos.z + u.zproj.y;\n"
                 "    float gw = u.zproj.z * in.a_pos.z + u.zproj.w;\n"
                 "    out.fogz = float2(u.vp_b.x * gw + u.vp_b.y * gz, gw);\n"
                 "    float4 clip = u.proj * float4(in.a_pos, 1.0f);\n"
                 "    float cz = clip.z * (1.0f - 1e-7f);\n"
                 "    float4 p;\n"
                 "    p.x = u.vp_a.x * clip.w + u.vp_a.y * clip.x;\n"
                 "    p.y = u.vp_a.z * clip.w + u.vp_a.w * clip.y;\n"
                 "    p.z = u.vp_b.x * clip.w + u.vp_b.y * cz;\n"
                 "    p.w = clip.w;\n"
                 "    out.pos = float4(p.x, -p.y, p.z, p.w);\n"
                 "    out.point_size = u.point_size;\n"
                 "    out.col0 = in.a_col0;\n"
                 "    out.col1 = in.a_col1;\n",
                 n, n);
        s += buf;
        for (int i = 0; i < 8; i++) {
            if (i < n) snprintf(buf, sizeof(buf), "    out.tex%d = in.a_tex%d;\n", i, i);
            else snprintf(buf, sizeof(buf), "    out.tex%d = float3(0.0f, 0.0f, 1.0f);\n", i);
            s += buf;
        }
        s += "    return out;\n}\n\n";
    }
    return s;
}

std::string gen_metal_pixel_shader(const ShaderKey& k) {
    static const bool no_alpha_test = getenv("GCN_NO_ALPHA_TEST") != nullptr;
    static const bool no_fog = getenv("GCN_NO_FOG") != nullptr;
    static const bool ras_white = getenv("GCN_RAS_WHITE") != nullptr;
    static const bool tex_white = getenv("GCN_TEX_WHITE") != nullptr;

    std::string s;
    char buf[1024];
    auto W = [&](const char* fmt, auto... args) {
        if constexpr (sizeof...(args) == 0) {
            s += fmt;
        } else {
            snprintf(buf, sizeof(buf), fmt, args...);
            s += buf;
        }
    };

    const uint32_t nstages = ((k.genmode >> 10) & 15) + 1;
    const uint32_t nind = (k.genmode >> 16) & 7;
    const bool zfreeze = (k.genmode >> 19) & 1;
    const bool has_depth_out = zfreeze || (k.ztex != 0);

    s += "#include <metal_stdlib>\nusing namespace metal;\n";
    s += kMtlUniformDecl;
    s += kMtlStageInOut;
    s += R"(
static inline float gx_mod(float x, float y) { return x - y * floor(x / y); }
static inline float2 snap_tex_fn(int texsnap, int m, float2 t) {
    return ((texsnap >> m) & 1) != 0 ? floor(t) + 0.5f : t;
}
)";
    s += "\nstruct GxFsOut {\n";
    if (k.dst_alpha == 2) {
        s += "    float4 color [[color(0), index(0)]];\n";
        s += "    float4 src1 [[color(0), index(1)]];\n";
    } else {
        s += "    float4 color [[color(0)]];\n";
    }
    if (has_depth_out) s += "    float depth [[depth(any)]];\n";
    s += "};\n\n";

    s += "fragment GxFsOut gx_fs(GxVarying in [[stage_in]],\n"
         "                      float2 point_coord [[point_coord]],\n"
         "                      constant GxUniforms& u [[buffer(1)]],\n"
         "                      texture2d<float> tex0 [[texture(0)]], sampler samp0 [[sampler(0)]],\n"
         "                      texture2d<float> tex1 [[texture(1)]], sampler samp1 [[sampler(1)]],\n"
         "                      texture2d<float> tex2 [[texture(2)]], sampler samp2 [[sampler(2)]],\n"
         "                      texture2d<float> tex3 [[texture(3)]], sampler samp3 [[sampler(3)]],\n"
         "                      texture2d<float> tex4 [[texture(4)]], sampler samp4 [[sampler(4)]],\n"
         "                      texture2d<float> tex5 [[texture(5)]], sampler samp5 [[sampler(5)]],\n"
         "                      texture2d<float> tex6 [[texture(6)]], sampler samp6 [[sampler(6)]],\n"
         "                      texture2d<float> tex7 [[texture(7)]], sampler samp7 [[sampler(7)]]";
    if (k.efb_pal_mask) {
        s += ",\n"
             "                      texture2d<float> pal0 [[texture(8)]],\n"
             "                      texture2d<float> pal1 [[texture(9)]],\n"
             "                      texture2d<float> pal2 [[texture(10)]],\n"
             "                      texture2d<float> pal3 [[texture(11)]],\n"
             "                      texture2d<float> pal4 [[texture(12)]],\n"
             "                      texture2d<float> pal5 [[texture(13)]],\n"
             "                      texture2d<float> pal6 [[texture(14)]],\n"
             "                      texture2d<float> pal7 [[texture(15)]]";
    }
    s += ") {\n";
    s += "  int4 prev = u.reg[0], c0 = u.reg[1], c1 = u.reg[2], c2 = u.reg[3];\n";
    s += "  int4 col0 = int4(round(in.col0 * 255.0f)), col1 = int4(round(in.col1 * 255.0f));\n";
    s += "  int4 tex = int4(0), ras = int4(0), konst = int4(0);\n";
    s += "  int alphabump = 0;\n";
    s += "  float2 tc_prev = float2(0.0f);\n";

    // texcoords (projective divide)
    for (uint32_t i = 0; i < 8; i++) {
        if (i < k.num_texgens)
            W("  float2 uv%u = (in.tex%u.xy + (u.points != 0 ? u.point_off[%u] * (point_coord - 0.5f) * in.tex%u.z : float2(0.0f)))"
              " / (in.tex%u.z == 0.0f ? 1.0f : in.tex%u.z);\n", i, i, i, i, i, i);
        else
            W("  float2 uv%u = float2(0.0f);\n", i);
    }

    // indirect stages
    for (uint32_t i = 0; i < nind; i++) {
        uint32_t map = (k.iref >> (6 * i)) & 7, coord = (k.iref >> (6 * i + 3)) & 7;
        W("  int4 indtex%u = int4(round(tex%u.sample(samp%u, snap_tex_fn(u.texsnap, %u, uv%u * u.indcoordscale[%u] * u.texsize[%u]) / u.texsize[%u]) * 255.0f));\n",
          i, map, map, map, coord, i, map, map);
    }

    for (uint32_t st = 0; st < nstages; st++) {
        uint32_t order = k.order[st / 2] >> ((st & 1) * 12);
        uint32_t map = order & 7, coord = (order >> 3) & 7;
        bool tex_en = (order >> 6) & 1;
        uint32_t chan = (order >> 7) & 7;
        uint32_t cenv = k.cenv[st], aenv = k.aenv[st];
        uint32_t ind = k.indcmd[st];
        W("  // stage %u\n  {\n", st);
        W("    float2 tc = uv%u * u.texsize[%u];\n", coord, map);
        uint32_t bt = ind & 3, fmt = (ind >> 2) & 3, bias = (ind >> 4) & 7, bs = (ind >> 7) & 3, mid = (ind >> 9) & 15;
        uint32_t sw = (ind >> 13) & 7, tw = (ind >> 16) & 7;
        bool fb = (ind >> 20) & 1;
        if (bt < nind && (mid != 0 || bs != 0)) {
            static const int mask[4] = {255, 31, 15, 7};
            W("    int3 icrd = indtex%u.abg & %d;\n", bt, mask[fmt]);
            if (bs) {
                static const char* bsc[4] = {"", "a", "b", "g"};
                static const int bmask[4] = {0xF8, 0xE0, 0xF0, 0xF8};
                W("    alphabump = indtex%u.%s & %d;\n", bt, bsc[bs], bmask[fmt]);
            }
            int b = fmt == 0 ? -128 : 1;
            if (bias & 1) W("    icrd.x += %d;\n", b);
            if (bias & 2) W("    icrd.y += %d;\n", b);
            if (bias & 4) W("    icrd.z += %d;\n", b);
            if (mid >= 1 && mid <= 3) {
                uint32_t m = mid - 1;
                W("    float2 ioff = float2(dot(float3(u.indmtx[%u].xyz), float3(icrd)), dot(float3(u.indmtx[%u].xyz), float3(icrd))) * exp2(float(u.indscale[%u])) / 1024.0f;\n",
                  m * 2, m * 2 + 1, m);
            } else if (mid >= 5 && mid <= 7) {
                W("    float2 ioff = tc * float(icrd.x) / 256.0f * exp2(float(u.indscale[%u]));\n", mid - 5);
            } else if (mid >= 9 && mid <= 11) {
                W("    float2 ioff = tc * float(icrd.y) / 256.0f * exp2(float(u.indscale[%u]));\n", mid - 9);
            } else {
                W("    float2 ioff = float2(0.0f);\n");
            }
        } else {
            W("    float2 ioff = float2(0.0f);\n");
        }
        static const float wrapsz[8] = {0, 256, 128, 64, 32, 16, 0.001f, 0};
        if (sw == 6) W("    tc.x = 0.0f;\n");
        else if (sw) W("    tc.x = gx_mod(tc.x, %.1ff);\n", wrapsz[sw]);
        if (tw == 6) W("    tc.y = 0.0f;\n");
        else if (tw) W("    tc.y = gx_mod(tc.y, %.1ff);\n", wrapsz[tw]);
        W("    tc += ioff;\n");
        if (fb) W("    tc += tc_prev;\n");
        W("    tc_prev = tc;\n");

        // texture lookup
        const uint32_t pal_bits = ((k.efb_pal_mask >> (8 + map)) & 1) ? 8 : ((k.efb_pal_mask >> map) & 1) ? 4 : 0;
        if (tex_en && !tex_white && pal_bits) {
            uint32_t tswap = (aenv >> 2) & 3;
            W("    float4 tf = tex%u.sample(samp%u, snap_tex_fn(u.texsnap, %u, tc) / u.texsize[%u]);\n",
              map, map, map, map);
            W("    tf = pal%u.read(uint2(uint(clamp(int(round(tf.r * %.1ff)), 0, %d)), 0u), 0);\n",
              map, pal_bits == 8 ? 255.0 : 15.0, pal_bits == 8 ? 255 : 15);
            W("    tex = int4(round(tf * 255.0f)).%s;\n", swizzle(k, tswap).c_str());
        } else if (tex_en && !tex_white) {
            uint32_t tswap = (aenv >> 2) & 3;
            W("    tex = int4(round(tex%u.sample(samp%u, snap_tex_fn(u.texsnap, %u, tc) / u.texsize[%u]) * 255.0f)).%s;\n",
              map, map, map, map, swizzle(k, tswap).c_str());
        } else {
            W("    tex = int4(255);\n");
        }

        // rasterized color
        {
            uint32_t rswap = aenv & 3;
            std::string sw_ = swizzle(k, rswap);
            if (ras_white) W("    ras = int4(255);\n");
            else switch (chan) {
            case 0: W("    ras = col0.%s;\n", sw_.c_str()); break;
            case 1: W("    ras = col1.%s;\n", sw_.c_str()); break;
            case 5: W("    ras = int4(alphabump);\n"); break;
            case 6: W("    ras = int4(alphabump | (alphabump >> 5));\n"); break;
            default: W("    ras = int4(0);\n"); break;
            }
        }
        W("    konst = u.kstage[%u];\n", st);

        // color combiner
        {
            uint32_t d = cenv & 15, c = (cenv >> 4) & 15, b = (cenv >> 8) & 15, a = (cenv >> 12) & 15;
            uint32_t bias_ = (cenv >> 16) & 3, op = (cenv >> 18) & 1, clamp = (cenv >> 19) & 1, scale = (cenv >> 20) & 3, dest = (cenv >> 22) & 3;
            W("    int3 ca = %s & 255, cb = %s & 255, cc = %s & 255, cd = %s;\n", kMtlColorIn[a], kMtlColorIn[b], kMtlColorIn[c], kMtlColorIn[d]);
            if (bias_ != 3) {
                static const char* biast[3] = {"", " + 128", " - 128"};
                static const char* sl[4] = {"", " << 1", " << 2", ""};
                static const char* lb[4] = {"", " + 128", "", " + 127"};
                W("    int3 ccx = cc + (cc >> 7);\n");
                W("    int3 cr = (((cd%s)%s) %c ((((ca * (256 - ccx) + cb * ccx)%s)%s) >> 8))%s;\n",
                  biast[bias_], sl[scale], op ? '-' : '+', sl[scale],
                  lb[2 * op + (scale != 3 ? 1 : 0)], scale == 3 ? " / 2" : "");
            } else {
                uint32_t mode = (scale << 1) | op;
                switch (mode) {
                case 0: W("    int3 cr = cd + ((ca.r > cb.r) ? cc : int3(0));\n"); break;
                case 1: W("    int3 cr = cd + ((ca.r == cb.r) ? cc : int3(0));\n"); break;
                case 2: W("    int3 cr = cd + (((ca.g << 8 | ca.r) > (cb.g << 8 | cb.r)) ? cc : int3(0));\n"); break;
                case 3: W("    int3 cr = cd + (((ca.g << 8 | ca.r) == (cb.g << 8 | cb.r)) ? cc : int3(0));\n"); break;
                case 4: W("    int3 cr = cd + (((ca.b << 16 | ca.g << 8 | ca.r) > (cb.b << 16 | cb.g << 8 | cb.r)) ? cc : int3(0));\n"); break;
                case 5: W("    int3 cr = cd + (((ca.b << 16 | ca.g << 8 | ca.r) == (cb.b << 16 | cb.g << 8 | cb.r)) ? cc : int3(0));\n"); break;
                case 6: W("    int3 cr = cd + select(int3(0), int3(1), ca > cb) * cc;\n"); break;
                case 7: W("    int3 cr = cd + select(int3(0), int3(1), ca == cb) * cc;\n"); break;
                }
            }
            if (clamp) W("    %s.rgb = clamp(cr, 0, 255);\n", kMtlDest[dest]);
            else W("    %s.rgb = clamp(cr, -1024, 1023);\n", kMtlDest[dest]);
        }

        // alpha combiner
        {
            uint32_t d = (aenv >> 4) & 7, c = (aenv >> 7) & 7, b = (aenv >> 10) & 7, a = (aenv >> 13) & 7;
            uint32_t bias_ = (aenv >> 16) & 3, op = (aenv >> 18) & 1, clamp = (aenv >> 19) & 1, scale = (aenv >> 20) & 3, dest = (aenv >> 22) & 3;
            W("    int aa = %s & 255, ab = %s & 255, ac = %s & 255, ad = %s;\n", kMtlAlphaIn[a], kMtlAlphaIn[b], kMtlAlphaIn[c], kMtlAlphaIn[d]);
            if (bias_ != 3) {
                static const char* biast[3] = {"", " + 128", " - 128"};
                static const char* sl[4] = {"", " << 1", " << 2", ""};
                static const char* lb[4] = {"", " + 128", "", " + 127"};
                W("    int acx = ac + (ac >> 7);\n");
                W("    int ar = (((ad%s)%s) %c ((((aa * (256 - acx) + ab * acx)%s)%s) >> 8))%s;\n",
                  biast[bias_], sl[scale], op ? '-' : '+', sl[scale],
                  lb[2 * op + (scale != 3 ? 1 : 0)], scale == 3 ? " / 2" : "");
            } else {
                uint32_t mode = (scale << 1) | op;
                switch (mode) {
                case 0: W("    int ar = ad + ((ca.r > cb.r) ? ac : 0);\n"); break;
                case 1: W("    int ar = ad + ((ca.r == cb.r) ? ac : 0);\n"); break;
                case 2: W("    int ar = ad + (((ca.g << 8 | ca.r) > (cb.g << 8 | cb.r)) ? ac : 0);\n"); break;
                case 3: W("    int ar = ad + (((ca.g << 8 | ca.r) == (cb.g << 8 | cb.r)) ? ac : 0);\n"); break;
                case 4: W("    int ar = ad + (((ca.b << 16 | ca.g << 8 | ca.r) > (cb.b << 16 | cb.g << 8 | cb.r)) ? ac : 0);\n"); break;
                case 5: W("    int ar = ad + (((ca.b << 16 | ca.g << 8 | ca.r) == (cb.b << 16 | cb.g << 8 | cb.r)) ? ac : 0);\n"); break;
                case 6: W("    int ar = ad + ((aa > ab) ? ac : 0);\n"); break;
                case 7: W("    int ar = ad + ((aa == ab) ? ac : 0);\n"); break;
                }
            }
            if (clamp) W("    %s.a = clamp(ar, 0, 255);\n", kMtlDest[dest]);
            else W("    %s.a = clamp(ar, -1024, 1023);\n", kMtlDest[dest]);
        }
        s += "  }\n";
    }

    s += "  int4 outc = prev & 255;\n";

    // alpha test
    {
        uint32_t f0 = k.alpha_func & 7, f1 = (k.alpha_func >> 3) & 7, logic = (k.alpha_func >> 6) & 3;
        char t0[128], t1[128];
        snprintf(t0, sizeof(t0), kMtlCompare[f0], "outc.a", "u.alpharef.x");
        snprintf(t1, sizeof(t1), kMtlCompare[f1], "outc.a", "u.alpharef.y");
        static const char* lop[4] = {"&&", "||", "!=", "=="};
        if (!(f0 == 7 && f1 == 7 && logic == 0) && !no_alpha_test)
            W("  if (!(%s %s %s)) discard_fragment();\n", t0, lop[logic], t1);
    }

    // fog
    if (!no_fog) {
        s += "  int fsel = u.fogmode & 7;\n"
             "  if (fsel >= 2) {\n"
             "    float zs = clamp(in.fogz.x / in.fogz.y, 0.0f, 1.0f) * 16777215.0f;\n"
             "    float ze = (u.fogmode & 8) != 0 ? u.fog.x * (zs / 16777215.0f)\n"
             "                                    : (u.fog.x * 16777216.0f) / (u.fog.z - floor(zs / exp2(u.fog.w)));\n"
             "    float fog = clamp(ze - u.fog.y, 0.0f, 1.0f);\n"
             "    if (fsel == 4) fog = 1.0f - exp2(-8.0f * fog);\n"
             "    else if (fsel == 5) fog = 1.0f - exp2(-8.0f * fog * fog);\n"
             "    else if (fsel == 6) fog = exp2(-8.0f * (1.0f - fog));\n"
             "    else if (fsel == 7) fog = exp2(-8.0f * (1.0f - fog) * (1.0f - fog));\n"
             "    float3 fc = mix(float3(outc.rgb), u.fogcolor.xyz * 255.0f, fog);\n"
             "    outc.rgb = int3(round(fc));\n"
             "  }\n";
    }

    s += "  GxFsOut o;\n";
    const char* fragz = "in.pos.z";
    if (zfreeze) {
        s += "  float zfrag = u.zplane.w != 0.0f ? clamp(u.zplane.x * in.pos.x + u.zplane.y * in.pos.y + u.zplane.z, 0.0f, 1.0f) : in.pos.z;\n";
        if (!k.ztex) s += "  o.depth = zfrag;\n";
        fragz = "zfrag";
    }
    if (k.ztex) {
        static const char* kZTexel[4] = {"tex.a", "(tex.a << 8 | tex.r)", "(tex.r << 16 | tex.g << 8 | tex.b)",
                                         "(tex.r << 16 | tex.g << 8 | tex.b)"};
        W("  int ztexel = (%s) + u.zbias;\n", kZTexel[k.ztex & 3]);
        if (((k.ztex >> 2) & 3) == 1) W("  ztexel += int(%s * 16777215.0f);\n", fragz);
        s += "  o.depth = float(ztexel & 0xFFFFFF) / 16777215.0f;\n";
    }
    s += "  o.color = float4(outc) / 255.0f;\n";
    if (k.dst_alpha == 2) s += "  o.src1 = o.color;\n";
    if (k.dst_alpha) s += "  o.color.a = u.dstalpha;\n";
    s += "  return o;\n}\n";
    return s;
}

std::string gen_metal_utility_shaders() {
    return R"(
#include <metal_stdlib>
using namespace metal;

struct QuadOut {
    float4 pos [[position]];
    float2 uv;
};

struct CopyUniforms {
    float4 rect;
    int mode;
    int _pad[3];
};

vertex QuadOut quad_vs(uint vid [[vertex_id]], constant CopyUniforms& u [[buffer(1)]]) {
    float2 p = float2(vid & 1, vid >> 1);
    QuadOut o;
    o.uv = mix(u.rect.xy, u.rect.zw, p);
    // p.y = 0 -> top of target (+1 in Metal NDC), p.y = 1 -> bottom (-1 in Metal NDC).
    o.pos = float4(p.x * 2.0f - 1.0f, 1.0f - p.y * 2.0f, 0.0f, 1.0f);
    return o;
}

fragment float4 copy_fs(QuadOut in [[stage_in]],
                        constant CopyUniforms& u [[buffer(1)]],
                        texture2d<float> src [[texture(0)]],
                        texture2d<float> depth [[texture(1)]],
                        sampler samp [[sampler(0)]],
                        sampler dsamp [[sampler(1)]]) {
    float4 c = src.sample(samp, in.uv);
    if ((u.mode & 32) != 0) {
        float z = depth.sample(dsamp, in.uv).r;
        uint zi = min(uint(z * 16777215.0f + 0.5f), 16777215u);
        c = float4(float((zi >> 16) & 255u), float((zi >> 8) & 255u), float(zi & 255u), 255.0f) / 255.0f;
        c = float4(c.r, c.g, c.b, c.r);
        int dfmt = u.mode & 15;
        if (dfmt == 11) c = float4(c.g, c.r, c.b, c.a);
        else if (dfmt == 12) c = float4(c.r, c.b, c.g, c.a);
    }
    int fmt = u.mode & 15;
    bool intensity = (u.mode & 16) != 0;
    if (intensity) {
        float y = clamp(dot(c.rgb, float3(0.257f, 0.504f, 0.098f)) + 16.0f / 255.0f, 0.0f, 1.0f);
        c.rgb = float3(y);
        if (fmt == 0) c = float4(floor(floor(y * 255.0f + 0.5f) / 16.0f) / 15.0f);
        else if (fmt == 1) c = float4(y);
    }
    if (fmt == 7) c = float4(c.a);
    else if (fmt == 0 && !intensity) c = float4(floor(c.r * 15.0f + 0.5f) / 15.0f);
    else if (fmt == 8) c = float4(c.r);
    else if (fmt == 9) c = float4(c.g);
    else if (fmt == 10) c = float4(c.b);
    else if (fmt == 1 && !intensity) c = float4(c.r);
    else if (fmt == 11) c = float4(c.g, c.g, c.g, c.r);
    else if (fmt == 12) c = float4(c.b, c.b, c.b, c.g);
    if (fmt == 4) c.a = 1.0f;
    return c;
}

fragment float4 blit_fs(QuadOut in [[stage_in]],
                        texture2d<float> src [[texture(0)]],
                        sampler samp [[sampler(0)]]) {
    return float4(src.sample(samp, in.uv).rgb, 1.0f);
}

struct ClearUniforms {
    float4 color;
    float depth;
    float _pad[3];
};

struct ClearOut {
    float4 pos [[position]];
};

struct ClearFsOut {
    float4 color [[color(0)]];
    float depth [[depth(any)]];
};

vertex ClearOut clear_vs(uint vid [[vertex_id]]) {
    float2 p = float2(vid & 1, vid >> 1);
    ClearOut o;
    o.pos = float4(p.x * 2.0f - 1.0f, 1.0f - p.y * 2.0f, 0.0f, 1.0f);
    return o;
}

fragment ClearFsOut clear_fs(constant ClearUniforms& u [[buffer(1)]]) {
    ClearFsOut o;
    o.color = u.color;
    o.depth = u.depth;
    return o;
}
)";
}

}  // namespace gx

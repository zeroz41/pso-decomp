#pragma once
#include "shadergen.h"
#include <cstdint>
#include <string>

namespace gx {

// Uniform buffer uploaded per draw to both vertex and fragment Metal shaders (buffer(1)).
// Explicit 16-byte/8-byte aligned types only (no bare float3/int3).
struct alignas(16) GxUniforms {
    float proj[16];          // column-major 4x4 projection
    float vp_a[4];           // {2*(ox-xoff)/W - 1, 2*sx/W, 2*(oy-yoff)/H - 1, 2*sy/H}
    float vp_b[4];           // {vp_far/16777215, sz/16777215, 0, 0}  (Metal NDC Z in [0, 1])
    float zproj[4];          // {p4, p5, persp ? -1 : 0, persp ? 0 : 1}
    int32_t reg[4][4];       // tev_reg[0..3]
    int32_t kstage[16][4];   // per-stage konst
    float texsize[8][2];     // per-map dimensions
    int32_t indmtx[6][4];    // 3x2 indirect matrices (.xyz used)
    int32_t indscale[4];     // [0..2] used
    float indcoordscale[4][2];
    float fog[4];            // A, C, bmag, bshift
    float fogcolor[4];       // .xyz used
    float zplane[4];         // depth plane in Metal EFB window coords
    float point_off[8];      // point sprite texcoord offset ranges
    int32_t alpharef[2];     // ref0, ref1
    int32_t fogmode;
    int32_t zbias;
    int32_t points;
    int32_t texsnap;
    int32_t clip_disable;
    int32_t _pad0;
    float point_size;
    float dstalpha;
    float _pad1[2];
};

static_assert(sizeof(GxUniforms) <= 4096, "GxUniforms must fit Metal setVertexBytes limit");

std::string gen_metal_vertex_shaders();
std::string gen_metal_pixel_shader(const ShaderKey& k);
std::string gen_metal_utility_shaders();

}  // namespace gx

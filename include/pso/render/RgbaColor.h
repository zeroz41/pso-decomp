#ifndef PSO_RENDER_RGBACOLOR_H
#define PSO_RENDER_RGBACOLOR_H
#include "types.h"
#include "pso/system/ByteOrder.h"

// The bytes of an RGBA colour word as GX takes it, red in the top byte and alpha in the bottom one. In memory they
// are r, g, b, a on a big-endian CPU and a, b, g, r on a little-endian one.
struct RgbaBytes {
#if PSO_LITTLE_ENDIAN
    u8 a, b, g, r;
#else
    u8 r, g, b, a;
#endif
};

// An RGBA colour word or its bytes.
union RgbaColor {
    u32 color;
    RgbaBytes rgba;
};

#endif

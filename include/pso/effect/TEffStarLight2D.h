#ifndef PSO_TEFFSTARLIGHT2D_H
#define PSO_TEFFSTARLIGHT2D_H
#include "pso/system/task/TObject.h"
#include "types.h"
#include "ByteOrder.h"
#include "pso/render/ColorLineList.h"
#include <stddef.h>
#include <dolphin/mtx/GeoTypes.h>

union StarLightColor {
    struct {
#if PSO_LITTLE_ENDIAN
        u8 b, g, r, a;
#else
        u8 a, r, g, b;
#endif
    } channels;

    u32 packed;
};

struct StarLightParameters {
    f32 width;
    f32 speed;
    StarLightColor color;
    s32 blend_mode;
    f32 alpha_step;
    void copy_from(StarLightParameters *source);
};

class TEffStarLight2D : public TObject {
public:
    static const char *class_name;
    TEffStarLight2D(Vec *position, StarLightParameters *parameters, TObject *parent);
    virtual ~TEffStarLight2D();
    virtual void render();
    virtual void run_task();

public:
    void set_parameters(StarLightParameters *source);
    void copy_position(const Vec *position);
    void queue_child_destruction();
    void draw_segment(NJS_POINT2 *a, NJS_POINT2 *b, NJS_POINT2 *c, NJS_POINT2 *d, s32 index);

    NJS_POINT2 screen_position;
    NJS_POINT2 previous_screen_position;
    Vec position;
    StarLightParameters parameters;
};

LAYOUT_ASSERT(StarLightColorSize, sizeof(StarLightColor) == 4);
LAYOUT_ASSERT(StarLightParametersSize, sizeof(StarLightParameters) == 0x14);
LAYOUT_ASSERT(TEffStarLight2DSize, sizeof(TEffStarLight2D) == 0x4C);
LAYOUT_ASSERT(StarLightPositionOffset, offsetof(TEffStarLight2D, position) == 0x2C);
LAYOUT_ASSERT(StarLightParametersOffset, offsetof(TEffStarLight2D, parameters) == 0x38);

#endif

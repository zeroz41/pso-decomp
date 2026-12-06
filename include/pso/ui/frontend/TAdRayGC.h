#ifndef PSO_UI_FRONTEND_TADRAYGC_H
#define PSO_UI_FRONTEND_TADRAYGC_H

#include "pso/system/task/TObject.h"
#include "types.h"

struct NJS_TEXLIST;

// run_task advances the state by frames.
enum TAdRayGC_state {
    RAY_STATE_LEFT = 0,  // the left ray only
    RAY_STATE_BOTH = 1,  // from frame 13
    RAY_STATE_RIGHT = 2, // from frame 19, until frame 32 ends the object
};

// draw_ray_quads' side: the f128_ray_left / f128_ray_right textures on the left / right half of the screen.
enum TAdRayGC_side {
    RAY_SIDE_LEFT = 0,
    RAY_SIDE_RIGHT = 1,
};

class TAdRayGC : public TObject {
public:
    static const char *name;
    static NJS_TEXLIST *ray_texture_list;
    TAdRayGC(TObject *parent);
    virtual ~TAdRayGC();
    virtual void run_task();
    virtual void render();

public:
    void draw_ray_quads(s32 frame, s32 color, TAdRayGC_side side);
    static void destroy_instance();
    TAdRayGC_state state; // 0x1C
    s32 frames;           // 0x20: frames since the ray started; picks the ray texture
};

LAYOUT_ASSERT(TAdRayGC_size, sizeof(TAdRayGC) == 0x24);

void register_texture_f128_ray(void);

#endif

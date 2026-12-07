#ifndef PSO_UI_FRONTEND_TADRAYGC_H
#define PSO_UI_FRONTEND_TADRAYGC_H

#include "pso/system/task/TObject.h"
#include "types.h"

struct NJS_TEXLIST;

class TAdRayGC : public TObject {
public:
    // run_task advances the state by frames.
    enum state_id {
        STATE_LEFT = 0,  // the left ray only
        STATE_BOTH = 1,  // from frame 13
        STATE_RIGHT = 2, // from frame 19, until frame 32 ends the object
    };

    // draw_ray_quads' side: the f128_ray_left / f128_ray_right textures on the left / right half of the screen.
    enum side_id {
        SIDE_LEFT = 0,
        SIDE_RIGHT = 1,
    };

    static const char *name;
    static NJS_TEXLIST *ray_texture_list;
    TAdRayGC(TObject *parent);
    virtual ~TAdRayGC();
    virtual void run_task();
    virtual void render();

public:
    void draw_ray_quads(s32 frame, s32 color, side_id side);
    static void destroy_instance();
    state_id state; // 0x1C
    s32 frames;     // 0x20: frames since the ray started; picks the ray texture
};

LAYOUT_ASSERT(TAdRayGC_size, sizeof(TAdRayGC) == 0x24);

void register_texture_f128_ray(void);

#endif

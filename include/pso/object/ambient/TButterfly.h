#ifndef PSO_OBJECT_AMBIENT_TBUTTERFLY_H
#define PSO_OBJECT_AMBIENT_TBUTTERFLY_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

struct ObjectSetData;

enum TButterfly_state {
    BUTTERFLY_HOVER = 0,
    BUTTERFLY_DRIFT = 1,
    BUTTERFLY_TURN = 2, // drifts while turning
};

struct TButterfly : public TObjBase {
    TButterfly(TObject *parent, ObjectSetData *set_data);
    virtual ~TButterfly();
    void init_motion();
    virtual void render();
    virtual void run_task();
    static void load_resources();
    static void destroy_instance();
    void draw_model();
    static void *create(ObjectSetData *set_data);

    Vec home_position; // where it spawned; y is the height it hovers around
    Vec velocity;
    f32 motion_frame; // frame passed to draw_ginja_model_with_motion, wraps at 5
    f32 phase_speed;  // added to motion_frame every frame
    f32 lift;
    s16 timer;   // frames left in the current state
    s16 angle;   // sine angle of the height it bobs to
    u8 state;    // TButterfly_state
    u8 alt_mode; // swaps the climb for a dive until motion_frame wraps
    u8 turn_dir; // BUTTERFLY_TURN: 0 turns one way, 1 the other
    u8 pad_bb[0x1];
};

LAYOUT_ASSERT(TButterfly_size, sizeof(TButterfly) == 0xBC);

#endif

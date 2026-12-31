#ifndef PSO_BOSS_DARKFALZ_TOBJDFUSOTOWER_H
#define PSO_BOSS_DARKFALZ_TOBJDFUSOTOWER_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

struct TObjDFUsoTower : public TObjBase {
    // What run_task does with fade_alpha: follow the camera's distance (up to 0.4), or step it to 1 or to 0.
    enum fade_state_id {
        FADE_BY_CAMERA_DISTANCE = 0,
        FADE_IN = 1,
        FADE_OUT = 2,
    };

    TObjDFUsoTower(TObject *parent);
    virtual ~TObjDFUsoTower();
    fade_state_id fade_state;
    static TObjDFUsoTower *create(TObject *parent);
    virtual void render();
    virtual void run_task();
    f32 fade_alpha;
    void set_fade_state(fade_state_id state);
    static const char *name;
};

LAYOUT_ASSERT(TObjDFUsoTower_state_offset, offsetof(TObjDFUsoTower, fade_state) == 0x90);
LAYOUT_ASSERT(TObjDFUsoTower_alpha_offset, offsetof(TObjDFUsoTower, fade_alpha) == 0x94);
LAYOUT_ASSERT(TObjDFUsoTower_size, sizeof(TObjDFUsoTower) == 0x98);

inline void TObjDFUsoTower::set_fade_state(fade_state_id state) {
    fade_state = state;
}

#endif

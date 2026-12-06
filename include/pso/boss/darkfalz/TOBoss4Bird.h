#ifndef PSO_BOSS_DARKFALZ_TOBOSS4BIRD_H
#define PSO_BOSS_DARKFALZ_TOBOSS4BIRD_H

#include "types.h"
#include "pso/boss/darkfalz/TOBoss4.h"
#include "pso/system/NinjaTypes.h"

// TOBoss4Bird::state.
enum TOBoss4Bird_state {
    BOSS4_BIRD_STATE_PICK_TARGET = 0,
    BOSS4_BIRD_STATE_FLY_TO_TARGET = 1,
};

// A flock of birds circling its set position, bobbing up and down.
struct TOBoss4Bird : public TOBoss4 {
    TOBoss4Bird(ObjectSetData *set_data);
    virtual ~TOBoss4Bird();
    virtual void run_task();
    virtual void render();
    static void *create(ObjectSetData *set_data);
    static const char *class_name;
    NJS_MOTION *motion;
    f32 animation_end_frame;
    f32 animation_step;
    f32 animation_frame;
    f32 speed;
    f32 wander_height;
    f32 wander_radius; // also the squared arrival distance
    TOBoss4Bird_state state;
    s32 count; // 1-6, set param 4 + 3
    Vec *offsets;
    s32 *angles;
    Vec target;
    f32 bob_height;
    f32 bob_offset;
    f32 bob_rate;
    s32 bob_angle_step;
    s32 bob_angle;
    s32 flight_timer;
};

LAYOUT_ASSERT(TOBoss4Bird_size, sizeof(TOBoss4Bird) == 0xE8);
#endif

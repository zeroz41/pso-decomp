#ifndef PSO_BOSS_BARBARAY_TBOSS7TENTACLE_H
#define PSO_BOSS_BARBARAY_TBOSS7TENTACLE_H
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"
#include "types.h"
#include <stddef.h>

struct NJS_OBJECT;
struct NJS_MOTION;

// TBoss7Tentacle::state and next_state.
enum TBoss7Tentacle_state {
    BARBA_RAY_TENTACLE_STATE_SWAY = 0,
    BARBA_RAY_TENTACLE_STATE_RAISE = 1,
    BARBA_RAY_TENTACLE_STATE_AIM = 2,
    BARBA_RAY_TENTACLE_STATE_STRIKE = 3,
    BARBA_RAY_TENTACLE_STATE_TURN_TO_REST = 4,
    BARBA_RAY_TENTACLE_STATE_DROP_BACK = 5,
};

// attack_phase, the steps of BARBA_RAY_TENTACLE_STATE_STRIKE.
enum TBoss7Tentacle_attack_phase {
    BARBA_RAY_TENTACLE_ATTACK_SHRINK = 0,
    BARBA_RAY_TENTACLE_ATTACK_REACH_OUT = 1,
    BARBA_RAY_TENTACLE_ATTACK_HOLD = 2,
    BARBA_RAY_TENTACLE_ATTACK_PULL_BACK = 3,
};

// One of Barba Ray's four tentacles. state is the running behaviour; next_state is the one requested, entered by
// switch_state().
class TBoss7Tentacle : public TObject {
public:
    // flags bit: the tentacle shrinks out of sight (update_extend_amount) while set.
    enum { HIDDEN = 2 };

    TBoss7Tentacle(TObject *parent, const f32 (*joint)[4], s32 index);
    virtual ~TBoss7Tentacle();
    void request_strike();
    void enter_sway();
    virtual void render();
    virtual void run_task();

public:
    void update_extend_amount();
    void switch_state();
    void shape_strike_arc(f32 length);
    void advance_path_position();
    void enter_drop_back();
    void reset_state();
    void setup_state();
    void enter_turn_to_rest();
    void enter_raise();
    void request_aim();
    void request_turn_to_rest();
    void request_sway();
    void init_segments();
    void start_attack_at_position(const Vec *target, s32 hold_time);
    s32 is_attack_finished();
    void speed_up_sway();
    void drop_back();
    void raise();
    void enable_retract();
    void enable_extend();
    // Load and release the shared tentacle model nodes (the boss's resource callback table, as the
    // TBoss7Crawfish pair next to them).
    static void load_static_resource();
    static void destroy_instance();

    NJS_OBJECT *model;
    NJS_MOTION *motion; // get_boss7_motion(17)
    Vec scale;
    TBoss7Tentacle_state state;
    TBoss7Tentacle_state next_state;
    TBoss7Tentacle_attack_phase attack_phase; // BARBA_RAY_TENTACLE_STATE_STRIKE: shrink, reach out, hold, pull back
    u32 flags;
    Vec position; // the joint's origin, set while striking
    s32 index;    // which of the four tentacles; picks its angle-table entries
    Vec segment_pos[14];
    s32 segment_ang[14];
    const f32 (*joint)[4]; // the boss matrix the tentacle hangs from
    f32 frame;
    f32 frame_speed;
    s32 yaw;
    s32 pitch;
    s32 sway_speed;
    s32 sway_phase;
    Vec target;
    f32 reach;
    f32 bend;
    f32 segment_scale;
    s32 timer;
    s32 hold_time;
    static Vec segment_offsets[14];
    static u32 needle_offsets[14];
    static const char *name;
    static const s32 target_angle_table[4];
};

LAYOUT_ASSERT(TBoss7TentacleSegmentPos, offsetof(TBoss7Tentacle, segment_pos) == 0x50);
LAYOUT_ASSERT(TBoss7TentacleJoint, offsetof(TBoss7Tentacle, joint) == 0x130);
LAYOUT_ASSERT(TBoss7TentacleReach, offsetof(TBoss7Tentacle, reach) == 0x158);
LAYOUT_ASSERT(TBoss7Tentacle_size, sizeof(TBoss7Tentacle) == 0x16C);

// The striking tentacle's draw scale (TBoss7Tentacle::render, BARBA_RAY_TENTACLE_STATE_STRIKE).
extern const f32 boss7_tentacle_draw_scale[3];
extern const s32 boss7_tentacle_angle_table[4];
extern const char *boss7_tentacle_needle_name_ptr;

#endif

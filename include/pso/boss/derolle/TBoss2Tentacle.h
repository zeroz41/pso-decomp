#ifndef PSO_BOSS_DEROLLE_TBOSS2TENTACLE_H
#define PSO_BOSS_DEROLLE_TBOSS2TENTACLE_H
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"
#include "types.h"
#include <stddef.h>

// TBoss2Tentacle::state and next_state.
enum TBoss2Tentacle_state {
    DE_ROL_LE_TENTACLE_STATE_SWAY = 0,
    DE_ROL_LE_TENTACLE_STATE_RAISE = 1,
    DE_ROL_LE_TENTACLE_STATE_AIM = 2,
    DE_ROL_LE_TENTACLE_STATE_STRIKE = 3,
    DE_ROL_LE_TENTACLE_STATE_TURN_TO_REST = 4,
    DE_ROL_LE_TENTACLE_STATE_DROP_BACK = 5,
};

// attack_phase, the steps of DE_ROL_LE_TENTACLE_STATE_STRIKE.
enum TBoss2Tentacle_attack_phase {
    DE_ROL_LE_TENTACLE_ATTACK_SHRINK = 0,
    DE_ROL_LE_TENTACLE_ATTACK_REACH_OUT = 1,
    DE_ROL_LE_TENTACLE_ATTACK_HOLD = 2,
    DE_ROL_LE_TENTACLE_ATTACK_PULL_BACK = 3,
};

// One of De Rol Le's four tentacles (twin of Barba Ray's TBoss7Tentacle). state is the running behaviour;
// next_state is the one requested, entered at the top of run_task().
struct NJS_MOTION;

class TBoss2Tentacle : public TObject {
public:
    TBoss2Tentacle(TObject *parent, const f32 (*joint)[4], s32 index);
    virtual ~TBoss2Tentacle();
    void request_strike();
    void enter_sway();
    virtual void render();
    virtual void run_task();

public:
    // Load and release the shared tentacle model nodes (the boss's resource callbacks).
    static void load_shared_model();
    static void release_shared_model();

    void run_task_stub();
    void strike_arc_stub();
    void shape_strike_arc(f32 length);
    void advance_motion_position();
    void enter_drop_back();
    void reset();
    void init_motion_from_table();
    void enter_turn_to_rest();
    void enter_raise();
    void request_drop_back();
    void request_aim();
    void request_turn_to_rest();
    void request_raise();
    void request_sway();
    void reset_segment_points();
    void speed_up_sway();
    void drop_back();
    void start_attack_at_target(const Vec *target_pos, s32 hold_time);
    void raise();
    // state == DE_ROL_LE_TENTACLE_STATE_TURN_TO_REST. Name inferred from the body.
    s32 is_turning_to_rest();

    TBoss2Tentacle_state state;
    TBoss2Tentacle_state next_state;
    TBoss2Tentacle_attack_phase attack_phase; // DE_ROL_LE_TENTACLE_STATE_STRIKE: shrink, reach out, hold, pull back
    u8 pad_28[0x4];
    s32 index; // which of the four tentacles; picks its angle-table entries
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
    Vec position; // the joint's origin, set while striking
    s32 timer;
    f32 segment_scale;
    s32 hold_time;
    static const char *name;
    static Vec segment_points[14];
    static NJS_MOTION *motion_data;
    static s32 segment_point_defaults[14];
};

LAYOUT_ASSERT(TBoss2TentacleSegmentPos, offsetof(TBoss2Tentacle, segment_pos) == 0x30);
LAYOUT_ASSERT(TBoss2TentacleSegmentAngles, offsetof(TBoss2Tentacle, segment_ang) == 0xD8);
LAYOUT_ASSERT(TBoss2TentacleJoint, offsetof(TBoss2Tentacle, joint) == 0x110);
LAYOUT_ASSERT(TBoss2TentacleTarget, offsetof(TBoss2Tentacle, target) == 0x12C);
LAYOUT_ASSERT(TBoss2TentaclePosition, offsetof(TBoss2Tentacle, position) == 0x140);
LAYOUT_ASSERT(TBoss2TentacleHoldTime, offsetof(TBoss2Tentacle, hold_time) == 0x154);
LAYOUT_ASSERT(TBoss2TentacleReach, offsetof(TBoss2Tentacle, reach) == 0x138);
LAYOUT_ASSERT(TBoss2Tentacle_size, sizeof(TBoss2Tentacle) == 0x158);

#endif

#ifndef PSO_OBJECT_AMBIENT_TOBJGRASS_H
#define PSO_OBJECT_AMBIENT_TOBJGRASS_H

#include <stddef.h>
#include "types.h"
#include "pso/object/base/EntityId.h"

struct NJS_OBJECT;
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/TAppearAlpha.h"
#include "pso/effect/TAttackTrace.h"

struct NJS_OBJECT;

struct TObjGrass : public TObjEnemy {
    // The mode numbers, named after the handlers run_task calls for them (mode 9 runs nothing).
    enum mode_id {
        MODE_IDLE = 0, // update_ai: fades in, then picks the next action
        MODE_MOVE_FORWARD = 1,
        MODE_CHASE_TARGET = 2,
        MODE_SWING_ATTACK = 3,
        MODE_CHARGE_ATTACK = 4,
        MODE_WEB_ATTACK = 5,
        MODE_MISS = 6, // update, set by run_miss_reaction
        MODE_HIT_REACTION = 7,
        MODE_DYING = 8,
        MODE_UNUSED = 9, // empty; nothing sets it
    };

    // The rows of grass_attack_params, as run_attack_action starts them.
    enum attack_choice_id {
        ATTACK_SWING = 0,
        ATTACK_WEB = 1,
        ATTACK_CHARGE = 2,
    };

    // TObjAction::phase in MODE_IDLE (update_ai).
    enum idle_phase_id {
        IDLE_PHASE_START_FADE_IN = 0,
        IDLE_PHASE_FADE_IN = 1,     // until the colour fade reaches its maximum
        IDLE_PHASE_PICK_ACTION = 2, // runs the move_mode behaviour
    };

    // TObjAction::phase in MODE_CHASE_TARGET (update_chase_target).
    enum chase_phase_id {
        CHASE_PHASE_TURN = 0,   // moves toward the target until it faces it within the attack angle
        CHASE_PHASE_PURSUE = 1, // pursues the target until it is within reach
    };

    // TObjAction::phase in the attack modes (update_swing_attack, update_charge_attack, update_web_attack).
    enum attack_phase_id {
        ATTACK_PHASE_AIM = 0,          // turns toward the target until it is within the attack angle
        ATTACK_PHASE_STRIKE = 1,       // the swing, the charge or the web shot
        ATTACK_PHASE_RECOVER = 2,      // counts timer down, then ends the attack
        ATTACK_PHASE_CHARGE_START = 3, // update_charge_attack: invulnerable until motion 7 ends, then STRIKE
    };

    // TObjAction::phase in MODE_DYING (update_dying).
    enum dying_phase_id {
        DYING_PHASE_START = 0, // until the first motion frame, with the death sound
        DYING_PHASE_SLIDE = 1, // slides to a halt until motion frame 23
        DYING_PHASE_SINK = 2,  // shrinks and sinks until it is destroyed
    };

    TObjGrass(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjGrass();
    virtual void refresh_target();
    virtual s32 is_target_in_attack_range();
    virtual s32 update_action_hold_status();
    virtual s32 update_movement_status();
    virtual void run_idle_action();
    virtual void run_move_action();
    virtual void run_attack_action();
    virtual void run_miss_reaction();
    virtual void run_hit_reaction();
    virtual void run_death_reaction();
    void update_move_forward();
    void update_swing_attack();
    void update_charge_attack();
    void update_hit_reaction();
    void update_demo(); // empty; run_task calls it in demo mode
    Vec camera_vec;
    Vec render_vec;
    Vec origin_vec;
    f32 charge_distance;    // how far the charge attack runs (target distance + 30, at least 100)
    s16 move_mode;          // 1 wander near home, 2 chase (parameters[1] > 0), 0 target lost
    s16 attack_kind;        // attack_choice_id: row of grass_attack_params bound as attack stats
    s32 particle_timer;     // update_dying spawns a particle every 4 frames
    s32 lost_target_frames; // frames moved without a target; the move ends past 150
    s32 view_detail;
    s32 fading_in;
    TAppearAlpha fade;
    TAttackTrace_Polygon *savers[2]; // attack traces; same type and role as TObjEneDubchik::saver (inferred name)
    void update_dying();
    static void update_camera_vec_by_stage(NJS_OBJECT *);
    void update();
    void update_web_attack();
    void update_chase_target();
    void update_ai();
    virtual void render();
    virtual void run_task();
    static TObjEnemy *create(EnemyPlacement *set_data);
    static void destroy_all();
    static void load_resources();
    void init_from_table_entry(s32 i);
    void clear_hit_targets();
    TObjAction *hit_targets[CLIENT_SLOT_COUNT]; // players this charge has already hit
};

LAYOUT_ASSERT(TObjGrassFadeOffset, offsetof(TObjGrass, fade) == 0x3B0);
LAYOUT_ASSERT(TObjGrass_size, sizeof(TObjGrass) == 0x404);
#endif

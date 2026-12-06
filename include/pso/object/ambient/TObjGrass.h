#ifndef PSO_OBJECT_AMBIENT_TOBJGRASS_H
#define PSO_OBJECT_AMBIENT_TOBJGRASS_H

#include <stddef.h>
#include "types.h"
#include "pso/object/base/EntityId.h"

struct NJS_OBJECT;
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include "pso/effect/TAttackTrace.h"

struct NJS_OBJECT;

// The mode numbers, named after the handlers run_task calls for them (mode 9 runs nothing).
enum TObjGrass_mode {
    GRASS_MODE_IDLE = 0, // update_ai: fades in, then picks the next action
    GRASS_MODE_MOVE_FORWARD = 1,
    GRASS_MODE_CHASE_TARGET = 2,
    GRASS_MODE_SWING_ATTACK = 3,
    GRASS_MODE_CHARGE_ATTACK = 4,
    GRASS_MODE_WEB_ATTACK = 5,
    GRASS_MODE_MISS = 6, // update, set by run_miss_reaction
    GRASS_MODE_HIT_REACTION = 7,
    GRASS_MODE_DYING = 8,
};

// The rows of grass_attack_params, as run_attack_action starts them.
enum TObjGrass_attack_kind {
    GRASS_ATTACK_SWING = 0,
    GRASS_ATTACK_WEB = 1,
    GRASS_ATTACK_CHARGE = 2,
};

// TObjChara::phase in GRASS_MODE_IDLE (update_ai).
enum TObjGrass_idle_phase {
    GRASS_IDLE_PHASE_START_FADE_IN = 0,
    GRASS_IDLE_PHASE_FADE_IN = 1,     // until the colour fade reaches its maximum
    GRASS_IDLE_PHASE_PICK_ACTION = 2, // runs the move_mode behaviour
};

// TObjChara::phase in GRASS_MODE_CHASE_TARGET (update_chase_target).
enum TObjGrass_chase_phase {
    GRASS_CHASE_PHASE_TURN = 0,   // moves toward the target until it faces it within the attack angle
    GRASS_CHASE_PHASE_PURSUE = 1, // pursues the target until it is within reach
};

// TObjChara::phase in the attack modes (update_swing_attack, update_charge_attack, update_web_attack).
enum TObjGrass_attack_phase {
    GRASS_ATTACK_PHASE_AIM = 0,          // turns toward the target until it is within the attack angle
    GRASS_ATTACK_PHASE_STRIKE = 1,       // the swing, the charge or the web shot
    GRASS_ATTACK_PHASE_RECOVER = 2,      // counts timer down, then ends the attack
    GRASS_ATTACK_PHASE_CHARGE_START = 3, // update_charge_attack: invulnerable until motion 7 ends, then STRIKE
};

// TObjChara::phase in GRASS_MODE_DYING (update_dying).
enum TObjGrass_dying_phase {
    GRASS_DYING_PHASE_START = 0, // until the first motion frame, with the death sound
    GRASS_DYING_PHASE_SLIDE = 1, // slides to a halt until motion frame 23
    GRASS_DYING_PHASE_SINK = 2,  // shrinks and sinks until it is destroyed
};

struct TObjGrass : public TObjEnemy {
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
    s16 attack_kind;        // TObjGrass_attack_kind: row of grass_attack_params bound as attack stats
    s32 particle_timer;     // update_dying spawns a particle every 4 frames
    s32 lost_target_frames; // frames moved without a target; the move ends past 150
    s32 view_detail;
    s32 fading_in;
    TObjEnemyColorFade fade;
    TAttackTraceStrip *savers[2]; // attack traces; same type and role as TObjEneDubchik::saver (inferred name)
    void update_dying();
    static void update_camera_vec_by_stage(NJS_OBJECT *);
    void update();
    void update_web_attack();
    void update_chase_target();
    void update_ai();
    virtual void render();
    virtual void run_task();
    static void *create(EnemyPlacement *set_data);
    static void destroy_all();
    static void load_resources();
    void init_from_table_entry(s32 i);
    void clear_hit_targets();
    TObjChara *hit_targets[CLIENT_SLOT_COUNT]; // players this charge has already hit
};

LAYOUT_ASSERT(TObjGrassFadeOffset, offsetof(TObjGrass, fade) == 0x3B0);
LAYOUT_ASSERT(TObjGrass_size, sizeof(TObjGrass) == 0x404);
#endif

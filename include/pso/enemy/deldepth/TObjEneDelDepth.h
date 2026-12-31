#ifndef PSO_ENEMY_DELDEPTH_TOBJENEDELDEPTH_H
#define PSO_ENEMY_DELDEPTH_TOBJENEDELDEPTH_H

#include "types.h"
#include "pso/object/base/ActorStatusFlags.h"
#include "pso/system/NinjaTypes.h"
#include "pso/enemy/TObjEnemy.h"

struct BmlResource;
struct DelDepthParameters;
struct NJS_TEXLIST;
struct NJS_OBJECT;

// DelDepthMotion::set_motion ids 6-9 play a motion of model 1 at a speed; ids 10-11 two
// model/motion pairs.
struct DelDepthMotionBinding {
    s32 motion;
    f32 speed;
};

struct DelDepthModelMotion {
    s32 model;
    s32 motion;
};

struct DelDepthPairBinding {
    DelDepthModelMotion first, second;
    f32 speed;
};

struct DelDepthMotion {
    DelDepthMotion(TObjMotion *actor);
    ~DelDepthMotion();
    s32 get_type();
    void draw_model_part();
    void update_animation_frame();
    s32 is_state_complete();
    void set_motion(s32 motion);

    TObjMotion *actor;
    s32 motion;
    NJS_OBJECT *model;
    NJS_TEXLIST *texture;
    NJS_MOTION *animation;
    NJS_OBJECT *secondModel;
    NJS_TEXLIST *secondTexture;
    NJS_MOTION *secondAnimation;
    f32 speed;
    f32 endFrame;
    f32 frame;
};

LAYOUT_ASSERT(DelDepthMotionSize, sizeof(DelDepthMotion) == 0x2C);
LAYOUT_ASSERT(DelDepthMotionTextureOffset, offsetof(DelDepthMotion, texture) == 0xC);
LAYOUT_ASSERT(DelDepthMotionSecondTextureOffset, offsetof(DelDepthMotion, secondTexture) == 0x18);

struct TObjEneDelDepth : public TObjEnemy {
    // The actions (action): rows of deldepth_actions, an enter and an update handler each.
    enum action_id {
        ACTION_RELOCATE = 0,               // hidden; surfaces when a player is near, moves home after five tries
        ACTION_SURFACE = 1,                // grows from flat_scale to full_scale, then moves or sinks
        ACTION_SHRINK = 2,                 // shrinks back to nothing, then relocates
        ACTION_SLIDE = 3,                  // slides toward a point near the player, then emerges or moves again
        ACTION_EMERGE = 4,                 // motion 10 to its end, then looks around or spins
        ACTION_DIVE = 5,                   // motion 11 to its end, then moves
        ACTION_LOOK_AROUND = 6,            // sweeps rotation.y looking for a player
        ACTION_SPIN_SEARCH = 7,            // spins until a flagged enemy is in line
        ACTION_APPROACH = 8,               // turns and creeps toward the target player, then casts or drops a bomb
        ACTION_ATTACK_CAST = 9,            // Barta, or Megid on Ultimate
        ACTION_BOMB_DROP = 10,             // creates a TObjEneDelDepthBomb
        ACTION_MISS = 11,                  // run_miss_reaction
        ACTION_DAMAGE = 12,                // run_hit_reaction
        ACTION_DEATH_FADE = 13,            // run_death_reaction
        ACTION_FALL_TO_GROUND_UNUSED = 14, // falls until it lands, then surfaces; never set
    };

    // The phases (actionPhase) of the death fade.
    enum death_fade_phase_id {
        DEATH_FADE_PHASE_WAIT = 0,     // until the death motion's timer runs out
        DEATH_FADE_PHASE_FADE_OUT = 1, // five frames of falling opacity
        DEATH_FADE_PHASE_DESTROY = 2,  // sends the dead state, leaves a dead spot and goes
    };

    // What set_collision_mode sets up: the collision body flags and targetable.
    enum collision_mode_id {
        // Ignores players and enemies and does not respond to them; invulnerable, no lock-on.
        COLLISION_MODE_UNTARGETABLE_NO_RESPONSE = 0,
        // Ignores players and enemies; invulnerable, no lock-on.
        COLLISION_MODE_UNTARGETABLE = 1,
        // Full collision; a lock-on candidate.
        COLLISION_MODE_TARGETABLE = 2,
        // A lock-on candidate; contact with players and enemies gets no response.
        COLLISION_MODE_TARGETABLE_NO_RESPONSE = 3,
    };

    TObjEneDelDepth(TObject *parent, EnemyPlacement *set_data);
    static TObjEnemy *create(EnemyPlacement *set_data);
    virtual ~TObjEneDelDepth();
    typedef void (TObjEneDelDepth::*Action)();

    struct ActionPair {
        Action enter;
        Action update;
    };

    void update_fall_to_ground();
    void enter_fall_to_ground();
    void update_death_fade();
    void enter_attack_cast();
    // ACTION_SPIN_SEARCH: spins until an enemy flagged ahead (500 units) is in line.
    void update_spin_search();
    // ACTION_LOOK_AROUND: sweeps rotation_y looking for a player within 162.5 units.
    void update_look_around();
    // ACTION_LOOK_AROUND enter: random sweep angle and turn direction.
    void enter_look_around();
    // ACTION_SURFACE: grows from flat_scale to full_scale, then slides toward a player within 200 units or
    // shrinks back (ACTION_SLIDE / _SHRINK).
    void update_surface();
    s32 adjust_height_to_ground();
    void render_in_demo(); // render() in demo mode; empty
    void set_action_state(action_id);
    void set_collision_mode(collision_mode_id);
    void set_random_timer(s32, s32);
    void set_body_flag();                   // COLLISION_BODY_ENABLED, set before each update
    void clear_body_flag_if_untargetable(); // clears it again after the update unless targetable
    virtual void run_death_reaction();
    virtual void run_hit_reaction();
    virtual void run_miss_reaction();
    action_id action;
    death_fade_phase_id actionPhase;
    DelDepthMotion *motionController;
    CollisionBody *collisionBody;
    s32 timer;
    s32 attackTimer;
    f32 progress; // surfacing progress 0..1 while appearing or sinking; distance left while moving
    f32 bombSpeed;
    s32 angle;
    f32 opacity;
    f32 drawOffsetY;
    Vec drawScale;
    f32 movementSpeed;
    Vec direction;
    s32 turnSpeed;
    s32 relocationAttempts;
    s32 targetPlayer;
    u8 pad_3c8[0xC];
    Vec fallVelocity;
    u32 groundFlags;
    Vec groundPoint;
    s32 targetable;
    u8 pad_3f4[0x40];
    f32 get_bomb_speed();
    void update_ground_check();
    void enter_death_fade();
    void update_damage();
    void update_miss();
    void enter_miss();
    void update_attack_cast();
    void update_bomb_drop();
    void enter_bomb_drop();
    void enter_approach();
    void enter_spin_search();
    void update_dive();
    void update_emerge();
    void enter_emerge();
    void update_slide();
    void enter_shrink();
    void enter_surface();
    void update_relocate();
    void enter_relocate();
    void set_random_timer_15();
    s32 draw_if_visible();
    virtual void render();
    virtual void run_task();
    void update_target_depth();
    void init();
    static void free_shared_data();
    static void load_assets();
    static void reset_globals();
    static void setup_draw_material_default(f32 opacity);
    static void setup_draw_material(f32 opacity, f32 red, f32 green, f32 blue);
    static BmlResource *get_data();
    static DelDepthParameters *tune_params;
    static BmlResource *shared_resource;
    int is_confused();
    int find_nearest_enemy_with_flag(Vec *direction, f32 range);
    void enter_damage();
    void enter_dive();
    void update_shrink();
    void update_approach();
    void enter_slide();
};

LAYOUT_ASSERT(TObjEneDelDepth_size, sizeof(TObjEneDelDepth) == 0x434);

inline int TObjEneDelDepth::is_confused() {
    return (this->actorFlags & ACTOR_STATUS_CONFUSE) != 0;
}

inline f32 TObjEneDelDepth::get_bomb_speed() {
    return bombSpeed;
}

inline int TObjEneDelDepth::find_nearest_enemy_with_flag(Vec *direction, f32 range) {
    s32 target_id;
    this->actorFlags |= ACTOR_FLAG_HIDDEN;
    target_id = find_nearest_hittable_enemy(direction, range);
    this->actorFlags &= ~ACTOR_FLAG_HIDDEN;
    return static_cast<u16>(target_id);
}

inline BmlResource *TObjEneDelDepth::get_data() {
    return shared_resource;
}

#endif

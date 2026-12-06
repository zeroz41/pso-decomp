#ifndef PSO_ENEMY_DOLMOLM_TOBJENEDOLMOLM_H
#define PSO_ENEMY_DOLMOLM_TOBJENEDOLMOLM_H

#include "types.h"

struct NJS_OBJECT;
#include "pso/enemy/beast/TObjEneBeastBase.h"
#include "pso/enemy/TObjEnemyColorFade.h"

class TAttackTraceStrip;

// The modes the Dolmolm adds to TObjEneBeastBase_mode, named after their handlers in run_task.
enum TObjEneDolmOlm_mode { DOLM_OLM_MODE_RETREAT = 10, DOLM_OLM_MODE_SPECIAL_ATTACK = 11 };

// The phases (phase) of the handlers that run in several phases.
enum TObjEneDolmOlm_appear_phase {
    DOLM_OLM_APPEAR_PHASE_START = 0,   // fades in only when appearing is set
    DOLM_OLM_APPEAR_PHASE_FADE_IN = 1, // until the fade reaches its maximum
    DOLM_OLM_APPEAR_PHASE_DONE = 2,    // on to the idle mode
};

enum TObjEneDolmOlm_retreat_phase {
    DOLM_OLM_RETREAT_PHASE_START = 0,   // the walk motion at double speed
    DOLM_OLM_RETREAT_PHASE_RETREAT = 1, // backs away until it has gone 50 units or is out of the target's reach
    DOLM_OLM_RETREAT_PHASE_DONE = 2,    // back to the approach mode
};

// The subtypes (subtype, from the set data), named after the rt index each one registers.
enum TObjEneDolmOlm_subtype {
    DOLM_OLM_SUBTYPE_DOLMOLM = 0,
    DOLM_OLM_SUBTYPE_DOLMDARL = 2,
};

struct TObjEneDolmOlm : public TObjEneBeastBase {
    TObjEneDolmOlm(TObject *parent, EnemyPlacement *set_data);
    static void *create(EnemyPlacement *set_data);
    virtual ~TObjEneDolmOlm();
    virtual void run_task();
    virtual void render();
    s32 render_model_if_visible();
    s32 check_path_ahead(s32 angle, f32 speed);
    // clamps variant to 0/1, loads its model, resamples the attack trails and sets the mode odds (name inferred)
    void apply_variant();
    void update_retreat();        // DOLM_OLM_MODE_RETREAT (name inferred)
    void update_special_attack(); // DOLM_OLM_MODE_SPECIAL_ATTACK (name inferred)
    void spawn_ground_effects(Vec *pos);
    virtual void run_attack_action();
    virtual void run_idle_action();
    virtual void run_move_action();
    virtual void beast_update_appear();
    virtual void request_stand_action();
    virtual void run_demo_task();
    virtual void select_post_attack_mode();
    virtual void play_death_sound();
    virtual void play_hurt_sound();
    virtual void play_attack_sound();
    virtual void play_alert_sound();
    virtual void spawn_death_effect();
    virtual void update_attack_trail();
    TObjEnemyColorFade fade;
    TAttackTraceStrip *attack_traces[2]; // driven by update_attack_trail
    f32 retreat_chance;                  // 0.3 + parameters[2]: select_post_attack_mode's odds of DOLM_OLM_MODE_RETREAT
    f32 special_attack_chance; // 0.3 + parameters[3]: run_attack_action's odds of DOLM_OLM_MODE_SPECIAL_ATTACK
    f32 retreat_distance;      // how far update_retreat has backed away; it stops at 50
    Vec floor_point;           // the floor hit under it, or its position off a reflecting floor
    u32 floor_flags;           // the floor hit's flags; 0x4000 is a reflecting floor
    void load_params_from_table(s32 i);
    static void load_shared_resources();
    static void free_shared_resources();
    static void toggle_effect_render(NJS_OBJECT *);
    void advance_position();
    void init_body_sub();
    static void reset_count();
};

LAYOUT_ASSERT(TObjEneDolmOlm_size, sizeof(TObjEneDolmOlm) == 0x3E8);

struct BmlResource;
struct SampledMotionPoints;
struct TObjMotionAction;

// What dispatch_shared_handler_a(78 / 79) gives each variant.
struct DolmOlmBehaviorParams {
    f32 params[4];     // the ctor copies them to far_move_speed, far_anim_speed, near_move_speed and near_anim_speed
    f32 special_range; // how near the target has to be for DOLM_OLM_MODE_SPECIAL_ATTACK
    f32 pad_14;
    s32 special_angle; // how far off its heading the target may be for DOLM_OLM_MODE_SPECIAL_ATTACK's hit
    s32 special_power; // DOLM_OLM_MODE_SPECIAL_ATTACK's hit passes 30 times this to TObjPlayer::play_effect
};

s32 max_difficulty_level_stub(void);

extern BmlResource *dolm_olm_resource_bundle;
extern SampledMotionPoints *dolm_olm_left_attack_samples;  // the left attack's (action 3) trail samples
extern SampledMotionPoints *dolm_olm_right_attack_samples; // the right attack's (action 4) trail samples
extern player_stats **dolm_olm_combat_stat_id_pair;
extern AttackParams **dolm_olm_shared_handler_ids;
extern ActorParamBlock **dolm_olm_registered_object_ids;
extern DolmOlmBehaviorParams **dolm_olm_behavior_params_by_variant;
extern s32 dolm_olm_effect_render_state;
extern TObjMotionAction dolm_olm_param_table[13];
extern const char *obj_ene_dolm_olm_class_name;

#endif

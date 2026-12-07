#ifndef PSO_ENEMY_SORCERER_TOBJENERE4SORCERER_H
#define PSO_ENEMY_SORCERER_TOBJENERE4SORCERER_H

#include "types.h"

struct NJS_OBJECT;
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/player/TargetCursorList.h"
#include "pso/render/RenderFadeState.h"
#include "pso/render/MaterialShadeFade.h"
#include <stddef.h>

// The states (TObjEneRe4Sorcerer::mode), named after their handlers in dispatch_action. START waits two frames;
// WARP picks the farthest player as target and warps next to it.
enum TObjEneRe4Sorcerer_state {
    CHAOS_SORCERER_STATE_START = 0,
    CHAOS_SORCERER_STATE_HIDDEN = 1,
    CHAOS_SORCERER_STATE_ENTER = 2,
    CHAOS_SORCERER_STATE_FADE_OUT = 3,
    CHAOS_SORCERER_STATE_WAIT = 4,
    CHAOS_SORCERER_STATE_ATTACK = 5,
    CHAOS_SORCERER_STATE_WARP = 6,
    CHAOS_SORCERER_STATE_CURE = 7,
    CHAOS_SORCERER_STATE_DAMAGE = 8,
    CHAOS_SORCERER_STATE_DEATH = 9,
};

struct TObjEneRe4Sorcerer : public TObjEneDD_ST {
    TObjEneRe4Sorcerer(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneRe4Sorcerer();
    virtual void dispatch_action(u32 state, s32 reason);
    virtual void update_body_colliders();
    virtual CsnHit *move_xz_on_ground(Vec *);
    virtual CsnHit *update_ground_contact();
    virtual void run_demo_task();
    virtual void render_demo();
    void run_death_reaction();
    void run_hit_reaction();
    void run_miss_reaction();
    void refresh_target();
    void render();
    void run_task();
    static void step_effect_sequence(NJS_OBJECT *);
    void handle_death_state(s32 mode);
    void update_state_machine(s32 reason);
    void state_wait(s32 mode);
    void handle_state(s32 mode);
    void create_effect();
    s32 cast_resta();
    s32 cast_technique();
    void turn_to_target();
    void calc_orb_positions();
    void apply_mylla_effect();
    void set_photon_state();
    s32 check_shield(TObjChara *target);
    void advance_anim_frame();
    void request_death_effect();
    s32 try_attack(f32 ranger_range_sq, f32 range_sq);
    void update_collision_center();
    void init_enemy();
    void create_enabled(Vec *anchor, u16 id, s32 set_index);
    void create_disabled(Vec *anchor, u16 id, s32 set_index);
    static void free_bits();
    static TObjEnemy *create(EnemyPlacement *set_data);
    static void load_resources();
    s32 update_farthest_target(TObjChara *player, f32 *farthest);

    s16 strip_scroll;
    u8 pad_3c2[0x2];
    f32 texture_scroll;
    s32 behavior_flags;
    Vec bit_anchors[2];
    u16 bit_ids[2];
    s32 attack_cycle;
    s32 warp_count;
    s32 warp_angle;
    s32 initial_evp; // evp when it was set up
    f32 effect_scale;
    MaterialShadeFade fade;
    TargetCursorList targets;
    RenderFadeState fades[4];
    s32 state_timer;
    s32 state_step;
    f32 farthest_distance;
    void set_motion_by_state();
    s32 select_attack_target(f32 ranger_range_sq, f32 range_sq);
    void update_damage_state(s32 reason);
    void update_cure_state(s32 reason);
    void update_attack_state(s32 reason);
    void update_fade_out_state(s32 reason);
    void update_enter_state(s32 reason);
    void update_hidden_state(s32 reason);
    void play_idle_sound();
    void enable_hits();
    void disable_hits();
    void warp_around_target(f32 speed);
    void apply_parameters();
};

LAYOUT_ASSERT(TObjEneRe4Sorcerer_m_3c0_offset, offsetof(TObjEneRe4Sorcerer, strip_scroll) == 0x3C0);
LAYOUT_ASSERT(TObjEneRe4Sorcerer_bit_ids_offset, offsetof(TObjEneRe4Sorcerer, bit_ids) == 0x3E4);
LAYOUT_ASSERT(TObjEneRe4Sorcerer_fade_offset, offsetof(TObjEneRe4Sorcerer, fade) == 0x3FC);
LAYOUT_ASSERT(TObjEneRe4Sorcerer_fades_offset, offsetof(TObjEneRe4Sorcerer, fades) == 0x474);
LAYOUT_ASSERT(TObjEneRe4Sorcerer_size, sizeof(TObjEneRe4Sorcerer) == 0x4F0);

struct BmlResource;
// The sorcerer model file; the Bit models come from it too (TObjEneRe4Bit::load_resources).
extern BmlResource *sorcerer_bml_resource;

#endif

#ifndef PSO_ENEMY_SORCERER_TOBJENERE4BIT_H
#define PSO_ENEMY_SORCERER_TOBJENERE4BIT_H

#include "types.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/render/MaterialShadeFade.h"
#include <stddef.h>

struct TObjEneRe4Sorcerer;

// The states (TObjEneRe4Bit::mode) of Bee R and Bee L, named after their handlers in dispatch_action. FOLLOW moves
// to RAISE after set_state_flag_and_mode and to LOWER after set_attack_flag.
enum TObjEneRe4Bit_state {
    BEE_STATE_START = 0,
    BEE_STATE_FOLLOW = 1,
    BEE_STATE_RAISE = 2,
    BEE_STATE_LOWER = 3,
    BEE_STATE_DAMAGE = 5,
    BEE_STATE_DEATH = 6,
};

struct TObjEneRe4Bit : public TObjEneDD_ST {
    TObjEneRe4Bit(TObject *parent, TObjEneRe4Sorcerer *owner, Vec *anchor, s32 enabled, u16 id, s32 set_index);
    virtual ~TObjEneRe4Bit();
    virtual void update_body_colliders();
    virtual void run_demo_task();
    virtual void render_demo();
    virtual void dispatch_action(u32 state, s32 reason);
    void set_flag3cc_bit2000();
    void call_vt_90_91();
    void invoke_state_callbacks();
    void set_state_flags();
    void reappear_with_sorcerer();
    void set_hold_flags();
    void vanish_with_sorcerer();
    void hide();
    void set_attack_flag();
    void set_state_flag_and_mode(s32 kind);
    void reset_texture();
    Vec *get_spell_data();
    s32 get_state();
    s32 can_cast();
    void clear_state_flags_when_done();
    void run_death_reaction();
    void run_hit_reaction();
    void run_miss_reaction();
    void apply_defense_stat_status(DirectAttackPayload *);
    void apply_attack_stat_status(DirectAttackPayload *);
    void clear_harmful_statuses();
    void apply_shock_status();
    void apply_movement_ailment(CollisionBody *);
    void apply_confusion_status();
    void apply_slow_status();
    void apply_paralysis();
    void apply_poison_status();
    void refresh_target();
    void render();
    void run_task();
    void handle_event(s32 mode);
    void handle_state_message(s32 msg);
    void reset_transform();
    void update_homing_velocity();
    void update_position_flag();
    void copy_pos();
    void init();
    static void load_resources();
    static void free_resources();
    static TObjEneRe4Bit *create(TObjEneRe4Sorcerer *owner, Vec *anchor, s32 enabled, u16 id, s32 set_index);

    Vec *anchor;
    s16 owner_id;
    u8 pad_3c6[0x2];
    s32 enabled;
    u32 behavior_flags;
    s32 texture_index;
    s32 technique_texture;
    f32 lift_height;
    MaterialShadeFade fade;
    Vec homing_velocity;
    s32 cast_state;
    s32 state_step;
    s32 pad_40c;
    void update_death_state(s32 reason);
    void update_damage_state(s32 reason);
    void update_lower_state(s32 reason);
    void update_raise_state(s32 reason);
};

LAYOUT_ASSERT(TObjEneRe4Bit_fade_offset, offsetof(TObjEneRe4Bit, fade) == 0x3DC);
LAYOUT_ASSERT(TObjEneRe4Bit_size, sizeof(TObjEneRe4Bit) == 0x410);

#endif

#ifndef PSO_ENEMY_SORCERER_TOBJENERE4BIT_H
#define PSO_ENEMY_SORCERER_TOBJENERE4BIT_H

#include "types.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/render/TDarkAlpha.h"
#include <stddef.h>
#include "pso/enemy/sorcerer/TObjEneRe4SorcererDefine.h"

struct TObjEneRe4Sorcerer;

struct TObjEneRe4Bit : public TObjEneDD_ST, public TObjEneRe4SorcererDefine {
    // The mode numbers of Bee R and Bee L, named after their handlers in dispatch_action (INIT:
    // handle_state_message). MODE_WAIT moves to MODE_RAISE after set_state_flag_and_mode and to MODE_LOWER after
    // set_attack_flag.
    enum mode_id {
        MODE_INIT = 0,
        MODE_WAIT = 1, // handle_event: until the Sorcerer asks it to raise or lower
        MODE_RAISE = 2,
        MODE_LOWER = 3,
        MODE_DAMAGE = 5,
        MODE_DEATH = 6,
    };

    // The steps (state_step) of update_raise_state; the other handlers count frames in it.
    enum raise_step_id {
        RAISE_STEP_RISE = 0,
        RAISE_STEP_HOLD = 1,
    };

    // cast_state: how far the raise the Sorcerer asked for has come (get_cast_state). The Sorcerer casts its
    // technique when it reads RAISED and gives the cast up when it reads KILLED.
    enum cast_state_id {
        CAST_STATE_NONE = 0,   // not in MODE_RAISE
        CAST_STATE_RISING = 1, // update_raise_state entered
        CAST_STATE_RAISED = 2, // at its full height
        CAST_STATE_KILLED = 3, // run_death_reaction during MODE_RAISE
    };

    TObjEneRe4Bit(TObject *parent, TObjEneRe4Sorcerer *owner, Vec *anchor, s32 enabled, u16 id, s32 set_index);
    virtual ~TObjEneRe4Bit();
    virtual void update_body_colliders();
    virtual void run_demo_task();
    virtual void render_demo();
    virtual void dispatch_action(u32 state, s32 reason);
    // Flag 0x2000: run_task skips one action update and clears it. The sorcerer sets it on its bits every frame it is
    // immobilized, so they stop with it.
    void skip_next_action_update();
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
    s32 get_cast_state();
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
    TDarkAlpha fade;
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

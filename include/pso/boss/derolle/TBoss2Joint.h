#ifndef PSO_BOSS_DEROLLE_TBOSS2JOINT_H
#define PSO_BOSS_DEROLLE_TBOSS2JOINT_H

#include "types.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/NinjaTypes.h"
#include <ginja/ChunkMaterial.h>

struct TBoss2Joint : public TObjEneDD {
    // What start_flash flashes for (the rows of joint_flash_colors).
    enum flash_id {
        FLASH_HIT = 0, // a hit on the shell
        FLASH_PAD = 1, // a photon pad spawning at the joint
        FLASH_COUNT = 2,
    };

    enum { SHELL_BROKEN = 1 }; // joint_flags

    // Words of the segment's polygon list, counted from the diffuse colour body_material points at.
    enum body_material_word_id {
        BODY_MATERIAL_HEAD = -2, // the material chunk's head
        BODY_STRIP_HEAD = 8,     // the strip chunk's head
    };

    TBoss2Joint(TObject *parent, u16 entity_id, s32 set_index, const Vec *anchor, u16 *body_material,
                ChunkColor *rim_material);
    virtual ~TBoss2Joint();
    void update_flash_color();
    virtual void run_task();
    virtual void render();
    virtual void refresh_target();
    virtual void apply_poison_status();
    virtual void apply_paralysis();
    virtual void apply_slow_status();
    virtual void apply_confusion_status();
    virtual void apply_movement_ailment(CollisionBody *);
    virtual void apply_shock_status();
    virtual void clear_harmful_statuses();
    virtual void run_miss_reaction();
    virtual void run_hit_reaction();
    virtual void run_death_reaction();
    virtual void dispatch_action(u32 state, s32 reason);
    virtual void update_body_colliders();
    virtual void enable_body_collision();
    virtual void break_shell();
    virtual void handle_state_0(s32 reason);
    void apply_flash_color();
    void start_pad_flash();
    void start_flash(s32 kind);
    void update_position_history();
    void init_params();

    s32 joint_flags;          // SHELL_BROKEN
    const Vec *anchor;        // run_task copies the joint's position from it (a TBoss2DeRolLe body point)
    s32 shell_hp;             // damage taken while the shell holds; break_shell runs when it reaches 0
    u16 *body_material;       // the segment's polygon list at its diffuse colour (body_material_word_id)
    ChunkColor *rim_material; // the diffuse colour of the segment's child node
    u32 color;                // packed ARGB that apply_flash_color writes into the materials
    f32 shell_alpha;          // 1, then 0 once the shell is broken; never read (inferred name)
    f32 flash;                // flash_color's weight, fading by 0.05 per frame
    NJS_ARGB flash_color;
    static const char *name;
    // Lobby stat ids, [0] for the intact shell and [1] for the broken one.
    static s32 stats_param_ids[2];
    static s32 attack_param_ids[2];
    static s32 resistance_param_ids[2];
    static EnemyMoveParams movement;
    static CollisionBody body;
};

LAYOUT_ASSERT(TBoss2Joint_size, sizeof(TBoss2Joint) == 0x3BC);

#endif

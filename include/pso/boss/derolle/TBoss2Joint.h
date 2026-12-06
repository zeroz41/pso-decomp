#ifndef PSO_BOSS_DEROLLE_TBOSS2JOINT_H
#define PSO_BOSS_DEROLLE_TBOSS2JOINT_H

#include "types.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/NinjaTypes.h"

// A shell segment's material in the De Rol Le body model: TBoss2DeRolLe's tables point just past a
// material chunk's head (polygon_list + 8), at its diffuse colour word.
struct TBoss2JointMaterial {
    u32 diffuse;
    u8 pad_4[0xC];
    u16 strip_head; // the following strip chunk's [flags|type] head
};

// What TBoss2Joint::start_flash flashes for (the rows of joint_flash_colors).
enum TBoss2Joint_flash {
    DE_ROL_LE_JOINT_FLASH_HIT = 0, // a hit on the shell
    DE_ROL_LE_JOINT_FLASH_PAD = 1, // a photon pad spawning at the joint
    DE_ROL_LE_JOINT_FLASH_COUNT = 2,
};

struct TBoss2Joint : public TObjEneDD {
    enum { SHELL_BROKEN = 1 }; // joint_flags

    TBoss2Joint(TObject *parent, u16 entity_id, s32 set_index, const Vec *anchor, TBoss2JointMaterial *body_material,
                TBoss2JointMaterial *rim_material);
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

    s32 joint_flags;                    // SHELL_BROKEN
    const Vec *anchor;                  // run_task copies the joint's position from it (a TBoss2DeRolLe body point)
    s32 shell_hp;                       // damage taken while the shell holds; break_shell runs when it reaches 0
    TBoss2JointMaterial *body_material; // from TBoss2DeRolLe's derolle_segment_joint_node_offsets
    TBoss2JointMaterial *rim_material;  // from TBoss2DeRolLe's boss2_derolle_segment_color_targets
    u32 color;                          // packed ARGB that apply_flash_color writes into the materials
    f32 pad_3a4;
    f32 flash; // flash_color's weight, fading by 0.05 per frame
    NJS_ARGB flash_color;
    static const char *name;
    // Lobby stat ids, [0] for the intact shell and [1] for the broken one.
    static s32 param_table[2];
    static s32 attack_stats[2];
    static s32 resistance_stats[2];
    static EnemyMoveParams movement;
    static CollisionBody body;
};

LAYOUT_ASSERT(TBoss2Joint_size, sizeof(TBoss2Joint) == 0x3BC);

#endif

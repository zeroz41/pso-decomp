#ifndef PSO_ENEMY_MOJA_TOBJENEMOJA_H
#define PSO_ENEMY_MOJA_TOBJENEMOJA_H
#include "types.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/render/TCloseUpAlpha.h"
#include "pso/system/BmlResource.h"

class TAttackTrace_Polygon;

extern BmlResource *moja_bml_resource;

// Empty; run_task calls it every frame with the Moja.
void moja_run_task_stub(void *);

struct TObjEneMoja : public TObjEnemy {
    // The mode numbers, named after their handlers in run_task; MISS and HIT are the reactions run_miss_reaction and
    // run_hit_reaction enter.
    enum mode_id {
        MODE_IDLE = 0,
        MODE_APPEARANCE_JUMP = 1,
        MODE_APPEARANCE_DROP_UNUSED = 2,
        MODE_APPROACH = 3,
        MODE_PUNCH_ATTACK = 4,
        MODE_TECHNIQUE = 5,
        MODE_ATTACK_JUMP = 6,
        MODE_MISS = 7,
        MODE_HIT = 8,
        MODE_DEATH = 9,
    };

    // attack: the row of a variant's moja_attack_params, named after the mode
    // run_attack_action starts for it.
    enum attack_id {
        ATTACK_PUNCH = 0,
        ATTACK_TECHNIQUE = 1,
        ATTACK_JUMP = 2,
        ATTACK_COUNT = 3,
    };

    // The phases (phase) of the handlers that run in several phases.
    enum idle_phase_id {
        IDLE_PHASE_START = 0,
        IDLE_PHASE_WANDER = 1,
    };

    enum appearance_jump_phase_id {
        APPEARANCE_JUMP_PHASE_START = 0,
        APPEARANCE_JUMP_PHASE_LEAP = 1,
        APPEARANCE_JUMP_PHASE_LAND = 2,
    };

    enum appearance_drop_phase_id {
        APPEARANCE_DROP_PHASE_START = 0,
        APPEARANCE_DROP_PHASE_LEAP = 1,
        APPEARANCE_DROP_PHASE_LAND = 2,
    };

    enum approach_phase_id {
        APPROACH_PHASE_START = 0,
        APPROACH_PHASE_PURSUE = 1,
    };

    enum punch_attack_phase_id {
        PUNCH_ATTACK_PHASE_START = 0,
        PUNCH_ATTACK_PHASE_PUNCH = 1,
        PUNCH_ATTACK_PHASE_REST = 2,
    };

    enum technique_phase_id {
        TECHNIQUE_PHASE_TURN = 0,
        TECHNIQUE_PHASE_CAST = 1,
        TECHNIQUE_PHASE_DONE = 2,
    };

    enum attack_jump_phase_id {
        ATTACK_JUMP_PHASE_START = 0,
        ATTACK_JUMP_PHASE_LEAP = 1,
        ATTACK_JUMP_PHASE_LAND = 2,
    };

    TObjEneMoja(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneMoja();
    void set_appearance_from_param();
    static void load_resources();
    virtual s32 update_action_hold_status();
    virtual s32 update_movement_status();
    virtual void run_idle_action();
    virtual void run_move_action();
    virtual s32 is_target_in_attack_range();
    virtual void run_attack_action();
    virtual void run_miss_reaction();
    virtual void run_hit_reaction();
    virtual void run_death_reaction();
    virtual void refresh_target();
    void render();
    void bindModel(int index);
    s32 appearance;
    f32 jumpSpeed;
    s32 unused_37C;
    s32 attack; // attack_id
    s32 attackSequence;
    s32 roar;
    f32 sinkOffset;
    f32 techniqueChance;
    f32 jumpChance;
    TAttackTrace_Polygon *attack_trace;
    TCloseUpAlpha camera_fades[4];
    static TObjEnemy *create(EnemyPlacement *set_data);
    static void free_resources();
    s32 calc_technique_level();
    void select_rare_variant();
    void update_death_state();
    void update_technique_state();
    void update_punch_attack();
    void update_miss();
    void update_hit_reaction();
    void update_approach_state();
    void update_idle_state();
    void update_appearance_jump();
    void update_appearance_drop();
    void update_attack_jump();
    void run_task();
};

LAYOUT_ASSERT(MojaSize, sizeof(TObjEneMoja) == 0x40C);

// The Moja model archive, shared with the town NPC TObjNpcMoja.
extern BmlResource *moja_bml_resource;

inline void TObjEneMoja::bindModel(int index) {
    model = moja_bml_resource->models[index].model;
    texlist = moja_bml_resource->models[index].texlist;
}

#include <stddef.h>
#define MOJA_OFFSET(field, offset) LAYOUT_ASSERT(MojaOffset_##field, offsetof(TObjEneMoja, field) == offset)
MOJA_OFFSET(appearance, 0x374);
MOJA_OFFSET(attackSequence, 0x384);
MOJA_OFFSET(roar, 0x388);
#undef MOJA_OFFSET
#endif

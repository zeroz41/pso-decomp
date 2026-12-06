#ifndef PSO_ENEMY_MOJA_TOBJENEMOJA_H
#define PSO_ENEMY_MOJA_TOBJENEMOJA_H
#include "types.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/render/RenderFadeState.h"

class TAttackTraceStrip;
struct BmlResource;

extern BmlResource *moja_bml_resource;

// The mode numbers, named after their handlers in run_task; MISS and HIT are the reactions run_miss_reaction and
// run_hit_reaction enter.
enum TObjEneMoja_mode {
    MOJA_MODE_IDLE = 0,
    MOJA_MODE_APPEARANCE_JUMP = 1,
    MOJA_MODE_APPEARANCE_DROP_UNUSED = 2,
    MOJA_MODE_APPROACH = 3,
    MOJA_MODE_PUNCH_ATTACK = 4,
    MOJA_MODE_TECHNIQUE = 5,
    MOJA_MODE_ATTACK_JUMP = 6,
    MOJA_MODE_MISS = 7,
    MOJA_MODE_HIT = 8,
    MOJA_MODE_DEATH = 9,
};

// TObjEneMoja::attack: the row of a variant's moja_attack_params, named after the mode
// run_attack_action starts for it.
enum TObjEneMoja_attack {
    MOJA_ATTACK_PUNCH = 0,
    MOJA_ATTACK_TECHNIQUE = 1,
    MOJA_ATTACK_JUMP = 2,
    MOJA_ATTACK_COUNT = 3,
};

// The phases (phase) of the handlers that run in several phases.
enum TObjEneMoja_idle_phase {
    MOJA_IDLE_PHASE_START = 0,
    MOJA_IDLE_PHASE_WANDER = 1,
};

enum TObjEneMoja_appearance_jump_phase {
    MOJA_APPEARANCE_JUMP_PHASE_START = 0,
    MOJA_APPEARANCE_JUMP_PHASE_LEAP = 1,
    MOJA_APPEARANCE_JUMP_PHASE_LAND = 2,
};

enum TObjEneMoja_appearance_drop_phase {
    MOJA_APPEARANCE_DROP_PHASE_START = 0,
    MOJA_APPEARANCE_DROP_PHASE_LEAP = 1,
    MOJA_APPEARANCE_DROP_PHASE_LAND = 2,
};

enum TObjEneMoja_approach_phase {
    MOJA_APPROACH_PHASE_START = 0,
    MOJA_APPROACH_PHASE_PURSUE = 1,
};

enum TObjEneMoja_punch_attack_phase {
    MOJA_PUNCH_ATTACK_PHASE_START = 0,
    MOJA_PUNCH_ATTACK_PHASE_PUNCH = 1,
    MOJA_PUNCH_ATTACK_PHASE_REST = 2,
};

enum TObjEneMoja_technique_phase {
    MOJA_TECHNIQUE_PHASE_TURN = 0,
    MOJA_TECHNIQUE_PHASE_CAST = 1,
    MOJA_TECHNIQUE_PHASE_DONE = 2,
};

enum TObjEneMoja_attack_jump_phase {
    MOJA_ATTACK_JUMP_PHASE_START = 0,
    MOJA_ATTACK_JUMP_PHASE_LEAP = 1,
    MOJA_ATTACK_JUMP_PHASE_LAND = 2,
};

struct TObjEneMoja : public TObjEnemy {
    TObjEneMoja(TObject *parent, EnemyPlacement *setData);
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
    s32 attack; // TObjEneMoja_attack
    s32 attackSequence;
    s32 roar;
    f32 sinkOffset;
    f32 techniqueChance;
    f32 jumpChance;
    TAttackTraceStrip *attack_trace;
    RenderFadeState camera_fades[4];
    static void *create(EnemyPlacement *setData);
    static void free_resources();
    s32 calc_technique_level();
    void select_rare_variant();
    void update_death_state();
    void update_technique_state();
    void update_punch_attack();
    void update_invincibility();
    void update_ground_effect();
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

#include <stddef.h>
#define MOJA_OFFSET(field, offset) LAYOUT_ASSERT(MojaOffset_##field, offsetof(TObjEneMoja, field) == offset)
MOJA_OFFSET(appearance, 0x374);
MOJA_OFFSET(attackSequence, 0x384);
MOJA_OFFSET(roar, 0x388);
#undef MOJA_OFFSET
#endif

#ifndef PSO_ENEMY_ILLGILL_TOBJENEILLGILL_H
#define PSO_ENEMY_ILLGILL_TOBJENEILLGILL_H

#include "types.h"

struct NJS_OBJECT;
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/TObjEnemyColorFade.h"

class TParticleCtrl;

struct IllGillAttackBehavior {
    f32 recoveryFrames;
    f32 animationSpeed;
    u32 pad_08[4];
    s32 specialParameter;
    s32 thirdSpecialParameter;
};

// The mode numbers, named after their handlers in run_task (mode 9 runs nothing).
enum TObjEneIllGill_mode {
    ILL_GILL_MODE_IDLE = 0,
    ILL_GILL_MODE_FORWARD_MOVEMENT = 1,
    ILL_GILL_MODE_CHASE_TARGET = 2,
    ILL_GILL_MODE_WEAPON_ATTACK = 3,
    ILL_GILL_MODE_CHARGE_ATTACK = 4,
    ILL_GILL_MODE_SHADOW_ATTACK = 5,
    // update_state_6: waits out actionTimer and clears ACTOR_FLAG_ATTACK_MISSED (as TObjEnemyCustom's
    // ENEMY_CUSTOM_MODE_MISS); never set
    ILL_GILL_MODE_MISS_UNUSED = 6,
    ILL_GILL_MODE_DAMAGE_RECOVERY = 7,
    ILL_GILL_MODE_DEATH_FALL = 8,
};

// The special the weapon attack hits with (weaponSpecial; 0 before the first weapon attack).
enum TObjEneIllGill_weapon_special {
    ILL_GILL_WEAPON_SPECIAL_FREEZE = 1,
    ILL_GILL_WEAPON_SPECIAL_THUNDER = 2,
    ILL_GILL_WEAPON_SPECIAL_INSTANT_DEATH = 3,
};

// The phases (phase) of the handlers that run in several phases.
enum TObjEneIllGill_idle_phase {
    ILL_GILL_IDLE_PHASE_START = 0,
    ILL_GILL_IDLE_PHASE_FADE_IN = 1,
    ILL_GILL_IDLE_PHASE_WANDER = 2,
};

enum TObjEneIllGill_chase_target_phase {
    ILL_GILL_CHASE_TARGET_PHASE_APPROACH = 0,
    ILL_GILL_CHASE_TARGET_PHASE_PURSUE = 2,
};

enum TObjEneIllGill_weapon_attack_phase {
    ILL_GILL_WEAPON_ATTACK_PHASE_TURN = 0,
    ILL_GILL_WEAPON_ATTACK_PHASE_SWING = 2,
    ILL_GILL_WEAPON_ATTACK_PHASE_REST = 3,
};

enum TObjEneIllGill_death_fall_phase {
    ILL_GILL_DEATH_FALL_PHASE_START = 0,
    ILL_GILL_DEATH_FALL_PHASE_SLIDE = 2,
    ILL_GILL_DEATH_FALL_PHASE_FALL_DOWN = 3,
    ILL_GILL_DEATH_FALL_PHASE_DELAY = 4,
};

enum TObjEneIllGill_shadow_attack_phase {
    ILL_GILL_SHADOW_ATTACK_PHASE_TURN = 0,
    ILL_GILL_SHADOW_ATTACK_PHASE_WIND_UP = 1,
    ILL_GILL_SHADOW_ATTACK_PHASE_CAST = 2,
    ILL_GILL_SHADOW_ATTACK_PHASE_REST = 4,
};

enum TObjEneIllGill_charge_attack_phase {
    ILL_GILL_CHARGE_ATTACK_PHASE_AIM = 0,
    ILL_GILL_CHARGE_ATTACK_PHASE_WIND_UP = 1,
    ILL_GILL_CHARGE_ATTACK_PHASE_CHARGE = 2,
    ILL_GILL_CHARGE_ATTACK_PHASE_RECOVER = 4,
};

struct TObjEneIllGill : public TObjEnemy {
    TObjEneIllGill(TObject *parent, EnemyPlacement *setData);
    virtual ~TObjEneIllGill();
    virtual s32 is_target_in_attack_range();
    s32 project_step_to_ground(s32);
    virtual void refresh_target();
    virtual s32 update_action_hold_status();
    virtual s32 update_movement_status();
    virtual void run_move_action();
    virtual void run_attack_action();
    virtual void run_miss_reaction();
    virtual void run_hit_reaction();
    virtual void run_death_reaction();
    virtual void run_idle_action();
    TObjEnemyColorFade fade;
    s32 fadingIn;
    s32 attackType;
    s32 weaponSpecial; // TObjEneIllGill_weapon_special
    s32 actionTimer;
    s32 deathTimer;
    s32 hitFrame;
    s32 viewDetail;
    f32 chargeDistance;
    Vec weaponEffectPosition;
    Vec shadowEffectPosition;
    Vec chargeEffectPosition1;
    Vec chargeEffectPosition2;
    TObjChara *chargeHits[4];
    u8 pad_3F0[0x20];
    s32 chargeFrames;
    TParticleCtrl *primaryEffect;
    TParticleCtrl *secondaryEffect;
    TParticleCtrl *tertiaryEffect;
    void clear_charge_hits();
    void update_shadow_attack();
    void update_damage_recovery();
    void update_state_6();
    void update_weapon_attack();
    void update_forward_movement();
    void update_charge_attack();
    static void capture_effect_positions(NJS_OBJECT *);
    void update_death_fall();
    void free_resources();
    void update_chase_target();
    void update_idle();
    void move_toward_dest_with_detour();
    void render();
    void run_task();
    static void *create(EnemyPlacement *setData);
    static void free_effect();
    static void load_shared_resources();
};

LAYOUT_ASSERT(IllGillFadeOffset, offsetof(TObjEneIllGill, fade) == 0x374);
LAYOUT_ASSERT(IllGillHitListOffset, offsetof(TObjEneIllGill, chargeHits) == 0x3E0);
LAYOUT_ASSERT(IllGillEffectsOffset, offsetof(TObjEneIllGill, primaryEffect) == 0x414);
LAYOUT_ASSERT(IllGillBehaviorSize, sizeof(IllGillAttackBehavior) == 0x20);
LAYOUT_ASSERT(TObjEneIllGill_size, sizeof(TObjEneIllGill) == 0x420);

#endif

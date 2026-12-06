#ifndef PSO_ENEMY_SHARK_TOBJENESHARK_H
#define PSO_ENEMY_SHARK_TOBJENESHARK_H

#include "types.h"
#include "pso/enemy/beast/TObjEneBeastBase.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include "pso/render/RenderFadeState.h"

class TAttackTraceStrip;

// The phases (phase) of beast_update_appear.
enum TObjEneShark_appear_phase {
    SHARK_APPEAR_PHASE_START = 0,
    SHARK_APPEAR_PHASE_FADE_IN = 1,
    SHARK_APPEAR_PHASE_DONE = 2,
};

// The subtypes (subtype, from the set data), named after the rt index each one registers.
enum TObjEneShark_subtype {
    SHARK_SUBTYPE_EVIL_SHARK = 0,
    SHARK_SUBTYPE_PAL_SHARK = 1,
    SHARK_SUBTYPE_GUIL_SHARK = 2,
};

class TObjEneShark : public TObjEneBeastBase {
public:
    TObjEneShark(TObject *parent, EnemyPlacement *setData);
    virtual ~TObjEneShark();
    static void *create(EnemyPlacement *setData);
    static void load_resources();
    static void free_resources();
    virtual void render();
    virtual void beast_update_appear();
    virtual void update_attack_trail();
    virtual void spawn_death_effect();
    virtual void play_alert_sound();
    virtual void play_attack_sound();
    virtual void play_hurt_sound();
    virtual void play_death_sound();
    virtual void run_demo_task();
    void set_model_variant(s32);
    void apply_clamped_mode_param();

    TObjEnemyColorFade fade;
    TAttackTraceStrip *attack_trails[2]; // fed the sampled attack-motion points by update_attack_trail
    RenderFadeState camera_fades[4];
};

#include <stddef.h>
LAYOUT_ASSERT(Shark_fade_offset, offsetof(TObjEneShark, fade) == 0x3A8);
LAYOUT_ASSERT(Shark_attack_trails_offset, offsetof(TObjEneShark, attack_trails) == 0x3C4);
LAYOUT_ASSERT(Shark_camera_fades_offset, offsetof(TObjEneShark, camera_fades) == 0x3CC);
LAYOUT_ASSERT(SharkFadeStride, sizeof(RenderFadeState) == 0x1C);
LAYOUT_ASSERT(SharkSize, sizeof(TObjEneShark) == 0x43C);

void moja_run_task_stub(void *);
void update_particle_by_phase(NJS_OBJECT *);

#endif

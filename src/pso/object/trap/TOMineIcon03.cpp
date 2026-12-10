#include "pso/system/BmlAccessors.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/object/base/TObjAction.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/trap/TOMine.h"
#include "pso/object/trap/TOMineIcon03.h"
#include "pso/object/trap/TOMineTrap.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/BmlResource.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/object/base/EntityId.h"
#include "fused.h"
#include "pso/system/Difficulty.h"
#include "pso/object/base/AttackKind.h"

const char *mine_icon03_name = "TOMineIcon03";

#pragma fp_contract on

TOMineIcon03::TOMineIcon03(TObject *parent, ObjectSetData *set_data) : TOMine(parent) {
    m_name = mine_icon03_name;
    apply_object_set_data(set_data);
    init_position_vectors();
    calc_attach_pos();
    model = get_bml_model(mine_model_archive, 6);
    texlist = get_bml_texlist(mine_model_archive, 6);
    light_model = get_bml_model(mine_model_archive, 2);
    light_textures = get_bml_texlist(mine_model_archive, 2);
    mode = MODE_WAIT;
    if (set_params[0] < 0) {
        set_params[0] = 0;
    }
    if (set_params[1] < ATTACK_KIND_HEAL) {
        set_params[1] = ATTACK_KIND_HEAL;
    } else if (set_params[1] > ATTACK_KIND_REVIVE) {
        set_params[1] = ATTACK_KIND_REVIVE;
    }
    if (set_params[2] < 0) {
        set_params[2] = 0;
    }
    attack.power = (f32)set_params[0] * FUSED_MUL_ADD(2.0f, (f32)game_difficulty_selection, 1.0f);
    if (game_difficulty_selection == DIFFICULTY_ULTIMATE) {
        attack.power *= 2.0f;
    }
    attack.kind = set_params[1];
    detect_radius = FUSED_MUL_ADD(0.5f, scale.x, 30.0f);
    trigger_radius = __fmadds(0.5f, scale.y, 60.0f);
    update_state();
    target_id = NO_ENTITY_ID;
    actorFlags |= (ACTOR_FLAG_ENEMY | ACTOR_FLAG_OBJECT);
    init_collision_body_parts(this, mine_collision_body_parts, 1);
    refresh_collision_body_centers(this);
    register_object_by_id();
}

#pragma fp_contract reset

TOMineIcon03::~TOMineIcon03() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

TObjBase *TOMineIcon03::create(ObjectSetData *set_data) {
    return new TOMineIcon03(tl_05, set_data);
}

void TOMineIcon03::spawn_blast_particle() {
    spawn_particle_effect(&body_center, 141);
    spawn_particle_effect(&body_center, 141);
}

void TOMineIcon03::run_demo_task() {}

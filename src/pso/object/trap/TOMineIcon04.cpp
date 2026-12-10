#include "pso/system/BmlAccessors.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/object/trap/TOMine.h"
#include "pso/object/trap/TOMineIcon04.h"
#include "pso/object/trap/TOMineTrap.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjAction.h"
#include "pso/map/FloorArea.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/base/TObjActionHelpers.h"
#include "pso/system/BmlResource.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/object/base/EntityId.h"
#include "fused.h"
#include "pso/system/Difficulty.h"
#include "pso/object/base/AttackKind.h"

const char *mine_icon04_name = "TOMineIcon04";

#pragma fp_contract on

TOMineIcon04::TOMineIcon04(TObject *parent, ObjectSetData *set_data) : TOMine(parent) {
    m_name = mine_icon04_name;
    apply_object_set_data(set_data);
    init_position_vectors();
    calc_attach_pos();
    model = get_bml_model(mine_model_archive, 7);
    texlist = get_bml_texlist(mine_model_archive, 7);
    light_model = get_bml_model(mine_model_archive, 3);
    light_textures = get_bml_texlist(mine_model_archive, 3);
    mode = MODE_WAIT;
    if (set_params[0] < 0) {
        set_params[0] = 0;
    }
    if (set_params[1] < ATTACK_KIND_PHYSICAL) {
        set_params[1] = ATTACK_KIND_PHYSICAL;
    } else if (set_params[1] > ATTACK_KIND_DARK) {
        set_params[1] = ATTACK_KIND_DARK;
    }
    if (set_params[2] < 0) {
        set_params[2] = 0;
    }
    attack.power = (f32)set_params[0] * FUSED_MUL_ADD(2.0f, (f32)game_difficulty_selection, 1.0f);
    if (game_difficulty_selection == DIFFICULTY_ULTIMATE) {
        attack.power *= 2.0f;
    }
    attack.kind = set_params[1];
    detect_radius = FUSED_MUL_ADD(0.5f, scale.x, 60.0f);
    trigger_radius = __fmadds(0.5f, scale.y, 120.0f);
    update_state();
    target_id = NO_ENTITY_ID;
    actorFlags |= (ACTOR_FLAG_ENEMY | ACTOR_FLAG_OBJECT);
    init_collision_body_parts(this, mine_collision_body_parts, 1);
    refresh_collision_body_centers(this);
    register_object_by_id();
}

#pragma fp_contract reset

TOMineIcon04::~TOMineIcon04() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

TObjBase *TOMineIcon04::create(ObjectSetData *set_data) {
    return new TOMineIcon04(tl_05, set_data);
}

void TOMineIcon04::play_trigger_sound() {
    floor_area area = get_current_floor_area();
    switch (area) {
    case AREA_FOREST1:
    case AREA_FOREST2:
        play_sound_effect(0x4C111, &this->position, 0, 0);
        return;
    case AREA_CAVE1:
    case AREA_CAVE2:
    case AREA_CAVE3:
        play_sound_effect(0x44110, &this->position, 0, 0);
        return;
    case AREA_MINE1:
    case AREA_MINE2:
        play_sound_effect(0x4004C10A, &this->position, 0, 0);
        return;
    case AREA_RUINS1:
    case AREA_RUINS2:
    case AREA_RUINS3:
        play_sound_effect(0x4004C111, &this->position, 0, 0);
        return;
    case AREA_VR_TEMPLE_ALPHA:
    case AREA_VR_TEMPLE_BETA:
        play_sound_effect(0x4BC07, &this->position, 0, 0);
        return;
    case AREA_VR_SPACESHIP_ALPHA:
    case AREA_VR_SPACESHIP_BETA:
        play_sound_effect(0x4004BC07, &this->position, 0, 0);
        return;
    case AREA_CENTRAL_CONTROL_AREA:
    case AREA_JUNGLE_NORTH:
    case AREA_JUNGLE_EAST:
    case AREA_MOUNTAIN:
    case AREA_SEASIDE:
        play_sound_effect(0x4BC19, &this->position, 0, 0);
    case AREA_SEABED_UPPER:
    case AREA_SEABED_LOWER:
        play_sound_effect(0x4004BC19, &this->position, 0, 0);
    default:
        return;
    }
}

void TOMineIcon04::spawn_blast_particle() {
    spawn_particle_effect(&body_center, 140);
}

void TOMineIcon04::run_demo_task() {}

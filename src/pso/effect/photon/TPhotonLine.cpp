#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/photon/TPhotonLine.h"
#include "pso/effect/photon/PhotonBlastSummon.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/TObjChara.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/object/base/CollisionActorLookup.h"
#include <ginja/MatrixOps.h>
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"

const char *TPhotonLine::class_name = "TPhotonLine";

// clang-format off
CollisionBody photon_line_collision_body_part[1] = {
    { { 0.0f, 0.0f, 0.0f }, 30.0f, 30.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_HIGH | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

TPhotonLine::TPhotonLine(PhotonLineParams *params, TObject *parent, u16 owner_id) : TObjChara(parent) {
    s32 i;

    m_name = class_name;
    VecCopy(&home_position, VecCopy(&position, &params->pos));
    VecCopy(&vel, &params->dir);
    vel.x *= params->speed;
    vel.y *= params->speed;
    vel.z *= params->speed;
    power = params->power;
    owner = find_entity_by_id(owner_id);
    init_collision_body_parts(this, photon_line_collision_body_part, 1);
    refresh_collision_body_centers();
    register_object_by_id();
    for (i = 0; i < ARRAY_COUNT(hit_ids); i++) {
        hit_ids[i] = NO_ENTITY_ID;
    }
    hit_count = 0;
}

TPhotonLine::~TPhotonLine() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TPhotonLine::run_task() {
    Vec next = position;
    s32 i;
    TObjBase *player;
    s32 j;

    vec3_add_to(&next, &vel);
    VecCopy(&body_center, &position);
    body_center.y += 60.0f;
    next.y += 60.0f;
    if (check_path_obstructed(this, &next) == 1) {
        queue_destruction();
        return;
    }
    clear_battle_param_slots();
    mark_enemy_body_contacts();
    if (bodies->flags & COLLISION_BODY_TOUCHES_ENEMY) {
        for (i = 0; i < 16; i++) {
            player = TObjPlayer::get_battle_param(i);
            if (player == NULL) {
                break;
            }
            for (j = 0; j < hit_count; j++) {
                if (hit_ids[j] == player->get_entity_id()) {
                    break;
                }
            }
            if (j == hit_count) {
                // Retail records the ninth ID before stopping hit dispatch.
                hit_ids[hit_count++] = player->get_entity_id();
                if ((s32)hit_count >= 9) {
                    break;
                }
                queue_photon_blast_hit(player->get_entity_id(), 1, 0, power);
                spawn_particle_effect(&player->position, 354);
                spawn_particle_effect(&player->position, 355);
            }
        }
    }
    position.x += vel.x;
    position.z += vel.z;
}

void TPhotonLine::render() {
    begin_effect_render();
    end_effect_render();
}

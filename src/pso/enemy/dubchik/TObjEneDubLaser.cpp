#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/enemy/dubchik/TObjEneDubLaser.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerCommands.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/vector.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixVector.h>
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include "pso/map/CsnQuery.h"
#include "pso/render/NinjaUtil.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/MatrixStack.h>
#include "pso/player/PlayerSlots.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "pso/object/base/AttackKind.h"

TObjEneDubLaser::TObjEneDubLaser(Vec *start, s32 angle, TObjBase *source, s32 power) : TObject(tl_06) {
    VecCopy(&pos, start);
    VecCopy(&prev_pos, start);
    distance = 0.0f;
    push_matrix_from(&identity_matrix);
    Vec step = { 0.0f, 0.0f, 7.0f };
    rotate_matrix_y(0, angle);
    rotate_vector_by_matrix(0, &step, &velocity);
    pop_matrix();
    this->source = source;
    Angle3 rotation;
    rotation.x = 0;
    rotation.y = angle + ANGLE_DEGREES(90);
    rotation.z = ANGLE_DEGREES(90);
    particle = spawn_particle_effect_with_rotation(start, &rotation, 109, 2);
    frame = 0;
    this->power = power;
}

TObjEneDubLaser::~TObjEneDubLaser() {
    if (particle != NULL) {
        particle->queue_destruction();
    }
}

void TObjEneDubLaser::run_task() {
    s32 i;
    vec3_add_to(&pos, &velocity);
    frame += 1;
    if (!(frame & 3)) {
        if (csnVector(&prev_pos, &pos, -1) != NULL) {
            queue_destruction();
            return;
        }
        VecCopy(&prev_pos, &pos);
    }
    if (particle != NULL) {
        particle->set_position(&pos);
    }
    distance += 7.0f;
    if (distance >= 150.0f) {
        queue_destruction();
        return;
    }
    for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
        TObjPlayer *player = get_player_by_client_id(i);
        try_hit_target(player);
    }
}

void TObjEneDubLaser::try_hit_target(TObjPlayer *player) {
    if (player == NULL) {
        return;
    }
    if (player->actorFlags & (ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD)) {
        return;
    }
    if (xz_distance_squared(&pos, &player->body_center) > 49.0f) {
        return;
    }
    DirectAttackPayload hit = { ATTACK_KIND_PHYSICAL, 0.0f };
    hit.power = power;
    player->receive_direct_attack(source, hit, 0, -1, -1);
    spawn_particle_effect(&player->body_center, 251);
    queue_destruction();
}

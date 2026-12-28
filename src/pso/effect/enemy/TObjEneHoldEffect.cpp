#include "types.h"
#include "pso/system/vector.h"
#include "pso/effect/enemy/TObjEneHoldEffect.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/effect/particle/TParticleCtrl.h"

#include "pso/object/base/TObjMotion.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include <ginja/MatrixStack.h>
#include "pso/player/PlayerSlots.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjAction.h"
#include "pso/camera/TCameraCtrl.h"
#include <ginja/MatrixTransforms.h>
#include "pso/object/base/TObjBase.h"
#include "pso/system/scene/OfflineGameScene.h"

const char *TObjEneHoldEffect::class_name = "TObjEneHoldEffect";

TObjEneHoldEffect::TObjEneHoldEffect(TObjBase *target, s32 type, s32 frames) : TObjBase(tl_07) {
    particle = NULL;
    if (target != NULL) {
        m_name = class_name;
        VecCopy(&position, &target->position);
        target_id = target->get_entity_id();
        frames_left = frames;
        switch (type) {
        case 1:
            effect = 303;
            break;
        case 2:
            effect = 527;
            break;
        case 3:
            effect = 547;
            break;
        default:
            queue_destruction();
            return;
        }
        particle = create_particle_emitter(&position, effect);
    } else {
        queue_destruction();
    }
}

void TObjEneHoldEffect::create(TObjBase *target, s32 type, s32 frames) {
    new TObjEneHoldEffect(target, type, frames);
}

TObjEneHoldEffect::~TObjEneHoldEffect() {
    if (particle != NULL) {
        TParticleCtrl::release(particle);
        particle = NULL;
    }
}

void TObjEneHoldEffect::render() {
    TObjPlayer *player = get_player_by_client_id(target_id);
    if (player == NULL) {
        return;
    }
    if (!player->all_parents_unqueued_for_destruction()) {
        return;
    }
    if (player->test_actor_flags(ACTOR_FLAG_DEAD)) {
        return;
    }
    if (particle == NULL) {
        return;
    }
    if (!particle->all_parents_unqueued_for_destruction()) {
        return;
    }
    Vec to_camera;
    Vec pos;
    VecCopy(&to_camera, &position);
    subtract_vector(&to_camera, &camera_ctrl_instance->pos);
    normalize_vector(&to_camera);
    pos.x = __fnmsubs(5.0f, to_camera.x, position.x);
    pos.y = position.y;
    pos.z = __fnmsubs(5.0f, to_camera.z, position.z);
    particle->set_position(&pos);
}

void TObjEneHoldEffect::run_task() {
    TObjPlayer *player = get_player_by_client_id(target_id);
    if (player != NULL && player->all_parents_unqueued_for_destruction() &&
        !player->test_actor_flags(ACTOR_FLAG_DEAD) && particle != NULL &&
        particle->all_parents_unqueued_for_destruction()) {
        if (effect == 527 && !is_split_screen()) {
            Vec to_camera;
            Vec pos;
            VecCopy(&to_camera, &position);
            subtract_vector(&to_camera, &camera_ctrl_instance->pos);
            normalize_vector(&to_camera);
            pos.x = __fnmsubs(5.0f, to_camera.x, position.x);
            pos.y = position.y;
            pos.z = __fnmsubs(5.0f, to_camera.z, position.z);
            particle->set_position(&pos);
        } else {
            particle->set_position(&position);
        }
    }
    if (frames_left-- < 0) {
        queue_destruction();
    }
}

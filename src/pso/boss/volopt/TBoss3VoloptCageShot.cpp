#include "pso/boss/volopt/TBoss3VoloptCageShot.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/render/NinjaUtil.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/enemy/gyaranzo/TObjGyaranzoMissile.h"
#include "pso/boss/volopt/TObjVoloptCage.h"
#include "pso/boss/volopt/TBoss3VoloptP02.h"
#include "pso/player/TObjPlayer.h"
#include "pso/render/render_util.h"
#include "pso/object/base/TObjChara.h"
#include "pso/system/vector.h"
#include <ginja/MatrixStack.h>
#include "pso/player/PlayerCommands.h"
#include "pso/map/CsnQuery.h"
#include "pso/object/base/ActorCollision.h"
#include <ginja/MatrixReflect.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixVector.h>
#include <ginja/MatrixStack.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/system/SoundEffect.h"
#include "AngleUnits.h"
#include "pso/object/base/AttackKind.h"

static const Vec volopt_shot_forward = { 0.0f, 0.0f, 0.0f };

// clang-format off
static CollisionBody volopt_shot_collision_body[1] = {
    { { 0.0f, 0.0f, 0.0f }, 5.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_OBJECT },
};
// clang-format on

void clear_cage_shot_in_flight(TObjEnemyCustom *boss) {
    boss->behavior_flags &= ~TBoss3VoloptP02::BEHAVIOR_FLAG_CAGE_SHOT_IN_FLIGHT;
}

// Float twin of TObjVoloptCage::get_int_param (volopt_cage_movement_params).
f32 TObjVoloptCage::get_float_param(s32 index) {
    return volopt_cage_movement_params->float_params[index];
}

TBoss3VoloptCageShot::TBoss3VoloptCageShot(TObjEnemy *owner, Vec *pos, s32 target) : TObjCollidable(owner) {
    init_collision_body_parts(this, volopt_shot_collision_body, 1);
    entity_id = owner->get_entity_id();
    VecCopy(&position, pos);
    target_id = target;
    rotation.x = 0;
    trail = spawn_particle_effect_with_rotation(&position, &rotation, 284, 2);
    glow = spawn_particle_effect_with_rotation(&position, &rotation, 285, 2);
    push_matrix_from(identity_matrix);
    {
        Vec dir = volopt_shot_forward;
        dir.z = TObjVoloptCage::get_float_param(0);
        rotate_matrix_y(0, ((TObjBase *)owner)->rotation.y);
        rotate_vector_by_matrix(0, &dir, &velocity);
    }
    pop_matrix();
    lifetime = TObjVoloptCage::get_int_param(0);
}

TBoss3VoloptCageShot::~TBoss3VoloptCageShot() {
    free_collision_body_parts(this);
    if (trail != NULL) {
        ((TObject *)trail)->queue_destruction();
    }
    if (glow != NULL) {
        ((TObject *)glow)->queue_destruction();
    }
    if (m_up != NULL) {
        clear_cage_shot_in_flight((TObjEnemyCustom *)m_up);
    }
}

void TBoss3VoloptCageShot::run_task() {
    TObjPlayer *player = get_player_by_client_id(target_id);
    if (player != NULL) {
        Vec steer = player->body_center;
        subtract_vector(&steer, &position);
        vec_set_length(&steer, TObjVoloptCage::get_float_param(1));
        vec3_add_to(&velocity, &steer);
        vec_set_length(&velocity, TObjVoloptCage::get_float_param(0));
    }
    VecCopy(&prev_position, &position);
    vec3_add_to(&position, &velocity);
    direction_to_rotation_yx(&velocity, &rotation.y, &rotation.z);
    rotation.z -= ANGLE_DEGREES(90);
    if (trail != NULL) {
        trail->set_position(&position);
        trail->set_direction(&rotation);
    }
    if (glow != NULL) {
        glow->set_position(&position);
        glow->set_direction(&rotation);
    }
    if (csnVector(&prev_position, &position, -1) != 0) {
        queue_destruction();
        return;
    }
    if (position.y < 25.0f && try_capture_target() != 0) {
        queue_destruction();
    }
    if (--lifetime <= 0) {
        queue_destruction();
        return;
    }
    play_persistent_sound(0x4003C11D, this, &position, 0, 0);
}

void TBoss3VoloptCageShot::render() {}

s32 TBoss3VoloptCageShot::try_capture_target() {
    s32 i;
    TObjChara *target;
    TObject *owner;
    clear_hit_actors();
    this->check_player_collisions();
    if (bodies->flags & COLLISION_BODY_TOUCHES_PLAYER) {
        for (i = 0; i < 16; i++) {
            target = TObjPlayer::get_hit_actor(i);
            if (target == NULL) {
                break;
            }
            if (obj_is_hit_receivable(target)) {
                DirectAttackPayload hit = { ATTACK_KIND_PHYSICAL, 0.0f };
                target->receive_direct_attack((TObjBase *)m_up, hit, NULL, -1, -1);
                owner = m_up;
                if (owner != NULL) {
                    ((TBoss3Volopt *)owner)->create_cage(target->get_entity_id());
                }
                return 1;
            }
        }
    }
    return 0;
}


#include "pso/effect/particle/ParticleFactory.h"
#include "pso/boss/volopt/TBoss3VoloptMissile.h"
#include "pso/render/NinjaUtil.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/volopt/TBoss3VoloptP02.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/ui/hud/TNowLoading.h"
#include <ginja/TextureState.h>
#include "pso/enemy/gyaranzo/TObjGyaranzoMissile.h"
#include "pso/player/TObjPlayer.h"
#include "pso/render/render_util.h"
#include "pso/object/base/TObjChara.h"
#include "pso/system/BmlResource.h"
#include <ginja/GinjaTextureMatrices.h>
#include "pso/system/vector.h"
#include <ginja/MatrixStack.h>
#include <ginja/ProjectedStripDraw.h>
#include <stdlib.h>
#include "pso/player/PlayerCommands.h"
#include "pso/map/CsnQuery.h"
#include "pso/object/base/ActorCollision.h"
#include <ginja/MatrixReflect.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/DebugFont.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/player/PlayerSlots.h"
#include "AngleUnits.h"
#include "pso/object/base/AttackKind.h"

// clang-format off
static CollisionBody volopt_missile_collision_body[1] = {
    { { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_ENEMY },
};
// clang-format on

static s32 volopt_missile_expire_tick;

TBoss3VoloptMissile::TBoss3VoloptMissile(TObject *parent, Vec *pos, s32 angle, s32 target) : TObjCollidable(parent) {
    init_collision_body_parts(this, volopt_missile_collision_body, 1);
    bodies->radius = 5.0f;
    VecCopy(&position, pos);
    target_id = target;
    rotation.x = 0;
    rotation.y = angle;
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = TBoss3VoloptP02::get_float_param(0);
    push_matrix_from(identity_matrix);
    rotate_matrix_y(0, rotation.y);
    rotate_matrix_x(0, rotation.x);
    matrix_mult_vec(0, &velocity, &velocity);
    pop_matrix();
    model = boss3_volopt_resources->models[22].model;
    textures = boss3_volopt_resources->models[22].texlist;
    age = 0;
    trail_rotation.z = 0;
    trail_rotation.y = 0;
    trail_rotation.x = 0;
    trail = spawn_particle_effect_with_rotation(&position, &trail_rotation, 274, 2);
    volopt_missile_expire_tick = (s32)TBoss3VoloptP02::get_float_param(3) + 240;
}

TBoss3VoloptMissile::~TBoss3VoloptMissile() {
    free_collision_body_parts(this);
    if (trail != NULL) {
        ((TObject *)trail)->queue_destruction();
    }
}

void TBoss3VoloptMissile::run_task() {
    TObjPlayer *player = get_player_by_client_id(target_id);
    if (player != NULL) {
        Vec steer = player->body_center;
        subtract_vector(&steer, &position);
        vec_set_length(&steer, TBoss3VoloptP02::get_float_param(1));
        vec3_add_to(&velocity, &steer);
        vec_set_length((Vec *)&velocity, TBoss3VoloptP02::get_float_param(0));
    }
    VecCopy(&prev_position, &position);
    vec3_add_to(&position, &velocity);
    direction_to_rotation_xy(&velocity, &rotation.x, &rotation.y);
    if (trail != NULL) {
        Vec back = velocity;
        back.x = -back.x;
        back.y = -back.y;
        back.z = -back.z;
        direction_to_rotation_yx(&back, &trail_rotation.y, &trail_rotation.z);
        trail_rotation.z -= ANGLE_DEGREES(90);
        trail->set_direction(&trail_rotation);
        vec_set_length(&back, 10.0f);
        vec3_add_to(&back, &position);
        trail->set_position(&back);
    }
    if (csnVector(&prev_position, &position, -1) != 0) {
        explode_and_destroy();
        return;
    }
    bodies->flags &= ~(COLLISION_BODY_LOW | COLLISION_BODY_HIGH);
    if (position.y < 22.0f) {
        bodies->flags |= COLLISION_BODY_LOW;
    } else {
        bodies->flags |= COLLISION_BODY_HIGH;
    }
    this->check_object_collisions();
    check_enemy_body_collisions(this);
    if (bodies->flags & (COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_TOUCHES_ENEMY)) {
        explode_and_destroy();
        return;
    }
    age++;
    if (age > volopt_missile_expire_tick) {
        explode_and_destroy();
        return;
    }
    play_persistent_sound(0x4003C114, this, &position, 0, 0);
}

void TBoss3VoloptMissile::render() {
    set_texture_list(textures);
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_x(0, rotation.x);
    rotate_matrix_y(0, rotation.y);
    model_render_flags &= ~0x400;
    draw_chunk_object(model);
    pop_matrix();
}

void TBoss3VoloptMissile::explode_and_destroy() {
    DirectAttackPayload attack = { ATTACK_KIND_PHYSICAL, 0.0f };
    s32 i;
    TObjChara *target;
    attack.power = TBoss3VoloptP02::get_int_param(0);
    if (TBoss3Volopt::is_v2_mode() && (1.0f / 32768.0f) * (f32)rand() < 0.16666667f) {
        attack.kind = ATTACK_KIND_SLOW;
    }
    play_sound_effect(0x4003AD15, &position, 0, 0);
    play_sound_effect(0x4001C112, &position, 0, 0);
    bodies->radius = 15.0f;
    clear_battle_param_slots();
    this->check_object_collisions();
    if (bodies->flags & COLLISION_BODY_TOUCHES_PLAYER) {
        for (i = 0; i < 16; i++) {
            target = TObjPlayer::get_battle_param(i);
            if (target == NULL) {
                break;
            }
            if (obj_is_hit_receivable(target)) {
                target->receive_direct_attack((TObjBase *)m_up, attack, NULL, -1, -1);
            }
        }
    }
    spawn_particle_effect(&position, 251);
    queue_destruction();
}

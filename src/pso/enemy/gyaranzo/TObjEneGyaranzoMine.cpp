#include "pso/object/base/CollisionActorLookup.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/system/vector.h"
#include "pso/enemy/gyaranzo/TObjEneGyaranzo.h"
#include "pso/enemy/gyaranzo/TObjEneGyaranzoMine.h"
#include <dolphin/mtx.h>
#include <stddef.h>
#include "pso/enemy/gyaranzo/TObjGyaranzoMissile.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjMotion.h"
#include <ginja/MatrixReflect.h>
#include <ginja/ProjectedStripDraw.h>
#include <ginja/MatrixStack.h>
#include "pso/map/CsnQuery.h"
#include "pso/system/BmlResource.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/enemy/AreaSoundRemap.h"
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixVector.h>
#include <ginja/MatrixOps.h>

#include "pso/object/base/TObjChara.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/render/model_render_state.h"
#include <ginja/MatrixStack.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/object/base/TObjBase.h"
#include "AngleUnits.h"
#include "pso/object/base/AttackKind.h"
#include "pso/enemy/EnemyRtIndex.h"

CollisionBody gyaranzo_missile_collision_body = { { 0.0f, 0.0f, 0.0f },
                                                  0.0f,
                                                  0.0f,
                                                  COLLISION_SHAPE_SPHERE,
                                                  COLLISION_BODY_ENABLED | COLLISION_BODY_LOW |
                                                      COLLISION_BODY_NO_RESPONSE_PLAYER |
                                                      COLLISION_BODY_NO_RESPONSE_ENEMY |
                                                      COLLISION_BODY_NO_RESPONSE_OBJECT | COLLISION_BODY_OBJECT,
                                                  { 0.0f, 0.0f, 0.0f },
                                                  0.0f };

TObjEneGyaranzoMine::TObjEneGyaranzoMine(TObjBase *owner, Vec *pos, s32 angle, s32 spin) : TObjCollidable(tl_04) {
    VecCopy(&position, pos);
    VecCopy(&probe_position, &position);
    probe_position.y += 5.0f;
    this->spin = spin;
    mine_model = gyaranzo_bml_resource->models[5].model;
    mine_textures = gyaranzo_bml_resource->models[5].texlist;
    room = owner->room;
    owner_id = owner->get_entity_id();
    pad_B8 = 0;
    yaw = angle + ANGLE_DEGREES(180);
    pitch = -ANGLE_DEGREES(90);
    state = GYARANZO_MINE_STATE_FALLING;
    timer = 0;
    push_matrix_from(identity_matrix);
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.5f;
    rotate_matrix_y(0, yaw);
    rotate_vector_by_matrix(0, &velocity, &velocity);
    pop_matrix();
    roll_distance = 0.0f;
    init_collision_body_parts(this, &gyaranzo_missile_collision_body, 1);
    bodies->radius = 3.0f;
    register_object_by_id();
    arm_delay = 15;
}

TObjEneGyaranzoMine::~TObjEneGyaranzoMine() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TObjEneGyaranzoMine::run_task() {
    timer++;
    switch (state) {
    case GYARANZO_MINE_STATE_FALLING:
        pitch += 0x200;
        if (pitch >= 0) {
            pitch = 0;
        }
        position.x += velocity.x;
        position.z += velocity.z;
        update_ground_fall(NULL, 0.0f);
        if (actorFlags & ACTOR_FLAG_ON_GROUND) {
            push_matrix_from(identity_matrix);
            velocity.x = 0.0f;
            velocity.y = 0.0f;
            velocity.z = 0.8f;
            yaw += spin;
            rotate_matrix_y(0, yaw);
            rotate_vector_by_matrix(0, &velocity, &velocity);
            pop_matrix();
            pitch = 0;
            spawn_particle_effect(&position, 243);
            state = GYARANZO_MINE_STATE_ROLLING;
        }
        break;
    case GYARANZO_MINE_STATE_ROLLING: {
        Vec next = probe_position;
        next.x += velocity.x;
        next.z += velocity.z;
        if (csnVector(&probe_position, &next, -1) == NULL) {
            position.x = next.x;
            position.z = next.z;
        } else {
            state = GYARANZO_MINE_STATE_STOPPED;
        }
        update_ground_fall(NULL, 0.0f);
        if (arm_delay > 0) {
            arm_delay--;
        } else {
            update_collisions();
            if (bodies->flags &
                (COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_TOUCHES_ENEMY | COLLISION_BODY_TOUCHES_OBJECT)) {
                explode();
                break;
            }
        }
        roll_distance += 0.8f;
        if (roll_distance >= 50.0f) {
            state = GYARANZO_MINE_STATE_STOPPED;
        }
        break;
    }
    case GYARANZO_MINE_STATE_STOPPED:
        update_ground_fall(NULL, 0.0f);
        break;
    }
    VecCopy(&probe_position, &position);
    probe_position.y += 5.0f;
    if (timer >= 150) {
        explode();
    }
}

void TObjEneGyaranzoMine::render() {
    set_texture_list(mine_textures);
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, yaw);
    rotate_matrix_x(0, pitch);
    model_render_flags &= ~0x400;
    draw_chunk_object(mine_model);
    pop_matrix();
}

void TObjEneGyaranzoMine::explode() {
    TObjCollidable *owner;
    s32 i;
    TObjChara *target;
    owner = find_entity_by_id(owner_id);
    bodies->radius = 5.0f;
    clear_battle_param_slots();
    check_object_collisions();
    check_enemy_body_collisions(this);
    if (bodies->flags & (COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_TOUCHES_ENEMY)) {
        for (i = 0; i < 16; i++) {
            target = TObjPlayer::get_battle_param(i);
            if (target == NULL) {
                break;
            }
            if (obj_is_hit_receivable(target) && target != owner) {
                DirectAttackPayload hit = { ATTACK_KIND_PHYSICAL, 0.0f };
                hit.power = get_gyaranzo_missile_int_parameter(3);
                target->receive_direct_attack(owner, hit, NULL, -1, -1);
            }
        }
    }
    spawn_particle_effect(&position, 251);
    play_sound_effect(remap_area_sound_id(0x4003A80C, RT_INDEX_GARANZ), &position, 0, 0);
    queue_destruction();
}

void TObjEneGyaranzoMine::update_ground_fall(Vec *ground, f32 height) {
    Vec ground_pos;
    s32 hit;
    VecCopy(&ground_pos, &position);
    hit = project_actor_to_ground(this, &ground_pos, 0);
    if (ground != NULL) {
        VecCopy(ground, &ground_pos);
    }
    if (hit == 1) {
        velocity.y += -0.10888889f;
        position.y += velocity.y;
        ground_pos.y += height;
        if (position.y <= ground_pos.y) {
            position.y = ground_pos.y;
            velocity.y = 0.0f;
            actorFlags |= ACTOR_FLAG_ON_GROUND;
            return;
        }
        actorFlags &= ~ACTOR_FLAG_ON_GROUND;
        return;
    }
    actorFlags &= ~ACTOR_FLAG_ON_GROUND;
}

s32 get_gyaranzo_missile_int_parameter(s32 i) {
    return gyaranzo_missile_param_table->ints[i];
}

f32 get_gyaranzo_missile_float_parameter(s32 i) {
    return gyaranzo_missile_param_table->floats[i];
}

void TObjEneGyaranzo::run_idle_action() {}

s32 TObjEneGyaranzo::is_target_in_attack_range() {
    return 0;
}

void TObjEneGyaranzo::run_move_action() {}

void TObjEneGyaranzo::run_miss_reaction() {}

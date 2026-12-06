#include "pso/system/BmlAccessors.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/enemy/gyaranzo/TObjGyaranzoMissile.h"
#include "pso/enemy/gyaranzo/TObjEneGyaranzo.h"
#include "pso/render/NinjaUtil.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/gyaranzo/TObjEneGyaranzoMine.h"
#include <ginja/TextureState.h>

#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/AngleLookup.h>
#include <stdlib.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include "pso/map/CsnQuery.h"
#include "pso/system/task/TObject.h"
#include "pso/enemy/AreaSoundRemap.h"
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjChara.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/npc/TargetPlayerLookup.h"
#include "pso/render/model_render_state.h"
#include "pso/render/render_util.h"
#include <ginja/DebugFont.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/object/base/TObjBase.h"
#include "AngleUnits.h"
#include "pso/object/base/AttackKind.h"
#include "pso/enemy/EnemyRtIndex.h"

CollisionBody gyaranzo_missile_collision_body_b = {
    { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_ENEMY,
    { 0.0f, 0.0f, 0.0f }, 0.0f
};

const char *gyaranzo_missile_class_name = "TObjGyaranzoMissile";
static const DirectAttackPayload gyaranzo_missile_explosion_attack[] = { { ATTACK_KIND_PHYSICAL, 0.0f } };

TObjGyaranzoMissile::TObjGyaranzoMissile(TObjEneGyaranzo *owner, GyaranzoMissileLaunch *launch, u16 target)
    : TObjCollidable(tl_04) {
    m_name = gyaranzo_missile_class_name;
    init_collision_body_parts(this, &gyaranzo_missile_collision_body_b, 1);
    bodies->radius = 4.0f;
    VecCopy(&position, launch->position);
    target_id = target;
    rotation.x = launch->rotation_x;
    rotation.y = launch->rotation_y;
    wobble_phase = (s32)(DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand())));
    wobble_speed = (s32)(launch->wobble_speed * (0.5f * __fmadds(1.0f / 32768.0f, (f32)rand(), 1.0f)));
    wobble_height = launch->wobble_height;
    room = owner->room;
    owner_id = owner->get_entity_id();
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = gyaranzo_missile_speed_scale;
    push_matrix_from(identity_matrix);
    rotate_matrix_y(0, rotation.y);
    rotate_matrix_x(0, rotation.x);
    matrix_mult_vec(NULL, &velocity, &velocity);
    pop_matrix();
    timer = 0;
}

TObjGyaranzoMissile::~TObjGyaranzoMissile() {
    free_collision_body_parts(this);
}

void TObjGyaranzoMissile::run_task() {
    TObjChara *chased;
    f32 dist;
    chased = (TObjChara *)find_active_entity_by_id(target_id);
    if (chased != NULL) {
        Vec d = chased->body_center;
        subtract_vector(&d, &position);
        dist = vector_length(&d);
        if (timer >= 15 && dist > gyaranzo_missile_max_range) {
            vec_set_length(&d, gyaranzo_missile_max_range);
            vec3_add_to(&velocity, &d);
            vec_set_length(&velocity, gyaranzo_missile_speed_scale);
        }
    }
    VecCopy(&prev_position, &position);
    vec3_add_to(&position, &velocity);
    direction_to_rotation_xy(&velocity, &rotation.x, &rotation.y);
    wobble_phase += wobble_speed;
    if (timer >= 10) {
        if (csnVector(&prev_position, &position, -1) != NULL) {
            explode();
            return;
        }
        Vec ground = position;
        if (project_actor_to_ground(this, &ground, 0) == 1) {
            if (position.y - ground.y < 22.0f) {
                bodies->flags |= COLLISION_BODY_LOW;
                bodies->flags &= ~COLLISION_BODY_HIGH;
                check_object_collisions();
                check_enemy_body_collisions(this);
                if (bodies->flags & (COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_TOUCHES_ENEMY)) {
                    explode();
                    return;
                }
            } else {
                bodies->flags &= ~COLLISION_BODY_LOW;
                bodies->flags |= COLLISION_BODY_HIGH;
            }
        }
    }
    timer++;
    if (timer > gyaranzo_missile_volley_end_time) {
        explode();
    }
}

void TObjGyaranzoMissile::render() {
    set_texture_list(get_bml_texlist(gyaranzo_bml_resource, 6));
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_x(0, rotation.x);
    rotate_matrix_y(0, rotation.y);
    translate_matrix(0, 0.0f, wobble_height * sin_table_lookup(wobble_phase), 0.0f);
    model_render_flags &= ~0x400;
    draw_chunk_object(get_bml_model(gyaranzo_bml_resource, 6));
    pop_matrix();
}

void TObjGyaranzoMissile::explode() {
    TObjCollidable *owner;
    s32 i;
    TObjChara *target;
    owner = find_entity_by_id(owner_id);
    bodies->radius = 6.0f;
    clear_battle_param_slots();
    check_object_collisions();
    check_enemy_body_collisions(this);
    if (bodies->flags & (COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_TOUCHES_ENEMY)) {
        for (i = 0; i < 16; i++) {
            target = TObjPlayer::get_battle_param(i);
            if (target == NULL) {
                break;
            }
            if (TObjCollidable::is_valid_and_active(target)) {
                DirectAttackPayload hit = gyaranzo_missile_explosion_attack[0];
                hit.power = get_gyaranzo_missile_int_parameter(2);
                target->receive_direct_attack(owner, hit, NULL, -1, -1);
            }
        }
    }
    spawn_particle_effect(&position, 251);
    play_sound_effect(remap_area_sound_id(0x4003A80C, RT_INDEX_GARANZ), &position, 0, 0);
    queue_destruction();
}

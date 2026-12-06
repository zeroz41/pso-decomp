
#include "pso/boss/volopt/TObjVoloptPillar.h"
#include "pso/render/NinjaUtil.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/MatrixTransforms.h>
#include "pso/camera/TCameraCtrl.h"
#include "pso/object/TObjChip.h"
#include <ginja/TextureState.h>
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/player/TObjPlayer.h"
#include "pso/render/BlobShadow.h"
#include "pso/object/base/TObjChara.h"
#include "pso/system/BmlResource.h"
#include "pso/system/vector.h"
#include "pso/boss/volopt/TBoss3VoloptP02.h"
#include <ginja/MatrixStack.h>
#include <ginja/ProjectedStripDraw.h>
#include "pso/boss/volopt/TBoss3VoloptParticleSpray.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/object/base/ActorCollision.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/DebugFont.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "AngleUnits.h"
#include "fused.h"
#include "pso/object/base/AttackKind.h"

const char *TObjVoloptPillar_name = "TObjVoloptPillar";
const DirectAttackPayload volopt_pillar_attack = { ATTACK_KIND_PHYSICAL, 0.0f };
const Vec volopt_pillar_push = { 0.0f, 0.0f, 0.0f };

static NJS_OBJECT *volopt_pillar_model;
static NJS_OBJECT *volopt_pillar_base_model;
static NJS_TEXLIST *volopt_pillar_textures;
static NJS_TEXLIST *volopt_pillar_base_textures;

// clang-format off
static CollisionBody volopt_pillar_collision_body[1] = {
    { { 0.0f, 18.0f, 0.0f }, 5.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_HIGH | COLLISION_BODY_ENEMY },
};
// clang-format on

TObjVoloptPillar::TObjVoloptPillar(Vec *pos, TObject *owner) : TObjCollidable(tl_04) {
    f32 dist;
    m_name = TObjVoloptPillar_name;
    init_collision_body_parts(this, volopt_pillar_collision_body, 1);
    VecCopy(&position, pos);
    dist = vec_xz_distance(&position, (Vec *)(u8 *)&boss3_volopt_spawn_pos);
    if (dist < 60.0f) {
        position.y = 90.0f;
    } else {
        position.y = __fnmsubs(0.33333334f, dist - 60.0f, 90.0f);
    }
    start_y = position.y;
    state = VOLOPT_PILLAR_STATE_START;

    this->owner = owner;
}

TObjVoloptPillar::~TObjVoloptPillar() {
    free_collision_body_parts(this);
}

void TObjVoloptPillar::cache_target_values() {
    volopt_pillar_model = boss3_volopt_resources->models[23].model;
    volopt_pillar_textures = boss3_volopt_resources->models[23].texlist;
    volopt_pillar_base_model = boss3_volopt_resources->models[21].model;
    volopt_pillar_base_textures = boss3_volopt_resources->models[21].texlist;
}

void TObjVoloptPillar::run_task() {
    s32 i;
    TObjChara *target;
    s32 angle;
    switch (state) {
    case VOLOPT_PILLAR_STATE_START:
        timer = TBoss3VoloptP02::get_int_param(5);
        state = VOLOPT_PILLAR_STATE_WAIT;
    case VOLOPT_PILLAR_STATE_WAIT:
        if (--timer <= 0) {
            spawn_debris_chips();
            state = VOLOPT_PILLAR_STATE_FALL;
        }
        break;
    case VOLOPT_PILLAR_STATE_FALL:
        position.y += -16.0f;
        if (position.y <= 0.0f) {
            timer = 15;
            state = VOLOPT_PILLAR_STATE_LANDED;
            bodies->flags |= COLLISION_BODY_LOW;
            clear_battle_param_slots();
            this->check_object_collisions();
            if (bodies->flags & COLLISION_BODY_TOUCHES_PLAYER) {
                for (i = 0; i < 16; i++) {
                    target = TObjPlayer::get_battle_param(i);
                    if (target == NULL) {
                        break;
                    }
                    if (obj_is_hit_receivable(target)) {
                        DirectAttackPayload attack = volopt_pillar_attack;
                        attack.power = TBoss3VoloptP02::get_int_param(1);
                        target->receive_direct_attack((TObjBase *)owner, attack, NULL, -1, -1);
                        if (!(target->actorFlags & ACTOR_FLAG_INVULNERABLE)) {
                            push_matrix_from(identity_matrix);
                            {
                                Vec away = *&target->position;
                                subtract_vector(&away, &boss3_volopt_spawn_pos);
                                angle = RADIANS_TO_ANGLE * atan2_float(away.x, away.z);
                                {
                                    Vec push = volopt_pillar_push;
                                    push.x = TBoss3VoloptP02::get_float_param(2);
                                    rotate_matrix_y(0, angle);
                                    matrix_mult_vec(0, &push, &target->velocity);
                                }
                            }
                            pop_matrix();
                        }
                    }
                }
            }
            bodies->flags &= ~COLLISION_BODY_ENABLED;
            {
                Vec pos = *&position;
                pos.y = 5.0f;
                new TBoss3VoloptParticleSpray(&pos, 286, 15, NULL, 0.25f, 40.0f);
            }
            TCameraCtrl::set_shake_preset(CAMERA_SHAKE_HEAVY);
            play_sound_effect(0x4003AD09, &position, 0, 0);
        }
        break;
    case VOLOPT_PILLAR_STATE_LANDED:
        if (--timer <= 0) {
            state = VOLOPT_PILLAR_STATE_RISE;
        }
        break;
    case VOLOPT_PILLAR_STATE_RISE:
        position.y += 16.0f;
        if (position.y >= 90.0f) {
            queue_destruction();
        }
        break;
    }
}

#pragma fp_contract on

void TObjVoloptPillar::render() {
    f32 scale;
    if (update_object_view_visibility(400.0f, 40.0f) != 0) {
        select_actor_lighting(this);
        toggle_particle_effect();
        push_matrix();
        post_translate_matrix(&position.x);
        set_texture_list(volopt_pillar_textures);
        draw_chunk_object(volopt_pillar_model);
        pop_matrix();
        push_matrix();
        translate_matrix(0, position.x, start_y, position.z);
        set_texture_list(volopt_pillar_base_textures);
        draw_chunk_object(volopt_pillar_base_model);
        pop_matrix();
        restore_scene_lighting();
        end_effect_render();
        scale = FUSED_MUL_ADD(0.011111111f, 90.0f - position.y, 1.0f);
        push_matrix();
        translate_matrix(0, position.x, 0.3f, position.z);
        rotate_matrix_y(0, rotation.y);
        rotate_matrix_x(0, -ANGLE_DEGREES(90));
        scale_matrix(0, scale, scale, scale);
        draw_blob_shadow(0);
        pop_matrix();
    }
}

#pragma fp_contract reset

// Throws three debris chips from the pillar's position.
void TObjVoloptPillar::spawn_debris_chips() {
    const TObjChipParams params = {
        0.5f,
        0.03f,
        0.25f,
        { this->position.x, this->position.y, this->position.z },
        { 4.5f, -3.0f, 4.5f },
        { 0x400, 0x100, 0x400 },
        4,
        60,
        0.0f,
        1.0f,
        boss3_volopt_resources->models[14].model,
        boss3_volopt_resources->models[14].texlist,
        2,
    };
    new TObjChip(tl_05, (TObjChipParams *)&params);
    new TObjChip(tl_05, (TObjChipParams *)&params);
    new TObjChip(tl_05, (TObjChipParams *)&params);
}

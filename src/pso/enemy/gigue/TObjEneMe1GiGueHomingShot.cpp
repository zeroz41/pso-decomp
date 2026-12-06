#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/render/NinjaUtil.h"
#include "pso/enemy/gigue/TObjEneMe1GiGueHomingShot.h"
#include "pso/system/vector.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/gigue/TObjEneMe1GiGue.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/enemy/gyaranzo/TObjGyaranzoMissile.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjChara.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/map/FloorArea.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/MatrixStack.h>
#include "pso/map/CsnQuery.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/DebugFont.h>
#include "AngleUnits.h"
#include "pso/network/client_id.h"
#include "pso/npc/TargetPlayerLookup.h"
#include "pso/object/base/AttackKind.h"

TObjEneMe1GiGueHomingShot::TObjEneMe1GiGueHomingShot(Vec *start, u16 target_id, Angle3 *angles, s32 delay,
                                                     s32 double_hit, u16 src_id)
    : TObjCollidable(tl_04) {
    Vec *target;
    this->target_id = target_id;
    this->src_id = src_id;
    this->double_hit = double_hit;
    this->start = start;
    pad_e8 = 0.0f;
    push_matrix_from(identity_matrix);
    {
        Vec v = { 0.0f, 0.0f, gigue_shot_speed };
        rotate_matrix_y(NULL, angles->y);
        rotate_matrix_x(NULL, angles->x);
        matrix_mult_vec(NULL, &v, &vel);
    }
    pop_matrix();
    timer = delay;
    target = (Vec *)&((TObjChara *)find_entity_by_id(target_id))->body_center.x;
    {
        Angle3 ang;
        ang.x = 0;
        ang.y = (s32)(RADIANS_TO_ANGLE * atan2_float(target->x - start->x, target->z - start->z)) + ANGLE_DEGREES(90);
        ang.z = ANGLE_DEGREES(90) -
                (s32)(RADIANS_TO_ANGLE * atan2_float(target->y - start->y, vec_xz_distance(target, start)));
        ptcl0 = (TParticleCtrl *)spawn_particle_effect_with_rotation(start, &ang, 513, 2);
        ptcl1 = (TParticleCtrl *)spawn_particle_effect_with_rotation(start, &ang, 514, 2);
    }
    speed = gigue_shot_homing;
    if (xz_distance_squared(target, start) < 22500.0f) {
        speed *= 2.0f;
    }
    state = GIGUE_HOMING_SHOT_STATE_WAIT;
}

TObjEneMe1GiGueHomingShot::~TObjEneMe1GiGueHomingShot() {
    if (ptcl0 != NULL) {
        ptcl0->queue_destruction();
        ptcl0 = NULL;
    }
    if (ptcl1 != NULL) {
        ptcl1->queue_destruction();
        ptcl1 = NULL;
    }
}

void TObjEneMe1GiGueHomingShot::run_task() {
    TObjEneMe1GiGue *src;
    TObjChara *tgt;
    Vec v;
    src = (TObjEneMe1GiGue *)find_entity_by_id(src_id);
    if (src == NULL) {
        queue_destruction();
        return;
    }
    tgt = (TObjChara *)find_active_entity_by_id(target_id);
    switch (state) {
    case GIGUE_HOMING_SHOT_STATE_WAIT:
        timer--;
        if (timer <= 0) {
            timer = 0;
            VecCopy(&pos, start);
            state = GIGUE_HOMING_SHOT_STATE_FLY;
            if (get_current_floor_area() == AREA_TOWER) {
                play_sound_effect(0x4003A313, &pos, 0, 0);
                return;
            }
            play_sound_effect(0x3A820, &pos, 0, 0);
            return;
        }
        if (ptcl0 != NULL) {
            ptcl0->enable();
        }
        if (ptcl1 != NULL) {
            ptcl1->enable();
        }
        return;
    case GIGUE_HOMING_SHOT_STATE_FLY:
        timer++;
        if (timer >= 90) {
            queue_destruction();
            return;
        }
        if (tgt != NULL) {
            VecCopy(&v, &tgt->body_center);
            subtract_vector(&v, &pos);
            vec_set_length(&v, speed);
            speed += gigue_shot_homing_step;
            vec3_add_to(&vel, &v);
            vec_set_length(&vel, gigue_shot_speed);
        }
        VecCopy(&prev, &pos);
        vec3_add_to(&pos, &vel);
        if (ptcl0 != NULL) {
            ptcl0->set_position(&pos);
        }
        if (ptcl1 != NULL) {
            ptcl1->set_position(&pos);
        }
        if (csnVector(&prev, &pos, -1) != 0) {
            queue_destruction();
            return;
        }
        if (tgt != NULL && !(tgt->actorFlags & (ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD | ACTOR_FLAG_INVULNERABLE)) &&
            xyz_distance_squared(&pos, &tgt->body_center) <= gigue_shot_speed * gigue_shot_speed) {
            DirectAttackPayload hit = { ATTACK_KIND_FIRE, (f32)gigue_shot_power };
            tgt->receive_direct_attack(src, hit, 0, -1, -1);
            if (double_hit == 1) {
                hit.kind = ATTACK_KIND_CONFUSE;
                tgt->receive_direct_attack(src, hit, 0, -1, -1);
            }
            spawn_particle_effect(&tgt->body_center, 142);
            if (local_client_id == target_id) {
                src->apply_hit_shake(tgt);
            }
            queue_destruction();
        }
        break;
    }
}

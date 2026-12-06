#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/enemy/nanodrago/TObjNanoDragoSingleBeam.h"
#include "pso/render/NinjaUtil.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/nanodrago/TObjEneNanoDrago.h"

#include "pso/player/TObjPlayer.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/enemy/gyaranzo/TObjGyaranzoMissile.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/map/CsnGroundQuery.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/TObjChara.h"
#include "pso/system/BmlResource.h"
#include "pso/system/task/TMainTask.h"
#include "pso/render/render_util.h"
#include "pso/network/client_id.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixTransforms.h>
#include "pso/map/CsnQuery.h"
#include <ginja/DebugFont.h>
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/MatrixVector.h>
#include "AngleUnits.h"
#include "pso/object/base/AttackKind.h"

TObjNanoDragoSingleBeam::TObjNanoDragoSingleBeam(Vec *origin, Vec *target_pos, s32 trail, TObjEneNanoDrago *owner)
    : TObjCollidable(tl_06) {
    Angle3 angle;
    f32 s;
    this->trail = trail;
    VecCopy(&pos, origin);
    distance = 0.0f;
    VecCopy(&velocity, target_pos);
    subtract_vector(&velocity, origin);
    s = nano_drago_single_beam_speed / vector_length(&velocity);
    velocity.x *= s;
    velocity.y *= s;
    velocity.z *= s;
    owner_id = owner->get_entity_id();
    angle.x = 0;
    angle.y =
        (s32)(RADIANS_TO_ANGLE * atan2_float(target_pos->x - origin->x, target_pos->z - origin->z)) + ANGLE_DEGREES(90);
    angle.z = ANGLE_DEGREES(90) -
              (s32)(RADIANS_TO_ANGLE * atan2_float(target_pos->y - origin->y, vec_xz_distance(target_pos, origin)));
    effect = spawn_particle_effect_with_rotation(origin, &angle, 245, 2);
    if (this->trail != 0) {
        VecCopy(&trail_pos, &pos);
        snap_to_ground(&trail_pos);
        trail_effect = spawn_continuous_particle_effect_with_flags(&trail_pos, 249, 2);
        trail_snap_timer = 0;
    } else {
        trail_effect = NULL;
    }
}

TObjNanoDragoSingleBeam::~TObjNanoDragoSingleBeam() {
    if (effect != NULL) {
        effect->queue_destruction();
        effect = NULL;
    }
    if (trail_effect != NULL) {
        trail_effect->queue_destruction();
        trail_effect = NULL;
    }
}

void TObjNanoDragoSingleBeam::run_task() {
    TObjCollidable *shooter;
    s32 i;
    TObjPlayer *player;
    Vec old = pos;
    vec3_add_to(&pos, &velocity);
    if (effect != NULL) {
        effect->set_position(&pos);
    }
    distance += nano_drago_single_beam_speed;
    if (trail != 0) {
        VecCopy(&trail_pos, &pos);
        trail_snap_timer++;
        if (trail_snap_timer > 4) {
            trail_snap_timer = 0;
            snap_to_ground(&trail_pos);
        }
        if (trail_effect != NULL) {
            trail_effect->set_position(&trail_pos);
        }
    }
    if (distance >= 500.0f) {
        queue_destruction();
        return;
    }
    if (csnVector(&old, &pos, -1) != 0) {
        queue_destruction();
        return;
    }
    shooter = find_entity_by_id(owner_id);
    if (shooter != NULL) {
        for (i = 0; i < registered_player_count + registered_enemy_count; i++) {
            player = TObjPlayer::get_player_data(i);
            if (player != NULL && TObjCollidable::is_valid_and_active(player)) {
                hit_object_in_radius(player, shooter);
            }
        }
    }
}

s32 TObjNanoDragoSingleBeam::snap_to_ground(Vec *origin) {
    CsnHit *hit = csnVecterUnder(origin, 0x16EF);
    if (hit == NULL) {
        return 0;
    }
    VecCopy(origin, &hit->contact->point);
    return 1;
}

void TObjNanoDragoSingleBeam::hit_object_in_radius(TObjChara *target, TObjCollidable *shooter) {
    if (target == NULL) {
        return;
    }
    if (target == shooter) {
        return;
    }
    if (target->actorFlags & (ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD | ACTOR_FLAG_INVULNERABLE)) {
        return;
    }
    if (xyz_distance_squared(&pos, &target->body_center) >
        nano_drago_single_beam_speed * nano_drago_single_beam_speed) {
        return;
    }
    DirectAttackPayload payload = { ATTACK_KIND_PHYSICAL, 0.0f };
    payload.power = nano_drago_single_beam_power;
    target->receive_direct_attack(shooter, payload, 0, -1, -1);
    if (shooter != NULL) {
        TObjEneNanoDrago *nano_drago = static_cast<TObjEneNanoDrago *>(shooter);
        if (target->actorFlags & ACTOR_FLAG_DEAD) {
            nano_drago->request_growth();
        }
        if (!is_split_screen() && local_client_id == target->get_entity_id()) {
            nano_drago->trigger_hit_camera_shake(target);
        }
    }
    spawn_particle_effect(&target->body_center, 251);
    spawn_particle_effect(&target->body_center, 252);
}

int TObjMotion::is_action_passing_frame(s32 action, f32 at_frame) {
    if (requested_action == action) {
        f32 current = frame;
        if (current >= at_frame && current < at_frame + play_speed) {
            return 1;
        }
    }
    return 0;
}

void TObjEneNanoDrago::load_entry_params_nanodrago(s32 i) {
    model = nano_drago_entry_params_resource->models[i].model;
    texlist = nano_drago_entry_params_resource->models[i].texlist;
}

void TObjEneNanoDrago::update_attack() {}

f32 TObjEneNanoDrago::get_float_parameter(s32 index) {
    return nano_drago_behavior_params->float_params[index];
}

s32 TObjEneNanoDrago::get_int_parameter(s32 index) {
    return nano_drago_behavior_params->int_params[index];
}

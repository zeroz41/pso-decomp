#define TOBJECT_OUT_OF_LINE_HELPERS
#include "types.h"
#include "pso/enemy/morfos/TObjEneMorfosGroundShot.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/enemy/morfos/TObjEneMorfos.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/particle/TParticleCtrl.h"

#include "pso/object/base/TObjChara.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/AngleLookup.h>
#include "pso/map/CsnQuery.h"
#include "pso/render/NinjaUtil.h"
#include "pso/object/base/TObjBase.h"
#include "AngleUnits.h"
#include "pso/object/base/AttackKind.h"

#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

TObjEneMorfosGroundShot::TObjEneMorfosGroundShot(const Vec *start, s32 angle, TObjChara *owner)
    : TObjCollidable(tl_06) {
    Angle3 a;
    VecCopy(&pos, start);
    distance = 0.0f;
    owner_id = owner->get_entity_id();
    a.x = 0;
    a.y = angle - ANGLE_DEGREES(90);
    a.z = ANGLE_DEGREES(90);
    vel.x = morfos_projectile_speed * sin_table_lookup(angle);
    vel.y = 0.0f;
    vel.z = morfos_projectile_speed * cos_table_lookup(angle);
    effect = (TParticleCtrl *)spawn_particle_effect_with_rotation(const_cast<Vec *>(start), &a, 531, 2);
    VecCopy(&ground_pos, &pos);
    snap_to_ground(&ground_pos);
    ground_timer = 0;
}

TObjEneMorfosGroundShot::~TObjEneMorfosGroundShot() {
    if (effect != NULL) {
        effect->queue_destruction();
    }
}

void TObjEneMorfosGroundShot::run_task() {
    TObjCollidable *owner;
    s32 i;
    TObjPlayer *p;
    Vec v = pos;
    vec3_add_to(&pos, &vel);
    if (effect != 0) {
        effect->set_position(&pos);
    }
    distance += morfos_projectile_speed;
    if (follow_ground != 0) {
        VecCopy(&ground_pos, &pos);
        ground_timer++;
        if (ground_timer > 4) {
            ground_timer = 0;
            snap_to_ground(&ground_pos);
        }
    }
    if (distance >= 500.0f) {
        queue_destruction();
        return;
    }
    if (csnVector(&v, &pos, -1) != 0) {
        queue_destruction();
        return;
    }
    owner = find_entity_by_id(owner_id);
    if (owner != 0) {
        for (i = 0; i < registered_player_count; i++) {
            p = TObjPlayer::get_player_data(i);
            if (TObjCollidable::is_valid_and_active(p) && fabs_float(pos.y - p->body_center.y) < 20.0f) {
                hit_target_in_range((TObjChara *)p, owner);
            }
        }
    }
}

s32 TObjEneMorfosGroundShot::snap_to_ground(Vec *position) {
    CsnHit *hit = csnVecterUnder(position, 0x16EF);
    if (hit == NULL) {
        return 0;
    }
    VecCopy(position, &hit->contact->point);
    return 1;
}

void TObjEneMorfosGroundShot::hit_target_in_range(TObjChara *target, TObjCollidable *owner) {
    Vec v = pos;
    subtract_vector(&v, &vel);
    if (target != 0 && target != owner &&
        !(target->actorFlags & (ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD | ACTOR_FLAG_INVULNERABLE))) {
        if (!(xz_distance_squared(&v, &target->body_center) >
              (1.5f * morfos_projectile_speed) * (1.5f * morfos_projectile_speed))) {
            DirectAttackPayload hit = { ATTACK_KIND_PHYSICAL, morfos_param_table_speed_copy };
            target->receive_direct_attack(owner, hit, 0, -1, -1);
        }
    }
}

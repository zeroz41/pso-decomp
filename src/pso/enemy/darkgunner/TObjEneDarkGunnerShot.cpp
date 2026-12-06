#include "pso/enemy/darkgunner/TObjEneDarkGunnerShot.h"

#include "types.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/enemy/darkgunner/TObjEneDarkGunner.h"
#include "pso/map/CsnQuery.h"
#include "AngleUnits.h"
#include <ginja/MatrixTransforms.h>
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/object/base/TObjChara.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/render/NinjaUtil.h"
#include <ginja/MatrixOps.h>
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/AttackKind.h"

// clang-format off
CollisionBody dark_gunner_shot_collision_body[] = {
    { { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

TObjEneDarkGunnerShot::TObjEneDarkGunnerShot(TObjEneDarkGunner *owner, Vec *start, Vec *target)
    : TObjCollidable(tl_04) {
    CsnHit *wall;
    init_collision_body_parts(this, dark_gunner_shot_collision_body, 1);
    bodies->radius = 0.75f * dark_gunner_shot_speed;
    owner_id = owner->get_entity_id();
    trail_particle_id = owner->is_death_gunner() ? 0xDA : 0xD5;
    room = owner->room;
    VecCopy(&position, start);
    VecCopy(&velocity, target);
    subtract_vector(&velocity, start);
    velocity.y = 0.0f;
    vec_set_length(&velocity, dark_gunner_shot_speed);
    trail_rotation.x = 0;
    trail_rotation.y = (s32)(RADIANS_TO_ANGLE * atan2_float(velocity.x, velocity.z)) + ANGLE_DEGREES(90);
    trail_rotation.z = ANGLE_DEGREES(90);
    trail = (TParticleCtrl *)spawn_particle_effect_with_rotation(&position, &trail_rotation, trail_particle_id, 0x42);
    {
        Vec end = velocity;
        vec_set_length(&end, 500.0f);
        vec3_add_to(&end, &position);
        wall = csnVector(&position, &end, -1);
    }
    if (wall != NULL) {
        lifetime = (s32)(vec_xz_distance(&position, &wall->contact->point) / dark_gunner_shot_speed);
    } else {
        lifetime = (s32)(500.0f / dark_gunner_shot_speed);
    }
}

TObjEneDarkGunnerShot::~TObjEneDarkGunnerShot() {
    free_collision_body_parts(this);
    if (trail != NULL) {
        trail->queue_destruction();
    }
}

void TObjEneDarkGunnerShot::run_task() {
    VecCopy(&prev_position, &position);
    vec3_add_to(&position, &velocity);
    if (trail != NULL) {
        trail->set_position(&position);
    }
    if (check_player_hits(owner_id) != 0) {
        queue_destruction();
        return;
    }
    if (--lifetime <= 0) {
        queue_destruction();
    }
}

s32 TObjEneDarkGunnerShot::check_player_hits(u16 id) {
    TObjCollidable *owner;
    s32 result = 0;
    s32 i;
    TObjChara *target;
    owner = find_entity_by_id(id);
    if (owner == NULL) {
        return 0;
    }
    owner->bodies->flags &= ~COLLISION_BODY_ENABLED;
    clear_battle_param_slots();
    check_object_collisions();
    check_enemy_body_collisions(this);
    owner->bodies->flags |= COLLISION_BODY_ENABLED;
    if (bodies->flags & (COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_TOUCHES_ENEMY)) {
        for (i = 0; i < 16; i++) {
            target = TObjPlayer::get_battle_param(i);
            if (target == NULL) {
                break;
            }
            if (obj_is_hit_receivable(target) && target != owner) {
                DirectAttackPayload hit = { ATTACK_KIND_PHYSICAL, 0.0f };
                hit.power = TObjEneDarkGunner::get_int_parameter(3);
                target->receive_direct_attack(owner, hit, NULL, -1, -1);
                target->apply_knockback_from_attacker(owner, 3.0f);
                result = 1;
            }
        }
    }
    return result;
}

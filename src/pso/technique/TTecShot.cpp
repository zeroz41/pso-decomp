#include "pso/map/CsnGroundCandidates.h"
#include "types.h"
#include "pso/system/vector.h"
#include "pso/technique/TTecShot.h"
#include "pso/technique/TTecCtrl.h"
#include <stddef.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/task/TObject.h"
#include <ginja/AngleLookup.h>
#include "AngleUnits.h"
#include <ginja/MatrixVector.h>
#include <ginja/MatrixStack.h>
#include "pso/map/CsnQuery.h"
#include "pso/render/render_util.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/EntityId.h"

void TTecShot::apply_to_target(TObjChara *) {}

// The facing form: the technique starts at `pos` and flies along the y angle
// `angle` instead of towards a target point.
TTecShot::TTecShot(TObjBase *source, Vec *pos, int angle, s32 level) : TEffect() {
    this->sourceId = NO_ENTITY_ID;
    this->position.x = pos->x;
    this->position.y = pos->y;
    this->position.z = pos->z;
    this->scale.x = 1.0f;
    this->scale.y = 1.0f;
    this->scale.z = 1.0f;
    this->traveled = 0.0f;
    this->source = source;
    if (level < 0) {
        this->level = 0;
    } else if (level >= 30) {
        this->level = 30;
    } else {
        this->level = level;
    }
    this->band = get_technique_level_tier(this->level);
    this->color.a = 1.0f;
    this->color.r = 1.0f;
    this->color.g = 1.0f;
    this->color.b = 1.0f;
    this->angles[0] = 0;
    this->angles[1] = angle;
    this->angles[0] = 0;
    this->halfWidth = 4.0f;
    this->speed = 3.0f;
    this->range = 30.0f;
    this->direction.x = sin_table_lookup(this->angles[1]);
    this->direction.y = 0.0f;
    this->direction.z = cos_table_lookup(this->angles[1]);
    if (0.0f != vector_length(&this->direction)) {
        normalize_vector(&this->direction);
    }
    direction_to_rotation_xz((u8 *)&this->direction, &this->angles[0], &this->angles[2]);
    this->collisionBody.offset.x = 0.0f;
    this->collisionBody.offset.y = 0.0f;
    this->collisionBody.offset.z = 0.0f;
    if (this->source->get_entity_id() < 4U && ((TObjPlayer *)this->source)->pk_state.is_enabled()) {
        this->collisionBody.offset.z = -10.0f;
    }
    this->collisionBody.radius = 5.0f;
    this->collisionBody.half_width = 1.0f;
    this->collisionBody.shape = COLLISION_SHAPE_BOX;
    if (this->source->get_entity_id() < 4U) {
        if (((TObjPlayer *)this->source)->pk_state.is_enabled()) {
            this->collisionBody.flags =
                COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_HIGH | COLLISION_BODY_ATTACK;
        } else {
            this->collisionBody.flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_HIGH |
                                        COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_ATTACK;
        }
    } else {
        this->collisionBody.flags =
            COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_HIGH | COLLISION_BODY_ATTACK;
    }
    this->collidable = new TObjCollidable(this);
    if (this->collidable != NULL) {
        init_collision_body_parts(this->collidable, &this->collisionBody, 1);
    }
}

TTecShot::TTecShot(TObjBase *source, Vec *pos, Vec *target, s32 level) : TEffect() {
    f32 dx;
    f32 dz;
    f32 dy;
    s32 yaw;
    Vec *from = pos;
    Vec *to = target;
    this->sourceId = NO_ENTITY_ID;
    dx = to->x - from->x;
    dz = to->z - from->z;
    dy = to->y - from->y;
    yaw = (s32)(RADIANS_TO_ANGLE * atan2_float(dx, dz));
    this->position.x = from->x;
    this->position.y = from->y;
    this->position.z = from->z;
    this->angles[0] = 0;
    this->angles[1] = yaw;
    this->angles[2] = 0;
    this->halfWidth = 4.0f;
    this->scale.x = 1.0f;
    this->scale.y = 1.0f;
    this->scale.z = 1.0f;
    this->traveled = 0.0f;
    this->source = source;
    if (level < 0) {
        this->level = 0;
    } else if (level >= 30) {
        this->level = 30;
    } else {
        this->level = level;
    }
    this->band = get_technique_level_tier(this->level);
    this->color.a = 1.0f;
    this->color.r = 1.0f;
    this->color.g = 1.0f;
    this->color.b = 1.0f;
    this->speed = 3.0f;
    this->range = 30.0f;
    this->direction.x = dx;
    this->direction.y = dy;
    this->direction.z = dz;
    if (0.0f != vector_length(&this->direction)) {
        normalize_vector(&this->direction);
    }
    direction_to_rotation_xz((u8 *)&this->direction, &this->angles[0], &this->angles[2]);
    this->collisionBody.offset.x = 0.0f;
    this->collisionBody.offset.y = 0.0f;
    this->collisionBody.offset.z = 0.0f;
    if (this->source->get_entity_id() < 4U && ((TObjPlayer *)this->source)->pk_state.is_enabled()) {
        this->collisionBody.offset.z = -10.0f;
    }
    this->collisionBody.radius = 5.0f;
    this->collisionBody.half_width = 1.0f;
    this->collisionBody.shape = COLLISION_SHAPE_BOX;
    if (this->source->get_entity_id() < 4U) {
        if (((TObjPlayer *)this->source)->pk_state.is_enabled()) {
            this->collisionBody.flags =
                COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_HIGH | COLLISION_BODY_ATTACK;
        } else {
            this->collisionBody.flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_HIGH |
                                        COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_ATTACK;
        }
    } else {
        this->collisionBody.flags =
            COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_HIGH | COLLISION_BODY_ATTACK;
    }
    this->collidable = new TObjCollidable(this);
    if (this->collidable != NULL) {
        init_collision_body_parts(this->collidable, &this->collisionBody, 1);
    }
}

TTecShot::~TTecShot() {
    if (collidable != NULL) {
        free_collision_body_parts(collidable);
        collidable = 0;
    }
}

void TTecShot::run_task() {
    move_technique_projectile();
    this->advance_lifetime_or_destroy();
}

void TTecShot::move_technique_projectile() {
    VecCopy(&previous, &position);
    position.x = __fmadds(direction.x, speed, position.x);
    position.y = __fmadds(direction.y, speed, position.y);
    position.z = __fmadds(direction.z, speed, position.z);
    check_technique_projectile_wall_hit();
}

void TTecShot::move_ground_technique_projectile() {
    step_ground_technique_projectile();
}

#pragma push
#pragma opt_common_subs off

void TTecShot::step_ground_technique_projectile() {
    Vec to;
    Vec from;
    Vec probe;
    Vec normal;
    s32 yaw;
    s32 pitch;
    f32 height;
    CsnHit *ground;
    CsnHit *wall;
    CsnContact *contact;
    VecCopy(&previous, &position);
    position.x = __fmadds(direction.x, speed, position.x);
    position.z = __fmadds(direction.z, speed, position.z);
    VecCopy(&probe, &position);
    probe.y += 10.0f;
    ground = csnVecterUnder(&probe, 0x16EF);
    if (ground != NULL) {
        position.y = 5.0f + ground->contact->point.y;
    }
    if (fabs_float(previous.y - position.y) > 12.0f) {
        position.y = previous.y;
        queue_destruction();
        return;
    }
    from.x = previous.x;
    height = 5.0f + previous.y;
    from.y = height;
    from.z = previous.z;
    to.x = position.x;
    to.y = height;
    to.z = position.z;
    wall = csnVector(&from, &to, 0x100);
    if (wall != NULL) {
        contact = wall->contact;
        normal.x = contact->normal.x;
        normal.y = contact->normal.y;
        normal.z = contact->normal.z;
        direction_to_rotation_xy(&normal, &yaw, &pitch);
        if (angle_difference_abs(0, yaw) >= ANGLE_DEGREES(30)) {
            queue_destruction();
        }
    }
}

#pragma pop

void TTecShot::advance_lifetime_or_destroy() {
    f32 distance;

    distance = this->traveled;
    if (distance > this->range) {
        queue_destruction();
        return;
    }
    this->traveled = (f32)(distance + this->speed);
}

void TTecShot::render() {}

void TTecShot::check_technique_projectile_wall_hit() {
    Vec to;
    Vec from;
    CsnHit *wall;
    from.x = previous.x;
    from.y = previous.y;
    from.z = previous.z;
    to.x = position.x;
    to.y = position.y;
    to.z = position.z;
    wall = csnVector(&from, &to, 0x100);
    if (wall != NULL) {
        VecCopy(&position, &wall->contact->point);
        this->spawn_miss_effect();
        queue_destruction();
    }
}

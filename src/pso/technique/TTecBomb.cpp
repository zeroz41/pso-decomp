#include "pso/technique/TTecCtrl.h"
#include "pso/render/render_util.h"
#include "pso/system/NinjaTypes.h"
#include "types.h"
#include "pso/technique/TTecBomb.h"

#include "pso/system/vector.h"
#include "pso/technique/TTecReverser.h"
#include "pso/technique/TechniqueParams.h"
#include "pso/technique/TechniqueContact.h"

#include "pso/system/task/TObject.h"
#include <ginja/MatrixVector.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjAction.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/EntityId.h"

TTecBomb::TTecBomb(TObjBase *source, Vec *pos, Vec *target, s32 level) : TEffect() {
    this->sourceId = NO_ENTITY_ID;
    VecCopy(&this->position, pos);
    VecCopy(&this->target, target);
    this->scale.x = 1.0f;
    this->scale.y = 1.0f;
    this->scale.z = 1.0f;
    this->pad_74 = 0;
    this->contact = 0;
    this->source = source;
    if (level < 0) {
        this->level = 0;
    } else if (level >= 30) {
        this->level = 30;
    } else {
        this->level = level;
    }
    this->band = get_technique_level_tier(this->level);
    this->color.a = 0.2f;
    this->color.r = 1.0f;
    this->color.g = 1.0f;
    this->color.b = 1.0f;
    this->speed = 3.0f;
    this->lifetime = 150.0f;
    this->collisionBody.offset.x = 0.0f;
    this->collisionBody.offset.y = 0.0f;
    this->collisionBody.offset.z = 0.0f;
    this->collisionBody.radius = 10.0f;
    this->collisionBody.half_width = 1.0f;
    this->collisionBody.shape = COLLISION_SHAPE_SPHERE;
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
    this->collidable = new TObjColli(this);
    if (this->collidable != NULL) {
        this->collidable->init_collision_body_parts(&this->collisionBody, 1);
    }
}

TTecBomb::TTecBomb(TObjBase *source, Vec *pos, s32 level) : TEffect() {
    this->sourceId = NO_ENTITY_ID;
    VecCopy(&this->position, pos);
    this->target.x = 0.0f;
    this->target.y = 0.0f;
    this->target.z = 0.0f;
    this->contact = 0;
    this->scale.x = 1.0f;
    this->scale.y = 1.0f;
    this->scale.z = 1.0f;
    this->pad_74 = 0;
    this->source = source;
    if (level < 0) {
        this->level = 0;
    } else if (level >= 30) {
        this->level = 30;
    } else {
        this->level = level;
    }
    this->band = get_technique_level_tier(this->level);
    this->color.a = 0.2f;
    this->color.r = 1.0f;
    this->color.g = 1.0f;
    this->color.b = 1.0f;
    this->speed = 3.0f;
    this->lifetime = 150.0f;
    this->collisionBody.offset.x = 0.0f;
    this->collisionBody.offset.y = 0.0f;
    this->collisionBody.offset.z = 0.0f;
    this->collisionBody.radius = 10.0f;
    this->collisionBody.half_width = 1.0f;
    this->collisionBody.shape = COLLISION_SHAPE_SPHERE;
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
    this->collidable = new TObjColli(this);
    if (this->collidable != NULL) {
        this->collidable->init_collision_body_parts(&this->collisionBody, 1);
    }
}

TTecBomb::~TTecBomb() {
    if (this->collidable != NULL) {
        this->collidable->free_collision_body_parts();
    }
}

void TTecBomb::run_task() {
    switch (this->state) {
    case STATE_TRAVELLING:
        move_toward_target();
        count_if_within_range();
        return;
    case STATE_SPREAD:
        this->tick_lifetime();
        return;
    }
}

void TTecBomb::move_toward_target() {
    approach_vector_fixed_distance(&this->position, &this->target, &this->position, this->speed);
}

void TTecBomb::count_if_within_range() {
    Vec diff;
    diff.x = this->position.x - this->target.x;
    diff.y = this->position.y - this->target.y;
    diff.z = this->position.z - this->target.z;
    if (vector_length(&diff) <= this->speed) {
        this->state = (this->state + 1);
    }
}

void TTecBomb::tick_lifetime() {
    this->state = STATE_SPREAD;
    this->age = (this->age + 1);
    if ((f32)this->age > this->lifetime) {
        queue_destruction();
    }
}

void TTecBomb::render() {
    Vec full_scale = { 50.0f, 50.0f, 50.0f }; // the scale it grows to once it has arrived
    switch (this->state) {
    case STATE_TRAVELLING:
        break;
    case STATE_SPREAD:
        approach_vector_in_place(&scale, &full_scale, 2.75f);
        break;
    }
    debug_draw_sphere(&this->position, &this->color, this->scale.x);
}

void TTecReverser::apply_params(TechniqueParams *params, s32 level) {
    params->power += (f32)level;
    this->speed = params->speed;
    this->lifetime = params->range;
}

void TTecBomb::apply_technique_to_area_targets() {
    TechniqueContactList *list;
    s32 i;
    TObjAction *target;
    if (collidable == 0) {
        queue_destruction();
        return;
    }
    if (source->get_entity_id() < 4) {
        if (((TObjPlayer *)source)->pk_state.is_enabled()) {
            list = collect_body_contacts_for_target(source);
        } else {
            list = find_area_contact(source);
        }
    } else {
        list = collect_body_contacts_for_target(source);
    }
    for (i = 0; i < list->count; i++) {
        if (TObjColli::is_valid_and_active(list->actors[i])) {
            target = (TObjAction *)list->actors[i];
            contact = list->bodies[i];
            apply_to_target(target);
        }
    }
}

#include "types.h"
#include "pso/object/base/TObjCollidable.h"
#include "pso/object/collision/TObjCollision.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjMotion.h"

#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/object/base/ObjectSetData.h"

const char *TObjCollision::class_name = "TObjCollision";

TObjCollision::TObjCollision(TObject *parent, ObjectSetData *set_data) : TObjCollidable(parent) {
    m_name = class_name;
    VecCopy(&position, &set_data->position);
    copy_xyz(&rotation, set_data->rotation);
    VecCopy(&scale, &set_data->scale);
    actorFlags |= ACTOR_FLAG_HIDDEN;
    body.offset.x = 0.0f;
    body.offset.y = 0.0f;
    body.offset.z = 0.0f;
    body.radius = scale.x;
    body.half_width = scale.y;
    body.shape = scale.z < 0.0f ? COLLISION_SHAPE_BOX : COLLISION_SHAPE_SPHERE;
    body.flags = COLLISION_BODY_ENABLED | COLLISION_BODY_OBJECT;
    if (fabs_float(scale.z) < 1000.0f) {
        body.flags &= ~COLLISION_BODY_NO_RESPONSE_PLAYER;
    } else {
        body.flags |= COLLISION_BODY_NO_RESPONSE_PLAYER;
    }
    init_collision_body_parts(this, &body, 1);
    register_object_by_id();
}

TObjCollision::~TObjCollision() {
    free_collision_body_parts(this);
    this->unregister_object_by_id();
}

TObjBase *TObjCollision::create(ObjectSetData *set_data) {
    return new TObjCollision(tl_06, set_data);
}

void TObjCollision::run_task() {}

void TObjCollision::render() {}

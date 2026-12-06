#include "types.h"
#include "pso/boss/galgryphon/TBoss5GryphonColli.h"
#include "pso/boss/galgryphon/TBoss5GryphonDemo.h"
#include "pso/boss/galgryphon/TBoss5GryphonColli_C.h"
#include <stddef.h>
#include "pso/system/vector.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"
#include <ginja/MatrixStack.h>
#include "pso/system/task/TObject.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include <ginja/MatrixVector.h>
#include <ginja/MatrixStack.h>
#include <ginja/DebugFont.h>
#include <ginja/MatrixReflect.h>

CollisionBody TBoss5GryphonColli_sphere_chain_desc = {
    { 0.0f, 0.0f, 0.0f },
    1.0f,
    0.0f,
    COLLISION_SHAPE_SPHERE,
    COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY,
};

const char *TBoss5GryphonColli_C::name = "TBoss5GryphonColli_C";
const char *TBoss5GryphonColli::name = "TBoss5GryphonColli";

TBoss5GryphonColli_C::TBoss5GryphonColli_C(TObject *parent, s32 count, const Vec *pos, f32 len)
    : TObjCollidable(parent) {
    f32 zero;
    f32 step;
    f32 z;
    CollisionBody *body;
    s32 i;
    m_name = TBoss5GryphonColli_C::name;
    entity_id = alloc_object_ids(0);
    VecCopy(&local_position, pos);
    body_count = count;
    bodies = new CollisionBody[body_count];
    step = 2.0f * len;
    body = bodies;
    zero = 0.0f;
    i = 0;
    z = len * (body_count - 1);
    for (; i < body_count; i++) {
        copy_collision_body(body, &TBoss5GryphonColli_sphere_chain_desc);
        body->offset.x = zero;
        body->offset.y = zero;
        body->offset.z = z;
        z -= step;
        body->radius = len;
        body->flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT;
        body++;
    }
    refresh_collision_body_centers();
    register_entity_by_id(this);
    clear_segment_flags();
}

TBoss5GryphonColli_C::~TBoss5GryphonColli_C() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TBoss5GryphonColli_C::set_segment_flags() {
    s32 i;
    for (i = 0; i < this->body_count; i++) {
        this->bodies[i].flags |= COLLISION_BODY_ENABLED;
    }
}

void TBoss5GryphonColli_C::clear_segment_flags() {
    s32 i;
    for (i = 0; i < this->body_count; i++) {
        this->bodies[i].flags &= ~COLLISION_BODY_ENABLED;
    }
}

// Places the chain at local_position from pos turned by angle and enables its bodies.
void TBoss5GryphonColli_C::enable_at(Vec *pos, s32 angle) {
    push_matrix();
    set_matrix_identity(NULL);
    post_translate_matrix(&pos->x);
    rotate_matrix_y(NULL, angle);
    matrix_mult_vec(NULL, &this->local_position, &this->position);
    pop_matrix();
    this->rotation.y = angle;
    this->refresh_collision_body_centers();
    this->set_segment_flags();
}

void TBoss5GryphonColli_C::disable() {
    this->clear_segment_flags();
}

void TBoss5GryphonColli_C::render() {}

TBoss5GryphonColli::TBoss5GryphonColli(TObject *parent) : TObject(parent) {
    Vec offset;
    m_name = TBoss5GryphonColli::name;
    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 30.0f;
    this->objects[0] = new TBoss5GryphonColli_C(this, 1, &offset, 35.0f);
}

TBoss5GryphonColli::~TBoss5GryphonColli() {
    for (s32 index = 0; index < 1; ++index) {
        if (objects[index] != NULL) {
            objects[index]->queue_destruction();
            objects[index] = NULL;
        }
    }
}

void TBoss5GryphonColli::enable_blocking_bodies(Vec *pos, s32 angle) {
    this->objects[0]->enable_at(pos, angle);
}

void TBoss5GryphonColli::disable_blocking_bodies() {
    this->objects[0]->disable();
}

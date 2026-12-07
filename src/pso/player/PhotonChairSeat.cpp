#include "types.h"
#include "pso/boss/TBoss7LaserImpact.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/macros.h"
#include "pso/player/PhotonChairSeat.h"
#include "pso/player/TObjPlayerActions.h"
#include "pso/player/TPlyPhotonChair.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"
#include "pso/object/base/EntityId.h"

void PhotonChairSeat::reset() {
    animation = get_no_action();
    owner_id = NO_ENTITY_ID;
    delay_6xB0 = delay_6xAF = pad_4 = 0;
}

PhotonChairSeat::~PhotonChairSeat() {}

int PhotonChairSeat::create_chair() {
    TPlyPhotonChair *chair;

    for (TPlyPhotonChair *node = (TPlyPhotonChair *)tl_05->m_down; node != NULL;
         node = (TPlyPhotonChair *)node->m_next) {
        if (node->check_value_equals(TPlyPhotonChair::class_name) && owner_id == node->get_owner_id() &&
            node->is_owner_seated()) {
            return 0;
        }
    }
    chair = new TPlyPhotonChair(owner_id, tl_05);
    if (chair == NULL) {
        return 0;
    }
    return 1;
}

void PhotonChairSeat::update() {}

void load_static_resource() {}

void TBoss7LaserImpact::destroy_instance() {}

TBoss7LaserImpact::TBoss7LaserImpact(TObject *parent, const Vec *origin) : TObject(parent) {
    hit_body.offset.x = 0.0f;
    hit_body.offset.y = 0.0f;
    hit_body.offset.z = 0.0f;
    hit_body.radius = 0.0f;
    hit_body.half_width = 0.0f;
    hit_body.shape = COLLISION_SHAPE_SPHERE;
    hit_body.flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_HIGH |
                     COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_NPC |
                     COLLISION_BODY_NO_RESPONSE_ENEMY | COLLISION_BODY_NO_RESPONSE_OBJECT |
                     COLLISION_BODY_NO_RESPONSE_ATTACK | COLLISION_BODY_OBJECT;
    hit_body.center.x = 0.0f;
    hit_body.center.y = 0.0f;
    hit_body.center.z = 0.0f;
    hit_body.defense = 0.0f;
    hit_set.colliders = &hit_body;
    hit_set.count = 1;
    VecCopy(&hit_set.position, origin);
    spawn_particle_effect(&hit_set.position, 529);
    create_timed_particle_emitter(&hit_set.position, 531, 0, 30);
}

#include "types.h"
#include "pso/boss/barbaray/TBoss7LaserImpact.h"
#include "pso/boss/barbaray/TBoss7DeRolLeC.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/macros.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/object/base/TObjAction.h"
#include "pso/object/ending/TObjOnlineEnding.h"
#include "pso/system/vector.h"
#include <stddef.h>

LAYOUT_ASSERT(TBoss7LaserImpact_hit_body_offset, offsetof(TBoss7LaserImpact, hit_body) == 0x34);

void TBoss7LaserImpact::load_static_resource() {}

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

TBoss7LaserImpact::~TBoss7LaserImpact() {}

void TBoss7LaserImpact::run_task() {
    s32 i;
    hit_body.radius += 20.0f;
    reset_global_table();
    collect_player_body_contacts(&hit_set);
    for (i = 0; i != TObjOnlineEnding::get_instance(); i++) {
        ActorBodyHit *hit = TObjOnlineEnding::get_attack_entry(i);
        static_cast<TBoss7DeRolLeC *>(m_up)->emit_hit_effect(&hit->target->position);
    }
    reset_global_table();
    if (60.0f < hit_body.radius) {
        queue_destruction();
    }
}

void TBoss7LaserImpact::render() {}

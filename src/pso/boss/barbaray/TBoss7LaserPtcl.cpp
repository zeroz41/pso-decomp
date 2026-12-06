#include "pso/effect/particle/ParticleFactory.h"
#include "pso/system/vector.h"
#include "pso/boss/barbaray/TBoss7LaserPtcl.h"
#include "pso/boss/TBoss7LaserImpact.h"
#include "types.h"

#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/boss/barbaray/TBoss7BreakUp.h"
#include "pso/boss/barbaray/TBoss7DeRolLeC.h"

#include <stddef.h>
#include "pso/ui/hud/TNowLoading.h"
#include "pso/object/ending/TObjOnlineEnding.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixOps.h>
#include "pso/render/render_util.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/ActorCollision.h"
#include <ginja/MatrixStack.h>
#include "AngleUnits.h"

LAYOUT_ASSERT(Laser_state_offset, offsetof(TBoss7LaserPtcl, state) == 0x1C);
LAYOUT_ASSERT(Laser_position_offset, offsetof(TBoss7LaserPtcl, position) == 0x20);
LAYOUT_ASSERT(Laser_direction_offset, offsetof(TBoss7LaserPtcl, direction) == 0x2C);
LAYOUT_ASSERT(Laser_displacement_offset, offsetof(TBoss7LaserPtcl, displacement) == 0x38);
LAYOUT_ASSERT(Laser_particles_offset, offsetof(TBoss7LaserPtcl, particles) == 0x44);
LAYOUT_ASSERT(Laser_distance_offset, offsetof(TBoss7LaserPtcl, travel_distance) == 0x4C);
LAYOUT_ASSERT(Laser_yaw_offset, offsetof(TBoss7LaserPtcl, yaw) == 0x54);
LAYOUT_ASSERT(LaserHit_body_offset, offsetof(TBoss7LaserImpact, hit_body) == 0x34);

// Defined without a shared declaration in their owners' headers.

const char *TBoss7LaserPtcl::class_name = "TBoss7LaserPtcl";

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

TBoss7LaserPtcl::TBoss7LaserPtcl(TObject *parent, Vec *origin, Vec *target) : TObject(parent) {
    m_name = TBoss7LaserPtcl::class_name;
    travel_distance = 80.0f;
    yaw = 0;
    state = BARBA_RAY_LASER_PTCL_STATE_INITIAL;
    VecCopy(&position, origin);
    VecCopy(&direction, target);
    update_position();
    particles[0] = spawn_continuous_particle_effect_with_flags(origin, 516, PARTICLE_FLAG_ANY_DISTANCE);
    particles[1] = spawn_continuous_particle_effect_with_flags(origin, 517, PARTICLE_FLAG_ANY_DISTANCE);
}

TBoss7LaserPtcl::~TBoss7LaserPtcl() {
    this->destroy_particles();
}

#pragma push
#pragma dont_inline off
#pragma inline_depth(4)

void TBoss7LaserPtcl::run_task() {
    Vec step;
    Vec point;
    Angle3 angles;
    TParticleCtrl **particle;
    s32 i;
    s32 n;

    particle = particles;
    for (i = 2; i != 0; i--) {
        if (*particle != NULL) {
            (*particle++)->set_position(&position);
        }
    }
    if (state == BARBA_RAY_LASER_PTCL_STATE_EXTENDING) {
        travel_distance += 30.0f;
        update_position();
        VecCopy(&step, &displacement);
        VecCopy(&point, &position);
        normalize_vector(&step);
        step.x *= 8.0f;
        step.y *= 8.0f;
        step.z *= 8.0f;
        angles.y = (s32)(RADIANS_TO_ANGLE * atan2_float(step.x, step.z));
        direction_to_rotation_xz((u8 *)&step, &angles.x, &angles.z);
        for (n = (s32)travel_distance / 8; n != 0; n--) {
            create_oneshot_particle_emitter(&point, &angles, 518, 0x40);
            create_oneshot_particle_emitter(&point, &angles, 519, 0x40);
            vec3_add_to(&point, &step);
        }
        if (500.0f <= travel_distance) {
            state = BARBA_RAY_LASER_PTCL_STATE_FINISHED;
            destroy_particles();
        }
    }
}

#pragma pop

void TBoss7LaserPtcl::render() {}

void TBoss7LaserPtcl::destroy_particles() {
    TParticleCtrl **particle = particles;
    s32 n = 2;
    do {
        TParticleCtrl *emitter = *particle;
        if (emitter != NULL) {
            emitter->queue_destruction();
            *particle = NULL;
        }
        n -= 1;
        particle++;
    } while (n != 0);
}

void TBoss7LaserPtcl::calc_position(u8 *origin, u8 *direction) {
    const Vec *from = (const Vec *)origin;
    const Vec *dir = (const Vec *)direction;
    position.x = __fmadds(2.0f, 5.0f * dir->x, from->x);
    position.y = __fmadds(5.0f, dir->y, from->y);
    position.z = __fmadds(5.0f, dir->z, from->z);
}

void TBoss7LaserPtcl::init_laser() {
    destroy_particles();

    subtract_vector(&direction, &position);
    normalize_vector_xz(&direction);
    direction.y = 0.0f;
    yaw = (s32)(RADIANS_TO_ANGLE * atan2_float(direction.x, direction.z));
    spawn_particle_effect_with_flags(&position, 522, PARTICLE_FLAG_ANY_DISTANCE);
    particles[0] = spawn_continuous_particle_effect_with_flags(&position, 375, PARTICLE_FLAG_ANY_DISTANCE);
    state = BARBA_RAY_LASER_PTCL_STATE_EXTENDING;
}

s32 TBoss7LaserPtcl::is_state_2() {
    return (u8)((u8)(this->state == BARBA_RAY_LASER_PTCL_STATE_FINISHED));
}

void TBoss7LaserPtcl::update_position() {
    displacement.x = direction.x * travel_distance;
    displacement.y = boss7_sea_level_y - position.y;
    displacement.z = direction.z * travel_distance;
}

void TBoss7LaserPtcl::calc_world_position(Vec *out) {
    if (out != NULL) {
        Vec *dst = out;
        dst->x = position.x + displacement.x;
        dst->y = position.y + displacement.y;
        dst->z = position.z + displacement.z;
    }
}

// Where the ray from the laser's origin along its displacement crosses y = 10.
void calc_laser_ray_hit_point(TBoss7LaserPtcl *laser, Vec *out) {
    f32 y;
    f32 t;
    if (out != NULL) {
        y = laser->position.y;
        t = (10.0f - y) / (boss7_sea_level_y - y);
        out->x = __fmadds(laser->displacement.x, t, laser->position.x);
        out->y = __fmadds(laser->displacement.y, t, laser->position.y);
        out->z = __fmadds(laser->displacement.z, t, laser->position.z);
    }
}

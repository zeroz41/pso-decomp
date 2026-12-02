#include "types.h"
#include "pso/ui/frontend/TAdLoadNetworkGC.h"
#include "pso/system/vector.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/ArrayCount.h"
#include "pso/math/AngleUnits.h"
#pragma readonly_strings on

void TAdLoadNetworkGC::render() {  }

Angle3 TAdLoadNetworkGC::object_offset_table[5] = {
    {ANGLE_DEGREES(90), 0, 0}, {ANGLE_DEGREES(90), 0, 0}, {0, 0, 0}, {ANGLE_DEGREES(90), 0, 0}, {ANGLE_DEGREES(90), 0, 0},
};

const s32 load_network_object_id_table[5] = {19, 21, 23, 29, 110};
const char *TAdLoadNetworkGC::class_name = "TAdLoadNetworkGC";
void TAdLoadNetworkGC::run_task() {
    u32 i;
    for (i = 0; i < ARRAY_COUNT(TAdLoadNetworkGC::object_offset_table); i++) {
        this->particles[i]->set_position(&this->position);
        this->particles[i]->set_direction(&TAdLoadNetworkGC::object_offset_table[i]);
    }
}
TAdLoadNetworkGC::~TAdLoadNetworkGC() {
    u32 i;
    for (i = 0; i < ARRAY_COUNT(this->particles); i++) {
        this->particles[i]->queue_destruction();
        this->particles[i] = 0;
    }
}

#pragma push
#pragma opt_common_subs off
TAdLoadNetworkGC::TAdLoadNetworkGC(TObject *parent, Vec *pos) : TObject(parent) {
    u32 i;
    m_name = TAdLoadNetworkGC::class_name;
    VecCopy(&this->position, pos);
    this->position.x = __fmadds(100.0f, ninja_camera.vx, ninja_camera.px);
    this->position.y = __fmadds(100.0f, ninja_camera.vy, ninja_camera.py);
    this->position.z = __fmadds(100.0f, ninja_camera.vz, ninja_camera.pz);
    for (i = 0; i < ARRAY_COUNT(TAdLoadNetworkGC::object_offset_table); i++) {
        this->particles[i] = 0;
        this->particles[i] = create_particle_controller_with_angles(&this->position, &TAdLoadNetworkGC::object_offset_table[i], load_network_object_id_table[i], 1);
    }
}
#pragma pop

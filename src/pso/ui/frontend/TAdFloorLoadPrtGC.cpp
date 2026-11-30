#include "types.h"
#include "pso/ui/frontend/TAdFloorLoadPrtGC.h"
#include "pso/system/vector.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <string.h>
#include "pso/math/AngleUnits.h"
#include "pso/system/ArrayCount.h"

#pragma readonly_strings on
#pragma pool_data off

void TAdFloorLoadPrtGC::render() {  }
void TAdFloorLoadPrtGC::run_task() {  }

const Vec floor_load_particle_positions[12] = {
    { 0.0f, 0.0f, 100.0f },
    { 0.0f, 49.0f, 86.2f },
    { 0.0f, 86.2f, 49.8f },
    { 0.0f, 100.0f, 0.0f },
    { 0.0f, 86.2f, -49.8f },
    { 0.0f, 49.8f, -86.2f },
    { 0.0f, 0.0f, -100.0f },
    { 0.0f, -49.0f, -86.2f },
    { 0.0f, -86.2f, -49.8f },
    { 0.0f, -100.0f, 0.0f },
    { 0.0f, -86.2f, 49.8f },
    { 0.0f, -49.8f, 86.2f },
};
const Angle3 TAdFloorLoadPrtGC::emitter_angles[12] = {
    { 0, 0, 0 },
    { ANGLE_DEGREES(30), 0, 0 },
    { ANGLE_DEGREES(60), 0, 0 },
    { ANGLE_DEGREES(90), 0, 0 },
    { ANGLE_DEGREES(120), 0, 0 },
    { ANGLE_DEGREES(150), 0, 0 },
    { ANGLE_DEGREES(180), 0, 0 },
    { ANGLE_DEGREES(210), 0, 0 },
    { ANGLE_DEGREES(240), 0, 0 },
    { ANGLE_DEGREES(270), 0, 0 },
    { ANGLE_DEGREES(300), 0, 0 },
    { ANGLE_DEGREES(330), 0, 0 },
};
const Vec origin_particle_position[1] = { { 0.0f, 0.0f, 0.0f } };
const Angle3 origin_particle_angles[1] = { { 0, 0, ANGLE_DEGREES(90) } };
const char *TAdFloorLoadPrtGC::class_name = "TAdFloorLoadPrtGC";

TAdFloorLoadPrtGC::~TAdFloorLoadPrtGC() {
    s32 i;
    if (origin_particle) {
        origin_particle->queue_destruction();
        origin_particle = NULL;
    }
    for (i = 0; i < ARRAY_COUNT(emitters); i++) {
        if (emitters[i].particle) {
            emitters[i].particle->queue_destruction();
            emitters[i].particle = NULL;
        }
    }
}

TAdFloorLoadPrtGC::TAdFloorLoadPrtGC(TObject *parent) : TObject(parent) {
    s32 i;
    m_name = TAdFloorLoadPrtGC::class_name;
    memset(emitters, 0, sizeof(emitters));
    origin_particle = NULL;
    for (i = 0; i < ARRAY_COUNT(floor_load_particle_positions); i++) {
        VecCopy(&emitters[i].position, &floor_load_particle_positions[i]);
        copy_xyz(&emitters[i].angles, (void *)&TAdFloorLoadPrtGC::emitter_angles[i]);
        emitters[i].particle = (TObject *)create_particle_controller_with_angles(
            &floor_load_particle_positions[i], const_cast<Angle3 *>(&TAdFloorLoadPrtGC::emitter_angles[i]), 0x65, 1, 0x40);
    }
    origin_particle = (TObject *)create_particle_controller_with_angles(origin_particle_position, const_cast<Angle3 *>(origin_particle_angles), 0x2F, 1, 0x40);
}

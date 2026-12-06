#include "pso/boss/galgryphon/TBoss5GryphonLightning.h"
#include "pso/boss/galgryphon/TBoss5GryphonLightningEff.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include <dolphin/mtx/GeoTypes.h>
#include "pso/system/vector.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "ArrayCount.h"

const char *TBoss5GryphonLightning::class_name = "TBoss5GryphonLightning";

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_dead_assignments off

TBoss5GryphonLightning::TBoss5GryphonLightning(TObject *parent, Vec *pos, f32 scale) : TObject(parent) {
    s32 i;
    m_name = TBoss5GryphonLightning::class_name;
    VecCopy(&this->start, pos);
    VecCopy(&this->end, &this->start);
    this->scale = scale;
    this->age = 0;
    this->effects[0] = spawn_continuous_particle_effect_with_flags(&this->start, 524, PARTICLE_FLAG_ANY_DISTANCE);
    this->effects[1] = spawn_continuous_particle_effect_with_flags(&this->start, 526, PARTICLE_FLAG_ANY_DISTANCE);
    this->effects[2] = spawn_continuous_particle_effect_with_flags(&this->end, 527, PARTICLE_FLAG_ANY_DISTANCE);
    this->effects[3] = spawn_continuous_particle_effect_with_flags(&this->end, 534, PARTICLE_FLAG_ANY_DISTANCE);
    for (i = 0; i < ARRAY_COUNT(this->segments); i++) {
        VecCopy(&this->segments[i].pos, &this->start);
        this->segments[i].length = 0.0f;
    }
    this->life_progress = 0.0f;
    this->grow_progress = 0.0f;
    this->segment_count = 1;
}

#pragma pop

TBoss5GryphonLightning::~TBoss5GryphonLightning() {
    if (this->effects[3] != nullptr) {
        this->effects[3]->queue_destruction();
        this->effects[3] = nullptr;
    }
    if (this->effects[2] != nullptr) {
        this->effects[2]->queue_destruction();
        this->effects[2] = nullptr;
    }
    if (this->effects[1] != nullptr) {
        this->effects[1]->queue_destruction();
        this->effects[1] = nullptr;
    }
    if (this->effects[0] != nullptr) {
        this->effects[0]->queue_destruction();
        this->effects[0] = nullptr;
    }
}

void TBoss5GryphonLightning::spawn_gryphon_lightning() {
    TBoss5GryphonLightningEff *eff;
    if (this->age++ % 2 == 0) {
        eff = new TBoss5GryphonLightningEff(tl_07, this->segments, this->segment_count, this->life_progress,
                                            this->grow_progress, this->scale);
        eff->set_two_sided();
    }
}

void TBoss5GryphonLightning::update_endpoints() {
    TBoss8Dragon::eval_bezier_curve(this->segments, this->segment_count, 0, &this->start, this->life_progress);
    TBoss8Dragon::eval_bezier_curve(this->segments, this->segment_count, 0, &this->end, this->grow_progress);
    if (this->effects[0] != 0) {
        this->effects[0]->set_position(&this->start);
    }
    if (this->effects[1] != 0) {
        this->effects[1]->set_position(&this->start);
    }
    if (this->effects[2] != 0) {
        this->effects[2]->set_position(&this->end);
    }
    if (this->effects[3] != 0) {
        this->effects[3]->set_position(&this->end);
    }
}

void TBoss5GryphonLightning::get_start_position(Vec *out) {
    VecCopy(out, &this->start);
}

void TBoss5GryphonLightning::get_end_position(Vec *out) {
    VecCopy(out, &this->end);
}

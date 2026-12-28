#include "pso/boss/galgryphon/TObjBoss5Common.h"
#include "types.h"
#include "pso/boss/galgryphon/TObjBoss5PillarDemo.h"
#include "pso/boss/galgryphon/TObjBoss5FloorGrass.h"
#include "pso/boss/galgryphon/TObjBoss5Pillar.h"
#include <ginja/ModelDrawContext.h>

#include "pso/ui/hud/TNowLoading.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/BmlResource.h"
#include "pso/system/NinjaTypes.h"

const char *TObjBoss5PillarDemo::name = "TObjBoss5PillarDemo";

void load_pillar_demo_stub(void) {}

void free_pillar_demo_stub(void) {}

TObjBoss5PillarDemo *TObjBoss5PillarDemo::create() {
    NJS_OBJECT *model = TObjBoss5Common::model_archive->models[3].model;
    return new TObjBoss5PillarDemo(tl_02, (Vec *)model->pos);
}

TObjBoss5PillarDemo::TObjBoss5PillarDemo(TObject *parent, Vec *pos) : TObjBoss5Pillar(parent, pos) {
    m_name = name;
    this->frame_step = 0.5f;
    this->models[0] = TObjBoss5Common::model_archive->models[3].model;
    this->models[1] = TObjBoss5Common::model_archive->models[4].model;
    this->motions[0] = TObjBoss5Common::model_archive->motions[0].motion;
    this->motions[1] = TObjBoss5Common::model_archive->motions[1].motion;
}

TObjBoss5PillarDemo::~TObjBoss5PillarDemo() {}

void TObjBoss5PillarDemo::update_active_pillar() {
    if (TObjBoss5Common::model_archive != NULL) {
        BmlModelEntry *models = TObjBoss5Common::model_archive->models;
        clear_chain_flags(models[7].model, models[6].model);
    }
}

void clear_pillar_target_refs(void) {
    if (TObjBoss5Common::model_archive != NULL) {
        BmlModelEntry *models = TObjBoss5Common::model_archive->models;
        clear_child_target_refs(models[7].model, models[6].model);
    }
}

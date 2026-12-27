#include "pso/boss/galgryphon/TObjBoss5Common.h"
#include "types.h"
#include "pso/boss/galgryphon/TObjBoss5PillarCtrl.h"

#include "pso/boss/galgryphon/TObjBoss5Pillar.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/task/TObject.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/system/BmlResource.h"
#include "pso/system/NinjaTypes.h"
#include "pso/boss/goldragon/DragonAttackRange.h"

const char *TObjBoss5PillarCtrl::name = "TObjBoss5PillarCtrl";

void TObjBoss5Pillar::play_sound_once() {
    if (this->state == STATE_WAITING) {
        play_sound_effect(0x4003A819, 0, 0, 0);
        this->state = STATE_PLAYING;
    }
}

void TObjBoss5PillarCtrl::load_resources() {
    load_pillar_stub();
}

void TObjBoss5PillarCtrl::free_resources() {
    free_pillar_stub();
}

TObjBoss5PillarCtrl *TObjBoss5PillarCtrl::create(TObject *parent) {
    return new TObjBoss5PillarCtrl(parent);
}

TObjBoss5PillarCtrl::TObjBoss5PillarCtrl(TObject *parent) : TObject(parent) {
    NJS_OBJECT *node;
    s32 i;
    NJS_OBJECT *root;
    m_name = name;
    this->count = 0;
    this->pillars = NULL;
    for (node = TObjBoss5Common::model_archive->models[2].model->child; node != NULL; node = node->sibling) {
        this->count++;
    }
    if (this->count <= 0) {
        queue_destruction();
        return;
    }
    root = TObjBoss5Common::model_archive->models[2].model;
    this->pillars = new TObjBoss5Pillar *[this->count];
    for (i = 0, node = root->child; i < this->count; i++) {
        this->pillars[i] = TObjBoss5Pillar::create((Vec *)node->pos);
        node = node->sibling;
    }
}

TObjBoss5PillarCtrl::~TObjBoss5PillarCtrl() {
    s32 i;
    for (i = this->count - 1; i >= 0; i--) {
        if (this->pillars[i] != NULL) {
            this->pillars[i]->queue_destruction();
            this->pillars[i] = NULL;
        }
    }
    delete[] this->pillars;
}

void TObjBoss5PillarCtrl::run_task() {}

void TObjBoss5PillarCtrl::render() {}

void TObjBoss5PillarCtrl::trigger_pillars_in_range(const Vec *pos, const DragonAttackParams *params) {
    f32 off;
    NJS_OBJECT *n;
    s32 i;

    n = TObjBoss5Common::model_archive->models[2].model;
    off = calc_sq_offset(params, 50.0f);
    n = n->child;
    for (i = 0; i < count; i++) {
        if (pillars[i] != NULL && is_within_xz_distance(pos, n, off)) {
            pillars[i]->play_sound_once();
        }
        n = n->sibling;
    }
}

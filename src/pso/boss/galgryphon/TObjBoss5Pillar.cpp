#include "pso/boss/galgryphon/Boss5CommonResource.h"
#include "types.h"
#include "pso/boss/galgryphon/TObjBoss5Pillar.h"
#include "pso/boss/galgryphon/TObjBoss5PillarDemo.h"
#include "pso/boss/galgryphon/TObjBoss5PillarSmoke.h"
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"
#include "pso/system/BmlResource.h"
#include "pso/system/NinjaTypes.h"

#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include <ginja/ModelDrawContext.h>
#include <ginja/MatrixStack.h>
#include "pso/system/task/TMainTask.h"
#include "pso/player/PhotonBlastResults.h"

const char *TObjBoss5Pillar::class_name = "TObjBoss5Pillar";

void pillar_forward_stub() {}

void pillar_update_stub() {}

TObjBoss5Pillar *TObjBoss5Pillar::create(Vec *pos) {
    return new TObjBoss5Pillar(tl_02, pos);
}

TObjBoss5Pillar::TObjBoss5Pillar(TObject *parent, Vec *pos) : TObject(parent) {
    m_name = TObjBoss5Pillar::class_name;
    VecCopy(&this->position, pos);
    this->state = BOSS5_PILLAR_STATE_WAITING;
    this->frame = 0.0f;
    this->frame_step = 1.0f;
    this->timer = 0;
    this->smoke = NULL;
    this->models[0] = boss5_common_bml_resource->models[0].model;
    this->models[1] = boss5_common_bml_resource->models[1].model;
    this->motions[0] = boss5_common_bml_resource->motions[2].motion;
    this->motions[1] = boss5_common_bml_resource->motions[3].motion;
}

TObjBoss5Pillar::~TObjBoss5Pillar() {
    if (this->smoke != NULL) {
        this->smoke->queue_destruction();
        this->smoke = NULL;
    }
}

void TObjBoss5Pillar::run_task() {
    u32 last;
    switch (this->state) {
    case BOSS5_PILLAR_STATE_WAITING:
        break;
    case BOSS5_PILLAR_STATE_PLAYING:
        if (this->smoke == NULL) {
            this->smoke = create_smoke(this, this->models[0]);
        }
        this->frame += this->frame_step;
        last = this->motions[0]->nbFrame - 1;
        if ((f32)last <= this->frame) {
            this->frame = (f32)last;
            this->state = BOSS5_PILLAR_STATE_SMOKE_SETTLING;
        }
        break;
    case BOSS5_PILLAR_STATE_SMOKE_SETTLING:
        if (this->smoke != NULL) {
            park_pillar_smoke_particles(this->smoke);
        }
        if (this->timer++ > 30) {
            if (this->smoke != NULL) {
                this->smoke->queue_destruction();
                this->smoke = NULL;
            }
            this->state = BOSS5_PILLAR_STATE_DONE;
        }
        break;
    case BOSS5_PILLAR_STATE_DONE:
        break;
    }
}

void TObjBoss5Pillar::render() {
    if (!is_any_teammate_in_state()) {
        push_matrix();
        set_texture_list(boss5_common_texture_list);
        post_translate_matrix(&this->position.x);
        if (this->state != BOSS5_PILLAR_STATE_DONE) {
            begin_pillar_smoke_node_capture(this->smoke);
            draw_ginja_model_with_motion(this->models[0], this->motions[0], this->frame);
            end_pillar_smoke_node_capture(this->smoke);
        }
        draw_ginja_model_with_motion(this->models[1], this->motions[1], this->frame);
        pop_matrix();
    }
}

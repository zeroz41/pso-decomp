#include "pso/boss/volopt/TObjVoloptShutter.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include <ginja/GinjaTextureMatrices.h>
#include <ginja/MatrixStack.h>
#include <ginja/ProjectedStripDraw.h>
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include "AngleUnits.h"

static const char *TObjVoloptShutter_name = "TObjVoloptShutter";

NJS_CNK_MODEL *volopt_shutter_model_a;
NJS_CNK_MODEL *volopt_shutter_model_b;
NJS_TEXLIST *volopt_shutter_global_param;

TObjVoloptShutter::TObjVoloptShutter(s32 index) : TObject(tl_04) {
    m_name = TObjVoloptShutter_name;
    this->index = index;
    rotation_y = (s32)(DEGREES_TO_ANGLE * (f32)(-90 - index * 60));
    offset_y = 0.0f;
    offset_z = 0.0f;
}

TObjVoloptShutter::~TObjVoloptShutter() {}

void TObjVoloptShutter::run_task() {
    switch (state) {
    case STATE_IDLE:
        break;
    case STATE_CLOSING:
        update_shutter_slide();
        break;
    case STATE_OPENING:
        update_shutter_state();
        break;
    }
}

void TObjVoloptShutter::render() {
    toggle_particle_effect();
    set_texture_list(volopt_shutter_global_param);
    push_matrix();
    model_render_flags &= ~0x400;
    rotate_matrix_y(NULL, rotation_y);
    push_matrix();
    translate_matrix(0, 0.0f, 0.0f, offset_z);
    draw_chunk_model(volopt_shutter_model_b);
    translate_matrix(0, 0.0f, offset_y, 0.0f);
    draw_chunk_model(volopt_shutter_model_a);
    pop_matrix();
    pop_matrix();
    end_effect_render();
}

void TObjVoloptShutter::update_shutter_state() {
    switch (substate) {
    case OPENING_DROP:
        offset_y += -0.3f;
        if (offset_y <= -3.0f) {
            offset_y = -3.0f;
            substate = OPENING_SLIDE;
        }
        break;
    case OPENING_SLIDE:
        offset_z += -1.8f;
        if (offset_z <= -18.0f) {
            offset_z = -18.0f;
            state = STATE_IDLE;
        }
        break;
    }
}

void TObjVoloptShutter::update_shutter_slide() {
    switch (substate) {
    case CLOSING_SLIDE:
        offset_z -= -1.8f;
        if (offset_z >= 0.0f) {
            offset_z = 0.0f;
            substate = CLOSING_RISE;
        }
        break;
    case CLOSING_RISE:
        offset_y -= -0.3f;
        if (offset_y >= 0.0f) {
            offset_y = 0.0f;
            state = STATE_IDLE;
        }
        break;
    }
}

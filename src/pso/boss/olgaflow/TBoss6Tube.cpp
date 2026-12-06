#include "pso/render/psoLoadTexture.h"
#include "pso/system/memory.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/BmlResourceLoader.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlAccessors.h"
#include "types.h"
#include "pso/render/render_util.h"
#include "pso/boss/olgaflow/TBoss6Tube.h"
#include "pso/boss/olgaflow/TBoss6PlotFalz.h"
#include "pso/camera/TCameraCtrl.h"
#include <ginja/TextureState.h>
#include "pso/system/SoundEffect.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/MatrixTransforms.h>
#include <stdlib.h>
#include <ginja/MatrixStack.h>
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/task/TObject.h"
#include <ginja/MatrixStack.h>
#include "pso/enemy/dd/TObjEneDD.h"
#include <ginja/GinjaMaterial.h>
#include "pso/render/GinjaTexture.h"
#include "ArrayCount.h"
#include "fused.h"

const char *boss06_tube_dat_model_names[4] = { "boss06_light01.gj", "boss06_light02.gj", "boss06_tube01.gj", NULL };
const char *boss06_tube_dat_motion_names[1] = { NULL };
BmlResourceDescriptor boss06_tube_dat_resource_descriptor = { "boss06_tube_dat.bml", boss06_tube_dat_model_names,
                                                              boss06_tube_dat_motion_names, 3, 0 };
const char *TBoss6Tube::name = "TBoss6Tube";
// The model drawn on each of render's three passes (name inferred).
const s32 boss6_tube_model_order[3] = { 2, 0, 1 };
BmlResource *boss6_tube_bml_resource;
NJS_TEXLIST *boss6_tube_texture_list;

s32 TBoss6Tube::previous_scroll_phase;
f32 TBoss6Tube::scroll_delta;

void TBoss6Tube::load_resources() {
    TBoss6Tube::reset_state();
    boss6_tube_bml_resource = new BmlResource(5, &boss06_tube_dat_resource_descriptor, 0, 0, NULL);
    boss6_tube_texture_list = LoadPvmFileTls("boss06_tube_dat.gvm");
    if (boss6_tube_bml_resource != NULL && boss6_tube_texture_list != NULL) {
        return;
    }
}

void TBoss6Tube::free_resources() {
    if (boss6_tube_bml_resource != NULL) {
        delete boss6_tube_bml_resource;
        boss6_tube_bml_resource = NULL;
    }
    if (boss6_tube_texture_list != NULL) {
        release_texture_list(boss6_tube_texture_list);
        safe_free(boss6_tube_texture_list);
        boss6_tube_texture_list = NULL;
    }
    TBoss6Tube::reset_state();
}

TBoss6Tube *TBoss6Tube::create(TObject *parent) {
    return new TBoss6Tube(parent);
}

TBoss6Tube::TBoss6Tube(TObject *parent) : TObject(parent) {
    m_name = TBoss6Tube::name;
    plot_falz = static_cast<TBoss6PlotFalz *>(parent);
    scroll_speed = 0;
    scroll_phase = 0;
    TBoss6Tube::reset_state();
    timer = 0;
    state = BOSS6_TUBE_STATE_COUNTDOWN;
}

TBoss6Tube::~TBoss6Tube() {
    TBoss6Tube::reset_state();
}

void TBoss6Tube::run_task() {
    if ((run_task_check_stub() == 0) && (TObjEneDD::query_teammate_state() == 0)) {
        switch (state) {
        case BOSS6_TUBE_STATE_COUNTDOWN:
            update_timer();
            return;
        case BOSS6_TUBE_STATE_WARP:
            spawn_trap();
            update_scroll_delta();
            return;
        case BOSS6_TUBE_STATE_WOBBLE:
            update_wobble();
            break;
        }
    }
}

void TBoss6Tube::update_timer() {
    timer = timer + 1;
    if ((s32)timer >= 270) {
        timer = 0;
        state = BOSS6_TUBE_STATE_WARP;
        play_sound_effect(0x4003351F, 0, 0, 0);
        TCameraCtrl::set_shake_preset(CAMERA_SHAKE_QUAKE);
    }
}

void TBoss6Tube::spawn_trap() {
    accelerate_scroll();
    play_persistent_sound(0x40033520, this, NULL, 0, 0);
}

#pragma push
#pragma fp_contract on

void TBoss6Tube::update_wobble() {
    scroll_speed = (s32)(scroll_speed + (s32)FUSED_MUL_ADD(-464.0f, (1.0f / 32768.0f) * (f32)rand(), -116.0f));
    if ((f32)scroll_speed <= 0.0f) {
        scroll_speed = 0;
        scroll_phase = (s32)((f32)scroll_phase + __fmsubs(13107.0f, (1.0f / 32768.0f) * (f32)rand(), 6553.0f));
    }
    scroll_phase = scroll_phase + scroll_speed;
    TBoss6Tube::scroll_delta = 0.0f;
    TBoss6Tube::previous_scroll_phase = scroll_phase;
}

#pragma pop

// Speeds the scroll up by 58 per frame (capped at 13107) with a +-7.5% jitter.
void TBoss6Tube::accelerate_scroll() {
    scroll_speed = scroll_speed + 58;
    if (scroll_speed > 13107) {
        scroll_speed = 13107;
    }
    scroll_speed = scroll_speed + (s32)((0.075f * (2.0f * __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f))) *
                                        fabs_float((f32)scroll_speed));
    scroll_phase = scroll_phase + scroll_speed;
}

void TBoss6Tube::reset_state() {
    TBoss6Tube::previous_scroll_phase = 0;
    TBoss6Tube::scroll_delta = 0.0f;
}

void TBoss6Tube::update_scroll_delta() {
    if ((0.0f == TBoss6Tube::scroll_delta) && ((s32)TBoss6Tube::previous_scroll_phase == 0)) {
        TBoss6Tube::previous_scroll_phase = this->scroll_phase;
        return;
    }
    TBoss6Tube::scroll_delta = TBoss6Tube::scale_by_const(
        TBoss6Tube::calc_tube_progress(TBoss6Tube::previous_scroll_phase - this->scroll_phase));
    TBoss6Tube::previous_scroll_phase = this->scroll_phase;
}

f32 TBoss6Tube::calc_tube_progress(s32 phase) {
    return 1.0f - ((f32)(phase & 0x7FFFF) / 524288.0f);
}

f32 TBoss6Tube::scale_by_const(f32 value) {
    return 800.0f * value;
}

void TBoss6Tube::render() {
    f32 lo = -1600.0f;
    f32 hi = 2400.0f;
    TBoss6Tube_render_mode mode;
    f32 start;
    f32 y;
    s32 i;
    if (TObjEneDD::query_teammate_state() != 0) {
        return;
    }
    mode = BOSS6_TUBE_RENDER_MODE_DEFAULT;
    switch (plot_falz->get_scene_state()) {
    case BOSS6_PLOT_STATE_VS_TYPE1: {
        f32 v = TBoss6PlotFalz::get_value();
        if (v < (-10.0f)) {
            mode = BOSS6_TUBE_RENDER_MODE_LOWER;
        } else if (v > 100.0f) {
            mode = BOSS6_TUBE_RENDER_MODE_UPPER;
        }
        break;
    }
    case BOSS6_PLOT_STATE_DEMO_START:
    case BOSS6_PLOT_STATE_DEMO_DED_T1:
        mode = BOSS6_TUBE_RENDER_MODE_FULL;
        break;
    }
    switch (mode) {
    case BOSS6_TUBE_RENDER_MODE_DEFAULT:
        break;
    case BOSS6_TUBE_RENDER_MODE_LOWER:
        lo = -4800.0f;
        hi = 1600.0f;
        break;
    case BOSS6_TUBE_RENDER_MODE_UPPER:
        lo = -800.0f;
        hi = 5600.0f;
        break;
    case BOSS6_TUBE_RENDER_MODE_FULL:
        lo = -4800.0f;
        hi = 5600.0f;
        break;
    }
    start = lo - TBoss6Tube::scale_by_const(TBoss6Tube::calc_tube_progress(scroll_phase));
    set_texture_list(boss6_tube_texture_list);
    set_draw_list_mask(3);
    for (i = 0; i < ARRAY_COUNT(boss6_tube_model_order); i++) {
        for (y = start; y < hi; y += 800.0f) {
            push_matrix();
            translate_matrix(0, 0.0f, y, 0.0f);
            draw_ginja_object(get_bml_model(boss6_tube_bml_resource, boss6_tube_model_order[i]));
            pop_matrix();
        }
    }
    restore_draw_list_mask();
}

s32 TBoss6Tube::run_task_check_stub() {
    return 0;
}

void TBoss6Tube::start_wobble() {
    timer = 0;
    state = BOSS6_TUBE_STATE_WOBBLE;
}

// BOSS6_TUBE_STATE_WARP: spawn the trap and run update_scroll_delta.
void TBoss6Tube::activate_warp() {
    state = BOSS6_TUBE_STATE_WARP;
    play_sound_effect(0x4003351F, 0, 0, 0);
}

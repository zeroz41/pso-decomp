#include "pso/system/SoundEffect.h"
#include "types.h"
#include "pso/ui/frontend/TAdMcSelectCursorGC.h"
#include "pso/ui/frontend/TAdMcCheckGC.h"
#include "pso/system/ControllerInputState.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/render/render_util.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/window/TWindowChoiceSetting.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/player/PrsTextureLoad.h"
#include <ginja/GinjaMaterialState.h>
#include "pso/system/task/TMainTask.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/render/GinjaTexture.h"
#include "pso/system/task/TObject.h"
#include "ArrayCount.h"
#include "fused.h"

NJS_TEXNAME mc_select_cursor_texname = { "f256_memorycard_select", 0, NULL };
__declspec(section ".data") NJS_TEXLIST mc_select_cursor_texture_list = { &mc_select_cursor_texname, 1 };

const char *TAdMcSelectCursorGC::class_name = "TAdMcSelectCursorGC";

NJS_TEXLIST *TAdMcSelectCursorGC::texture_entry;

TAdMcSelectCursorGC *TAdMcSelectCursorGC::instance;

TAdMcCheckGC *TAdMcSelectCursorGC::get_cursor_type(int slot) {
    return memcard_cursor_instance_table[slot];
}

TAdMcCheckGC::check_step_id TAdMcCheckGC::get_check_step() {
    return check_step;
}

void TAdMcSelectCursorGC::init_resource() {
    TAdMcSelectCursorGC::texture_entry = &mc_select_cursor_texture_list;
    load_streamed_prs_texture("f256_memorycard_select", &mc_select_cursor_texture_list);
}

void TAdMcSelectCursorGC::release_cursor_entry() {
    if (TAdMcSelectCursorGC::texture_entry != NULL) {
        NJS_TEXNAME *entry = TAdMcSelectCursorGC::texture_entry->textures;
        if (entry->texture != NULL) {
            release_texture_list(TAdMcSelectCursorGC::texture_entry);
        }
    }
}

TAdMcSelectCursorGC *TAdMcSelectCursorGC::get_instance(TObject *parent) {
    if (TAdMcSelectCursorGC::instance == NULL) {
        TAdMcSelectCursorGC::instance = new TAdMcSelectCursorGC(parent);
    }
    return TAdMcSelectCursorGC::instance;
}

TAdMcSelectCursorGC::TAdMcSelectCursorGC(TObject *parent) : TObject(parent) {
    m_name = TAdMcSelectCursorGC::class_name;
    m_138 = 0;
    m_12c = 0;
    m_134 = 0;
    cursor_alpha = 0;
    render_direct = 1;
    selection_locked = 0;
    selected_slot = 0;
    previous_slot = selected_slot;
    for (s32 i = 0; i < ARRAY_COUNT(quads); i++) {
        quads[i].u0 = 0.0f;
        quads[i].v0 = 0.0f;
        quads[i].u1 = 1.0f;
        quads[i].v1 = 1.0f;
    }
}

TAdMcSelectCursorGC::~TAdMcSelectCursorGC() {
    if (TAdMcSelectCursorGC::instance != NULL) {
        TAdMcSelectCursorGC::instance = NULL;
    }
}

#pragma push
#pragma fp_contract on

void TAdMcSelectCursorGC::run_task() {
    TAdMcCheckGC *t2;
    TAdMcCheckGC *t;
    TAdMcCheckGC *t1;
    s32 i;
    if (selection_locked == 0) {
        t = TAdMcSelectCursorGC::get_cursor_type(1 - selected_slot);
        if (test_buttons_press_or_repeat_color(&controller_physical_port_bank.controllers[0], BUTTON_RIGHT, 6, 1) ||
            test_buttons_press_or_repeat(&controller_input_state.keyboard, BUTTON_RIGHT, 6, 1)) {
            if (t->get_check_step() >= TAdMcCheckGC::CHECK_STEP_CORRUPT) {
                selected_slot++;
                if (selected_slot > 1) {
                    selected_slot = 1;
                }
            }
        } else if ((test_buttons_press_or_repeat_color(&controller_physical_port_bank.controllers[0], BUTTON_LEFT, 6,
                                                       1) ||
                    test_buttons_press_or_repeat(&controller_input_state.keyboard, BUTTON_LEFT, 6, 1)) &&
                   t->get_check_step() >= TAdMcCheckGC::CHECK_STEP_CORRUPT) {
            selected_slot--;
            if (selected_slot < 0) {
                selected_slot = 0;
            }
        }
    }
    t1 = TAdMcSelectCursorGC::get_cursor_type(selected_slot);
    t2 = TAdMcSelectCursorGC::get_cursor_type(1 - selected_slot);
    if (t1 != 0 && t1->get_check_step() == TAdMcCheckGC::CHECK_STEP_NO_CARD) {
        if (t2 != 0 && t2->get_check_step() == TAdMcCheckGC::CHECK_STEP_NO_CARD) {
            cursor_alpha = 0;
        } else {
            selected_slot = 1 - selected_slot;
        }
    } else {
        cursor_alpha += 0x19;
        cursor_alpha = cursor_alpha > 0xFF ? 0xFF : cursor_alpha;
    }
    for (i = 0; i < ARRAY_COUNT(quads); i++) {
        quads[i].x0 = FUSED_MUL_ADD(286.0f, selected_slot, 51.0f);
        quads[i].y0 = 116.0f;
        quads[i].x1 = 256.0f + quads[i].x0;
        quads[i].y1 = 372.0f;
    }
    if (selected_slot != previous_slot) {
        play_sound_effect(0x54100, 0, 0, 0);
        cursor_alpha = 0;
    }
    previous_slot = selected_slot;
}

#pragma pop

void TAdMcSelectCursorGC::render() {
    if ((s32)this->render_direct == 1) {
        if (TMainTask::get_render_pass() == 1) {
            return;
        }
    } else {
        if ((s32)this->defer_render() != 0) {
            return;
        }
        set_depth_buffer_settings_2();
    }
    set_additive_blend();
    render_cursor();
    set_default_alpha_blend();
    if ((s32)this->render_direct == 0) {
        restore_saved_depth_alpha_state();
    }
}

void TAdMcSelectCursorGC::render_cursor() {
    begin_screen_draw(1);
    set_texture_list(reinterpret_cast<NJS_TEXLIST *>(TAdMcSelectCursorGC::texture_entry));
    set_draw_texture_and_color(0, ((this->cursor_alpha << 24) | 0xFF0000 | 0xFFFF));
    draw_textured_quad_at_depth(&quads[0].x0, 0.9f);
    end_screen_draw();
}

#include "pso/system/SoundEffect.h"
#include "types.h"
#include "pso/system/ControllerInputState.h"
#include "pso/render/model_render_state.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/main_loop.h"
#include "pso/ui/frontend/TAdTrialAgreementGC.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdScrollWinGC.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"
#include "pso/ui/frontend/TAdAgreementBaseGC.h"
#include "pso/network/TLobby.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/render/MaterialColorFade.h"
#include "pso/boss/derolle/TBoss2DeRolLe.h"
#include "pso/ui/TitleTextureResources.h"
#include <ginja/ChunkMaterialState.h>
#include "pso/ui/TTitleMenu.h"
#include "pso/ui/window/TWindowChoiceSetting.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/TTitleLogo.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/render/render_util.h"
#include "pso/system/task/TObject.h"
#include "pso/system/ControllerInput.h"
#include <ginja/AngleLookup.h>
#include "pso/render/ScreenSpriteDraw.h"
#include "pso/ui/TitleTextures.h"
#include "AngleUnits.h"

void load_title_menu_resources() {}

void free_title_menu_resources() {}

TTitleMenu::TTitleMenu(TObject *parent) : TObject(parent) {
    owner = parent;
    cursor = 0;
    state = TITLE_MENU_PROMPT;
    color.a = 0.0f;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    frame = 0;
}

TTitleMenu::~TTitleMenu() {}

void TTitleMenu::run_task() {
    switch (state) {
    case TITLE_MENU_PROMPT:
        update_title_prompt();
        break;
    case TITLE_MENU_CURSOR:
        handle_cursor_input();
        break;
    case TITLE_MENU_CONFIRMED:
        break;
    }
    frame++;
}

void TTitleMenu::render() {
    s32 current_state;
    s32 cursor;
    s32 i;
    if (TMainTask::get_render_pass() != 0) {
        begin_effect_render();
        TCameraCtrl::restore_full_screen_view();
        saved_model_render_flags = model_render_flags;
        copy_argb(&saved_model_draw_color, &model_material_color);
        if (state == TITLE_MENU_PROMPT) {
            model_render_flags |= 0x10;
            set_constant_material(&color);
            bind_title_texture_list();
            draw_with_camera(get_record(10), 10, 0x22, -10.0f);
        }
        current_state = state;
        if ((current_state == TITLE_MENU_CURSOR) || (current_state == TITLE_MENU_CONFIRMED)) {
            i = 11;
            do {
                draw_record_with_camera(i, i);
                i += 1;
            } while (i != 15);
            bind_title_texture_list();
            set_additive_blend();
            cursor = get_cursor();
            if (state == TITLE_MENU_CURSOR) {
                draw_record_with_camera(cursor + 15, 15);
                draw_record_with_camera(cursor + 19, 19);
                draw_record_with_camera(cursor + 23, 23);
            }
            if (state == TITLE_MENU_CONFIRMED) {
                draw_record_with_camera(cursor + 27, 27);
                draw_record_with_camera(cursor + 31, 31);
                draw_record_with_camera(cursor + 35, 35);
            }
            set_default_alpha_blend();
        }
        copy_argb(&model_material_color, &saved_model_draw_color);
        model_render_flags = saved_model_render_flags;
        TCameraCtrl::restore_saved_view();
        end_effect_render();
    }
}

void TTitleMenu::handle_cursor_input() {
    ControllerInputContext *input;
    input = &controller_physical_port_bank.controllers[0];
    color.a = 1.0f;
    if (test_buttons_press_or_repeat_color(input, BUTTON_UP, 6, 1) ||
        test_buttons_press_or_repeat(&controller_input_state.keyboard, BUTTON_UP, 6, 1)) {
        cursor = cursor - 1;
        if (cursor < 0) {
            cursor = 3;
        }
        play_sound_effect(0x54100, 0, 0, 0);
    }
    if (test_buttons_press_or_repeat_color(input, BUTTON_DOWN, 6, 1) ||
        test_buttons_press_or_repeat(&controller_input_state.keyboard, BUTTON_DOWN, 6, 1)) {
        cursor = cursor + 1;
        if (cursor >= 4) {
            cursor = 0;
        }
        play_sound_effect(0x54100, 0, 0, 0);
    }
    if (test_pressed_buttons_packed(input, BUTTON_A) ||
        test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_A)) {
        state = TITLE_MENU_CONFIRMED;
        play_sound_effect(0x40042309, 0, 0, 0);
    }
}

void TTitleMenu::update_title_prompt() {
    float wave;
    if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_START) ||
        test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_A)) {
        play_sound_effect(0x52D01, 0, 0, 0);
        state = TITLE_MENU_CURSOR;
    }
    wave = 1.0f + sin_table_lookup((s32)(DEGREES_TO_ANGLE * ((f32)((frame % 120) * 3))));
    color.a = (f32)(wave / 2.0f);
}

s32 TTitleMenu::get_cursor() {
    return cursor;
}

s32 TTitleMenu::is_title_choice_confirmed() {
    return state == TITLE_MENU_CONFIRMED;
}

void TTitleMenu::draw_record_with_camera(s32 record, s32 camera) {
    draw_with_camera(get_record(record), camera, 0x20, -10.0f);
}

#include "pso/system/SoundEffect.h"
#include "types.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowSubAreaMap.h"
#include "pso/ui/window/TWindowMainMenu.h"

#include "pso/ui/window/TWindowSubAreaMapDisp.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/task/TObject.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/ControllerInputState.h"
const char *TWindowSubAreaMap::class_name = "TWindowSubAreaMap";

void TWindowSubAreaMapDisp::update_manual_scroll() {
    ControllerInputContext *pad;
    if (this->manual_scroll != 0) {
        pad = &controller_input_state.controllers[0];
        if (test_held_buttons_with_cstick(pad, BUTTON_UP) ||
            test_held_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_UP)) {
            this->pan_y_speed += 6.0f;
        }
        if (test_held_buttons_with_cstick(pad, BUTTON_DOWN) ||
            test_held_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_DOWN)) {
            this->pan_y_speed -= 6.0f;
        }
        if (test_held_buttons_with_cstick(pad, BUTTON_LEFT) ||
            test_held_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_LEFT)) {
            this->pan_x_speed += 6.0f;
        }
        if (test_held_buttons_with_cstick(pad, BUTTON_RIGHT) ||
            test_held_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_RIGHT)) {
            this->pan_x_speed -= 6.0f;
        }
        if (test_held_buttons_with_cstick(pad, BUTTON_L)) {
            this->zoom_speed -= 6.0f;
        }
        if (test_held_buttons_with_cstick(pad, BUTTON_R)) {
            this->zoom_speed += 6.0f;
        }
        TRaderMapCore::pan_horizontal(this->pan_x_speed);
        TRaderMapCore::pan_vertical(this->pan_y_speed);
        TRaderMapCore::add_zoom_distance(this->zoom_speed);
        this->pan_x_speed *= 0.8f;
        this->pan_y_speed *= 0.8f;
        this->zoom_speed *= 0.8f;
    }
}

TWindowSubAreaMap::TWindowSubAreaMap(TObject *parent, s32 client) : TObject(parent) {
    this->m_name = class_name;
    parent_menu = static_cast<TWindowMainMenu *>(parent);
    this->client = client;
    map_disp = new TWindowSubAreaMapDisp();
}

TWindowSubAreaMap::~TWindowSubAreaMap() {
    if (map_disp != NULL) {
        map_disp->close();
        map_disp = NULL;
    }
}

void TWindowSubAreaMap::run_task() {
    if (test_pressed_buttons_with_cstick(&controller_input_state.controllers[0], BUTTON_B) ||
        test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        parent_menu->on_submenu_closed();
    }
}

void TWindowSubAreaMap::render() {}

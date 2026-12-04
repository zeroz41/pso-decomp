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
const char *TWindowSubAreaMap::class_name = "TWindowSubAreaMap";

void TWindowSubAreaMapDisp::update_manual_scroll() {
    ControllerInputContext *pad;
    if (this->manual_scroll != 0) {
        pad = &controller_input_state.controllers[0];
        if (test_previous_buttons_packed(pad, 0x10) ||
            test_previous_buttons_color(&controller_input_state.keyboard, 0x10)) {
            this->pan_y_speed += 6.0f;
        }
        if (test_previous_buttons_packed(pad, 0x20) ||
            test_previous_buttons_color(&controller_input_state.keyboard, 0x20)) {
            this->pan_y_speed -= 6.0f;
        }
        if (test_previous_buttons_packed(pad, 0x40) ||
            test_previous_buttons_color(&controller_input_state.keyboard, 0x40)) {
            this->pan_x_speed += 6.0f;
        }
        if (test_previous_buttons_packed(pad, 0x80) ||
            test_previous_buttons_color(&controller_input_state.keyboard, 0x80)) {
            this->pan_x_speed -= 6.0f;
        }
        if (test_previous_buttons_packed(pad, 0x20000)) {
            this->zoom_speed -= 6.0f;
        }
        if (test_previous_buttons_packed(pad, 0x10000)) {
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
    this->m_name = TWindowSubAreaMap::class_name;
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
    if (test_pressed_buttons_packed(&controller_input_state.controllers[0], 2) ||
        test_controller_flag_4c_color(&controller_input_state.keyboard, 2)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        parent_menu->on_submenu_closed();
    }
}

void TWindowSubAreaMap::render() {}

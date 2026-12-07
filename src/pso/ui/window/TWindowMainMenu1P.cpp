#include "types.h"
#include "pso/camera/CameraViewParams.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/TWindowMainMenu1P.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerSlots.h"
#include "fused.h"

const NJS_POINT2 window_layout_rect_table[210] = {
    { 13.0f, 256.0f },  { 13.0f, 317.0f },  { 324.0f, 256.0f },     { 13.0f, 256.0f },  { 324.0f, 256.0f },
    { 324.0f, 318.0f }, { 324.0f, 318.0f }, { 13.0f, 256.0f },      { 221.0f, 256.0f }, { 395.0f, 256.0f },
    { 221.0f, 256.0f }, { 409.0f, 256.0f }, { 16.0f, 172.0f },      { 13.0f, 317.0f },  { 320.0f, 340.0f },
    { 13.0f, 256.0f },  { 227.0f, 256.0f }, { 433.0f, 256.0f },     { 13.0f, 256.0f },  { 200.0f, 256.0f },
    { 385.0f, 256.0f }, { 13.0f, 256.0f },  { 210.0f, 256.0f },     { 85.0f, 256.0f },  { 13.0f, 256.0f },
    { 299.0f, 256.0f }, { 28.0f, 85.0f },   { 17.0f, 312.0f },      { 28.0f, 37.0f },   { 226.0f, 37.0f },
    { 30.0f, 444.0f },  { 471.0f, 337.0f }, { 373.0f, 203.0f },     { 373.0f, 123.0f }, { 254.0f, 37.0f },
    { 17.0f, 306.0f },  { 132.0f, 202.0f }, { 463.0f, 37.0f },      { 12.0f, 50.0f },   { 400.0f, 50.0f },
    { 12.0f, 418.0f },  { 12.0f, 389.0f },  { 12.0f, 389.0f },      { 266.0f, 270.0f }, { 294.0f, 365.0f },
    { 400.0f, 50.0f },  { 12.0f, 50.0f },   { 98.0f, 364.0f },      { 124.0f, 98.0f },  { 215.0f, 177.0f },
    { 176.0f, 130.0f }, { 227.0f, 130.0f }, { 17.0f, 224.0f },      { 228.0f, 224.0f }, { 244.0f, 224.0f },
    { 106.0f, 120.0f }, { 260.0f, 62.0f },  { 260.0f, 62.0f },      { 275.0f, 175.0f }, { 388.0f, 177.0f },
    { 400.0f, 340.0f }, { 270.0f, 215.0f }, { 20.0f, 120.0f },      { 87.0f, 356.0f },  { 87.0f, 356.0f },
    { 12.0f, 189.0f },  { 12.0f, 50.0f },   { 320.0f, 140.0f },     { 140.0f, 300.0f }, { 500.0f, 300.0f },
    { 320.0f, 240.0f }, { 292.0f, 144.0f }, { 320.0f, 140.0f },     { 140.0f, 300.0f }, { 500.0f, 300.0f },
    { 320.0f, 240.0f }, { 292.0f, 144.0f }, { 320.0f, 140.0f },     { 140.0f, 300.0f }, { 500.0f, 300.0f },
    { 320.0f, 240.0f }, { 292.0f, 144.0f }, { 151.0f, 166.0f },     { 17.0f, 287.0f },  { 104.0f, 357.0f },
    { 288.0f, 212.0f }, { 99.0f, 120.0f },  { 359.0f, 282.0f },     { 12.0f, 305.0f },  { 13.0f, 256.0f },
    { 13.0f, 256.0f },  { 239.0f, 256.0f }, { 341.0f, 256.0f },     { 341.0f, 318.0f }, { 341.0f, 318.0f },
    { 341.0f, 256.0f }, { 13.0f, 256.0f },  { 13.0f, 357.0f },      { 13.0f, 142.0f },  { 13.0f, 243.0f },
    { 13.0f, 340.0f },  { 341.0f, 256.0f }, { 341.0f, 128.0f },     { 341.0f, 190.0f }, { 341.0f, 190.0f },
    { 341.0f, 128.0f }, { 13.0f, 128.0f },  { 13.0f, 155.0f },      { 13.0f, 128.0f },  { 13.0f, 155.0f },
    { 13.0f, 182.0f },  { 341.0f, 102.0f }, { 13.0f, 256.0f },      { 39.0f, 340.0f },  { 13.0f, 256.0f },
    { 13.0f, 256.0f },  { 420.0f, 256.0f }, { 420.0f, 256.0f },     { 420.0f, 314.0f }, { 13.0f, 256.0f },
    { 13.0f, 256.0f },  { 13.0f, 316.0f },  { 208.0f, 256.0f },     { 388.0f, 256.0f }, { 388.0f, 366.0f },
    { 208.0f, 256.0f }, { 388.0f, 335.0f }, { 13.0f, 256.0f },      { 435.0f, 256.0f }, { 194.0f, 256.0f },
    { 402.0f, 256.0f }, { 402.0f, 315.0f }, { 402.0f, 304.0f },     { 194.0f, 256.0f }, { 419.0f, 256.0f },
    { 419.0f, 256.0f }, { 419.0f, 314.0f }, { 194.0f, 256.0f },     { 194.0f, 256.0f }, { 439.0f, 256.0f },
    { 194.0f, 256.0f }, { 194.0f, 314.0f }, { 194.0f, 256.0f },     { 419.0f, 256.0f }, { 194.0f, 256.0f },
    { 194.0f, 256.0f }, { 419.0f, 256.0f }, { 429.0f, 256.0f },     { 194.0f, 256.0f }, { 194.0f, 256.0f },
    { 419.0f, 256.0f }, { 419.0f, 256.0f }, { 419.0f, 256.0f },     { 419.0f, 256.0f }, { 8.0f, 256.0f },
    { 188.0f, 256.0f }, { 408.0f, 256.0f }, { 408.0f, 256.0f },     { 408.0f, 256.0f }, { 408.0f, 314.0f },
    { 397.0f, 256.0f }, { 188.0f, 256.0f }, { 397.0f, 315.0f },     { 327.0f, 256.0f }, { 13.0f, 256.0f },
    { 435.0f, 256.0f }, { 194.0f, 256.0f }, { 419.0f, 256.0f },     { 366.0f, 37.0f },  { 270.0f, 75.0f },
    { 254.0f, 37.0f },  { 30.0f, 116.0f },  { 117.0f, 7.0f },       { 88.0f, 120.0f },  { 181.0f, 50.0f },
    { 622.0f, 37.0f },  { 18.0f, 53.0f },   { 17.0f, 287.0f },      { 17.0f, 277.0f },  { 395.0f, 256.0f },
    { 68.0f, 251.0f },  { 82.0f, 292.0f },  { 96.0f, 333.0f },      { 26.0f, 359.0f },  { 325.0f, 359.0f },
    { 30.0f, 346.0f },  { 17.0f, 285.0f },  { 352.0f, 266.0f },     { 12.0f, 266.0f },  { 12.0f, 345.0f },
    { 294.0f, 365.0f }, { 167.0f, 153.0f }, { 18.0f, 308.0f },      { 294.0f, 305.0f }, { 41.0f, 128.0f },
    { 99.0f, 128.0f },  { 109.0f, 164.0f }, { 10000.0f, 10000.0f }, { 399.0f, 256.0f }, { 18.0f, 265.0f },
    { 41.0f, 128.0f },  { 43.0f, 54.0f },   { 18.0f, 300.0f },      { 351.0f, 66.0f },  { 351.0f, 86.0f },
    { 176.0f, 253.0f }, { 85.0f, 119.0f },  { 99.0f, 160.0f },      { 113.0f, 201.0f }, { 127.0f, 242.0f },
};

const NJS_POINT2 window_layout_position_table[92] = {
    { 2.0f, 14.0f },    { 2.0f, 74.0f },    { 72.0f, 14.0f },     { 2.0f, 14.0f },    { 86.0f, 14.0f },
    { 86.0f, 75.0f },   { 86.0f, 75.0f },   { 2.0f, 14.0f },      { 139.0f, 14.0f },  { 83.0f, 14.0f },
    { 125.0f, 14.0f },  { 97.0f, 14.0f },   { 1000.0f, 172.0f },  { 2.0f, 74.0f },    { 156.0f, 100.0f },
    { 2.0f, 13.0f },    { 103.0f, 13.0f },  { 120.0f, 13.0f },    { 2.0f, 14.0f },    { 131.0f, 14.0f },
    { 68.0f, 14.0f },   { 2.0f, 14.0f },    { 10.0f, 14.0f },     { 0.0f, 8.0f },     { 1.0f, 0.0f },
    { 25.0f, 66.0f },   { 0.0f, 0.0f },     { 106.0f, 34.0f },    { 0.0f, 0.0f },     { 155.0f, -1.0f },
    { 0.0f, 200.0f },   { 234.0f, 144.0f }, { 53.0f, -10.0f },    { 53.0f, -10.0f },  { 268.0f, 217.0f },
    { 47.0f, 58.0f },   { 0.0f, 34.0f },    { 381.0f, 304.0f },   { 1.0f, 10.0f },    { 140.0f, 0.0f },
    { 10.0f, 115.0f },  { 10.0f, 91.0f },   { 10.0f, 91.0f },     { 227.0f, 21.0f },  { 30.0f, 139.0f },
    { 140.0f, 0.0f },   { 0.0f, 0.0f },     { 98.0f, 364.0f },    { 82.0f, 36.0f },   { 8.0f, 47.0f },
    { 16.0f, 39.0f },   { 2.0f, 52.0f },    { 17.0f, 224.0f },    { 228.0f, 224.0f }, { 244.0f, 224.0f },
    { 100.0f, 108.0f }, { 16.0f, 52.0f },   { 1000.0f, 1000.0f }, { 89.0f, 57.0f },   { 132.0f, 0.0f },
    { 96.0f, 94.0f },   { 118.0f, 80.0f },  { 20.0f, 120.0f },    { 2.0f, 5.0f },     { 1.0f, 73.0f },
    { 12.0f, 50.0f },   { 43.0f, 1.0f },    { 164.0f, 80.0f },    { 140.0f, 300.0f }, { 500.0f, 300.0f },
    { 320.0f, 240.0f }, { 164.0f, 80.0f },  { 164.0f, 80.0f },    { 140.0f, 300.0f }, { 500.0f, 300.0f },
    { 320.0f, 240.0f }, { 164.0f, 80.0f },  { 164.0f, 80.0f },    { 140.0f, 300.0f }, { 500.0f, 300.0f },
    { 320.0f, 240.0f }, { 164.0f, 80.0f },  { 151.0f, 166.0f },   { 63.0f, 98.0f },   { 150.0f, 168.0f },
    { 154.0f, 212.0f }, { 8.0f, 128.0f },   { 359.0f, 282.0f },   { 43.0f, 1.0f },    { 186.0f, 91.0f },
    { 20.0f, 240.0f },  { 145.0f, 180.0f },
};

const char *TWindowMainMenu1P::class_name = "TWindowMainMenu1P";

TWindowMainMenu1P::TWindowMainMenu1P(TObject *parent, s32 client) : TWindowMainMenu(parent, client) {
    this->m_name = class_name;
    transition_x = 0;
    transition_y = 0;
    backdrop.screen.projection.center_x = 320.0f;
    backdrop.screen.projection.center_y = 240.0f;
    backdrop.screen.viewport_width = 640.0f;
    backdrop.screen.viewport_height = 480.0f;
    backdrop.scissor.x0 = 0.0f;
    backdrop.scissor.y0 = 0.0f;
    backdrop.scissor.x1 = 20.0f;
    backdrop.scissor.y1 = 15.0f;
    backdrop.view_scale[0] = 1.0f;
    backdrop.view_scale[1] = 0.85f;
}

TWindowMainMenu1P::~TWindowMainMenu1P() {
    if (menu_flags & 2) {
        end_view_override();
    }
}

void TWindowMainMenu1P::run_task() {
    handle_menu_selection();
    toggle_help_window();
    update_backdrop_transition();
}

void TWindowMainMenu1P::render() {}

#pragma push
#pragma fp_contract on

void TWindowMainMenu1P::update_backdrop_transition() {
    f32 tilt;
    s32 flags_now;
    s32 flags_after;
    flags_now = menu_flags;
    if (!(flags_now & 1)) {
        transition_x -= 1;
        transition_y -= 1;
        if (((s8)transition_x) < 0) {
            transition_x = 0;
        }
        if (((s8)transition_y) < 0) {
            transition_y = 0;
        }
        if ((((s8)transition_x) == 0) && (((s8)transition_y) == 0)) {
            flags_after = menu_flags;
            if (flags_after & 2) {
                menu_flags = (s32)(flags_after & 0xFFFFFFFD);
                end_view_override();
            }
        }
    } else if (flags_now & 8) {
        transition_x += 1;
        transition_y -= 1;
        if (((f32)(s8)transition_x) > 6.0f) {
            transition_x = 6U;
        }
        if (((s8)transition_y) < 0) {
            transition_y = 0;
        }
    } else {
        transition_x += 1;
        transition_y += 1;
        if (((f32)(s8)transition_x) > 3.0f) {
            transition_x = 3U;
        }
        if (((f32)(s8)transition_y) > 3.0f) {
            transition_y = 3U;
        }
    }
    backdrop.screen.projection.center_x = FUSED_MUL_ADD(26.666666f, (f32)(s8)transition_x, 320.0f);
    backdrop.screen.projection.center_y = FUSED_SUB_MUL(240.0f, 37.333332f, (f32)(s8)transition_y);
    TWindowCtrlMain::set_left(53.333332f * ((f32)(s8)transition_x), client_index);
    TWindowCtrlMain::set_bottom(FUSED_SUB_MUL(480.0f, 74.666664f, (f32)(s8)transition_y), client_index);
    backdrop.view_scale[0] = (640.0f - (backdrop.screen.projection.center_x)) / 320.0f;
    backdrop.view_scale[1] = (backdrop.screen.projection.center_y) / 240.0f;
    tilt = backdrop.view_scale[1];
    if ((backdrop.view_scale[0]) < (backdrop.view_scale[1])) {
        backdrop.view_scale[0] = backdrop.view_scale[1];
    }
    backdrop.view_scale[1] = 0.85f * (backdrop.view_scale[0]);
    if ((menu_flags) & 2) {
        backdrop.apply_if_overridden();
    }
}

#pragma pop

void TWindowMainMenu1P::open_main_menu() {
    u8 *player;
    if (!(menu_flags & 1)) {
        player = (u8 *)get_player_by_client_id(client_index);
        if (player != NULL) {
            if (((TObjPlayer *)player)->is_android()) {
                this->open(main_menu_1p_android_entries);
            } else {
                this->open(main_menu_1p_entries);
            }
            this->create_char_select_slot();
            this->on_menu_opened();
        }
    }
}

void TWindowMainMenu1P::close_main_menu() {
    if (menu_flags & 1) {
        TWindowMainMenu::close_and_clear_flags();
    }
}

void TWindowMainMenu1P::on_menu_opened() {
    s32 flags;

    flags = menu_flags;
    if (!(flags & 2)) {
        menu_flags = flags | 2;
        backdrop.begin_override();
    }
}

void TWindowMainMenu1P::on_submenu_closed() {
    if (close_active_submenu() != 0) {
        this->create_char_select_slot();
    }
}

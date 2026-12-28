#include "pso/render/ColorLineList.h"
#include "pso/ui/charcreate/TChCrEffWall.h"
#include "pso/ui/UISprite.h"
#include "pso/render/render_util.h"

#include "pso/ui/window/TWindowCtrlMain.h"

#include "types.h"
#include "pso/system/NinjaTypes.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/render/ScreenSpriteDraw.h"
#include "ArrayCount.h"

const char *TChCrEffWall::name = "TChCrEffWall";
extern const NJS_POINT2 creation_effwall_sprite_position_table[6] = {
    { 0.0f, 0.0f }, { 0.0f, 256.0f }, { 256.0f, 0.0f }, { 256.0f, 128.0f }, { 256.0f, 256.0f }, { 256.0f, 384.0f },
};
extern const NJS_POINT2 creation_effwall_sprite_size_table[2] = {
    { 384.0f, 0.0f },
    { 384.0f, 256.0f },
};

NJS_COLOR chcr_eff_wall_gradient_table[4] = {
    0x00000000,
    0xFF181818,
    0xFF181818,
    0x00000000,
};
NJS_POINT2 chcr_eff_wall_left_strip[4] = {
    { 140.0f, 0.0f },
    { 384.0f, 0.0f },
    { 384.0f, 600.0f },
    { 140.0f, 600.0f },
};
NJS_POINT2 chcr_eff_wall_right_strip[4] = {
    { 640.0f, 0.0f },
    { 384.0f, 0.0f },
    { 384.0f, 600.0f },
    { 640.0f, 600.0f },
};
NJS_COLOR chcr_eff_wall_right_gradient_table[4] = {
    0xEC181818,
    0xFF181818,
    0xFF181818,
    0xEC181818,
};

TChCrEffWall *create_TChCrEffWall(TObject *parent) {
    return new TChCrEffWall(parent);
}

TChCrEffWall::TChCrEffWall(TObject *object) : TObject(object) {
    m_name = name;
}

TChCrEffWall::~TChCrEffWall() {}

void TChCrEffWall::render() {
    NJS_POINT2COL args;
    s32 i;
    set_depth_buffer_settings_1();
    for (i = 0; i < ARRAY_COUNT(creation_effwall_sprite_position_table); i++) {
        draw_default_sprite(i + 10, &creation_effwall_sprite_position_table[i], -9935.0f);
    }
    for (i = 0; i < 2; i++) {
        draw_default_sprite(i + 10, &creation_effwall_sprite_size_table[i], -9935.0f);
    }
    TCameraCtrl::restore_full_screen_view();
    args.col = chcr_eff_wall_gradient_table;
    args.tex = 0;
    args.num = 4;
    args.p = chcr_eff_wall_left_strip;
    draw_strip_swap_color(&args, 4, 6, -9934.0f);
    args.col = chcr_eff_wall_right_gradient_table;
    args.p = chcr_eff_wall_right_strip;
    draw_strip_swap_color(&args, 4, 6, -9934.0f);
    TCameraCtrl::restore_saved_view();
    restore_saved_depth_alpha_state();
}

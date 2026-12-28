#include "types.h"
#include "pso/system/scene/TAdEndPlayer.h"
#include "pso/ui/frontend/TAdEndText.h"
#include "pso/system/vector.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/TObjEndingPlayer.h"
#include "pso/item/TItemData.h"
#include "pso/system/scene/EndingSceneTables.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/TLevelSelect.h"
#include "AngleUnits.h"
#include "pso/system/Difficulty.h"
#include "pso/item/ItemType.h"
#include "pso/system/scene/TEnding.h"

const Vec ending_player_positions_hunter[12] = {
    { 7.0f, -7.27548f, -25.0f }, { -2000.0f, 0.0f, 0.0f },  { 8.4f, -8.3f, -21.0f }, { 12.0f, -23.6f, -36.0f },
    { -2000.0f, 0.0f, 0.0f },    { 22.8f, -25.2f, -56.0f }, { 9.7f, -6.8f, -32.5f }, { 13.2f, -25.8f, -47.0f },
    { -2000.0f, 0.0f, 0.0f },    { -2000.0f, 0.0f, 0.0f },  { 2.8f, -8.6f, -6.0f },  { 18.4f, -28.2f, -60.0f },
};
const EndingPlayerAngle ending_player_angles_hunter[12] = {
    { 7, 5, 0 },  { 0, 0, 0 },    { 0, -5, 9 }, { 18, -7, 0 }, { 0, 0, 0 },     { 12, -1, -9 },
    { 12, 9, 5 }, { 1, -6, -12 }, { 0, 0, 0 },  { 0, 0, 0 },   { -10, -2, -6 }, { 2, -17, -15 },
};

const Vec ending_player_positions_ranger[12] = {
    { 7.0f, -7.27548f, -25.0f }, { -2000.0f, 0.0f, 0.0f },  { 8.4f, -8.3f, -21.0f }, { 12.0f, -23.6f, -36.0f },
    { -2000.0f, 0.0f, 0.0f },    { 24.8f, -26.4f, -56.0f }, { 9.7f, -6.8f, -32.5f }, { 13.2f, -25.8f, -47.0f },
    { -2000.0f, 0.0f, 0.0f },    { -2000.0f, 0.0f, 0.0f },  { 2.8f, -8.6f, -6.0f },  { 18.4f, -28.2f, -60.0f },
};
const EndingPlayerAngle ending_player_angles_ranger[12] = {
    { 8, -15, 0 }, { 0, 0, 0 }, { 0, 2, 0 },    { 3, 0, 1 },        { 0, 0, 0 },  { -15, -43, 11 },
    { -5, -9, 5 }, { 0, 0, 0 }, { 9, 128, -8 }, { -11, -170, -19 }, { 0, -4, 0 }, { 0, -5, 0 },
};

const Vec ending_player_positions_force[12] = {
    { 7.0f, -7.27548f, -25.0f }, { -2000.0f, 0.0f, 0.0f },  { 8.4f, -8.3f, -21.0f }, { 12.0f, -23.6f, -36.0f },
    { -2000.0f, 0.0f, 0.0f },    { 22.8f, -25.2f, -56.0f }, { 9.7f, -6.8f, -32.5f }, { 13.2f, -25.8f, -47.0f },
    { -2000.0f, 0.0f, 0.0f },    { -2000.0f, 0.0f, 0.0f },  { 8.0f, -8.6f, -28.5f }, { 18.4f, -28.2f, -60.0f },
};
const EndingPlayerAngle ending_player_angles_force[12] = {
    { 7, -17, 0 }, { 0, 0, 0 },  { 0, 12, 0 }, { 16, -6, 0 }, { 0, 0, 0 },   { 0, -13, 0 },
    { 8, -8, 2 },  { -5, 9, 8 }, { 0, 0, 0 },  { 0, 0, 0 },   { -3, -9, 0 }, { 1, -13, -12 },
};

const EndingLightColor player_light_color_argb_table[21] = {
    { 255, 250, 245, 255 }, { 255, 255, 255, 255 }, { 255, 255, 180, 100 }, { 255, 150, 240, 230 },
    { 255, 255, 255, 255 }, { 255, 190, 175, 150 }, { 255, 180, 230, 240 }, { 255, 255, 150, 103 },
    { 255, 255, 255, 255 }, { 255, 255, 255, 255 }, { 255, 180, 200, 180 }, { 255, 220, 230, 255 },
};

const Vec player_light_direction_color_table[12] = {
    { -0.235111f, 0.493468f, 0.837384f }, { -0.235111f, 0.493468f, 0.837384f }, { -0.007547f, 0.051515f, 0.998644f },
    { -0.087003f, 0.193907f, 0.977154f }, { -0.235111f, 0.493468f, 0.837384f }, { -0.017669f, 0.579824f, 0.81455f },
    { -0.01638f, 0.079103f, 0.996732f },  { -0.226251f, 0.087892f, 0.970095f }, { -0.235111f, 0.493468f, 0.837384f },
    { -0.235111f, 0.493468f, 0.837384f }, { -0.029589f, 0.125681f, 0.991629f }, { -0.033862f, 0.483642f, 0.874611f },
};

__declspec(section ".rodata") Vec ending_player_start_position = { -2000.0f, 0.0f, 0.0f };
__declspec(section ".rodata") Vec ending_camera_position = { 0.0f, 0.0f, 71.593f };
__declspec(section ".rodata") Vec ending_camera_direction = { 0.0f, 0.0f, -1.0f };

TObjEndingPlayer *ending_player;
s8 player_light_index;
player_class_type ending_player_class_type;

TAdEndPlayer::TAdEndPlayer(TObject *parent) : TObject(parent) {
    TItemData item;

    player_light_index = 0;
    Vec position = ending_player_start_position;
    ending_player = TObjEndingPlayer::create(TAdSinglePlyChrSelectGC::get_char_index(0xFFFF));
    ending_player->set_position_from(&position);
    item.init();
    item.data1.data_u8[0] = ITEM_TYPE_MAG;
    item.data1.data_u8[1] = 0;
}

TAdEndPlayer::~TAdEndPlayer() {}

void TAdEndPlayer::run_task() {
    set_camera();
    publish_light();
}

void TAdEndPlayer::render() {}

void TAdEndPlayer::set_picture(s32 picture) {
    if (game_difficulty_selection != DIFFICULTY_ULTIMATE && !is_secret_ending_active()) {
        player_class_type class_type;

        player_light_index = (s8)picture;
        class_type = ending_player->get_class_type();
        ending_player_class_type = class_type;
        pose_player(class_type, (s8)picture);
    }
}

void TAdEndPlayer::set_camera() {
    CameraParams camera;
    Vec position = ending_camera_position;
    Vec direction = ending_camera_direction;

    activate_camera_mode(CAMERA_MODE_FIXED);
    VecCopy(&camera.position, &position);
    VecCopy(&camera.target, &direction);
    camera.fov = 0x1693;

    set_active_camera_pose_from_params(&camera);
}

void TAdEndPlayer::publish_light() {
    NJS_ARGB c;

    c.a = player_light_color_argb_table[player_light_index].a / 255.0f;
    c.r = player_light_color_argb_table[player_light_index].r / 255.0f;
    c.g = player_light_color_argb_table[player_light_index].g / 255.0f;
    c.b = player_light_color_argb_table[player_light_index].b / 255.0f;

    publish_light_direction_color(0, &player_light_direction_color_table[player_light_index], &c);
}

player_class_type TObjPlayer::get_class_type() {
    s32 flags = this->appearance.classFlags;
    player_class_type class_type = CLASS_TYPE_HUNTER;

    if (flags & CLASS_FLAG_HUNTER) {
        class_type = CLASS_TYPE_HUNTER;
    }
    if (flags & CLASS_FLAG_RANGER) {
        class_type = CLASS_TYPE_RANGER;
    }
    if (flags & CLASS_FLAG_FORCE) {
        return CLASS_TYPE_FORCE;
    }
    return class_type;
}

void TAdEndPlayer::pose_player(player_class_type class_type, s8 picture) {
    switch (class_type) {
    case CLASS_TYPE_HUNTER: {
        ending_player->set_position_from(&ending_player_positions_hunter[picture]);
        ending_player->rotation.y = DEGREES_TO_ANGLE * (f32)ending_player_angles_hunter[picture].y;
        ending_player->set_animation_from_data(picture);
        break;
    }
    case CLASS_TYPE_RANGER: {
        ending_player->set_position_from(&ending_player_positions_ranger[picture]);
        ending_player->rotation.y = DEGREES_TO_ANGLE * (f32)ending_player_angles_ranger[picture].y;
        ending_player->set_animation_from_data(picture);
        break;
    }
    case CLASS_TYPE_FORCE: {
        ending_player->set_position_from(&ending_player_positions_force[picture]);
        ending_player->rotation.y = DEGREES_TO_ANGLE * (f32)ending_player_angles_force[picture].y;
        ending_player->set_animation_from_data(picture);
        break;
    }
    }
}

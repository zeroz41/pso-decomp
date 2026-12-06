#include "pso/object/ending/TObjOnlineEnding.h"
#include "pso/object/ending/TObjOnlineEndingHexLine.h"
#include "pso/object/ending/TObjOnlineEndingHexMove.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/map/FloorArea.h"
#include <ginja/TextureState.h>
#include "pso/object/base/TObjMotion.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/player/PlayerCommands.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/system/BmlAccessors.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/audio/MusicControl.h"
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/frontend/TAdSubPlyItemGC.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowChallengeResult.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/ChallengeRank.h"
#include "pso/ui/font/MenuFontGlyphs.h"
#include "pso/network/TLobby.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include "types.h"
#include <string.h>
#include "pso/ui/MenuText.h"
#include "AngleUnits.h"
#include "ArrayCount.h"

__declspec(section ".data") const char *onlineending_dat_model_names[2] = {
    "ending_blue_oya.nj",
    NULL,
};
const char *onlineending_dat_motion_names[26] = {
    "ed_A_a_body.njm",     "ed_A_b_body.njm",
    "ed_B_a_body.njm",     "ed_B_b_body.njm",
    "ed_C_a_body.njm",     "ed_C_b_body.njm",
    "ed_D_a_body.njm",     "ed_D_b_body.njm",
    "ed_E_a_body.njm",     "ed_E_b_body.njm",
    "ed_F_a_body.njm",     "ed_F_b_body.njm",
    "ed_G_a_body.njm",     "ed_G_b_body.njm",
    "ed_H_a_body.njm",     "ed_H_b_body.njm",
    "ed_I_a_body.njm",     "ed_I_b_body.njm",
    "ed_J_a_body.njm",     "ed_J_b_body.njm",
    "ed_K_a_body.njm",     "ed_K_b_body.njm",
    "ed_L_a_body.njm",     "ed_L_b_body.njm",
    "ending_blue_oya.njm", NULL,
};
// onlineending_dat_resource_descriptor, named after its archive.
BmlResourceDescriptor onlineending_dat_resource_descriptor = {
    "onlineending_dat.bml", onlineending_dat_model_names, onlineending_dat_motion_names, 1, 25,
};

OnlineEndingPlayerPlacement online_ending_player_placements[48] = {
    { { -18.8999996f, -8.0f, -9.0f }, 9466, 1.25f },
    { { 5.8499999f, -8.0f, -9.0f }, 0, 1.25f },
    { { -5.8499999f, -13.0f, -9.0f }, 1815, 1.25f },
    { { 19.3500004f, -13.0f, -9.0f }, 11026, 1.25f },
    { { -18.0f, -6.0f, -10.0f }, 84815, 1.25f },
    { { 6.75f, -6.0f, -10.0f }, 33602, 1.25f },
    { { -6.29999971f, -10.5f, -10.0f }, -4276, 1.25f },
    { { 19.7999992f, -11.0f, -10.0f }, -13142, 1.25f },
    { { -18.4499989f, -6.5f, -8.9999752f }, 5694, 1.20000005f },
    { { 6.29999971f, -6.5f, -8.9999752f }, -5841, 1.20000005f },
    { { -5.8499999f, -12.0f, -5.4999752f }, 3233, 1.20000005f },
    { { 16.1999989f, -13.5f, -5.4999752f }, -2503, 1.20000005f },
    { { -18.0f, -7.5f, -8.5f }, 771, 1.25f },
    { { 5.8499999f, -7.5f, -8.5f }, -8093, 1.25f },
    { { -6.75f, -14.0f, -10.5f }, -13246, 1.25f },
    { { 19.3500004f, -14.0f, -10.5f }, 7092, 1.25f },
    { { -19.3500004f, -7.0f, -9.0f }, -10537, 1.0f },
    { { 6.75f, -6.5f, -9.0f }, -837, 1.0f },
    { { -4.5f, -14.0f, -9.0f }, 10515, 1.0f },
    { { 18.4499989f, -14.5f, -9.0f }, -5756, 1.0f },
    { { -18.4499989f, -6.0f, -9.0f }, 8135, 1.25f },
    { { 6.29999971f, -5.5f, -9.0f }, 0, 1.25f },
    { { -6.29999971f, -12.0f, -9.0f }, -7301, 1.25f },
    { { 19.7999992f, -11.5f, -9.0f }, 1355, 1.25f },
    { { -18.4499989f, -5.5f, -10.0f }, -12516, 1.25f },
    { { 6.75f, -6.0f, -10.0f }, -6675, 1.25f },
    { { -6.75f, -12.0f, -10.0f }, 0, 1.25f },
    { { 18.4499989f, -12.5f, -10.0f }, -10221, 1.25f },
    { { -19.7999992f, -8.0f, -10.0f }, 7822, 1.25f },
    { { 5.8499999f, -7.5f, -10.0f }, -3337, 1.25f },
    { { -7.64999962f, -17.5f, -10.0f }, 13448, 1.25f },
    { { 18.4499989f, -16.5f, -10.0f }, -60920, 1.25f },
    { { -18.8999996f, -8.5f, -9.5f }, 12307, 1.25f },
    { { 5.8499999f, -6.5f, -9.5f }, 5319, 1.25f },
    { { -5.8499999f, -12.0f, -9.5f }, 5006, 1.25f },
    { { 19.3500004f, -13.0f, -9.5f }, -4797, 1.25f },
    { { -17.5762348f, -4.0f, -3.54770803f }, 109, 1.25f },
    { { 5.71477032f, -4.0f, -3.54770803f }, -11104, 1.25f },
    { { -6.27946186f, -12.5f, -3.137012f }, 0, 1.25f },
    { { 16.7950974f, -12.5f, -3.137012f }, -6371, 1.25f },
    { { -19.8624954f, -7.0f, -14.1389103f }, -30037, 1.25f },
    { { 6.29999971f, -7.0f, -14.1389103f }, -8738, 1.25f },
    { { -6.61436462f, -12.5f, -13.6433401f }, -11832, 1.25f },
    { { 20.0431976f, -12.5f, -13.6433401f }, -19660, 1.25f },
    { { -19.0971432f, -3.8311491f, -7.84405184f }, 7281, 1.25f },
    { { 5.81419611f, -3.8311491f, -7.84405184f }, 1365, 1.25f },
    { { -6.31618214f, -12.2981701f, -7.44805622f }, -13835, 1.25f },
    { { 18.3655605f, -12.2981701f, -7.44805622f }, -8556, 1.25f },
};
s32 online_ending_motion_ids[24] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23,
};
s32 online_ending_seat_slots[4] = { 2, 1, 0, 3 };
s32 online_ending_motion_variants[4] = { 1, 0, 0, 1 };
Vec online_ending_scene_origin = { 20000.0f, 0.0f, 0.0f };
NJS_POINT2 online_ending_quad_vertices[4] = {
    { 256.0f, 0.0f },
    { 384.0f, 0.0f },
    { 128.0f, 0.0f },
    { 514.0f, 0.0f },
};

const char *online_ending_class_name = "TObjOnlineEnding";
// The camera position and target run_task gives the ending scene.
static const Vec online_ending_camera_eye = { 20000.0f, 0.0f, 0.0f };
static const Vec online_ending_camera_target = { 20000.0f, 0.0f, -100.0f };
f32 online_ending_scene_scale = 0.88f;
f32 online_ending_quad_y_offset = -24.0f;
f32 online_ending_scene_z_offset;
BmlResource *online_ending_resource;
s8 online_ending_scene_translation_initialized;
s8 online_ending_quad_vertices_initialized;

void load_online_ending_resource() {
    if (online_ending_resource == NULL) {
        online_ending_resource = new BmlResource(5, &onlineending_dat_resource_descriptor, NULL, NULL, NULL);
        if (online_ending_resource == NULL) {
            return;
        }
    }
}

void TBoss4DarkFalz::free_global_instance() {
    if (online_ending_resource != NULL) {
        delete online_ending_resource;
        online_ending_resource = NULL;
    }
}

TObjOnlineEnding *TObjOnlineEnding::create(TObject *parent) {
    return new TObjOnlineEnding(parent);
}

#pragma push
#pragma opt_common_subs off

TObjOnlineEnding::TObjOnlineEnding(TObject *parent) : TObjBase(parent) {
    s32 i;
    TObjPlayer *player;
    OnlineEndingPlayer *entry;

    m_name = online_ending_class_name;
    ending_area = get_current_floor_area();
    ending_variant = 0;
    TObject *object = this;
    switch (ending_area) {
    case AREA_DARK_FALZ:
        ending_variant = 0;
        break;
    case AREA_OLGA_FLOW:
        ending_variant = 1;
        break;
    default:
        object->queue_destruction();
        return;
    }
    scene_model = get_bml_model(online_ending_resource, 0);
    scene_textures = get_bml_texlist(online_ending_resource, 0);
    scene_motion = get_bml_motion(online_ending_resource, 24);
    player_count = 0;
    for (i = 0; i < ARRAY_COUNT(players); i++) {
        players[i].active = 0;
        players[i].name[0] = 0;
    }
    for (i = 0; i < 4; i++) {
        player = get_player_by_client_id(i);
        if (player != NULL && ending_area == player->get_area()) {
            s32 class_type;
            entry = &players[player_count];
            entry->active = 1;
            entry->id = i;
            strncpy(entry->name, player->appearance.name, sizeof(player->appearance.name));
            class_type = player->appearance.classId;
            {
                OnlineEndingPlayerPlacement *placement =
                    &online_ending_player_placements[online_ending_seat_slots[player_count] + class_type * 4];
                entry->position = &placement->position;
                entry->yaw = placement->yaw;
                entry->scale = placement->scale;
            }
            entry->motion =
                get_bml_motion(online_ending_resource,
                               online_ending_motion_ids[online_ending_motion_variants[player_count] + class_type * 2]);
            player_count++;
        }
    }
    scene_frame = -0.3f;
    restore_player_cameras();
    switch (ending_variant) {
    case 0:
        play_area_music((char *)"ENDING_LOOP.adx");
        break;
    default:
    case 1:
        play_area_music((char *)"CUBE_ENDING_LOOP.adx");
        break;
    }
    reset_hex_line_params();
    TObjOnlineEndingHexMove::create(this);
    create_result_window();
    elapsed_frames = 0;
    scene_state = ONLINE_ENDING_START;
}

#pragma pop

TObjOnlineEnding::~TObjOnlineEnding() {
    close_window();
    restore_player_cameras();
}

void TObjOnlineEnding::run_task() {
    s32 i;
    for (i = 0; i < player_count; i++) {
        if (players[i].active != 0 && get_player_by_client_id(players[i].id) == NULL) {
            players[i].active = 0;
        }
    }
    switch (scene_state) {
    case ONLINE_ENDING_START:
        scene_state = ONLINE_ENDING_SET_CAMERA;
        break;
    case ONLINE_ENDING_SET_CAMERA: {
        activate_camera_mode(CAMERA_MODE_FIXED);
        Vec eye = online_ending_camera_eye;
        Vec target = online_ending_camera_target;
        CameraParams cam;
        VecCopy(&cam.position, &eye);
        VecCopy(&cam.target, &target);
        cam.fov = ANGLE_DEGREES(36);
        set_active_camera_pose_from_params(&cam);
        scene_state = ONLINE_ENDING_PLAY;
        break;
    }
    default:
        if ((scene_frame += 0.3f) >= 17.0f) {
            scene_frame = 17.0f;
        }
        if (++elapsed_frames >= 450) {
            queue_destruction();
        }
        break;
    }
}

void TObjOnlineEnding::render() {
    s32 i;
    OnlineEndingPlayer *entry;
    if (online_ending_scene_translation_initialized == 0) {
        online_ending_scene_origin.z = -100.0f + online_ending_scene_z_offset;
        online_ending_scene_translation_initialized = 1;
    }
    begin_effect_render();
    push_matrix();
    post_translate_matrix(&online_ending_scene_origin.x);
    scale_matrix(0, online_ending_scene_scale, 1.0f, 1.0f);
    set_texture_list(scene_textures);
    draw_model_motion(scene_model, scene_motion, scene_frame);
    pop_matrix();
    for (i = 0; i < player_count; i++) {
        entry = &players[i];
        if (entry->active != 0) {
            if (online_ending_quad_vertices_initialized == 0) {
                online_ending_quad_vertices[0].y = 63.0f + online_ending_quad_y_offset;
                online_ending_quad_vertices[1].y = 343.0f + online_ending_quad_y_offset;
                online_ending_quad_vertices[2].y = 343.0f + online_ending_quad_y_offset;
                online_ending_quad_vertices[3].y = 63.0f + online_ending_quad_y_offset;
                online_ending_quad_vertices_initialized = 1;
            }
            {
                char *name = entry->name;
                u32 width = calc_text_width(name);
                NJS_POINT2 pos = online_ending_quad_vertices[i];
                pos.x -= static_cast<f32>(width >> 1);
                draw_menu_text_scaled(pos.x, pos.y, 0.1f, name, -1);
            }
            push_matrix();
            post_translate_matrix(&online_ending_scene_origin.x);
            post_translate_matrix(&entry->position->x);
            rotate_matrix_y(0, entry->yaw);
            scale_matrix(0, entry->scale, entry->scale, entry->scale);
            TObjPlayer::draw_player_model_by_client(entry->id, entry->motion, 0.0f, 1.0f);
            pop_matrix();
        }
    }
    end_effect_render();
}

void TObjOnlineEnding::create_result_window() {
    result_window = NULL;
    if (is_challenge_mode()) {
        if (current_challenge_stage() == challenge_set_stage_count(RECORD_SET_CURRENT) - 1) {
            result_window = new TWindowChallengeResult(reinterpret_cast<const char *>(get_lobby_name()),
                                                       get_challenge_total_time(), get_card_window_value());
        }
    }
}

void TObjOnlineEnding::close_window() {
    if (result_window != NULL) {
        result_window->close();
        result_window = NULL;
    }
}

ActorBodyHit *TObjOnlineEnding::get_attack_entry(int index) {
    return &player_unique_pair_entries[index];
}

int TObjOnlineEnding::get_instance() {
    return player_unique_pair_entry_count;
}

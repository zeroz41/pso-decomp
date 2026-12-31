#include "pso/system/BmlAccessors.h"
#include "pso/render/GinjaMaterialTextureSlot.h"
#include "pso/render/GinjaTexture.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/warp/TObjAreaWarp.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/object/warp/TObjWarpJung.h"
#include "pso/object/warp/TObjWarpJungMain.h"
#include "pso/object/door/TObjDoorJung.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include <ginja/TextureState.h>
#include "pso/system/NinjaTypes.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/GinjaModel.h>
#include "pso/render/GinjaUvScroll.h"
#include <ginja/MatrixStack.h>
#include <ginja/ModelDrawContext.h>
#include "pso/object/base/TObjAction.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/task/TObject.h"
#include "pso/object/warp/TObjWarpBase.h"
#include <dolphin/base/PPCArch.h>
#include "pso/ui/frontend/TAdVIConfigGC.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/system/GameModeQueries.h"
#include "pso/ui/window/TWindowCondition.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "ArrayCount.h"
#include "pso/system/TextGroup.h"

const char *bm_obj_warp_jung_model_names[3] = { "fe_obj_warp_dodai.gj", "fe_obj_warp_jogo_light.gj", NULL };
const char *bm_obj_warp_jung_motion_names[2] = { "fe_obj_warp_jogo_light.njm", NULL };
BmlResourceDescriptor jungle_warp_beam_resource_descriptor = {
    "bm_obj_warp_jung.bml", bm_obj_warp_jung_model_names, bm_obj_warp_jung_motion_names, 2, 1,
};
const char *warp_jung_name = "TObjWarpJung";
const char *warp_jung_main_name = "TObjWarpJungMain";
// Text ids (TEXT_GROUP_FLOOR_NAMES) of the three menu entries, and the area each one warps to.
s32 jungle_warp_destination_text_ids[3] = { 0x16, 0x18, 0x19 };
s32 jungle_warp_destination_ids[3] = { 6, 8, 9 };

// The beam archive and what load_resources picks out of it.
BmlResource *TObjWarpJungModel::model_archive;
NJS_MOTION *TObjWarpJungModel::beam_motion;
NJS_TEXLIST *TObjWarpJungModel::texture_list;
s32 TObjWarpJungModel::last_scroll_tick;
GinjaModel *TObjWarpJungModel::beam_uv_model;
s32 TObjWarpJungModel::beam_red_tex_entry;
s32 TObjWarpJungModel::beam_blue_tex_entry;
s32 TObjWarpJungModel::nakalight_tex_entry;
GinjaModel *TObjWarpJungModel::beam_models[6];

void TObjWarpJungMain::debug_print_area_num() {}

void TObjWarpJungModel::load_resources() {
    NJS_OBJECT *root;
    BmlResource *resource = new BmlResource(5, &jungle_warp_beam_resource_descriptor, 0, 0, NULL);
    model_archive = resource;
    beam_motion = get_bml_motion(resource, 0);
    texture_list = get_bml_texlist(model_archive, 0);
    root = (get_bml_model(model_archive, 1))->child;
    beam_models[0] = root->child->ginja_model;
    beam_models[1] = root->child->sibling->ginja_model;
    beam_models[2] = root->child->sibling->sibling->ginja_model;
    beam_models[3] = root->child->sibling->sibling->sibling->ginja_model;
    beam_models[4] = root->child->sibling->sibling->sibling->sibling->ginja_model;
    beam_models[5] = root->sibling->ginja_model;
    beam_uv_model = root->sibling->sibling->sibling->ginja_model;
    last_scroll_tick = 0;
    beam_red_tex_entry = find_texture_entry_by_name(texture_list, "ts064_beam_aka");
    beam_blue_tex_entry = find_texture_entry_by_name(texture_list, "ts064_beam_ao");
    nakalight_tex_entry = find_texture_entry_by_name(texture_list, "ts032_warp_nakalight");
}

void TObjWarpJungModel::free_resources() {
    s32 i;
    delete model_archive;
    model_archive = NULL;
    beam_motion = NULL;
    texture_list = NULL;
    for (i = 0; i < ARRAY_COUNT(beam_models); i++) {
        beam_models[i] = NULL;
    }
}

s32 TObjWarpJung::update_warp_display() {
    if (actor_frame_tick != TObjWarpJungModel::last_scroll_tick) {
        TObjWarpJungModel::last_scroll_tick = actor_frame_tick;
        if (TObjWarpJungModel::nakalight_tex_entry >= 0) {
            scroll_ginja_mesh_uvs(TObjWarpJungModel::beam_uv_model, 0, 5, TObjWarpJungModel::nakalight_tex_entry, 1);
            return 1;
        }
    }
    return 0;
}

s32 TObjWarpJung::set_beam_texture(s32 color) {
    s32 i;
    switch (color) {
    case WARP_JUNG_BEAM_RED:
        if (TObjWarpJungModel::beam_red_tex_entry >= 0) {
            for (i = 0; i < ARRAY_COUNT(TObjWarpJungModel::beam_models); i++) {
                set_ginja_model_texture_slot(TObjWarpJungModel::beam_models[i],
                                             TObjWarpJungModel::beam_red_tex_entry & 0xFFFF);
            }
        }
        break;
    case WARP_JUNG_BEAM_BLUE:
        if (TObjWarpJungModel::beam_blue_tex_entry >= 0) {
            for (i = 0; i < ARRAY_COUNT(TObjWarpJungModel::beam_models); i++) {
                set_ginja_model_texture_slot(TObjWarpJungModel::beam_models[i],
                                             TObjWarpJungModel::beam_blue_tex_entry & 0xFFFF);
            }
        }
        break;
    }
    return 1;
}

void TObjWarpJung::render_warp(s32 model_index) {
    draw_ginja_object(get_bml_model(TObjWarpJungModel::model_archive, model_index));
}

void TObjWarpJung::render_warp_effect(s32 model_index, s32 frame) {
    draw_ginja_model_with_motion(get_bml_model(TObjWarpJungModel::model_archive, model_index),
                                 TObjWarpJungModel::beam_motion, (f32)frame);
}

void TObjWarpJung::set_global_render_param() {
    set_texture_list(TObjWarpJungModel::texture_list);
}

f32 TObjWarpJung::get_beam_motion_frame_count() {
    return (f32)TObjWarpJungModel::beam_motion->nbFrame;
}

TObjWarpJung::TObjWarpJung(TObject *parent, ObjectSetData *set_data) : TObjAreaWarp(parent, set_data) {
    m_name = warp_jung_name;
    beam_frame = 0.0f;
    set_params[2] = fabs_float(set_params[2] % WARP_JUNG_BEAM_COLOR_COUNT);
    if (get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE && set_params[2] == WARP_JUNG_BEAM_BLUE) {
        this->queue_destruction();
        return;
    }
    warp_range = 15.0f;
    if (is_split_screen_active() == 1) {
        party_check = new WarpPartyCheck(&position, 20.0f);
    } else {
        party_check = NULL;
    }
}

TObjWarpJung::~TObjWarpJung() {}

void TObjWarpJung::run_task() {
    beam_frame += 4.0f;
    if (beam_frame > (TObjWarpJungModel::beam_motion->nbFrame - 1)) {
        beam_frame = 0.0f;
    }
    handle_area_selection();
}

void TObjWarpJung::confirm_area_transfer(TObjPlayer *player) {
    TObjAreaWarp::confirm_area_transfer(player);
}

void TObjWarpJung::render() {
    if (update_object_view_visibility(550.0f, 40.0f) != 0) {
        if (update_warp_display() != 0) {
            PPCSync();
        }
        switch (set_params[2]) {
        case WARP_JUNG_BEAM_RED:
            set_beam_texture(WARP_JUNG_BEAM_RED);
            break;
        case WARP_JUNG_BEAM_BLUE:
            set_beam_texture(WARP_JUNG_BEAM_BLUE);
            break;
        }
        set_global_render_param();
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        render_warp(0);
        begin_effect_render();
        render_warp_effect(1, (s32)beam_frame);
        end_effect_render();
        pop_matrix();
    }
}

TObjBase *TObjWarpJung::create(ObjectSetData *set_data) {
    return new TObjWarpJung(tl_05, set_data);
}

TObjWarpJungMain::TObjWarpJungMain(TObject *parent, ObjectSetData *set_data) : TObjAreaWarp(parent, set_data) {
    m_name = warp_jung_main_name;
    beam_frame = 0.0f;
    set_params[2] = fabs_float(set_params[2] % WARP_JUNG_BEAM_COLOR_COUNT);
    if (get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE && set_params[2] == WARP_JUNG_BEAM_RED) {
        this->queue_destruction();
        return;
    }
    warp_range = 15.0f;
    if (is_split_screen_active() == 1) {
        party_check = new WarpPartyCheck(&position, 20.0f);
    } else {
        party_check = NULL;
    }
}

TObjWarpJungMain::~TObjWarpJungMain() {}

void TObjWarpJungMain::run_task() {
    beam_frame += 4.0f;
    if (beam_frame > (TObjWarpJungModel::beam_motion->nbFrame - 1)) {
        beam_frame = 0.0f;
    }
    handle_area_selection();
}

// Opens the three-entry destination menu for the player with this client id.
void TObjWarpJungMain::open_confirm_window(s32 client_id) {
    s32 i;
    if (menu_window == NULL) {
        menu_window = create_window_menu(get_window_layout_position(50), 3, client_id);
        for (i = 0; i < ARRAY_COUNT(jungle_warp_destination_text_ids); i++) {
            menu_window->add_text_entry(
                get_localized_text_entry(TEXT_GROUP_FLOOR_NAMES, jungle_warp_destination_text_ids[i]), 0xE, i);
        }
        menu_window->calc_window_size();
        menu_window->align_menu_entry_positions();
        menu_window->set_cursor_ignores_main_stick();
        menu_window->set_loss_flag();
        disable_chat_dpad_shortcuts();
        user_client_id = client_id;
    }
}

void TObjWarpJungMain::close_menu() {
    TObjWarpBase::close_menu();
    TWindowCtrl::enable_chat_dpad_shortcuts();
}

void TObjWarpJungMain::confirm_area_transfer(TObjPlayer *player) {
    TObjAreaWarp::confirm_area_transfer(player);
}

// Returns 1 once the destination menu is decided, with dest_floor set to the chosen area.
s32 TObjWarpJungMain::is_choice_confirmed_by(s32) {
    if (menu_window != NULL && menu_window->is_decided()) {
        dest_floor = jungle_warp_destination_ids[menu_window->get_selected_value()];
        return 1;
    }
    return 0;
}

// The texture entry names TObjWarpJungModel::load_resources looks up.

void TObjWarpJungMain::render() {
    s32 i;
    if (update_object_view_visibility(550.0f, 40.0f) != 0) {
        if (actor_frame_tick != TObjWarpJungModel::last_scroll_tick) {
            TObjWarpJungModel::last_scroll_tick = actor_frame_tick;
            if (TObjWarpJungModel::nakalight_tex_entry >= 0) {
                scroll_ginja_mesh_uvs(TObjWarpJungModel::beam_uv_model, 0, 5, TObjWarpJungModel::nakalight_tex_entry,
                                      1);
            }
            PPCSync();
        }
        switch (set_params[2]) {
        case WARP_JUNG_BEAM_RED:
            if (TObjWarpJungModel::beam_red_tex_entry >= 0) {
                for (i = 0; i < ARRAY_COUNT(TObjWarpJungModel::beam_models); i++) {
                    set_ginja_model_texture_slot(TObjWarpJungModel::beam_models[i],
                                                 TObjWarpJungModel::beam_red_tex_entry & 0xFFFF);
                }
            }
            break;
        case WARP_JUNG_BEAM_BLUE:
            if (TObjWarpJungModel::beam_blue_tex_entry >= 0) {
                for (i = 0; i < ARRAY_COUNT(TObjWarpJungModel::beam_models); i++) {
                    set_ginja_model_texture_slot(TObjWarpJungModel::beam_models[i],
                                                 TObjWarpJungModel::beam_blue_tex_entry & 0xFFFF);
                }
            }
            break;
        }
        set_texture_list(TObjWarpJungModel::texture_list);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, rotation.y);
        draw_ginja_object(get_bml_model(TObjWarpJungModel::model_archive, 0));
        begin_effect_render();
        draw_ginja_model_with_motion(get_bml_model(TObjWarpJungModel::model_archive, 1), TObjWarpJungModel::beam_motion,
                                     beam_frame);
        end_effect_render();
        pop_matrix();
    }
}

TObjBase *TObjWarpJungMain::create(ObjectSetData *set_data) {
    return new TObjWarpJungMain(tl_05, set_data);
}

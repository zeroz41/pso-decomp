#include "pso/system/BmlAccessors.h"
#include "pso/map/Episode.h"
#include "pso/ui/frontend/TAdVIConfigGC.h"
#include "pso/system/BmlResource.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/system/NinjaTypes.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/ModelDrawContext.h>
#include "pso/object/city/CityTraffic.h"
#include "types.h"
#include "pso/system/BmlResourceLoader.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/system/task/TMainTask.h"

#include "pso/object/warp/TObjMapWarp.h"

#include "pso/object/warp/TObjAreaWarp.h"

#include "pso/ui/window/TWindowMenu.h"

#include "pso/ui/window/TWindowSubComCardList.h"

#include "pso/object/warp/TObjCityAreaWarp.h"

#include "pso/object/warp/TObjCityMainWarp.h"

#include "pso/object/warp/TObjCityMapWarp.h"

#include "pso/object/warp/TObjLaboMapWarp.h"

#include "pso/effect/particle/TParticleCtrl.h"

#include "pso/boss/darkfalz/TBoss4DarkFalz.h"

#include "pso/network/TLobby.h"

#include "pso/ui/window/TWindowCtrl.h"

#include "pso/ui/window/TWindowSubComCard.h"

#include "pso/ui/window/TWindowSubTradeMain.h"

#include "pso/npc/TObjNpcEnemy.h"

#include "pso/ui/frontend/TAdChrSelASlotGC.h"

#include "pso/object/warp/TObjCityMainWarpChallenge.h"

#include "pso/player/TObjPlayer.h"

#include "pso/map/FloorMapSelection.h"

#include "pso/map/FloorArea.h"

#include "pso/render/NinjaUtil.h"
#include <ginja/MatrixStack.h>
#include "pso/system/SoundEffect.h"
#include "pso/ui/window/WindowLayout.h"

#include "pso/player/PlayerCommands.h"

#include "pso/object/base/TObjActionHelpers.h"

#include <ginja/DebugFont.h>

#include <ginja/MatrixStack.h>

#include <ginja/TextureState.h>

#include "pso/object/warp/TObjWarpBase.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/system/GameModeQueries.h"
#include "pso/network/client_id.h"
#include "pso/player/PlayerSlots.h"
#include "pso/system/scene/OnlineLobbyScene.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/ui/window/TWindowComCardFollower.h"
#include <ginja/MatrixReflect.h>
#include "ArrayCount.h"
#include "pso/system/TextGroup.h"

#pragma opt_lifetimes off

s32 city_main_warp_enabled_destinations;

s32 city_main_warp_visible_destination_mask;

BmlResource *labo_map_warp_resource_bundle;

const char *bm_obj_warp_labo_model_names[3] = {
    "warp_citybeam.gj",
    "warp_obj01.gj",
    NULL,
};

const char *bm_obj_warp_labo_motion_names[2] = {
    "warp_citybeam.njm",
    NULL,
};

BmlResourceDescriptor bm_obj_warp_labo_resource_descriptor = {
    "bm_obj_warp_labo.bml", bm_obj_warp_labo_model_names, bm_obj_warp_labo_motion_names, 2, 1,
};

// Text ids (TEXT_GROUP_FLOOR_NAMES) of the city warp menu entries, per episode. The episode 1 tables (these text ids
// and episode1_city_warp_floor_destinations) have 16 entries, but open_confirm_window walks 17 mask bits in both
// episodes: a set bit 16 would read the first entry of the table that follows.
const s32 episode1_city_warp_text_ids[16] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
};

const s32 episode2_city_warp_text_ids[17] = {
    0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21,
};

const s32 episode1_city_warp_floor_destinations[16] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 16, 17,
};

// The episode 2 counterpart of episode1_city_warp_floor_destinations; TObjCityMainWarp::is_choice_confirmed reads it
// when get_episode() != EPISODE_1, indexed by episode2_menu_destinations, which open_confirm_window fills.
const s32 episode2_city_warp_floor_destinations[17] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17,
};

// Text ids (TEXT_GROUP_FLOOR_NAMES) of the map warp destinations (governor, city, Labo), indexed by a
// map_warp_destination (set_params[2] in TObjLaboMapWarp__vt13 and TObjCityMapWarp__vt13).
const s32 map_warp_dest_text_ids[MAP_WARP_DEST_COUNT] = { 0x22, 0x23, 0x10 };

const char *TObjCityMainWarp::class_name = "TObjCityMainWarp";
const char *TObjCityAreaWarp::class_name = "TObjCityAreaWarp";
const char *TObjCityMapWarp::class_name = "TObjCityMapWarp";
const char *TObjLaboMapWarp::class_name = "TObjLaboMapWarp";

TObjPlayer *find_local_city_warp_player(TObjAreaWarp *warp, f32 range) {
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if (player != NULL) {
        s32 current_floor = get_current_floor();
        s32 player_floor = player->get_floor();
        if ((player_floor == current_floor) &&
            (xz_distance_squared(&warp->position, &player->position) < (range * range))) {
            return player;
        }
    }
    return NULL;
}

s32 TObjCityMainWarpChallenge::are_all_players_in_range() {
    s32 r = 1;
    s32 i;
    TObjPlayer *p;
    for (i = 0; i < 4; i++) {
        p = get_player_by_client_id(i);
        if (p != 0) {
            if (p->get_floor() != get_current_floor() ||
                xz_distance_squared(&p->position, &position) > this->warp_range * this->warp_range) {
                r = 0;
            }
        }
    }
    return r;
}

s32 TObjCityMainWarp::get_phase_flag() {
    return ((get_main_phase() - MAIN_PHASE_ONLINE) == 0) ? TLobby::connection_lost : 0;
}

char *get_area_title() {
    return area_title;
}

void TWindowMenu::set_flag70_bit10() {
    this->menu_flags |= 0x10;
}

void TObjCityMainWarp::reset() {
    clear_enabled_main_warps();
    update_main_warp_visible_mask(CITY_MAIN_WARP_SELECT_NORMAL);
}

void TObjCityMainWarp::free_resources() {}

s32 TObjCityMainWarp::get_floor_warp_bit(s32 floor) {
    s32 bit = -1;
    s32 bits[36] = {
        -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
        -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
    };
    if (!is_warp_excluded_area(get_floor_area(floor))) {
        bit = bits[floor];
    }
    return bit;
}

void TObjCityMainWarp::set_active_bit(s32 floor) {
    s32 floor_warp_bit;

    floor_warp_bit = get_floor_warp_bit(floor);
    if (floor_warp_bit >= 0) {
        city_main_warp_enabled_destinations |= 1 << floor_warp_bit;
    }
}

void update_main_warp_visible_mask(s32 select_type) {
    s32 b;
    s32 c;
    s32 a;
    s32 i;
    city_main_warp_visible_destination_mask = city_main_warp_enabled_destinations;
    if (get_episode() == EPISODE_1) {
        city_main_warp_visible_destination_mask |= 1 << CITY_MAIN_WARP_ENTRY_FOREST1;
        if (is_online() || is_split_screen()) {
            a = 23;
            b = 32;
            c = 42;
        } else {
            a = 24;
            b = 33;
            c = 48;
        }
        if (get_story_flag(a) != 0) {
            city_main_warp_visible_destination_mask |= 1 << CITY_MAIN_WARP_ENTRY_CAVE1;
        }
        if (get_story_flag(b) != 0) {
            city_main_warp_visible_destination_mask |= 1 << CITY_MAIN_WARP_ENTRY_MINE1;
        }
        if (get_story_flag(c) != 0) {
            city_main_warp_visible_destination_mask |= 1 << CITY_MAIN_WARP_ENTRY_RUINS1;
        }
        for (i = CITY_MAIN_WARP_ENTRY_DRAGON; i < CITY_MAIN_WARP_ENTRY_COUNT; i++) {
            city_main_warp_visible_destination_mask &= ~(1 << i);
        }
        return;
    }
    switch (select_type) {
    case CITY_MAIN_WARP_SELECT_NORMAL:
        TObjCityMainWarp::update_unlock_flags();
        break;
    case CITY_MAIN_WARP_SELECT_VR:
        TObjCityMainWarp::init_visible_mask();
        break;
    case CITY_MAIN_WARP_SELECT_CTRL_CENTER:
        TObjCityMainWarp::update_warp_flags_from_story();
        break;
    }
    for (i = CITY_MAIN_WARP_ENTRY_GAL_GRYPHON; i < CITY_MAIN_WARP_ENTRY_SEASIDE_NIGHT; i++) {
        city_main_warp_visible_destination_mask &= ~(1 << i);
    }
}

void TObjCityMainWarp::update_unlock_flags() {
    s32 flag2;
    s32 flag3;
    s32 flag;

    city_main_warp_visible_destination_mask |= 1 << CITY_MAIN_WARP_ENTRY_VR_TEMPLE_ALPHA;
    if (is_online() || is_split_screen()) {
        flag = 0x4C;
        flag2 = 0x4F;
        flag3 = 0x52;
    } else {
        flag = 0x4D;
        flag2 = 0x50;
        flag3 = 0x53;
    }
    if (get_story_flag(flag) != 0) {
        city_main_warp_visible_destination_mask |= 1 << CITY_MAIN_WARP_ENTRY_VR_SPACESHIP_ALPHA;
    }
    if (get_story_flag(flag2) != 0) {
        city_main_warp_visible_destination_mask |= 1 << CITY_MAIN_WARP_ENTRY_CENTRAL_CONTROL_AREA;
    }
    if (get_story_flag(flag3) != 0) {
        city_main_warp_visible_destination_mask |= 1 << CITY_MAIN_WARP_ENTRY_SEABED_UPPER;
    }
}

void TObjCityMainWarp::init_visible_mask() {
    s32 flag;
    s32 i;
    city_main_warp_visible_destination_mask |= 1 << CITY_MAIN_WARP_ENTRY_VR_TEMPLE_ALPHA;
    if (is_online() || is_split_screen()) {
        flag = 0x4C;
    } else {
        flag = 0x4D;
    }
    if (get_story_flag(flag) != 0) {
        city_main_warp_visible_destination_mask |= 1 << CITY_MAIN_WARP_ENTRY_VR_SPACESHIP_ALPHA;
    }
    for (i = CITY_MAIN_WARP_ENTRY_CENTRAL_CONTROL_AREA; i < CITY_MAIN_WARP_ENTRY_GAL_GRYPHON; i++) {
        city_main_warp_visible_destination_mask &= ~(1 << i);
    }
    for (i = CITY_MAIN_WARP_ENTRY_SEASIDE_NIGHT; i < CITY_MAIN_WARP_ENTRY_COUNT; i++) {
        city_main_warp_visible_destination_mask &= ~(1 << i);
    }
}

void TObjCityMainWarp::update_warp_flags_from_story() {
    s32 flag2;
    s32 flag;
    s32 i;
    if (is_online() || is_split_screen()) {
        flag = 0x4F;
        flag2 = 0x52;
    } else {
        flag = 0x50;
        flag2 = 0x53;
    }
    if (get_story_flag(flag) != 0) {
        city_main_warp_visible_destination_mask |= 1 << CITY_MAIN_WARP_ENTRY_CENTRAL_CONTROL_AREA;
    }
    if (get_story_flag(flag2) != 0) {
        city_main_warp_visible_destination_mask |= 1 << CITY_MAIN_WARP_ENTRY_SEABED_UPPER;
    }
    for (i = CITY_MAIN_WARP_ENTRY_VR_TEMPLE_ALPHA; i < CITY_MAIN_WARP_ENTRY_CENTRAL_CONTROL_AREA; i++) {
        city_main_warp_visible_destination_mask &= ~(1 << i);
    }
    for (i = CITY_MAIN_WARP_ENTRY_SEASIDE_NIGHT; i < CITY_MAIN_WARP_ENTRY_COUNT; i++) {
        city_main_warp_visible_destination_mask &= ~(1 << i);
    }
}

void TObjCityMainWarp::clear_active_bit(s32 floor) {
    s32 floor_warp_bit;

    floor_warp_bit = get_floor_warp_bit(floor);
    if (floor_warp_bit >= 0) {
        city_main_warp_enabled_destinations &= ~(1 << floor_warp_bit);
    }
}

void clear_enabled_main_warps(void) {
    city_main_warp_enabled_destinations = 0;
}

void unlock_main_warp_destination(s32 id) {
    if (get_episode() == EPISODE_1) {
        TObjCityMainWarp::set_active_bit(id);
        if (id == 8) {
            set_story_flag_or_send_quest_flag(STORY_FLAG_RUINS_REACHED);
        }
    } else {
        switch (id) {
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            TObjCityMainWarp::set_active_bit(id);
            break;
        }
    }
}

TObjCityMainWarp::TObjCityMainWarp(TObject *parent, ObjectSetData *set_data) : TObjAreaWarp(parent, set_data) {
    s32 i;
    s32 j;
    m_name = class_name;
    warp_range = 25.0f;
    frame = 0.0f;
    for (i = 0; i < ARRAY_COUNT(episode1_menu_destinations); i++) {
        episode1_menu_destinations[i] = 0;
    }
    for (j = 0; j < ARRAY_COUNT(episode2_menu_destinations); j++) {
        episode2_menu_destinations[j] = 0;
    }
    if (is_split_screen() == 1) {
        party_check = new WarpPartyCheck(&position, 25.0f);
    } else {
        party_check = NULL;
    }
    select_type = set_params[1];
    if (select_type < 0) {
        select_type = CITY_MAIN_WARP_SELECT_NORMAL;
    }
    if (select_type > CITY_MAIN_WARP_SELECT_CTRL_CENTER) {
        select_type = CITY_MAIN_WARP_SELECT_CTRL_CENTER;
    }
}

TObjCityMainWarp::~TObjCityMainWarp() {}

TObjBase *TObjCityMainWarp::create(ObjectSetData *set_data) {
    return new TObjCityMainWarp(tl_05, set_data);
}

void TObjCityMainWarp::open_confirm_window(s32 client_id) {
    s32 i;
    s32 n;
    s32 j;
    s32 k;
    s32 j2;
    s32 k2;

    if (menu_window != NULL) {
        return;
    }
    if (!is_quest_active()) {
        update_main_warp_visible_mask(select_type);
    } else {
        city_main_warp_visible_destination_mask = city_main_warp_enabled_destinations;
    }
    if (get_episode() == EPISODE_1) {
        for (i = 0; i < ARRAY_COUNT(episode1_menu_destinations); i++) {
            episode1_menu_destinations[i] = 0;
        }
        n = 0;
        for (i = 0; i < ARRAY_COUNT(episode1_menu_destinations); i++) {
            if (city_main_warp_visible_destination_mask & (1 << i)) {
                episode1_menu_destinations[n++] = i;
            }
        }
    } else {
        for (i = 0; i < ARRAY_COUNT(episode2_menu_destinations); i++) {
            episode2_menu_destinations[i] = 0;
        }
        n = 0;
        for (i = 0; i < ARRAY_COUNT(episode2_menu_destinations); i++) {
            if (city_main_warp_visible_destination_mask & (1 << i)) {
                episode2_menu_destinations[n++] = i;
            }
        }
    }
    if (n > 0) {
        menu_window = create_window_menu(get_window_layout_position(50), n, client_id);
        if (menu_window != NULL) {
            if (get_episode() == EPISODE_1) {
                for (j = 0, k = 0; j < CITY_MAIN_WARP_ENTRY_COUNT; j++) {
                    if (city_main_warp_visible_destination_mask & (1 << j)) {
                        if (get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE) {
                            menu_window->add_text_entry(get_area_title(), 0xE, k);
                        } else {
                            menu_window->add_text_entry(
                                get_localized_text_entry(TEXT_GROUP_FLOOR_NAMES, episode1_city_warp_text_ids[j]), 0xE,
                                k);
                        }
                        k++;
                    }
                }
            } else {
                for (j2 = 0, k2 = 0; j2 < ARRAY_COUNT(episode2_city_warp_text_ids); j2++) {
                    if (city_main_warp_visible_destination_mask & (1 << j2)) {
                        if (get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE) {
                            menu_window->add_text_entry(get_area_title(), 0xE, k2);
                        } else {
                            menu_window->add_text_entry(
                                get_localized_text_entry(TEXT_GROUP_FLOOR_NAMES, episode2_city_warp_text_ids[j2]), 0xE,
                                k2);
                        }
                        k2++;
                    }
                }
            }
            menu_window->set_flag70_bit10();
            menu_window->set_loss_flag();
            menu_window->update_layout_height(288.0f);
            if (((TWindowSubComCardList *)menu_window)->target_size[1] > 160.0f) {
                menu_window->set_scroll_target(288.0f, 160.0f);
            }
            menu_window->align_menu_entry_positions();
        }
    }
    request_active_window_close();
    user_client_id = client_id;
}

void TObjCityMainWarp::close_menu() {
    if (menu_window != NULL) {
        TObjWarpBase::close_menu();
        TWindowCtrl::clear_flag();
    }
}

s32 TObjCityMainWarp::is_choice_confirmed() {
    if (get_episode() == EPISODE_1) {
        if (menu_window != NULL && menu_window->is_decided()) {
            dest_floor =
                episode1_city_warp_floor_destinations[episode1_menu_destinations[menu_window->get_selected_value()]];
            return 1;
        }
        return 0;
    }
    if (menu_window != NULL && menu_window->is_decided()) {
        dest_floor =
            episode2_city_warp_floor_destinations[episode2_menu_destinations[menu_window->get_selected_value()]];
        return 1;
    }
    return 0;
}

s32 TObjCityMainWarp::is_choice_confirmed_by(s32) {
    return is_choice_confirmed();
}

s32 TObjCityMainWarp::is_warp_enabled() {
    if ((get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE) && !is_quest_active()) {
        return 0;
    }
    return TObjAreaWarp::is_warp_enabled();
}

void TObjCityMainWarp::run_task() {
    f32 lim = (f32)(city_common_model_archive->motions[7].motion->nbFrame - 1);

    frame += 4.0f;
    if (frame >= lim) {
        frame -= lim;
    }
    handle_area_selection();
}

void TObjCityMainWarp::render() {
    if (update_object_view_visibility(400.0f, 35.0f) != 0) {
        set_texture_list(city_common_texture_list);
        push_matrix();
        post_translate_matrix(&this->position.x);
        rotate_matrix_y(NULL, this->rotation.y);
        draw_ginja_object(city_common_model_archive->models[12].model);
        begin_effect_render();
        draw_ginja_model_with_motion(city_common_model_archive->models[0].model,
                                     city_common_model_archive->motions[5].motion, this->frame);
        end_effect_render();
        pop_matrix();
    }
}

void TObjCityMainWarp::debug_print_area_num() {
    select_type = set_params[1];
    if (select_type < 0) {
        select_type = CITY_MAIN_WARP_SELECT_NORMAL;
    }
    if (select_type > CITY_MAIN_WARP_SELECT_CTRL_CENTER) {
        select_type = CITY_MAIN_WARP_SELECT_CTRL_CENTER;
    }
    const char *type_names[CITY_MAIN_WARP_SELECT_TYPE_COUNT] = { "SELECT TYPE NORMAL", "SELECT TYPE VR",
                                                                 "SELECT TYPE CTRL CENTER" };
    set_debug_text_color(0xFF00FF);
    debug_printf_at(0x130021, "%s", type_names[select_type]);
    set_debug_text_color(0xF0F0F0FF);
}

TObjCityAreaWarp::TObjCityAreaWarp(TObject *parent, ObjectSetData *set_data) : TObjAreaWarp(parent, set_data) {
    this->m_name = class_name;
    warp_range = 23.0f;
    this->frame = 0.0f;
    this->dest_floor = 15;
}

TObjCityAreaWarp::~TObjCityAreaWarp() {}

TObjBase *TObjCityAreaWarp::create(ObjectSetData *set_data) {
    return new TObjCityAreaWarp(tl_05, set_data);
}

void TObjCityAreaWarp::open_confirm_window(s32 client_id) {
    if (menu_window == NULL) {
        menu_window = create_window_menu(get_window_layout_position(51), 1, client_id);
        menu_window->add_text_entry(get_localized_text_entry(TEXT_GROUP_FLOOR_NAMES, TEXT_FLOOR_NAMES_LOBBY), 0xA, 0,
                                    -1);
        menu_window->set_flag70_bit10();
        menu_window->disable_input();
        menu_window->calc_window_size();
        menu_window->align_menu_entry_positions();
        user_client_id = client_id;
    }
}

void TObjCityAreaWarp::run_task() {
    f32 lim;
    if (is_online()) {
        lim = (f32)(city_common_model_archive->motions[7].motion->nbFrame - 1);
        frame += 4.0f;
        if (frame >= lim) {
            frame -= lim;
        }
        handle_area_selection();
    }
}

void TObjCityAreaWarp::do_warp() {
    if (this->update_object_view_visibility(400.0f, 32.0f) != 0) {
        set_texture_list(city_common_texture_list);
        push_matrix();
        post_translate_matrix(&this->position.x);
        rotate_matrix_y(NULL, this->rotation.y);
        begin_effect_render();
        draw_ginja_model_with_motion(city_common_model_archive->models[1].model,
                                     city_common_model_archive->motions[6].motion, this->frame);
        end_effect_render();
        pop_matrix();
    }
}

void TObjCityAreaWarp::render() {
    if (is_online()) {
        do_warp();
    }
}

void TObjCityAreaWarp::debug_print_area_num() {
    this->do_warp();
}

void TObjCityAreaWarp::confirm_area_transfer(TObjPlayer *) {
    play_sound_effect(0x40003205, 0, 0, 0);
    lobby_floor_reload_pending = 1;
}

TObjCityMapWarp::TObjCityMapWarp(TObject *parent, ObjectSetData *set_data) : TObjMapWarp(parent, set_data) {
    m_name = class_name;
    clamp_destination_index();
    warp_range = 23.0f;
    animation_frame = 0.0f;
}

TObjCityMapWarp::~TObjCityMapWarp() {}

TObjBase *TObjCityMapWarp::create(ObjectSetData *set_data) {
    return new TObjCityMapWarp(tl_05, set_data);
}

void TObjCityMapWarp::open_confirm_window(s32 client_id) {
    if (playerPopups[client_id] == NULL) {
        playerPopups[client_id] = create_window_menu(get_window_layout_position(51), 1, client_id);
        clamp_destination_index();
        playerPopups[client_id]->add_text_entry(
            get_localized_text_entry(TEXT_GROUP_FLOOR_NAMES, map_warp_dest_text_ids[set_params[2]]), 0xA, 0, -1);
        playerPopups[client_id]->set_flag70_bit10();
        playerPopups[client_id]->disable_input();
        playerPopups[client_id]->calc_window_size();
        playerPopups[client_id]->align_menu_entry_positions();
    }
}

void TObjCityMapWarp::clamp_destination_index() {
    s32 dest_index = this->set_params[2];
    if (dest_index < 0) {
        dest_index = MAP_WARP_DEST_GOVERNOR;
    } else if (dest_index >= MAP_WARP_DEST_COUNT) {
        dest_index = MAP_WARP_DEST_CITY;
    }
    this->set_params[2] = dest_index;
}

int TObjCityMapWarp::is_field88_zero() {
    return set_params[1] == 0;
}

void TObjCityMapWarp::run_task() {
    u32 n = city_common_model_archive->motions[7].motion->nbFrame;
    f32 lim = (n - 1);
    animation_frame += 4.0f;
    if (animation_frame >= lim) {
        animation_frame -= lim;
    }
    if (get_episode() == EPISODE_1 &&
        (get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE || get_game_play_mode() == GAME_PLAY_MODE_BATTLE)) {
        return;
    }
    process_player_warps();
}

void TObjCityMapWarp::render() {
    if (this->update_object_view_visibility(400.0f, 32.0f) != 0) {
        set_texture_list(city_common_texture_list);
        push_matrix();
        post_translate_matrix(&this->position.x);
        rotate_matrix_y(NULL, this->rotation.y);
        if (is_field88_zero()) {
            draw_ginja_object(city_common_model_archive->models[13].model);
            begin_effect_render();
            draw_ginja_model_with_motion(city_common_model_archive->models[3].model,
                                         city_common_model_archive->motions[7].motion, this->animation_frame);
            end_effect_render();
        } else {
            begin_effect_render();
            draw_ginja_model_with_motion(city_common_model_archive->models[1].model,
                                         city_common_model_archive->motions[6].motion, this->animation_frame);
            end_effect_render();
        }
        pop_matrix();
    }
}

const char *labo_map_warp_dest_name_table_a[MAP_WARP_DEST_COUNT] = { "GOVERNOR", "CITY", "LABO" };

void TObjCityMapWarp::draw_debug_destinations() {
    clamp_destination_index();
    set_debug_text_color(0xFF00FF);
    debug_printf_at(0x13001C, "<- DST POS X");
    debug_printf_at(0x13001D, "<- DST POS Y");
    debug_printf_at(0x13001E, "<- DST POS Z");
    debug_printf_at(0x130020, "<- DST ANG Y");
    debug_printf_at(0x130021, "<- MODEL TYPE");
    debug_printf_at(0x130022, "<- MESSAGE : %s", labo_map_warp_dest_name_table_a[set_params[2]]);
    set_debug_text_color(0xF0F0F0FF);
}

TObjLaboMapWarp::TObjLaboMapWarp(TObject *parent, ObjectSetData *set_data) : TObjMapWarp(parent, set_data) {
    m_name = class_name;
    clamp_index();
    warp_range = 23.0f;
    animation_frame = 0.0f;
}

TObjLaboMapWarp::~TObjLaboMapWarp() {}

TObjBase *TObjLaboMapWarp::create(ObjectSetData *set_data) {
    return new TObjLaboMapWarp(tl_05, set_data);
}

void TObjLaboMapWarp::load_static_resource() {
    BmlResource *resource = new BmlResource(5, &bm_obj_warp_labo_resource_descriptor, 0, 0, NULL);
    labo_map_warp_resource_bundle = resource;
}

void TObjLaboMapWarp::release_static_resource() {
    if (labo_map_warp_resource_bundle != NULL) {
        delete labo_map_warp_resource_bundle;
        labo_map_warp_resource_bundle = NULL;
    }
}

void TObjLaboMapWarp::open_confirm_window(s32 client_id) {
    if (playerPopups[client_id] == NULL) {
        playerPopups[client_id] = create_window_menu(get_window_layout_position(51), 1, client_id);
        clamp_index();
        playerPopups[client_id]->add_text_entry(
            get_localized_text_entry(TEXT_GROUP_FLOOR_NAMES, map_warp_dest_text_ids[set_params[2]]), 0xA, 0, -1);
        playerPopups[client_id]->set_flag70_bit10();
        playerPopups[client_id]->disable_input();
        playerPopups[client_id]->calc_window_size();
        playerPopups[client_id]->align_menu_entry_positions();
    }
}

void TObjLaboMapWarp::clamp_index() {
    s32 dest_index = this->set_params[2];
    if (dest_index < 0) {
        dest_index = MAP_WARP_DEST_GOVERNOR;
    } else if (dest_index >= MAP_WARP_DEST_COUNT) {
        dest_index = MAP_WARP_DEST_LABO;
    }
    this->set_params[2] = dest_index;
}

int TObjLaboMapWarp::is_field88_zero() {
    return set_params[1] == 0;
}

void TObjLaboMapWarp::run_task() {
    f32 lim = (f32)(get_bml_motion(labo_map_warp_resource_bundle, 0)->nbFrame - 1);
    animation_frame += 4.0f;
    if (animation_frame >= lim) {
        animation_frame -= lim;
    }
    if (get_episode() == EPISODE_1 &&
        (get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE || get_game_play_mode() == GAME_PLAY_MODE_BATTLE)) {
        return;
    }
    process_player_warps();
}

void TObjLaboMapWarp::render() {
    if (this->update_object_view_visibility(400.0f, 32.0f) != 0) {
        set_texture_list(get_bml_texlist(labo_map_warp_resource_bundle, 1));
        push_matrix();
        post_translate_matrix(&this->position.x);
        rotate_matrix_y(NULL, this->rotation.y);
        if (is_field88_zero()) {
            draw_ginja_object(get_bml_model(labo_map_warp_resource_bundle, 1));
            begin_effect_render();
            draw_ginja_model_with_motion(get_bml_model(labo_map_warp_resource_bundle, 0),
                                         get_bml_motion(labo_map_warp_resource_bundle, 0), animation_frame);
            end_effect_render();
        } else {
            begin_effect_render();
            draw_ginja_model_with_motion(get_bml_model(labo_map_warp_resource_bundle, 0),
                                         get_bml_motion(labo_map_warp_resource_bundle, 0), animation_frame);
            end_effect_render();
        }
        pop_matrix();
    }
}

const char *labo_map_warp_dest_name_table_b[MAP_WARP_DEST_COUNT] = { "GOVERNOR", "CITY", "LABO" };

void TObjLaboMapWarp::draw_debug_destinations() {
    clamp_index();
    set_debug_text_color(0xFF00FF);
    debug_printf_at(0x13001C, "<- DST POS X");
    debug_printf_at(0x13001D, "<- DST POS Y");
    debug_printf_at(0x13001E, "<- DST POS Z");
    debug_printf_at(0x130020, "<- DST ANG Y");
    debug_printf_at(0x130021, "<- MODEL TYPE");
    debug_printf_at(0x130022, "<- MESSAGE : %s", labo_map_warp_dest_name_table_b[set_params[2]]);
    set_debug_text_color(0xF0F0F0FF);
}

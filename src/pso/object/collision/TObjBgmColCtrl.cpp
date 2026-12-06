#include "pso/player/PlayerCommands.h"
#include "types.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/collision/TObjBgmColCtrl.h"
#include "pso/audio/MusicControl.h"
#include "pso/network/TLobby.h"
#include "pso/network/LobbyEventTheme.h"

#include "pso/map/FloorArea.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/system/vector.h"
#include "pso/player/TObjPlayer.h"
#include "pso/render/NinjaUtil.h"
#include "pso/object/collision/TObjBgmCol.h"

#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/player/PlayerSlots.h"
#include "pso/network/client_id.h"
#include "pso/quest/TQuestBgmCtrl.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#include "ArrayCount.h"

const char *area_music_filename_table[BGM_ZONE_COUNT] = {
    "SHOP.adx", "GUILD.adx", "MEDICAL.adx", "soutoku.adx", "city.adx", "labo.adx",
};

s32 bgm_zone_category;
// Cleared each frame before the zones run; a zone the local player is inside sets it.
s32 bgm_zone_claimed;
// The root the BGM collision zones hang under (created next to the controller).
TObject *bgm_col_ctrl_instance;
u32 bgm_col_ctrl_current_theme_id;

const BgmZoneRow pioneer2_ep1_bgm_zones[12] = {
    { { -2.11f, 0.0f, -0.24f }, 72.0f, BGM_ZONE_CITY },      { { -165.09f, 0.0f, 100.0f }, 41.0f, BGM_ZONE_CITY },
    { { 184.49f, 0.0f, 144.57f }, 38.0f, BGM_ZONE_CITY },    { { 206.61f, 0.0f, -104.79f }, 26.0f, BGM_ZONE_CITY },
    { { 184.93f, 0.0f, 209.99f }, 28.0f, BGM_ZONE_GUILD },   { { 285.81f, 0.0f, 234.67f }, 31.0f, BGM_ZONE_GUILD },
    { { 236.71f, 0.0f, 309.0f }, 80.0f, BGM_ZONE_GUILD },    { { -163.69f, 0.0f, 175.02f }, 33.0f, BGM_ZONE_SHOP },
    { { 213.35f, 0.0f, -181.0f }, 26.0f, BGM_ZONE_MEDICAL }, { { 212.49f, 0.0f, -279.87f }, 25.0f, BGM_ZONE_MEDICAL },
    { { 0.66f, 0.0f, -1728.83f }, 52.0f, BGM_ZONE_SOUTOKU }, { { 0.0f, 0.0f, -2000.0f }, 81.0f, BGM_ZONE_SOUTOKU },
};
const BgmZoneRow pioneer2_ep2_bgm_zones[12] = {
    { { 160.7f, 0.0f, 40.87f }, 41.0f, BGM_ZONE_CITY },       { { 32.6f, 0.0f, 62.73f }, 28.0f, BGM_ZONE_CITY },
    { { -21.28f, 0.0f, -60.15f }, 27.0f, BGM_ZONE_CITY },     { { -19.82f, 0.0f, -159.58f }, 30.0f, BGM_ZONE_CITY },
    { { 42.22f, 0.0f, -151.92f }, 37.0f, BGM_ZONE_CITY },     { { 27.0f, 0.0f, 257.4f }, 37.0f, BGM_ZONE_GUILD },
    { { 27.0f, 0.0f, 125.99f }, 28.0f, BGM_ZONE_GUILD },      { { -74.8f, 0.0f, -61.64f }, 26.0f, BGM_ZONE_SHOP },
    { { -75.8f, 0.0f, -160.94f }, 26.0f, BGM_ZONE_SHOP },     { { -10000.0f, 0.0f, 36.28f }, 52.0f, BGM_ZONE_LABO },
    { { -10000.0f, 30.0f, -187.68f }, 32.0f, BGM_ZONE_LABO }, { { 12.82f, 0.0f, -204.0f }, 26.0f, BGM_ZONE_MEDICAL },
};

const char *bgm_col_name = "TObjBgmCol";
const char *bgm_col_ctrl_name = "TObjBgmColCtrl";

int get_quest_bgm_issued_flag(void) {
    return quest_bgm_ctrl_bgm_issued_flag;
}

s32 TObjBgmColCtrl::is_active() {
    return (u8)((u8)(music_state != MUSIC_STATE_STOPPED));
}

TObjBgmCol::TObjBgmCol(TObject *parent, ObjectSetData *set_data) : TObjBase(parent) {
    this->m_name = bgm_col_name;
    this->apply_object_set_data(set_data);
    this->outside = 1;
    this->radius = (f32)this->scale.x;
    this->category = (s32)(this->set_params[0] % BGM_ZONE_COUNT);
    if (this->category < 0) {
        this->category = 0;
    }
}

TObjBgmCol::~TObjBgmCol() {}

void TObjBgmCol::run_task() {
    if (get_quest_bgm_issued_flag() == 0) {
        switch (check()) {
        case BGM_COL_CHECK_ENTERED:
            if (bgm_zone_category != this->category) {
                if (this->category == BGM_ZONE_CITY) {
                    TObjBgmColCtrl::play_lobby_theme_music();
                } else {
                    play_area_music((char *)area_music_filename_table[this->category]);
                }
                bgm_zone_category = this->category;
            }
            bgm_zone_claimed = 1;
            return;
        case BGM_COL_CHECK_INSIDE:
            bgm_zone_claimed = 1;
            break;
        case BGM_COL_CHECK_OUTSIDE:
            break;
        }
    }
}

TObjBgmCol_check TObjBgmCol::check() {
    f32 radius;

    radius = this->radius;
    if (is_within_distance(radius * radius)) {
        if ((s32)this->outside != 0) {
            this->outside = 0;
            return BGM_COL_CHECK_ENTERED;
        }
        return BGM_COL_CHECK_INSIDE;
    }
    if ((s32)this->outside != 0) {
        return BGM_COL_CHECK_OUTSIDE;
    }
    this->outside = 1;
    return BGM_COL_CHECK_LEFT;
}

s32 TObjBgmCol::is_within_distance(f32 distance_sq) {
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if ((player != NULL) && (xyz_distance_squared(&player->position, &position) < distance_sq)) {
        return 1;
    }
    return 0;
}

void create_bgm_col_zones(void) {
    ObjectSetData set;
    s32 i;
    bgm_zone_category = BGM_ZONE_CITY;
    init_object_set_data(&set);
    switch (get_current_floor_area()) {
    case AREA_PIONEER2_EP1:
        for (i = 0; i < ARRAY_COUNT(pioneer2_ep1_bgm_zones); i++) {
            VecCopy(&set.position, &pioneer2_ep1_bgm_zones[i].pos);
            set.scale.x = pioneer2_ep1_bgm_zones[i].radius;
            set.set_params[0] = pioneer2_ep1_bgm_zones[i].category;
            new TObjBgmCol(bgm_col_ctrl_instance, &set);
        }
        break;
    case AREA_PIONEER2_EP2:
        for (i = 0; i < ARRAY_COUNT(pioneer2_ep2_bgm_zones); i++) {
            VecCopy(&set.position, &pioneer2_ep2_bgm_zones[i].pos);
            set.scale.x = pioneer2_ep2_bgm_zones[i].radius;
            set.set_params[0] = pioneer2_ep2_bgm_zones[i].category;
            new TObjBgmCol(bgm_col_ctrl_instance, &set);
        }
        break;
    }
}

void TObjPlayer::set_camera_mode(s32 zone) {
    if ((get_quest_bgm_issued_flag() == 0) && (is_split_screen_active() != 1) && (zone != bgm_zone_category)) {
        bgm_zone_category = zone;
        play_area_music((char *)area_music_filename_table[zone]);
    }
}

TObjBgmColCtrl::TObjBgmColCtrl(TObject *parent) : TObject(parent) {
    this->m_name = bgm_col_ctrl_name;
    this->start_delay = 3;
    bgm_col_ctrl_current_theme_id = LOBBY_EVENT_NONE;
}

TObjBgmColCtrl::~TObjBgmColCtrl() {
    if (bgm_col_ctrl_instance != NULL) {
        delete bgm_col_ctrl_instance;
        bgm_col_ctrl_instance = NULL;
    }
}

void TObjBgmColCtrl::create_controller() {
    bgm_col_ctrl_instance = new TObject(NULL);
    new TObjBgmColCtrl(tl_05);
    create_bgm_col_zones();
}

void TObjBgmColCtrl::run_task() {
    s32 frames_left;

    frames_left = this->start_delay;
    this->start_delay = (frames_left - 1);
    if ((frames_left <= 0) &&
        ((get_current_floor_area() == AREA_LOBBY) || (get_player_by_client_id(local_client_id) != NULL)) &&
        (get_quest_bgm_issued_flag() == 0)) {
        if (is_split_screen_active() == 1) {
            if (!TObjBgmColCtrl::is_active()) {
                TObjBgmColCtrl::play_lobby_theme_music();
            }
        } else {
            bgm_zone_claimed = 0;
            TObject *root = bgm_col_ctrl_instance;
            if (root != NULL) {
                root->run_tasks();
            }
            if (bgm_zone_claimed == 0) {
                if (!TObjBgmColCtrl::is_active()) {
                    TObjBgmColCtrl::play_lobby_theme_music();
                }
                if ((get_current_floor_area() == AREA_LOBBY) &&
                    ((s32)TLobby::event_theme_id != (s32)bgm_col_ctrl_current_theme_id)) {
                    TObjBgmColCtrl::play_lobby_theme_music();
                }
            }
        }
    }
}

void TObjBgmColCtrl::render() {}

void TObjBgmColCtrl::play_lobby_theme_music() {
    const char *names[2] = { "city.adx", "LOBBY.ADX" };
    const char *name;
    if (get_current_floor_area() == AREA_LOBBY) {
        name = names[1];
        bgm_col_ctrl_current_theme_id = TLobby::event_theme_id;
    } else {
        name = names[0];
        bgm_col_ctrl_current_theme_id = LOBBY_EVENT_NONE;
    }
    switch (bgm_col_ctrl_current_theme_id) {
    case LOBBY_EVENT_CHRISTMAS:
        play_area_music("Jinglebell.adx");
        break;
    case LOBBY_EVENT_NEW_YEAR:
        play_area_music("Zarathustra.adx");
        break;
    case LOBBY_EVENT_VALENTINE:
    case LOBBY_EVENT_WHITE_DAY:
        play_area_music("Valentine.adx");
        break;
    case LOBBY_EVENT_EASTER:
        play_area_music("Easter.adx");
        break;
    case LOBBY_EVENT_HALLOWEEN:
        play_area_music("HALLOWEEN.adx");
        break;
    case LOBBY_EVENT_SONIC:
        play_area_music("open.adx");
        break;
    case LOBBY_EVENT_KOUHAKU:
    case LOBBY_EVENT_MUSIC_ONLY:
        play_area_music("Event.adx");
        break;
    case LOBBY_EVENT_WEDDING:
        play_area_music("WEDDING.adx");
        break;
    default:
        play_area_music((char *)name);
        break;
    }
}

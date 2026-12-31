#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/PageIndicator.h"
#include "types.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/system/task/TObject.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/window/TWindowDuelResult.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/player/TBgmVolOfs.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/player/PlayerSlots.h"
#include "pso/map/area/AreaScene.h"
#include "pso/ui/window/TWindowItemString.h"
#include "pso/ui/window/TWindowItemNumber.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/system/TextGroup.h"

const char *TWindowDuelResult::class_name = "TWindowDuelResult";

extern "C" const char duel_result_time_separator[] = ":";
TWindowDuelResult::RankingLayout TWindowDuelResult::layout_entries = {
    19,
    1,
    { LAYOUT_RECORD_TEXT, { 0.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { { { LAYOUT_RECORD_TEXT, { 0.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
        { LAYOUT_RECORD_TEXT, { 75.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, duel_result_time_separator },
        { LAYOUT_RECORD_TEXT, { 85.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
        { LAYOUT_RECORD_TEXT, { 380.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, NULL } },
      { { LAYOUT_RECORD_TEXT, { 0.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
        { LAYOUT_RECORD_TEXT, { 75.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, duel_result_time_separator },
        { LAYOUT_RECORD_TEXT, { 85.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
        { LAYOUT_RECORD_TEXT, { 380.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, NULL } },
      { { LAYOUT_RECORD_TEXT, { 0.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
        { LAYOUT_RECORD_TEXT, { 75.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, duel_result_time_separator },
        { LAYOUT_RECORD_TEXT, { 85.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
        { LAYOUT_RECORD_TEXT, { 380.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, NULL } },
      { { LAYOUT_RECORD_TEXT, { 0.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
        { LAYOUT_RECORD_TEXT, { 75.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, duel_result_time_separator },
        { LAYOUT_RECORD_TEXT, { 85.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
        { LAYOUT_RECORD_TEXT, { 380.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, NULL } } },
    { LAYOUT_RECORD_SPRITE_PART,
      { 70.0f, 132.0f },
      { 18.0f, 18.0f },
      178.0f,
      203.0f,
      0.5f,
      0xFFFFFFFF,
      &hud_texlist,
      0,
      0x14 },
    { LAYOUT_RECORD_TEXT, { 88.0f, 132.0f }, 0.5f, 0xFFFFFFFF, 0x100, NULL },
};
TWindowDuelResult::StatsLayout duel_result_window_layout_table = {
    16,
    1,
    { LAYOUT_RECORD_TEXT, { 0.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 0.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { { { LAYOUT_RECORD_TEXT, { 0.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
        { LAYOUT_RECORD_TEXT, { 270.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, duel_result_time_separator },
        { LAYOUT_RECORD_NUMBER, { 380.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, 0 } },
      { { LAYOUT_RECORD_TEXT, { 0.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
        { LAYOUT_RECORD_TEXT, { 270.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, duel_result_time_separator },
        { LAYOUT_RECORD_NUMBER, { 380.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, 0 } },
      { { LAYOUT_RECORD_TEXT, { 0.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
        { LAYOUT_RECORD_TEXT, { 270.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, duel_result_time_separator },
        { LAYOUT_RECORD_NUMBER, { 380.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, 0 } },
      { { LAYOUT_RECORD_TEXT, { 0.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
        { LAYOUT_RECORD_TEXT, { 270.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, duel_result_time_separator },
        { LAYOUT_RECORD_NUMBER, { 380.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, 0 } } },
    { LAYOUT_RECORD_SPRITE_PART,
      { 70.0f, 132.0f },
      { 18.0f, 18.0f },
      178.0f,
      203.0f,
      0.5f,
      0xFFFFFFFF,
      &hud_texlist,
      0,
      0x14 },
    { LAYOUT_RECORD_TEXT, { 88.0f, 132.0f }, 0.5f, 0xFFFFFFFF, 0x100, NULL },
};
WindowDescriptor window_duel_result_descriptor = {
    { 388.0f, 164.0f },
    50043.0f,
    NULL,
    3,
};

TWindowDuelResult::TWindowDuelResult(s32 client)
    : TWindowBase(&window_duel_result_descriptor, (s16)client, get_window_layout_position(36)) {
    m_name = class_name;
    page_indicator = new PageIndicator(0, 2, client_index);
    if (TCameraCtrl::get_camera_view_count() > 2) {
        scale_x = 0.8f;
        scale_y = 0.8f;
    } else if (TCameraCtrl::get_camera_view_count() == 2) {
        scale_x = 1.0f;
        scale_y = 1.0f;
    } else {
        scale_x = 1.0f;
        scale_y = 1.0f;
    }
    build_page();
}

TWindowDuelResult::~TWindowDuelResult() {
    delete_if_allocated(page_indicator, 1);
}

void TWindowDuelResult::run_task() {
    if (!(window_flags & 2)) {
        open_tick = 0x01000000;
    }
    if (page_indicator->handle_flip_input() != 0) {
        build_page();
    }
    update_page();
    update_window();
    update_window_entry_list(&entry_list);
}

void TWindowDuelResult::render() {
    WindowDrawContext *context = setup_window_draw_context(&scale_x);
    draw_window_frame(context);
    draw_visible_window_entries(this, &entry_list, context);
    page_indicator->draw(context);
}

void TWindowDuelResult::build_page() {
    typedef void (TWindowDuelResult::*PageMethod)();
    static PageMethod build[] = { &TWindowDuelResult::build_ranking_page, &TWindowDuelResult::build_stats_page };
    entry_list.destroy_all_items();
    s8 page = page_indicator->get_type();
    (this->*build[page])();
    update_page();
}

void TWindowDuelResult::update_page() {
    typedef void (TWindowDuelResult::*PageMethod)();
    static PageMethod update[] = { &TWindowDuelResult::update_ranking_page, &TWindowDuelResult::update_stats_page };
    s8 page = page_indicator->get_type();
    (this->*update[page])();
}

void TWindowDuelResult::build_ranking_page() {
    s32 i;
    s32 none;
    BattleRanking *e;
    TObjPlayer *player;
    TWindowItemString *a;
    TWindowItemString *b;
    TWindowItemString *c;
    TWindowItemString *d;
    init_window_layout_entries(&entry_list, &TWindowDuelResult::layout_entries, client_index);
    a = static_cast<TWindowItemString *>(get_array_entry(0));
    set_default_status(a, get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_BATTLE_RESULT));
    b = static_cast<TWindowItemString *>(get_array_entry(18));
    set_default_status(b, get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_CANCEL));
    none = 1;
    e = get_battle_rankings();
    for (i = 0; i < 4; i++, e++) {
        player = (e->client_id == NO_ENTITY_ID) ? NULL : get_player_by_client_id(e->client_id);
        if (player != NULL && e->place != 0) {
            none = 0;
        }
    }
    e = get_battle_rankings();
    for (i = 0; i < 4; i++, e++) {
        a = static_cast<TWindowItemString *>(get_array_entry(i * 4 + 1));
        b = static_cast<TWindowItemString *>(get_array_entry(i * 4 + 2));
        c = static_cast<TWindowItemString *>(get_array_entry(i * 4 + 3));
        d = static_cast<TWindowItemString *>(get_array_entry(i * 4 + 4));
        player = (e->client_id == NO_ENTITY_ID) ? NULL : get_player_by_client_id(e->client_id);
        if (player == NULL) {
            a->flags |= 2;
            b->flags |= 2;
            c->flags |= 2;
            d->flags |= 2;
        } else {
            if (none) {
                set_default_status(a, get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_DRAW));
            } else if (lobby_rule_settings.get_is_teams() == 1) {
                if (e->place == 0) {
                    set_default_status(a, get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_WIN));
                } else {
                    set_default_status(a, get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_LOSE));
                }
            } else {
                set_default_status(a,
                                   get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, e->place + TEXT_BATTLE_MODE_1ST));
            }
            c->set_text_entry_string(player->appearance.name, 0x20);
            text_builder_reset();
            text_builder_append_int(e->score);
            text_builder_append(get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_POINTS_SUFFIX));
            d->set_text_entry_string(get_shared_text_buffer(), 0x20);
            measure_message_text_width_default(d);
            d->x = 372.0f - d->width;
        }
    }
}

void TWindowDuelResult::update_ranking_page() {}

void TWindowDuelResult::build_stats_page() {
    s32 vals[4];
    TObjPlayer *pl;
    s32 i;
    TWindowItemString *a;
    TWindowItemNumber *b;
    TWindowItemString *c;
    init_window_layout_entries(&entry_list, &duel_result_window_layout_table, client_index);
    a = static_cast<TWindowItemString *>(get_array_entry(0));
    set_default_status(a, get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_BATTLE_RESULT));
    c = static_cast<TWindowItemString *>(get_array_entry(15));
    set_default_status(c, get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_CANCEL));
    pl = get_player_by_client_id(client_index);
    if (pl != 0) {
        static_cast<TWindowItemString *>(get_array_entry(1))->set_text_entry_string(pl->appearance.name, 0x20);
        vals[0] = pl->battle_score.kills.get_total();
        vals[1] = pl->battle_score.deaths.get_total();
        vals[2] = pl->battle_score.damage_given.get_total();
        vals[3] = pl->battle_score.damage_taken.get_total();
        for (i = 0; i < ARRAY_COUNT(vals); i++) {
            a = static_cast<TWindowItemString *>(get_array_entry(i * 3 + 2));
            b = static_cast<TWindowItemNumber *>(get_array_entry(i * 3 + 4));
            set_default_status(
                a, get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, i + TEXT_BATTLE_MODE_GIVE_DAMAGE_POINT));
            b->value = vals[i];
        }
    }
}

void TWindowDuelResult::update_stats_page() {}

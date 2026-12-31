#include "pso/player/TPlayerBattleCtrl.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/ui/window/TWindowItemNumber.h"
#include "pso/player/TPlyDispData.h"
#include "pso/ui/window/TWindowItemString.h"
#include "pso/ui/window/PageIndicator.h"
#include "pso/ui/window/TWindowItemTexture.h"
#include "types.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/window/ChallengeRank.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/enemy/dimedian/TObjEneDimedian.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/object/base/TObjAction.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowHelpItem.h"
#include "pso/object/DisplayNames.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/charcreate/CharacterAppearance.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/window/ListPageIndicator.h"
#include "pso/player/PlayerRequirementStats.h"
#include "pso/system/TextGroup.h"

const char *TWindowSubStatusDisp::class_name = "TWindowSubStatusDisp";

SummaryPageLayout TWindowSubStatusDisp::summary_page_layout = {
    18,
    1,
    { LAYOUT_RECORD_TEXT, { 0.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 210.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, "Lv" },
    { LAYOUT_RECORD_NUMBER, { 269.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, 1 },
    { LAYOUT_RECORD_TEXT, { 0.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 0.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_DIRECT_SPRITE_PART,
      { 271.0f, 20.0f },
      { 32.0f, 32.0f },
      0.0f,
      0.0f,
      1.0f,
      1.0f,
      0.5f,
      0xFFFFFFFF,
      NULL,
      0,
      4 },
    { LAYOUT_RECORD_TEXT, { 0.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 128.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 231.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 231.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, "pt" },
    { LAYOUT_RECORD_TEXT, { 0.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 128.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 231.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 231.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, "pt" },
    { LAYOUT_RECORD_TEXT, { 0.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 128.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 231.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 231.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
};

StatPageLayout TWindowSubStatusDisp::stat_page_layout = {
    36,
    1,
    { LAYOUT_RECORD_TEXT, { 0.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 56.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 113.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 115.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, "(" },
    { LAYOUT_RECORD_NUMBER, { 171.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 171.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, ")" },
    { LAYOUT_RECORD_TEXT, { 0.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 56.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 113.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 115.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, "(" },
    { LAYOUT_RECORD_NUMBER, { 171.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 171.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, ")" },
    { LAYOUT_RECORD_TEXT, { 0.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 56.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 113.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 115.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, "(" },
    { LAYOUT_RECORD_NUMBER, { 171.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 171.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, ")" },
    { LAYOUT_RECORD_TEXT, { 0.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 56.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 113.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 115.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, "(" },
    { LAYOUT_RECORD_NUMBER, { 171.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 171.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, ")" },
    { LAYOUT_RECORD_TEXT, { 0.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 56.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 113.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 115.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, "(" },
    { LAYOUT_RECORD_NUMBER, { 171.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 171.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, ")" },
    { LAYOUT_RECORD_TEXT, { 0.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 56.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 113.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 115.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, "(" },
    { LAYOUT_RECORD_NUMBER, { 171.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 171.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, ")" },
};

ResistanceLayout TWindowSubStatusDisp::resistance_layout = {
    30,
    1,
    { LAYOUT_RECORD_TEXT, { 0.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 56.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 113.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 115.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, "(" },
    { LAYOUT_RECORD_NUMBER, { 171.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 171.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, ")" },
    { LAYOUT_RECORD_TEXT, { 0.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 56.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 113.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 115.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, "(" },
    { LAYOUT_RECORD_NUMBER, { 171.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 171.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, ")" },
    { LAYOUT_RECORD_TEXT, { 0.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 56.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 113.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 115.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, "(" },
    { LAYOUT_RECORD_NUMBER, { 171.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 171.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, ")" },
    { LAYOUT_RECORD_TEXT, { 0.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 56.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 113.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 115.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, "(" },
    { LAYOUT_RECORD_NUMBER, { 171.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 171.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, ")" },
    { LAYOUT_RECORD_TEXT, { 0.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 56.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 113.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 115.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, "(" },
    { LAYOUT_RECORD_NUMBER, { 171.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 171.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, ")" },
};

RecordSummaryLayout TWindowSubStatusDisp::record_summary_layout = {
    16,
    1,
    { LAYOUT_RECORD_TEXT, { 0.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 0.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 56.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 138.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 0.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 56.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 138.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 0.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 56.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 138.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 0.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 56.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 138.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 0.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 134.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 216.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
};

RankTimeRecordsLayout TWindowSubStatusDisp::rank_time_records_layout = {
    16,
    1,
    { LAYOUT_RECORD_TEXT, { 0.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 0.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 106.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 2, ":" },
    { LAYOUT_RECORD_TEXT, { 116.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 0.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 106.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 2, ":" },
    { LAYOUT_RECORD_TEXT, { 116.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 0.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 106.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 2, ":" },
    { LAYOUT_RECORD_TEXT, { 116.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 0.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 106.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 2, ":" },
    { LAYOUT_RECORD_TEXT, { 116.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 0.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 106.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 2, ":" },
    { LAYOUT_RECORD_TEXT, { 116.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
};

NumberedTimesLayout TWindowSubStatusDisp::numbered_times_layout = {
    10,
    1,
    { LAYOUT_RECORD_TEXT, { 0.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_TEXT, { 0.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 0.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 0.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 0.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 0.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 160.0f, 20.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 160.0f, 40.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 160.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
    { LAYOUT_RECORD_TEXT, { 160.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 2, NULL },
};

WindowDescriptor TWindowSubStatusDisp::window_layout = { { 312.0f, 160.0f }, 50050.0f, NULL, 3 };

const s32 status_disp_vt5_message_ids[4] = {
    TEXT_MENU_CHALLENGE_TIME_RECORD_1,
    TEXT_MENU_CHALLENGE_TIME_RECORD_2,
    TEXT_MENU_CHALLENGE_TIME_RECORD_1,
    TEXT_MENU_CHALLENGE_TIME_RECORD_2,
};

#include "types.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/window/TWindowComCard.h"
#include "pso/enemy/BattleParamTables.h"

// list type of page_indicator per page: the page-flip list kind passed to PageIndicator::reset
const u8 status_page_list_kinds[4] = { 3, 4, 4, 0 };

TWindowSubStatusDisp::TWindowSubStatusDisp(s32 client)
    : TWindowBase(&TWindowSubStatusDisp::window_layout, client, get_window_layout_position(25)) {
    m_name = class_name;
    client_index = client;
    page = PAGE_PLAYER_PARAMETER;
    requested_page = page;
    scale_x = 1.0f;
    scale_y = 1.0f;
    page_indicator = new PageIndicator(0, 3, client);
    dispatch_page_init();
}

TWindowSubStatusDisp::~TWindowSubStatusDisp() {
    delete_if_allocated(page_indicator, 1);
}

void TWindowSubStatusDisp::run_task() {
    if (!((this->window_flags) & 2)) {
        this->open_tick = 0x01000000;
    }
    if ((this->page_indicator->handle_flip_input() != 0) || ((this->page) != (this->requested_page))) {
        if ((this->page) != (this->requested_page)) {
            this->page = this->requested_page;
            this->page_indicator->reset(status_page_list_kinds[this->page]);
        }
        this->entry_list.destroy_all_items();
        this->dispatch_page_init();
    }
    this->dispatch_page_update();
    update_window();
    this->update_window_entry_list(&this->entry_list);
}

void TWindowSubStatusDisp::render() {
    WindowDrawContext *context;

    if (get_player_by_client_id(this->client_index) != NULL) {
        context = this->setup_window_draw_context(&this->scale_x);
        draw_window_frame(context);
        draw_visible_window_entries(this, &this->entry_list, context);
        page_indicator->draw(context);
    }
}

void TWindowSubStatusDisp::dispatch_page_init() {
    static void (TWindowSubStatusDisp::*page0[3])() = {
        &TWindowSubStatusDisp::vt0,
        &TWindowSubStatusDisp::vt1,
        &TWindowSubStatusDisp::vt2,
    };
    static void (TWindowSubStatusDisp::*page1[4])() = {
        &TWindowSubStatusDisp::vt3,
        &TWindowSubStatusDisp::vt4,
        &TWindowSubStatusDisp::vt5,
        &TWindowSubStatusDisp::vt5,
    };
    static void (TWindowSubStatusDisp::*page2[4])() = {
        &TWindowSubStatusDisp::vt7,
        &TWindowSubStatusDisp::vt4,
        &TWindowSubStatusDisp::vt5,
        &TWindowSubStatusDisp::vt5,
    };

    switch (page) {
    case PAGE_PLAYER_PARAMETER:
        (this->*page0[page_indicator->get_type()])();
        break;
    case PAGE_ONLINE_SCORE:
        (this->*page1[page_indicator->get_type()])();
        break;
    case PAGE_OFFLINE_SCORE:
        (this->*page2[page_indicator->get_type()])();
        break;
    }
}

void TWindowSubStatusDisp::dispatch_page_update() {
    static void (TWindowSubStatusDisp::*page0[3])() = {
        &TWindowSubStatusDisp::vt11,
        &TWindowSubStatusDisp::vt12,
        &TWindowSubStatusDisp::vt13,
    };
    static void (TWindowSubStatusDisp::*page1[4])() = {
        &TWindowSubStatusDisp::vt14,
        &TWindowSubStatusDisp::vt15,
        &TWindowSubStatusDisp::vt16,
        &TWindowSubStatusDisp::vt16,
    };
    static void (TWindowSubStatusDisp::*page2[4])() = {
        &TWindowSubStatusDisp::vt18,
        &TWindowSubStatusDisp::vt15,
        &TWindowSubStatusDisp::vt16,
        &TWindowSubStatusDisp::vt16,
    };

    switch (page) {
    case PAGE_PLAYER_PARAMETER:
        (this->*page0[page_indicator->get_type()])();
        break;
    case PAGE_ONLINE_SCORE:
        (this->*page1[page_indicator->get_type()])();
        break;
    case PAGE_OFFLINE_SCORE:
        (this->*page2[page_indicator->get_type()])();
        break;
    }
}

void TWindowSubStatusDisp::vt0() {
    TWindowItemString *e;
    TWindowItemTexture *portrait;
    TObjPlayer *pl;
    const char *v;
    disp_data_part2 *st;
    if ((f32)this->open_tick > 7.5f) {
        this->open_tick = 7;
    }
    init_window_layout_entries(&this->entry_list, &TWindowSubStatusDisp::summary_page_layout, this->client_index);
    e = static_cast<TWindowItemString *>(get_array_entry(6));
    e->set_text_entry_string(get_message_10(TEXT_MENU_TOTAL_EXP), 0x20);
    e = static_cast<TWindowItemString *>(get_array_entry(10));
    e->set_text_entry_string(get_message_10(TEXT_MENU_TO_NEXT_LV), 0x20);
    e = static_cast<TWindowItemString *>(get_array_entry(14));
    e->set_text_entry_string(get_message_10(TEXT_MENU_MONEY), 0x20);
    e = static_cast<TWindowItemString *>(get_array_entry(17));
    e->set_text_entry_string(get_meseta_unit(), 0x20);
    pl = get_player_by_client_id(this->client_index);
    if (pl != NULL) {
        st = &pl->appearance;
        if (st != NULL) {
            v = pl->get_name();
            static_cast<TWindowItemString *>(get_array_entry(0))->set_text_entry_string(v, 0x20);
            v = get_class_name_text(st->char_class);
            static_cast<TWindowItemString *>(get_array_entry(3))->set_text_entry_string(v, 0);
            v = get_section_id_name(st->section_id);
            static_cast<TWindowItemString *>(get_array_entry(4))->set_text_entry_string(v, 0);
        }
        portrait = static_cast<TWindowItemTexture *>(get_array_entry(5));
        portrait->texture_list_slot = &this->body_textures;
        this->body_textures = &pl->body_textures.list;
    }
}

void TWindowSubStatusDisp::vt11() {
    TObjPlayer *p = get_player_by_client_id(client_index);
    player_stats *q;
    TWindowItemNumber *e;
    if (p != NULL) {
        q = p->get_stats();
        if (q != NULL) {
            e = static_cast<TWindowItemNumber *>(get_array_entry(2));
            e->value = p->get_actor_level_index() + 1;
            e = static_cast<TWindowItemNumber *>(get_array_entry(16));
            e->value = q->meseta;
            e = static_cast<TWindowItemNumber *>(get_array_entry(8));
            e->value = q->exp;
            e = static_cast<TWindowItemNumber *>(get_array_entry(12));
            e->value = p->get_next_level_exp() - q->exp;
        }
    }
}

void TWindowSubStatusDisp::vt1() {
    TWindowItemString *e;
    if ((f32)this->open_tick > 7.5f) {
        this->open_tick = 7;
    }
    init_window_layout_entries(&this->entry_list, &TWindowSubStatusDisp::stat_page_layout, this->client_index);
    e = static_cast<TWindowItemString *>(get_array_entry(0));
    e->set_text_entry_string(get_message_10(TEXT_MENU_ATP), 0x20);
    e = static_cast<TWindowItemString *>(get_array_entry(6));
    e->set_text_entry_string(get_message_10(TEXT_MENU_DFP), 0x20);
    e = static_cast<TWindowItemString *>(get_array_entry(12));
    e->set_text_entry_string(get_message_10(TEXT_MENU_MST), 0x20);
    e = static_cast<TWindowItemString *>(get_array_entry(18));
    e->set_text_entry_string(get_message_10(TEXT_MENU_ATA), 0x20);
    e = static_cast<TWindowItemString *>(get_array_entry(24));
    e->set_text_entry_string(get_message_10(TEXT_MENU_EVP), 0x20);
    e = static_cast<TWindowItemString *>(get_array_entry(30));
    e->set_text_entry_string(get_message_10(TEXT_MENU_LCK), 0x20);
}

void TWindowSubStatusDisp::vt12() {
    PlayerRequirementStats cur;
    PlayerRequirementStats req;
    TWindowItemNumber *e2;
    TObjPlayer *pl;
    TWindowItemNumber *e;
    player_stats *q;
    cur.clear_fields();
    req.clear_fields();
    pl = get_player_by_client_id(this->client_index);
    if (pl != NULL) {
        e2 = static_cast<TWindowItemNumber *>(get_array_entry(2));
        e2->value = pl->get_atp_range() + (pl->get_atp() + pl->get_actor_attack_params_atp_min());
        e = static_cast<TWindowItemNumber *>(get_array_entry(8));
        e->value = pl->get_dfp();
        e = static_cast<TWindowItemNumber *>(get_array_entry(20));
        e->value = pl->get_ata();
        e = static_cast<TWindowItemNumber *>(get_array_entry(26));
        e->value = pl->get_evp();
        q = pl->get_stats();
        if (q != NULL) {
            e = static_cast<TWindowItemNumber *>(get_array_entry(14));
            e->value = q->mst;
            e = static_cast<TWindowItemNumber *>(get_array_entry(32));
            e->value = q->lck;
        }
    }
    if (pl->build_player_equipment_requirement_stats(&cur) != 0) {
        build_player_class_stat_template(pl, &req);
#define ROW(idx, k)                                                                                                    \
    e = static_cast<TWindowItemNumber *>(get_array_entry(idx));                                                        \
    e->value = cur.k;                                                                                                  \
    if (req.k <= cur.k) {                                                                                              \
        e->color = 0xFFFFFF00;                                                                                         \
    } else {                                                                                                           \
        e->color = 0xFFFFFFFF;                                                                                         \
    }
        ROW(4, atp)
        ROW(10, dfp)
        ROW(22, ata)
        ROW(28, evp)
        ROW(16, mst)
        ROW(34, lck)
#undef ROW
    }
}

void TWindowSubStatusDisp::vt2() {
    TWindowItemString *entry;
    if ((f32)this->open_tick > 7.5f) {
        this->open_tick = 7;
    }
    init_window_layout_entries(&this->entry_list, &TWindowSubStatusDisp::resistance_layout, this->client_index);
    entry = static_cast<TWindowItemString *>(get_array_entry(0));
    entry->set_text_entry_string(get_message_10(TEXT_MENU_EFR), 0x20);
    entry = static_cast<TWindowItemString *>(get_array_entry(6));
    entry->set_text_entry_string(get_message_10(TEXT_MENU_EIC), 0x20);
    entry = static_cast<TWindowItemString *>(get_array_entry(12));
    entry->set_text_entry_string(get_message_10(TEXT_MENU_ETH), 0x20);
    entry = static_cast<TWindowItemString *>(get_array_entry(18));
    entry->set_text_entry_string(get_message_10(TEXT_MENU_EDK), 0x20);
    entry = static_cast<TWindowItemString *>(get_array_entry(24));
    entry->set_text_entry_string(get_message_10(TEXT_MENU_ELT), 0x20);
}

void TWindowSubStatusDisp::vt13() {
    TObjPlayer *player;
    TWindowItemNumber *entry_2;
    TWindowItemNumber *entry_8;
    TWindowItemNumber *entry_e;
    TWindowItemNumber *entry_20;
    TWindowItemNumber *entry_26;

    player = get_player_by_client_id(this->client_index);
    if (player != NULL) {
        entry_2 = static_cast<TWindowItemNumber *>(this->get_array_entry(2));
        entry_2->value = (s32)player->get_efr();
        entry_8 = static_cast<TWindowItemNumber *>(this->get_array_entry(8));
        entry_8->value = (s32)player->get_eic();
        entry_e = static_cast<TWindowItemNumber *>(this->get_array_entry(14));
        entry_e->value = (s32)player->get_eth();
        entry_20 = static_cast<TWindowItemNumber *>(this->get_array_entry(20));
        entry_20->value = (s32)player->get_edk();
        entry_26 = static_cast<TWindowItemNumber *>(this->get_array_entry(26));
        entry_26->value = (s32)player->get_elt();
    }
}

void TWindowSubStatusDisp::vt3() {
    s32 card_flag;
    TWindowItemString *label;
    TWindowItemNumber *number;
    if ((f32)this->open_tick > 7.5f) {
        this->open_tick = 7;
    }
    init_window_layout_entries(&this->entry_list, &TWindowSubStatusDisp::record_summary_layout, this->client_index);
    label = static_cast<TWindowItemString *>(get_array_entry(0));
    label->set_text_entry_string(get_message_10(TEXT_MENU_ONLINE_BATTLE_RECORD), 0);
    label = static_cast<TWindowItemString *>(get_array_entry(1));
    label->set_text_entry_string(get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_1ST), 0);
    label = static_cast<TWindowItemString *>(get_array_entry(4));
    label->set_text_entry_string(get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_2ND), 0);
    label = static_cast<TWindowItemString *>(get_array_entry(7));
    label->set_text_entry_string(get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_3RD), 0);
    label = static_cast<TWindowItemString *>(get_array_entry(10));
    label->set_text_entry_string(get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_4TH), 0);
    label = static_cast<TWindowItemString *>(get_array_entry(13));
    label->set_text_entry_string(get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_DISCONNECTED), 0);
    number = static_cast<TWindowItemNumber *>(get_array_entry(3));
    number->value = (s32)TAdSinglePlyChrSelectGC::get_online_first_place_count((u16)this->client_index);
    number = static_cast<TWindowItemNumber *>(get_array_entry(6));
    number->value = (s32)TAdSinglePlyChrSelectGC::get_online_second_place_count((u16)this->client_index);
    number = static_cast<TWindowItemNumber *>(get_array_entry(9));
    number->value = (s32)TAdSinglePlyChrSelectGC::get_online_third_place_count((u16)this->client_index);
    number = static_cast<TWindowItemNumber *>(get_array_entry(12));
    number->value = (s32)TAdSinglePlyChrSelectGC::get_online_fourth_place_count((u16)this->client_index);
    card_flag = TAdSinglePlyChrSelectGC::get_online_disconnect_count((u16)this->client_index);
    if (is_battle_mode_running()) {
        card_flag -= 1;
    }
    static_cast<TWindowItemNumber *>(get_array_entry(15))->value = card_flag;
}

void TWindowSubStatusDisp::vt14() {}

void TWindowSubStatusDisp::vt7() {
    TWindowItemString *label;
    TWindowItemNumber *number;
    if ((f32)this->open_tick > 7.5f) {
        this->open_tick = 7;
    }
    init_window_layout_entries(&this->entry_list, &TWindowSubStatusDisp::record_summary_layout, this->client_index);
    label = static_cast<TWindowItemString *>(get_array_entry(0));
    label->set_text_entry_string(get_message_10(TEXT_MENU_OFFLINE_BATTLE_RECORD), 0);
    label = static_cast<TWindowItemString *>(get_array_entry(1));
    label->set_text_entry_string(get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_1ST), 0);
    label = static_cast<TWindowItemString *>(get_array_entry(4));
    label->set_text_entry_string(get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_2ND), 0);
    label = static_cast<TWindowItemString *>(get_array_entry(7));
    label->set_text_entry_string(get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_3RD), 0);
    label = static_cast<TWindowItemString *>(get_array_entry(10));
    label->set_text_entry_string(get_localized_text_entry(TEXT_GROUP_BATTLE_MODE, TEXT_BATTLE_MODE_4TH), 0);
    static_cast<TWindowItemString *>(get_array_entry(13))->hide();
    static_cast<TWindowItemString *>(get_array_entry(14))->hide();
    number = static_cast<TWindowItemNumber *>(get_array_entry(3));
    number->value = (s32)TAdSinglePlyChrSelectGC::get_split_first_place_count((u16)this->client_index);
    number = static_cast<TWindowItemNumber *>(get_array_entry(6));
    number->value = (s32)TAdSinglePlyChrSelectGC::get_split_second_place_count((u16)this->client_index);
    number = static_cast<TWindowItemNumber *>(get_array_entry(9));
    number->value = (s32)TAdSinglePlyChrSelectGC::get_split_third_place_count((u16)this->client_index);
    number = static_cast<TWindowItemNumber *>(get_array_entry(12));
    number->value = (s32)TAdSinglePlyChrSelectGC::get_split_fourth_place_count((u16)this->client_index);
    static_cast<TWindowItemNumber *>(get_array_entry(15))->hide();
}

void TWindowSubStatusDisp::vt18() {}

// rank letters by clear rank
const char *challenge_rank_letters[4] = { "", "B", "A", "S" };

// Best-time records page: TWindowSubStatusDisp::PAGE_OFFLINE_SCORE shows the split-screen record sets.
void TWindowSubStatusDisp::vt4() {
    enum { RecordEntryHidden = 2 };

    if ((f32)open_tick > 7.5f) {
        open_tick = 7;
    }
    init_window_layout_entries(&entry_list, &TWindowSubStatusDisp::rank_time_records_layout, client_index);
    page_indicator->get_type();
    s32 slot = page == PAGE_OFFLINE_SCORE ? RECORD_SET_EP1_SPLIT : RECORD_SET_EP1;
    TWindowItemString *title = static_cast<TWindowItemString *>(get_array_entry(0));
    if (slot == RECORD_SET_EP1) {
        title->set_text_entry_string(get_message_10(TEXT_MENU_ONLINE_CHALLENGE_RANK), 0);
    } else {
        title->set_text_entry_string(get_message_10(TEXT_MENU_OFFLINE_CHALLENGE_RANK), 0);
    }

    title = static_cast<TWindowItemString *>(get_array_entry(1));
    TWindowItemString *spacer = static_cast<TWindowItemString *>(get_array_entry(2));
    TWindowItemString *value = static_cast<TWindowItemString *>(get_array_entry(3));
    const char *player_name = get_challenge_rank_title(client_index);
    if (slot != RECORD_SET_EP1 || player_name == NULL || *player_name == 0) {
        title->flags |= RecordEntryHidden;
        spacer->flags |= RecordEntryHidden;
        value->flags |= RecordEntryHidden;
    } else {
        title->flags &= ~RecordEntryHidden;
        spacer->flags &= ~RecordEntryHidden;
        value->flags &= ~RecordEntryHidden;
        title->set_text_entry_string(get_message_10(TEXT_MENU_CHALLENGE_TITLE), 0);
        value->set_text_entry_string(player_name, 0x20);
        value->color = get_challenge_title_color(client_index);
    }

    title = static_cast<TWindowItemString *>(get_array_entry(4));
    spacer = static_cast<TWindowItemString *>(get_array_entry(5));
    value = static_cast<TWindowItemString *>(get_array_entry(6));
    s32 rank = get_challenge_rank(client_index, slot);
    if (rank == 0) {
        title->flags |= RecordEntryHidden;
        spacer->flags |= RecordEntryHidden;
        value->flags |= RecordEntryHidden;
    } else {
        title->flags &= ~RecordEntryHidden;
        spacer->flags &= ~RecordEntryHidden;
        value->flags &= ~RecordEntryHidden;
        if (slot == RECORD_SET_EP1) {
            title->set_text_entry_string(get_message_10(TEXT_MENU_ONLINE_CHALLENGE_STAGE_RANK), 0);
        } else {
            title->set_text_entry_string(get_message_10(TEXT_MENU_OFFLINE_CHALLENGE_STAGE_RANK), 0);
        }
        value->set_text_entry_string(challenge_rank_letters[rank], 0);
    }

    title = static_cast<TWindowItemString *>(get_array_entry(7));
    spacer = static_cast<TWindowItemString *>(get_array_entry(8));
    value = static_cast<TWindowItemString *>(get_array_entry(9));
    s32 time = get_challenge_set_time(client_index, slot);
    if (time == 0) {
        title->flags |= RecordEntryHidden;
        spacer->flags |= RecordEntryHidden;
        value->flags |= RecordEntryHidden;
    } else {
        title->flags &= ~RecordEntryHidden;
        spacer->flags &= ~RecordEntryHidden;
        value->flags &= ~RecordEntryHidden;
        if (slot == RECORD_SET_EP1) {
            title->set_text_entry_string(get_message_10(TEXT_MENU_ONLINE_CHALLENGE_TIME), 0);
        } else {
            title->set_text_entry_string(get_message_10(TEXT_MENU_OFFLINE_CHALLENGE_TIME), 0);
        }
        text_builder_reset();
        append_play_time(time);
        value->set_text_entry_string(get_shared_text_buffer(), 0x20);
    }

    slot = RECORD_SET_EP2;
    if (page == PAGE_OFFLINE_SCORE) {
        slot = RECORD_SET_EP2_SPLIT;
    }
    title = static_cast<TWindowItemString *>(get_array_entry(10));
    spacer = static_cast<TWindowItemString *>(get_array_entry(11));
    value = static_cast<TWindowItemString *>(get_array_entry(12));
    rank = get_challenge_rank(client_index, slot);
    if (rank == 0) {
        title->flags |= RecordEntryHidden;
        spacer->flags |= RecordEntryHidden;
        value->flags |= RecordEntryHidden;
    } else {
        title->flags &= ~RecordEntryHidden;
        spacer->flags &= ~RecordEntryHidden;
        value->flags &= ~RecordEntryHidden;
        title->set_text_entry_string(get_message_10(TEXT_MENU_EP2_CHALLENGE_STAGE_RANK), 0);
        value->set_text_entry_string(challenge_rank_letters[rank], 0);
    }

    title = static_cast<TWindowItemString *>(get_array_entry(13));
    spacer = static_cast<TWindowItemString *>(get_array_entry(14));
    value = static_cast<TWindowItemString *>(get_array_entry(15));
    time = get_challenge_set_time(client_index, slot);
    if (time == 0) {
        title->flags |= RecordEntryHidden;
        spacer->flags |= RecordEntryHidden;
        value->flags |= RecordEntryHidden;
    } else {
        title->flags &= ~RecordEntryHidden;
        spacer->flags &= ~RecordEntryHidden;
        value->flags &= ~RecordEntryHidden;
        title->set_text_entry_string(get_message_10(TEXT_MENU_EP2_CHALLENGE_TIME), 0);
        text_builder_reset();
        append_play_time(time);
        value->set_text_entry_string(get_shared_text_buffer(), 0x20);
    }
}

void TWindowSubStatusDisp::vt15() {}

void TWindowSubStatusDisp::vt5() {
    s32 type;
    s32 stage_count;
    TWindowItemString *e;
    s32 time;
    s32 i;
    int stage_in_set;
    if ((f32)this->open_tick > 7.5f) {
        this->open_tick = 7;
    }
    init_window_layout_entries(&this->entry_list, &TWindowSubStatusDisp::numbered_times_layout, this->client_index);
    type = get_display_mode();
    e = static_cast<TWindowItemString *>(get_array_entry(0));
    e->set_text_entry_string(get_message_10(status_disp_vt5_message_ids[type]), 0);
    stage_count = challenge_set_stage_count(type);
    i = 0;
    do {
        e = static_cast<TWindowItemString *>(get_array_entry(i + 1));
        stage_in_set = stage_count > i;
        if (!stage_in_set) {
            e->flags |= 2;
        } else {
            time = get_challenge_stage_time(i, this->client_index, type);
            if (time == 0) {
                e->flags |= 2;
            } else {
                e->flags &= ~2;
                text_builder_reset();
                append_padded_number(i + 1, 2);
                text_builder_append(":");
                append_play_time(time);
                e->set_text_entry_string(get_shared_text_buffer(), 0x20);
            }
        }
        i++;
    } while (i < 9);
}

void TWindowSubStatusDisp::vt16() {}

// The record set this page shows: TWindowSubStatusDisp::PAGE_OFFLINE_SCORE shows the split-screen sets.
s32 TWindowSubStatusDisp::get_display_mode() {
    s32 r;
    if (page == PAGE_OFFLINE_SCORE) {
        s8 t = page_indicator->get_type();
        r = RECORD_SET_EP2_SPLIT;
        if (t == 2)
            r = RECORD_SET_EP1_SPLIT;
        return r;
    }
    return page_indicator->get_type() != 2 ? RECORD_SET_EP2 : RECORD_SET_EP1;
}

void TWindowSubStatusDisp::set_requested_page(s16 value) {
    requested_page = value;
}

void TWindowSubStatusDisp::set_scale(f32 x, f32 y) {
    scale_x = x;
    scale_y = y;
}

#include "types.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowBreakIn.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/chat/TWindowSubShortMail.h"
#include "pso/ui/window/TWindowItem.h"

#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/ui/window/WindowLayout.h"

const char *TWindowBreakIn::class_name = "TWindowBreakIn";

BreakInWindowLayout window_break_in_layout_entries = {
    8,
    1,
    {
        { LAYOUT_RECORD_SPRITE_PART,
          { 72.0f, 0.0f },
          { 40.0f, 30.0f },
          137.0f,
          203.0f,
          0.4f,
          0xFFFFFFFF,
          &hud_texlist,
          0,
          6 },
        { LAYOUT_RECORD_SPRITE_PART,
          { 76.0f, 0.0f },
          { 32.0f, 30.0f },
          185.0f,
          62.0f,
          0.6f,
          0xFFFFFFFF,
          &hud_texlist,
          0,
          10 },
        { LAYOUT_RECORD_SPRITE_PART,
          { 48.0f, 0.0f },
          { 40.0f, 30.0f },
          137.0f,
          203.0f,
          0.4f,
          0xFFFFFFFF,
          &hud_texlist,
          0,
          6 },
        { LAYOUT_RECORD_SPRITE_PART,
          { 52.0f, 0.0f },
          { 32.0f, 30.0f },
          224.0f,
          185.0f,
          0.6f,
          0xFFFFFFFF,
          &hud_texlist,
          0,
          10 },
        { LAYOUT_RECORD_SPRITE_PART,
          { 24.0f, 0.0f },
          { 40.0f, 30.0f },
          137.0f,
          203.0f,
          0.4f,
          0xFFFFFFFF,
          &hud_texlist,
          0,
          6 },
        { LAYOUT_RECORD_SPRITE_PART,
          { 28.0f, 0.0f },
          { 32.0f, 30.0f },
          224.0f,
          152.0f,
          0.6f,
          0xFFFFFFFF,
          &hud_texlist,
          0,
          10 },
        { LAYOUT_RECORD_SPRITE_PART,
          { 0.0f, 0.0f },
          { 40.0f, 30.0f },
          137.0f,
          203.0f,
          0.4f,
          0xFFFFFFFF,
          &hud_texlist,
          0,
          6 },
        { LAYOUT_RECORD_SPRITE_PART,
          { 4.0f, 0.0f },
          { 32.0f, 30.0f },
          224.0f,
          119.0f,
          0.6f,
          0xFFFFFFFF,
          &hud_texlist,
          0,
          10 },
    },
};

WindowDescriptor window_break_in_layout = {
    { 112.0f, 30.0f },
    50000.0f,
    &window_break_in_layout_entries,
    0x823,
};

s32 is_guild_card_receive_active(void) {
    return (short_mail_flags >> 1U) & 1;
}

s32 is_com_card_active(void) {
    return (short_mail_flags >> 2U) & 1;
}

s32 TWindowSubShortMail::is_active() {
    return short_mail_flags & 1;
}

s32 is_trade_active(void) {
    return (short_mail_flags >> 3U) & 1;
}

TWindowBreakIn::TWindowBreakIn() : TWindowBase(&window_break_in_layout, 4, get_window_layout_position(170)) {
    m_name = class_name;
}

TWindowBreakIn::~TWindowBreakIn() {}

void TWindowBreakIn::run_task() {
    update_entry_visibility();
    update_window();
    update_window_entry_list(&entry_list);
}

void TWindowBreakIn::render() {
    WindowDrawContext *context = draw_default_entry();
    draw_visible_window_entries(this, &entry_list, context);
}

void TWindowBreakIn::update_entry_visibility() {
    TWindowItem *entry7 = this->get_array_entry(7);
    TWindowItem *entry6 = this->get_array_entry(6);
    TWindowItem *entry5 = this->get_array_entry(5);
    TWindowItem *entry4 = this->get_array_entry(4);
    TWindowItem *entry3 = this->get_array_entry(3);
    TWindowItem *entry2 = this->get_array_entry(2);
    TWindowItem *entry1 = this->get_array_entry(1);
    TWindowItem *entry0 = this->get_array_entry(0);
    if (is_guild_card_receive_active()) {
        if (entry7 != NULL) {
            entry7->show();
        }
        if (entry6 != NULL) {
            entry6->show();
        }
    } else {
        if (entry7 != NULL) {
            entry7->hide();
        }
        if (entry6 != NULL) {
            entry6->hide();
        }
    }
    if (is_com_card_active()) {
        if (entry5 != NULL) {
            entry5->show();
        }
        if (entry4 != NULL) {
            entry4->show();
        }
    } else {
        if (entry5 != NULL) {
            entry5->hide();
        }
        if (entry4 != NULL) {
            entry4->hide();
        }
    }
    if (TWindowSubShortMail::is_active()) {
        if (entry3 != NULL) {
            entry3->show();
        }
        if (entry2 != NULL) {
            entry2->show();
        }
    } else {
        if (entry3 != NULL) {
            entry3->hide();
        }
        if (entry2 != NULL) {
            entry2->hide();
        }
    }
    if (is_trade_active()) {
        if (entry1 != NULL) {
            entry1->show();
        }
        if (entry0 != NULL) {
            entry0->show();
        }
    } else {
        if (entry1 != NULL) {
            entry1->hide();
        }
        if (entry0 != NULL) {
            entry0->hide();
        }
    }
}

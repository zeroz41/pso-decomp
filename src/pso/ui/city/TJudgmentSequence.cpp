#include "types.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/city/TJudgmentSequence.h"
#include "pso/ui/window/MesetaWindowCreate.h"
#include "pso/ui/window/TWindowMeseta.h"
#include "pso/ui/city/TShopSequence.h"

#include "pso/ui/city/TShopWindowBase.h"
#include "pso/ui/city/TShopJudgmentItemWindow.h"
#include "pso/ui/CounterTextLookup.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/window/WindowLayout.h"
#include "ArrayCount.h"

s32 TJudgmentSequence::slot_flags[4];
TJudgmentSequence *judgment_sequence_instance;

const char *TJudgmentSequence::class_name = "TJudgmentSequence";

void TShopWindowBase::send_message(s32 id, s32 flags) {}

void TJudgmentSequence::init_slot_flags() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(TJudgmentSequence::slot_flags); i++) {
        TJudgmentSequence::slot_flags[i] = 0;
    }
}

void TJudgmentSequence::release_slot_flags() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(TJudgmentSequence::slot_flags); i++) {
        TJudgmentSequence::slot_flags[i] = 0;
    }
}

TJudgmentSequence::TJudgmentSequence(TObject *parent, TObjPlayer *player) : TShopSequence(parent) {
    m_name = class_name;
    this->player = player;
    meseta_window = 0;
    counter_camera = NULL;
    judgment_sequence_instance = this;
    set_state(JUDGMENT_RESTORE_PLAYER_STATE);
    TJudgmentSequence::slot_flags[get_split_screen_slot()] = 1;
}

TJudgmentSequence::~TJudgmentSequence() {
    if (counter_camera != NULL) {
        counter_camera->queue_destruction();
        counter_camera = NULL;
    }
    close_message_window();
    if (meseta_window != NULL) {
        meseta_window->close();
        meseta_window = NULL;
    }
    judgment_sequence_instance = NULL;
    TJudgmentSequence::slot_flags[get_split_screen_slot()] = 0;
}

void TJudgmentSequence::update_state() {
    switch (state) {
    case JUDGMENT_RESTORE_PLAYER_STATE:
        restore_player_state();
        break;
    case JUDGMENT_OPEN_GREETING:
        setup_counter_camera();
        break;
    case JUDGMENT_GREETING_ACK:
        handle_confirm();
        break;
    case JUDGMENT_OPEN_ITEM_WINDOW:
        open_judgment_window();
        break;
    case JUDGMENT_CLOSE:
        handle_close_input();
        break;
    case JUDGMENT_ITEM_WINDOW_OPEN:
        break;
    }
}

void TJudgmentSequence::restore_player_state() {
    TShopSequence::restore_player_state();
    set_state(JUDGMENT_OPEN_GREETING);
}

void TJudgmentSequence::setup_counter_camera() {
    NJS_POINT2 pos;
    f32 x;
    pos.x = 332.0f;
    pos.y = 80.0f;
    x = 332.0f;
    create_message_window(get_window_layout_position(44), &pos);
    send_message(TEKKER_TEXT_WELCOME, 1);
    meseta_window = (TWindowBase *)create_meseta_window(((s32)get_player_entity_id()) & 0xFFFF);
    set_state(JUDGMENT_GREETING_ACK);
    counter_camera = set_service_counter_camera(this, 2);
}

void TJudgmentSequence::handle_confirm() {
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        set_state(JUDGMENT_OPEN_ITEM_WINDOW);
    }
}

void TJudgmentSequence::open_judgment_window() {
    TShopJudgmentItemWindow *o = new TShopJudgmentItemWindow(tl_05, this, player);
    o->m_16c = on_judgment_item_window_state_8;
    o->on_close = on_judgment_closed;
    o->on_cancel = on_judgment_cancelled;
    set_state(JUDGMENT_ITEM_WINDOW_OPEN);
}

void TJudgmentSequence::handle_close_input() {
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        TShopSequence::close_window();
        queue_destruction();
    }
}

void TJudgmentSequence::on_judgment_cancelled(TShopWindowBase *window) {
    if (window != NULL) {
        window->send_message(TEKKER_TEXT_GOODBYE, 1);
        window->set_state(JUDGMENT_CLOSE);
    }
}

void on_judgment_item_window_state_8(TShopWindowBase *window) {
    if (window != NULL) {
        window->set_state(JUDGMENT_CLOSE);
    }
}

void TJudgmentSequence::on_judgment_closed(TShopWindowBase *window) {
    if (window != NULL) {
        window->set_state(JUDGMENT_CLOSE);
    }
}

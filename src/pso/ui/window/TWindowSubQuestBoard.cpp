#include "types.h"
#include "pso/ui/window/TWindowSubQuestBoard.h"
#include "pso/quest/TQuestThread.h"
#include "pso/ui/window/TWindowSubQuestBoardSelect.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowSubOption.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowMainMenu.h"

const char *TWindowSubQuestBoard::class_name = "TWindowSubQuestBoard";

int TWindowSubQuestBoardSelect::is_cancelled() {
    return this->state_flags & 0x2;
}

int TWindowSubQuestBoardSelect::is_open() {
    return this->state_flags & 0x1;
}

u8 TWindowSubQuestBoardSelect::get_page_index() {
    return this->slot;
}

TWindowSubQuestBoard::TWindowSubQuestBoard(TObject *object, s32 client) : TObject(object) {
    this->m_name = class_name;
    parent_menu = static_cast<TWindowMainMenu *>(object);
    this->client = client;
    select_window = new TWindowSubQuestBoardSelect();
    this->quest_thread_board = NULL;
    this->state = STATE_INIT;
    TWindowCtrl::set_quest_board_open();
}

TWindowSubQuestBoard::~TWindowSubQuestBoard() {
    TWindowCtrl::clear_quest_board_open();
    if (select_window != NULL) {
        select_window->close();
        select_window = NULL;
    }
}

void TWindowSubQuestBoard::run_task() {
    switch (this->state) {
    case STATE_INIT:
    case STATE_OPEN_SELECT:
        select_window->clear_decided();
        this->state = STATE_SELECT;
    case STATE_SELECT:
        if (select_window->is_cancelled()) {
            parent_menu->on_submenu_closed();
            this->state = STATE_CLOSED;
            break;
        }
        if (select_window->is_open()) {
            this->state = STATE_OPEN_THREAD_BOARD;
        }
        break;
    case STATE_OPEN_THREAD_BOARD:
        this->quest_thread_board =
            TQuestThreadBoard::create_instance(quest_board_handlers[(s8)select_window->get_page_index()].label);
        this->state = STATE_THREAD_BOARD;
    case STATE_THREAD_BOARD:
        if (!this->quest_thread_board->all_parents_unqueued_for_destruction()) {
            this->quest_thread_board = NULL;
            this->state = STATE_OPEN_SELECT;
        }
        break;
    case STATE_CLOSED:
        break;
    }
}

void TWindowSubQuestBoard::render() {}

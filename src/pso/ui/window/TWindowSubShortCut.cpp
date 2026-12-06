#include "types.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowShortCut.h"
#include "pso/ui/window/TWindowSubShortCut.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/system/TextGroup.h"
class TChCrTagPlBack;
struct TWindowShortCut;
#include "pso/ui/chat/TWindowChat.h"

#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowMessageYesNo.h"
#include "pso/ui/window/TWindowSubQuestBoardSelect.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/ui/window/TWindowSubShortCutList.h"
#include "pso/ui/chat/ChatShortcuts.h"
#include "pso/ui/chat/TWindowSubShortMail.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/ui/window/WindowLayout.h"

const char *TWindowSubShortCut::class_name = "TWindowSubShortCut";

void TWindowChat::set_flag1e_bit80() {
    flags |= 0x80;
}

TWindowSubShortCut::TWindowSubShortCut(TObject *parent, s32 client) : TObject(parent) {
    this->m_name = TWindowSubShortCut::class_name;
    parent_menu = static_cast<TWindowMainMenu *>(parent);
    client_id = client;
    this->com_card_list = 0;
    this->menu = 0;
    this->confirm_window = 0;
    this->chat_window = 0;
    this->shortcut_window = 0;
    this->shortcut_slot = 0;
    this->state = SUB_SHORTCUT_STATE_INIT;
}

TWindowSubShortCut::~TWindowSubShortCut() {
    if (chat_window != NULL) {
        chat_window->queue_destruction();
        this->chat_window = 0;
    }
    if (confirm_window != NULL) {
        confirm_window->close();
        this->confirm_window = 0;
    }
    if (shortcut_window != NULL) {
        shortcut_window->close();
        this->shortcut_window = 0;
    }
    if (menu != NULL) {
        menu->close();
        menu = NULL;
    }
    if (com_card_list != NULL) {
        com_card_list->close();
        com_card_list = NULL;
    }
}

void TWindowSubShortCut::run_task() {
    switch (this->state) {
    case SUB_SHORTCUT_STATE_INIT:
    case SUB_SHORTCUT_STATE_OPEN_SHORTCUT_LIST:
        if (this->chat_window != NULL) {
            this->chat_window->queue_destruction();
            this->chat_window = 0U;
        }
        if (this->confirm_window != NULL) {
            this->confirm_window->close();
            this->confirm_window = 0U;
        }
        if (this->shortcut_window != NULL) {
            this->shortcut_window->close();
            this->shortcut_window = 0U;
        }
        if (this->menu != NULL) {
            this->menu->close();
            this->menu = 0U;
        }
        if (com_card_list == NULL) {
            com_card_list = open_com_card_list();
        }
        com_card_list->refresh_entries();
        com_card_list->clear_decided();
        this->state = SUB_SHORTCUT_STATE_SHORTCUT_LIST;
    case SUB_SHORTCUT_STATE_SHORTCUT_LIST:
        if (com_card_list->is_cancelled()) {
            parent_menu->on_submenu_closed();
            this->state = SUB_SHORTCUT_STATE_CLOSED;
            return;
        }
        if (com_card_list->is_decided()) {
            this->state = SUB_SHORTCUT_STATE_OPEN_MENU;
        }
        break;
    case SUB_SHORTCUT_STATE_OPEN_MENU:
        if (this->confirm_window != NULL) {
            this->confirm_window->close();
            this->confirm_window = 0U;
        }
        if (this->menu == NULL) {
            this->menu = open_menu();
        }
        this->menu->clear_flag_and_release();
        this->menu->clear_transition_flag();
        this->state = SUB_SHORTCUT_STATE_MENU;
    case SUB_SHORTCUT_STATE_MENU:
        if (this->menu->is_cancelled()) {
            this->state = SUB_SHORTCUT_STATE_OPEN_SHORTCUT_LIST;
            return;
        }
        if (this->menu->is_decided()) {
            this->state = this->menu->get_selected_value();
            return;
        }
        break;
    case SUB_SHORTCUT_STATE_REGISTER:
        if (this->menu != NULL) {
            this->menu->close();
            this->menu = 0U;
        }
        if (com_card_list != NULL) {
            this->shortcut_slot = com_card_list->get_cursor_value();
            com_card_list->close();
            this->com_card_list = NULL;
        }
        if (this->chat_window == NULL) {
            this->chat_window = new TWindowChat(this, &this->chat_submission);
            this->chat_window->set_keyboard_flag62_bit4();
            this->chat_window->close_and_clear_flag();
            this->chat_window->set_flag1e_bit80();
        }
        this->state = SUB_SHORTCUT_STATE_CHAT_INPUT;
    case SUB_SHORTCUT_STATE_CHAT_INPUT:
        if (this->chat_window->is_visible()) {
            this->state = SUB_SHORTCUT_STATE_OPEN_SHORTCUT_LIST;
            return;
        }
        if (this->chat_window->is_mode_bit4()) {
            this->state = SUB_SHORTCUT_STATE_OPEN_REGISTER_CONFIRM;
            return;
        }
        break;
    case SUB_SHORTCUT_STATE_OPEN_REGISTER_CONFIRM:
        if (this->chat_window != NULL) {
            this->chat_window->queue_destruction();
            this->chat_window = 0U;
        }
        if (this->shortcut_window == NULL) {
            this->shortcut_window = new TWindowShortCut(get_window_layout_position(115), this->shortcut_slot,
                                                        (s32 *)&this->chat_submission);
        }
        if (this->confirm_window == NULL) {
            this->confirm_window = open_confirm_prompt();
        }
        this->state = SUB_SHORTCUT_STATE_REGISTER_CONFIRM;
    case SUB_SHORTCUT_STATE_REGISTER_CONFIRM:
        if (this->confirm_window->is_cancelled()) {
            this->state = SUB_SHORTCUT_STATE_OPEN_SHORTCUT_LIST;
            return;
        }
        if (this->confirm_window->is_child_visible()) {
            if (this->confirm_window->get_selected_value() == 0) {
                store_chat_shortcut(this->shortcut_slot, &this->chat_submission);
                this->state = SUB_SHORTCUT_STATE_OPEN_SHORTCUT_LIST;
                return;
            }
            this->state = SUB_SHORTCUT_STATE_OPEN_SHORTCUT_LIST;
            return;
        }
        break;
    case SUB_SHORTCUT_STATE_DELETE:
        this->menu->open();
        if (this->confirm_window == NULL) {
            this->confirm_window = open_confirm_message();
        }
        this->state = SUB_SHORTCUT_STATE_DELETE_CONFIRM;
    case SUB_SHORTCUT_STATE_DELETE_CONFIRM:
        if (this->confirm_window->is_cancelled()) {
            this->state = SUB_SHORTCUT_STATE_OPEN_MENU;
            return;
        }
        if (this->confirm_window->is_child_visible()) {
            if (this->confirm_window->get_selected_value() == 0) {
                clear_chat_shortcut(com_card_list->get_cursor_value());
                this->state = SUB_SHORTCUT_STATE_OPEN_SHORTCUT_LIST;
                return;
            }
            this->state = SUB_SHORTCUT_STATE_OPEN_MENU;
        }
        break;
    case SUB_SHORTCUT_STATE_CLOSED:
        break;
    }
}

void TWindowSubShortCut::render() {}

TWindowSubShortCutList *TWindowSubShortCut::open_com_card_list() {
    return TWindowSubShortCutList::create(get_window_layout_position(114), shortcut_slot);
}

TWindowMenu *TWindowSubShortCut::open_menu() {
    TWindowMenu *list;
    ChatShortcut *chat_shortcut;

    chat_shortcut = get_chat_shortcut(com_card_list->get_cursor_value());
    list = create_titled_window_menu_default(get_window_layout_position(116), 2,
                                             TWindowSubStatusDisp::get_message_10(TEXT_MENU_REGISTER_TITLE));
    list->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_REGISTER)), 6, SUB_SHORTCUT_STATE_REGISTER);
    if (chat_shortcut->kind.value != CHAT_SHORTCUT_KIND_NONE) {
        list->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_DELETE)), 6, SUB_SHORTCUT_STATE_DELETE);
    } else {
        add_gray_text_entry(list, (const char *)(TWindowSubStatusDisp::get_message_10(TEXT_MENU_DELETE)), 6,
                            SUB_SHORTCUT_STATE_DELETE);
    }
    list->set_flag70_bit10();
    list->update_layout_height(205.0f);
    list->align_menu_entry_positions();
    return list;
}

TWindowMessageYesNo *TWindowSubShortCut::open_confirm_prompt() {
    TWindowMessageYesNo *dialog = TWindowMessageYesNo::create(this, this->client_id, 0, 0);
    open_yes_no_prompt(dialog, (TWindowSubStatusDisp::get_message_10(TEXT_MENU_CONFIRM_TITLE)),
                       (TWindowSubStatusDisp::get_message_10(TEXT_MENU_SHORTCUT_REGISTER_PROMPT)),
                       get_window_layout_position(117), 205.0f);
    dialog->set_choice_menu_flag70_bit10();
    return dialog;
}

TWindowMessageYesNo *TWindowSubShortCut::open_confirm_message() {
    TWindowMessageYesNo *dialog;

    dialog = TWindowMessageYesNo::create(this, this->client_id, 0, 0);
    open_yes_no_prompt(dialog, (TWindowSubStatusDisp::get_message_10(TEXT_MENU_CONFIRM_TITLE)),
                       (TWindowSubStatusDisp::get_message_10(TEXT_MENU_DELETE_PROMPT)), get_window_layout_position(118),
                       205.0f);
    dialog->set_menu_selected_index(1);
    dialog->set_choice_menu_flag70_bit10();
    return dialog;
}

int TWindowSubQuestBoardSelect::is_shortcut_active() {
    return this->state_flags & 0x4;
}

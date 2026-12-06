#include "types.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowSubQuestBoard.h"
#include "pso/quest/TQuestThread.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowSubQuestBoardSelect.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowSubOption.h"
#include "pso/system/task/TObject.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubMagPhoton.h"
#include "pso/ui/window/TWindowKeyBoardHard.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowCheckBox.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowSubShortCutList.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/system/PadRumble.h"
#include "pso/ui/frontend/TAdDialingSelectGC.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/ui/window/DeferredPackets.h"

// The {width, height} of the option value window create_option_value_window opens.
__declspec(section ".rodata") static const NJS_POINT2 option_value_window_size ATTRIBUTE_ALIGN(8) = { 302.0f, 148.0f };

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
    this->state = QUEST_BOARD_STATE_INIT;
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
    case QUEST_BOARD_STATE_INIT:
    case QUEST_BOARD_STATE_OPEN_SELECT:
        select_window->clear_decided();
        this->state = QUEST_BOARD_STATE_SELECT;
    case QUEST_BOARD_STATE_SELECT:
        if (select_window->is_cancelled()) {
            parent_menu->on_submenu_closed();
            this->state = QUEST_BOARD_STATE_CLOSED;
            break;
        }
        if (select_window->is_open()) {
            this->state = QUEST_BOARD_STATE_OPEN_THREAD_BOARD;
        }
        break;
    case QUEST_BOARD_STATE_OPEN_THREAD_BOARD:
        this->quest_thread_board =
            TQuestThreadBoard::create_instance(quest_board_handlers[(s8)select_window->get_page_index()].label);
        this->state = QUEST_BOARD_STATE_THREAD_BOARD;
    case QUEST_BOARD_STATE_THREAD_BOARD:
        if (!this->quest_thread_board->all_parents_unqueued_for_destruction()) {
            this->quest_thread_board = NULL;
            this->state = QUEST_BOARD_STATE_OPEN_SELECT;
        }
        break;
    case QUEST_BOARD_STATE_CLOSED:
        break;
    }
}

void TWindowSubQuestBoard::render() {}

void set_card_flags_direct(s32 client_id, s32 value) {
    set_card_window_flags(client_id, value, -2);
}

void set_card_flags_scaled(s32 client_id, s32 value) {
    set_card_window_flags(client_id, value * 2, -3);
}

void set_card_flag_4(s32 client_id, s32 value) {
    set_card_window_flags(client_id, value * 4, -5);
}

void clear_card_window_flags(s32 client_id, s32 value) {
    set_card_window_flags(client_id, value * 8, -9);
}

void set_card_window_flags(s32 client_id, s32 value) {
    set_card_window_flags(client_id, value << 8, -0x301);
}

void set_board_flags(s32 client_id, s32 value) {
    set_card_window_flags(client_id, value << 10, -0x1C01);
}

TWindowSubOption::TWindowSubOption(TWindowMainMenu *parent, s32 client) : TObject(parent) {
    this->parent = parent;
    client_id = client;
    menu = create_option_menu_window();
    value_window = 0;
    state = SUB_OPTION_STATE_INIT;
}

TWindowSubOption::~TWindowSubOption() {
    if (value_window != 0) {
        value_window->close();
        value_window = 0;
    }
    if (menu != NULL) {
        menu->close();
        menu = NULL;
    }
}

void TWindowSubOption::run_task() {
    s32 t;
    switch (state) {
    case SUB_OPTION_STATE_INIT:
    case SUB_OPTION_STATE_OPEN_MENU:
        if (value_window != 0U) {
            value_window->close();
            value_window = 0U;
        }
        menu->clear_flag_and_release();
        state = SUB_OPTION_STATE_MENU;
    case SUB_OPTION_STATE_MENU:
        if (menu->is_cancelled()) {
            parent->on_submenu_closed();
            state = SUB_OPTION_STATE_CLOSED;
            break;
        }
        if (menu->is_decided()) {
            state = SUB_OPTION_STATE_OPEN_VALUE_WINDOW;
        }
        break;
    case SUB_OPTION_STATE_OPEN_VALUE_WINDOW:
        t = menu->get_selected_value();
        value_window = create_option_value_window(t);
        state = SUB_OPTION_STATE_VALUE_WINDOW;
    case SUB_OPTION_STATE_VALUE_WINDOW:
        this->update_photon_selection();
        update_quest_board_card_flags();
        if (value_window->is_cancelled()) {
            state = SUB_OPTION_STATE_OPEN_MENU;
        }
        break;
    }
}

void TWindowSubOption::render() {}

TWindowMenu *TWindowSubOption::create_option_menu_window() {
    TWindowMenu *titled_window_menu;

    titled_window_menu = create_titled_window_menu(
        get_window_layout_position(21), 6, TWindowSubStatusDisp::get_message_10(TEXT_MENU_OPTIONS_TITLE), client_id);
    if (!is_split_screen()) {
        titled_window_menu->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_MAP_DIRECTION)), 6,
                                           GAME_OPTION_MAP_DIRECTION);
    }
    titled_window_menu->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_BUTTON_CONFIG)), 6,
                                       GAME_OPTION_BUTTON_CONFIG);
    titled_window_menu->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_CURSOR_POSITION)), 6,
                                       GAME_OPTION_CURSOR_POSITION);
    titled_window_menu->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_MESSAGE_SPEED)), 6,
                                       GAME_OPTION_MESSAGE_SPEED);
    titled_window_menu->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_RUMBLE)), 6, GAME_OPTION_RUMBLE);
    if (!is_split_screen()) {
        titled_window_menu->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_AUTO_DISCONNECT)), 6,
                                           GAME_OPTION_AUTO_DISCONNECT);
    }
    titled_window_menu->set_flag70_bit10();
    titled_window_menu->update_layout_height(195.0f);
    titled_window_menu->align_menu_entry_positions();
    titled_window_menu->set_depth(get_main_menu_layer_depth((u8 *)parent, 0));
    return titled_window_menu;
}

TWindowCheckBox *TWindowSubOption::create_option_value_window(s32 option) {
    s16 value;
    TWindowCheckBox *window;
    s32 flag;
    window = TWindowCheckBox::create(get_window_layout_position(22), &option_value_window_size, (s32)client_id);
    switch (option) {
    case GAME_OPTION_MAP_DIRECTION:
        window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MAP_DIRECTION));
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MAP_DIRECTION_FIXED), 0);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MAP_DIRECTION_NON_FIXED), 1);
        value = is_card_flag_set(client_id);
        break;
    case GAME_OPTION_BUTTON_CONFIG:
        window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_BUTTON_CONFIG));
        window->draw_status(TWindowSubStatusDisp::get_message_10(TEXT_MENU_BUTTON_CONFIG_L_CAMERA), 0);
        window->draw_status(TWindowSubStatusDisp::get_message_10(TEXT_MENU_BUTTON_CONFIG_R_CAMERA), 1);
        value = TWindowKeyBoardHard::test_card_flag_2(client_id);
        break;
    case GAME_OPTION_CURSOR_POSITION:
        window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CURSOR_POSITION));
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CURSOR_POSITION_SAVED), 0);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CURSOR_POSITION_NON_SAVED), 1);
        value = test_keyboard_card_flag4(client_id);
        break;
    case GAME_OPTION_RUMBLE:
        window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_RUMBLE));
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ON), 0);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_OFF), 1);
        flag = TWindowKeyBoardHard::test_card_flag_8(client_id);
        vibration = flag;
        value = (s16)flag;
        break;
    case GAME_OPTION_MESSAGE_SPEED:
        window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MESSAGE_SPEED));
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MESSAGE_SPEED_SLOW), 0);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MESSAGE_SPEED_NORMAL), 1);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MESSAGE_SPEED_FAST), 2);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MESSAGE_SPEED_VERY_FAST), 3);
        value = TWindowSubStatusDisp::get_card_window_flags(client_id);
        break;
    case GAME_OPTION_AUTO_DISCONNECT:
        window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_AUTO_DISCONNECT));
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_AUTO_DISCONNECT_15_MINUTES), 0);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_AUTO_DISCONNECT_30_MINUTES), 1);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_AUTO_DISCONNECT_45_MINUTES), 2);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_AUTO_DISCONNECT_60_MINUTES), 3);
        value = get_idle_timeout_setting(client_id);
        break;
    }
    window->set_selected_index(value);
    window->set_flag70_bit10();
    window->set_depth(get_main_menu_layer_depth((u8 *)parent, 1));
    return window;
}

void TWindowSubOption::update_quest_board_card_flags() {
    s32 selected_menu_value;
    s32 value;

    selected_menu_value = menu->get_selected_value();
    value = value_window->update_selected_item();
    switch (selected_menu_value) {
    case GAME_OPTION_MAP_DIRECTION:
        set_card_flags_direct(client_id, value);
        return;
    case GAME_OPTION_BUTTON_CONFIG:
        set_card_flags_scaled(client_id, value);
        return;
    case GAME_OPTION_CURSOR_POSITION:
        set_card_flag_4(client_id, value);
        return;
    case GAME_OPTION_RUMBLE:
        clear_card_window_flags(client_id, value);
        return;
    case GAME_OPTION_MESSAGE_SPEED:
        set_card_window_flags(client_id, value);
        return;
    case GAME_OPTION_AUTO_DISCONNECT:
        set_board_flags(client_id, value);
        return;
    }
}

void TWindowSubOption::update_photon_selection() {
    s32 selected_menu_value;
    s32 value;

    selected_menu_value = menu->get_selected_value();
    value = value_window->update_selected_item();
    if ((selected_menu_value == GAME_OPTION_RUMBLE) && ((s8)vibration != value)) {
        (vibration) = (u8)value;
        if ((s8)vibration == 0) {
            start_pad_rumble_client(0xC0, 15, (s16)client_id);
        }
    }
}

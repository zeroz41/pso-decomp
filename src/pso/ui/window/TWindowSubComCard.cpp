#include "pso/player/GuildCardEntry.h"
#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/window/TWindowKeyBoardSoft.h"
#include "pso/quest/TQuestThread.h"
#include "pso/ui/window/TWindowUserSort.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/map/FloorArea.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjAction.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/network/protocol/choice_search.h"
#include "pso/system/ControllerInput.h"

#include "types.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/ui/window/TWindowChoiceSetting.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/network/TPacket.h"
#include "pso/system/ControllerInputState.h"
#include "pso/system/TextGroup.h"

class TChCrTagPlBack;
#include "pso/ui/window/TWindowComCard.h"
#include "pso/network/TProtocol.h"
#include "pso/network/GuildCardRecord.h"

#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowMenuInfomation.h"
#include "pso/ui/window/TWindowKeyBoardHard.h"
#include "pso/ui/window/TWindowLockOn.h"
#include "pso/ui/window/TWindowMakeTeam.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowMessageYesNo.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowShortListCtrl.h"
#include "pso/ui/chat/TWindowSubShortMail.h"
#include "pso/ui/frontend/TAdChrSelASlotGC.h"

#include "pso/ui/chat/ShortMail.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowBreakIn.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/network/client_id.h"
#include "pso/system/SoundEffect.h"
#include "pso/ui/window/TWindowSubComCard_CardSlots.h"
#include "pso/ui/window/TWindowItemString.h"

const char *TWindowSubComCard::class_name = "TWindowSubComCard";

// Window sizes {width, height} passed to TWindowMessage::create / the choice-setting window.
static const f32 com_card_layout_message_size[2] = { 188.0f, 120.0f };
static const f32 com_card_choice_list_size[2] = { 405.0f, 144.0f };
static const f32 com_card_entry_list_size[2] = { 405.0f, 144.0f };
static const f32 choice_search_result_message_size[2] = { 206.0f, 122.0f };
static const f32 com_card_message_size[2] = { 206.0f, 82.0f };
static const s32 com_card_help_message_ids[] = {
    TEXT_MENU_GUILD_CARD_HELP_MY_CARD,
    TEXT_MENU_GUILD_CARD_HELP_CARD_LIST,
    TEXT_MENU_GUILD_CARD_HELP_SEARCH_RESULT,
    TEXT_MENU_GUILD_CARD_HELP_CHOICE_SEARCH,
    TEXT_MENU_GUILD_CARD_HELP_CHOICE_SETTING,
    TEXT_MENU_GUILD_CARD_HELP_BLOCK_SENDER,
    0,
};

void TWindowMenu::mark_selected_value() {
    set_marked_row((s16)get_selected_value());
}

void TWindowMenuInfomation::set_cursor_ignores_main_stick() {
    state_flags |= STATE_FLAG_CURSOR_IGNORES_MAIN_STICK;
}

void TWindowMenu::set_marked_row(s16 row) {
    marked_row = row;
}

s16 TWindowMenu::get_entry_count() {
    return entry_count;
}

void TKeyBoardControl::set_soft_cursor_ignores_main_stick() {
    if (m_soft != NULL) {
        m_soft->set_cursor_ignores_main_stick();
    }
}

char *GuildCardRecord::get_sub_obj() {
    return name;
}

char *GuildCardRecord::get_ship_name() {
    return ship_name;
}

char *get_guild_card_block_name(GuildCardRecord *entry) {
    return entry->block_name;
}

char *GuildCardRecord::get_team_name() {
    return team_name;
}

GuildCardRecord *get_selected_guild_card_record(void) {
    return &selected_guild_card_record;
}

void TWindowSubComCard::set_choice_search_disabled(s32 client_id, s32 disabled) {
    set_saved_option_bits(client_id, disabled << 18, ~SAVED_OPTION_CHOICE_SEARCH_DISABLED);
}

TWindowSubComCard::TWindowSubComCard(TObject *parent, s32 client) : TObject(parent) {
    m_name = class_name;
    this->parent_menu = (TWindowMainMenu *)parent;
    client_id = client;
    this->menu_window = 0;
    this->com_card_menu = 0;
    this->com_card_window = NULL;
    this->user_sort_window = NULL;
    this->sub_menu = 0;
    this->message_window = 0;
    this->confirm_window = NULL;
    this->keyboard = 0;
    this->card_list = 0;
    this->entry_list_window = NULL;
    this->search_options = NULL;
    this->dirty_flags = 0;
    this->selected_card = -1;
    clear_choice_search_selections(choice_selections.entries);
    this->state = STATE_INIT;
}

TWindowSubComCard::~TWindowSubComCard() {
    handle_close_flag();
    send_state_if_dirty();
    if (state == STATE_WAIT_FOR_MEET_USER) {
        TWindowCtrl::unlock_client_main_menu(client_id);
    }
    if (entry_list_window != NULL) {
        entry_list_window->close();
        entry_list_window = NULL;
    }
    if (confirm_window != NULL) {
        confirm_window->close();
        confirm_window = NULL;
    }
    if (card_list != NULL) {
        card_list->close();
        card_list = NULL;
    }
    if (keyboard != NULL) {
        keyboard->queue_destruction();
        keyboard = NULL;
    }
    if (sub_menu != NULL) {
        sub_menu->close();
        sub_menu = NULL;
    }
    if (com_card_menu != NULL) {
        com_card_menu->close();
        com_card_menu = NULL;
    }
    if (user_sort_window != NULL) {
        user_sort_window->close();
        user_sort_window = NULL;
    }
    if (com_card_window != NULL) {
        com_card_window->close();
        com_card_window = NULL;
    }
    if (message_window != NULL) {
        message_window->close();
        message_window = NULL;
    }
    if (menu_window != NULL) {
        menu_window->close();
        menu_window = NULL;
    }
}

void TWindowSubComCard::run_task() {
    char *text;
    CharacterSaveRecord *character_save_record;
    CharacterSaveRecord *option_record;
    CharacterSaveRecord *chosen_record;
    GuildCardEntry *own_card;
    s32 idle_ticks;
    GuildCardRecord *record;
    s32 selected_value;
    switch (this->state) {
    case STATE_INIT:
    case STATE_OPEN_MENU:
        this->send_state_if_dirty();
        if (this->keyboard != NULL) {
            this->keyboard->queue_destruction();
            this->keyboard = NULL;
        }
        if (this->entry_list_window != NULL) {
            this->entry_list_window->close();
            this->entry_list_window = NULL;
        }
        if (this->confirm_window != NULL) {
            this->confirm_window->close();
            this->confirm_window = NULL;
        }
        if (this->card_list != NULL) {
            this->card_list->close();
            this->card_list = NULL;
        }
        if (this->sub_menu != NULL) {
            this->sub_menu->close();
            this->sub_menu = NULL;
        }
        if (this->com_card_menu != NULL) {
            this->com_card_menu->close();
            this->com_card_menu = NULL;
        }
        if (this->user_sort_window != NULL) {
            this->user_sort_window->close();
            this->user_sort_window = NULL;
        }
        if (this->com_card_window != NULL) {
            this->com_card_window->close();
            this->com_card_window = NULL;
        }
        if (this->message_window != NULL) {
            this->message_window->close();
            this->message_window = NULL;
        }
        if (this->menu_window == NULL) {
            this->menu_window = this->create_menu();
        }
        if (this->message_window == NULL) {
            this->message_window = this->open_layout_window();
            this->shown_message = -1;
        }
        this->menu_window->clear_flag_and_release();
        this->state = STATE_MENU;
    case STATE_MENU:
        this->set_help_message((int)this->menu_window->get_cursor_pos());
        if (this->menu_window->is_cancelled()) {
            this->parent_menu->on_submenu_closed();
            this->state = STATE_CLOSED;
            return;
        }
        if (this->menu_window->is_decided()) {
            if (this->message_window != NULL) {
                this->message_window->close();
                this->message_window = NULL;
            }
            this->state = this->menu_window->get_selected_value();
            return;
        }
        break;
    case STATE_OPEN_MY_CARD_MENU:
        if (this->sub_menu != NULL) {
            this->sub_menu->close();
            this->sub_menu = NULL;
        }
        if (this->com_card_window == NULL) {
            this->com_card_window = create_com_card_window(get_window_layout_position(129));
        }
        if (this->com_card_menu == NULL) {
            this->com_card_menu = this->create_send_action_menu();
        }
        this->com_card_menu->clear_flag_and_release();
        this->com_card_menu->clear_transition_flag();
        this->state = STATE_MY_CARD_MENU;
    case STATE_MY_CARD_MENU:
        if (this->com_card_menu->is_cancelled()) {
            this->state = STATE_OPEN_MENU;
            return;
        }
        if (this->com_card_menu->is_decided()) {
            this->state = this->com_card_menu->get_selected_value();
            return;
        }
        break;
    case STATE_OPEN_SEND_PLAYER_LIST:
        if (this->sub_menu == NULL) {
            this->sub_menu = create_player_list_menu();
        }
        this->com_card_menu->open();
        this->state = STATE_SEND_PLAYER_LIST;
    case STATE_SEND_PLAYER_LIST:
        if (this->sub_menu->is_cancelled()) {
            this->state = STATE_OPEN_MY_CARD_MENU;
            return;
        }
        if (this->sub_menu->is_decided()) {
            send_guild_card_to_client(this->sub_menu->get_selected_value());
            this->state = STATE_OPEN_CARD_SENT_MESSAGE;
            return;
        }
        break;
    case STATE_OPEN_CARD_SENT_MESSAGE:
        if (this->sub_menu != NULL) {
            this->sub_menu->close();
            this->sub_menu = NULL;
        }
        if (this->sub_menu == NULL) {
            this->sub_menu = this->create_single_entry_window();
        }
        this->state = STATE_CARD_SENT_MESSAGE;
    case STATE_CARD_SENT_MESSAGE:
        if (test_pressed_buttons_with_cstick(&controller_input_state.controllers[0], BUTTON_B | BUTTON_A) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_B | BUTTON_A)) {
            this->state = STATE_OPEN_MY_CARD_MENU;
            return;
        }
        break;
    case STATE_OPEN_WRITE_MY_COMMENT:
        if (this->com_card_menu != NULL) {
            this->com_card_menu->close();
            this->com_card_menu = NULL;
        }
        if (this->com_card_window != NULL) {
            this->com_card_window->close();
            this->com_card_window = NULL;
        }
        if (this->menu_window != NULL) {
            this->menu_window->close();
            this->menu_window = NULL;
        }
        this->keyboard = create_keyboard();
        this->state = STATE_WRITE_MY_COMMENT;
    case STATE_WRITE_MY_COMMENT:
        if (this->keyboard->is_cancelled()) {
            this->state = STATE_OPEN_MENU;
            return;
        }
        if (this->keyboard->is_confirmed()) {
            text = this->keyboard->realloc_buffer();
            mask_profanity_words(text, get_shared_text_buffer());
            own_card = get_own_guild_card();
            own_card->set_text(get_shared_text_buffer());
            delete[] text;
            this->state = STATE_OPEN_MENU;
            return;
        }
        break;
    case STATE_OPEN_CARD_LIST:
        if (this->com_card_menu != NULL) {
            this->com_card_menu->close();
            this->com_card_menu = NULL;
        }
        if (this->message_window == NULL) {
            this->message_window = this->create();
            this->message_window->hide_window();
            this->shown_message = -1;
        }
        if (this->card_list == NULL) {
            this->card_list = open_all_cards_list();
        }
        if (this->com_card_window == NULL) {
            this->selected_card = this->card_list->get_selected_value();
            this->com_card_window = send_command(this->selected_card);
        }
        this->message_window->snap_to(get_window_layout_position(153));
        this->message_window->request_close();
        this->card_list->clear_flag_and_release();
        this->state = STATE_CARD_LIST;
    case STATE_CARD_LIST:
        update_display_value(this->card_list, this->com_card_window, &this->selected_card);
        this->set_card_index(this->card_list->get_selected_value());
        if (test_pressed_buttons_with_cstick(&controller_input_state.controllers[0], BUTTON_X)) {
            if (this->message_window->is_open_and_unblocked()) {
                this->message_window->request_close();
            } else {
                this->message_window->request_show();
            }
        }
        if (this->card_list->is_cancelled()) {
            this->state = STATE_OPEN_MENU;
            return;
        }
        if (this->card_list->is_decided()) {
            this->state = STATE_OPEN_CARD_MENU;
            return;
        }
        break;
    case STATE_OPEN_CARD_MENU:
        if (this->message_window != NULL) {
            this->message_window->close();
            this->message_window = NULL;
        }
        if (this->confirm_window != NULL) {
            this->confirm_window->close();
            this->confirm_window = NULL;
        }
        if (this->sub_menu != NULL) {
            this->sub_menu->close();
            this->sub_menu = NULL;
        }
        if (this->com_card_window != NULL) {
            this->com_card_window->close();
            this->com_card_window = NULL;
        }
        if (this->com_card_menu == NULL) {
            this->com_card_menu = this->open_menu();
        }
        this->com_card_menu->clear_transition_flag();
        this->com_card_menu->clear_flag_and_release();
        this->state = STATE_CARD_MENU;
    case STATE_CARD_MENU:
        if (this->com_card_menu->is_cancelled()) {
            this->state = STATE_OPEN_CARD_LIST;
            return;
        }
        if (this->com_card_menu->is_decided()) {
            this->state = this->com_card_menu->get_selected_value();
            return;
        }
        break;
    case STATE_SEARCH:
        send_find_user_for_selected_card();
        this->state = STATE_SEARCH_SENT;
    case STATE_SEARCH_SENT:
        this->state = STATE_OPEN_CARD_LIST;
        return;
    case STATE_OPEN_VIEW_COMMENT:
        if (this->com_card_menu != NULL) {
            this->com_card_menu->close();
            this->com_card_menu = NULL;
        }
        if (this->message_window == NULL) {
            this->message_window = this->create();
            this->shown_message = -1;
        }
        this->set_card_index(this->card_list->get_selected_value());
        this->state = STATE_VIEW_COMMENT;
    case STATE_VIEW_COMMENT:
        if (test_pressed_buttons_with_cstick(&controller_input_state.controllers[0], BUTTON_B | BUTTON_A) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_B | BUTTON_A)) {
            this->state = STATE_OPEN_CARD_LIST;
            return;
        }
        break;
    case STATE_OPEN_WRITE_COMMENT:
        if (this->com_card_menu != NULL) {
            this->com_card_menu->close();
            this->com_card_menu = NULL;
        }
        if (this->card_list != NULL) {
            this->selected_card = this->card_list->get_selected_value();
            this->card_list->close();
            this->card_list = NULL;
        }
        if (this->menu_window != NULL) {
            this->menu_window->close();
            this->menu_window = NULL;
        }
        this->keyboard = create_keyboard(this->selected_card);
        this->state = STATE_WRITE_COMMENT;
    case STATE_WRITE_COMMENT:
        if (this->keyboard->is_cancelled()) {
            this->state = STATE_OPEN_MENU;
            return;
        }
        if (this->keyboard->is_confirmed()) {
            text = this->keyboard->realloc_buffer();
            mask_profanity_words(text, get_shared_text_buffer());
            set_card_text(this->selected_card, get_shared_text_buffer());
            delete[] text;
            this->state = STATE_OPEN_MENU;
            return;
        }
        break;
    case STATE_OPEN_DELETE_PROMPT:
        this->com_card_menu->open();
        this->confirm_window = this->create_delete_card_prompt();
        this->state = STATE_DELETE_PROMPT;
    case STATE_DELETE_PROMPT:
        if (this->confirm_window->is_cancelled()) {
            this->state = STATE_OPEN_CARD_MENU;
            return;
        }
        if (this->confirm_window->is_child_visible()) {
            if (this->confirm_window->get_selected_value() == 0) {
                remove_card_at(this->card_list->get_selected_value());
                this->state = STATE_OPEN_MENU;
                return;
            }
            this->state = STATE_OPEN_CARD_MENU;
            return;
        }
        break;
    case STATE_SORT_NEXT_CARD:
        this->card_list->clear_flag_and_release();
        this->state = STATE_SORT_CARD_LIST;
    case STATE_SORT_CARD_LIST:
        update_display_value(this->card_list, this->com_card_window, &this->selected_card);
        if (this->card_list->is_cancelled()) {
            this->state = STATE_OPEN_MENU;
            return;
        }
        if (this->card_list->is_decided()) {
            this->state = STATE_SORT_MARK_CARD;
            return;
        }
        break;
    case STATE_SORT_MARK_CARD:
        if (this->com_card_menu != NULL) {
            this->com_card_menu->close();
            this->com_card_menu = NULL;
        }
        if (this->card_list == NULL) {
            this->card_list = open_all_cards_list();
        }
        if (this->com_card_window == NULL) {
            this->selected_card = this->card_list->get_selected_value();
            this->com_card_window = send_command(this->selected_card);
        }
        this->card_list->mark_selected_value();
        this->card_list->clear_flag_and_release();
        this->state = STATE_SORT_SWAP_TARGET_LIST;
    case STATE_SORT_SWAP_TARGET_LIST:
        update_display_value(this->card_list, this->com_card_window, &this->selected_card);
        if (this->card_list->is_cancelled()) {
            this->card_list->reset_selection();
            this->state = STATE_OPEN_MENU;
            return;
        }
        if (this->card_list->is_decided()) {
            swap_cards((int)this->card_list->get_selected_index(), (this->card_list->get_selected_value()));
            this->card_list->reset_selection();
            this->card_list->refresh_page();
            this->state = STATE_SORT_NEXT_CARD;
            return;
        }
        break;
    case STATE_OPEN_SEARCH_RESULT_LIST:
        if (this->com_card_menu != NULL) {
            this->com_card_menu->close();
            this->com_card_menu = NULL;
        }
        if (this->user_sort_window != NULL) {
            this->user_sort_window->close();
            this->user_sort_window = NULL;
        }
        this->sub_menu = this->create_result_list_menu();
        this->sub_menu->add_text_entry("", 0x15, -1);
        rebuild_com_card_list(this->sub_menu);
        this->state = STATE_SEARCH_RESULT_LIST;
    case STATE_SEARCH_RESULT_LIST:
        if (is_com_card_active()) {
            rebuild_com_card_list(this->sub_menu);
        }
        if (this->sub_menu->is_cancelled()) {
            this->state = STATE_OPEN_MENU;
            return;
        }
        if (this->sub_menu->is_decided()) {
            find_and_load_com_card(this->sub_menu->get_selected_value());
            this->state = STATE_OPEN_SEARCH_RESULT_MENU;
            return;
        }
        break;
    case STATE_OPEN_SEARCH_RESULT_MENU:
        if (this->sub_menu != NULL) {
            this->sub_menu->close();
            this->sub_menu = NULL;
        }
        if (this->user_sort_window == NULL) {
            record = get_selected_guild_card_record();
            this->user_sort_window = new TWindowUserSort(get_window_layout_position(138), record);
        }
        if (this->com_card_menu == NULL) {
            this->com_card_menu = this->create_contact_menu();
        }
        this->state = STATE_SEARCH_RESULT_MENU;
    case STATE_SEARCH_RESULT_MENU:
        if (this->com_card_menu->is_cancelled()) {
            this->state = STATE_OPEN_SEARCH_RESULT_LIST;
            return;
        }
        if (this->com_card_menu->is_decided()) {
            this->state = this->com_card_menu->get_selected_value();
            return;
        }
        break;
    case STATE_OPEN_MAIL_KEYBOARD:
        if (this->confirm_window != NULL) {
            this->confirm_window->close();
            this->confirm_window = NULL;
        }
        if (this->sub_menu != NULL) {
            this->sub_menu->close();
            this->sub_menu = NULL;
        }
        if (this->com_card_menu != NULL) {
            this->com_card_menu->close();
            this->com_card_menu = NULL;
        }
        if (this->user_sort_window != NULL) {
            this->user_sort_window->close();
            this->user_sort_window = NULL;
        }
        if (this->menu_window != NULL) {
            this->menu_window->close();
            this->menu_window = NULL;
        }
        if (this->keyboard == NULL) {
            this->keyboard = TWindowSubShortMail::create_keyboard();
        }
        this->keyboard->set_position(get_window_layout_position(187));
        reinterpret_cast<TKeyBoardControl *>(keyboard)->clear_keyboard_confirmed();
        this->keyboard->show();
        this->state = STATE_MAIL_KEYBOARD;
    case STATE_MAIL_KEYBOARD:
        if (this->keyboard->is_cancelled()) {
            this->state = STATE_OPEN_MENU;
            return;
        }
        if (this->keyboard->is_confirmed()) {
            this->state = STATE_OPEN_SEND_MAIL_PROMPT;
            return;
        }
        break;
    case STATE_OPEN_SEND_MAIL_PROMPT:
        this->keyboard->set_position(get_window_layout_position(188));
        this->keyboard->hide();
        this->confirm_window = TWindowSubShortMail::open_send_confirm_prompt(this, client_id);
        this->state = STATE_SEND_MAIL_PROMPT;
    case STATE_SEND_MAIL_PROMPT:
        if (this->confirm_window->is_cancelled()) {
            this->state = STATE_OPEN_MAIL_KEYBOARD;
            return;
        }
        if (this->confirm_window->is_child_visible()) {
            if (this->confirm_window->get_selected_value() == 0) {
                this->send_short_mail();
                this->state = STATE_OPEN_MENU;
                return;
            }
            this->state = STATE_OPEN_MAIL_KEYBOARD;
            return;
        }
        break;
    case STATE_MEET_USER:
        jump_to_guild_card_owner(get_selected_guild_card_record());
        TWindowCtrl::lock_client_main_menu(this->client_id);
        this->wait_ticks = 0;
        this->state = STATE_WAIT_FOR_MEET_USER;
    case STATE_WAIT_FOR_MEET_USER:
        idle_ticks = this->wait_ticks;
        this->wait_ticks = (idle_ticks + 1);
        if ((f32)idle_ticks > 450.0f) {
            TWindowCtrl::unlock_client_main_menu(this->client_id);
            this->parent_menu->on_submenu_closed();
            this->state = STATE_CLOSED;
            return;
        }
        break;
    case STATE_REQUEST_CHOICE_SEARCH_OPTIONS:
    case STATE_REQUEST_CHOICE_SETTING_OPTIONS:
        if (get_choice_search_options() == NULL) {
            TLobby::protocol_instance->send_choice_search_options_request();
        }
        if (this->state == STATE_REQUEST_CHOICE_SEARCH_OPTIONS) {
            this->state = STATE_WAIT_CHOICE_SEARCH_OPTIONS;
        } else {
            this->state = STATE_WAIT_CHOICE_SETTING_OPTIONS;
        }
    case STATE_WAIT_CHOICE_SEARCH_OPTIONS:
    case STATE_WAIT_CHOICE_SETTING_OPTIONS:
        if (test_pressed_buttons_with_cstick(&controller_input_state.controllers[0], BUTTON_B) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_B)) {
            play_sound_effect(0x52F16, 0, 0, 0);
            this->state = STATE_OPEN_MENU;
        }
        if (get_choice_search_options() != NULL) {
            if (this->search_options == NULL) {
                this->search_options = get_choice_search_options();
                character_save_record = get_character_save_record(0xFFFF);
                rebuild_choice_search_selections(&choice_selections, this->search_options);
                rebuild_choice_search_selections(&character_save_record->choice_search, this->search_options);
            }
            if (this->state == STATE_WAIT_CHOICE_SEARCH_OPTIONS) {
                this->state = STATE_OPEN_CHOICE_SEARCH_LIST;
                return;
            }
            this->state = STATE_OPEN_CHOICE_SETTING_LIST;
            return;
        }
        break;
    case STATE_OPEN_CHOICE_SEARCH_LIST:
        if (this->com_card_menu != NULL) {
            this->com_card_menu->close();
            this->com_card_menu = NULL;
        }
        if (this->entry_list_window == NULL) {
            this->entry_list_window = this->create_choice_search_window();
        }
        this->entry_list_window->expand_to_height(148.0f);
        this->entry_list_window->clear_decided();
        this->state = STATE_CHOICE_SEARCH_LIST;
    case STATE_CHOICE_SEARCH_LIST:
        if (this->entry_list_window->is_cancelled() != 0) {
            this->state = STATE_OPEN_MENU;
            return;
        }
        if (this->entry_list_window->is_decided()) {
            if (this->entry_list_window->get_selected_entry_id() == 0) {
                this->state = STATE_SEND_CHOICE_SEARCH;
                return;
            }
            this->state = STATE_OPEN_CHOICE_SEARCH_OPTION_LIST;
            return;
        }
        break;
    case STATE_OPEN_CHOICE_SEARCH_OPTION_LIST:
        this->entry_list_window->shrink_to_selected_entry();
        this->com_card_menu = this->create_option_list_window(choice_selections.entries,
                                                              this->entry_list_window->get_selected_entry_id());
        this->state = STATE_CHOICE_SEARCH_OPTION_LIST;
    case STATE_CHOICE_SEARCH_OPTION_LIST:
        if (this->com_card_menu->is_cancelled()) {
            this->state = STATE_OPEN_CHOICE_SEARCH_LIST;
            return;
        }
        if (this->com_card_menu->is_decided()) {
            this->set_choice_search_option(choice_selections.entries,
                                           (this->entry_list_window->get_selected_entry_id()),
                                           (this->com_card_menu->get_selected_value()));
            this->state = STATE_OPEN_CHOICE_SEARCH_LIST;
            return;
        }
        break;
    case STATE_SEND_CHOICE_SEARCH:
        release();
        send_choice_search(choice_selections.entries);
        this->state = STATE_WAIT_CHOICE_SEARCH_RESULTS;
    case STATE_WAIT_CHOICE_SEARCH_RESULTS:
        if (test_pressed_buttons_with_cstick(&controller_input_state.controllers[0], BUTTON_B) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_B)) {
            play_sound_effect(0x52F16, 0, 0, 0);
            this->state = STATE_OPEN_CHOICE_SEARCH_LIST;
        }
        if (get_choice_search_results() != NULL) {
            this->state = STATE_OPEN_CHOICE_SEARCH_RESULT_LIST;
            return;
        }
        break;
    case STATE_OPEN_CHOICE_SEARCH_RESULT_LIST:
        if (this->com_card_menu != NULL) {
            this->com_card_menu->close();
            this->com_card_menu = NULL;
        }
        if (this->entry_list_window != NULL) {
            this->entry_list_window->close();
            this->entry_list_window = NULL;
        }
        if (this->sub_menu == NULL) {
            this->sub_menu = this->create_choice_search_result_menu();
        }
        if (this->message_window == NULL) {
            this->message_window = this->create_choice_search_result_message();
            this->shown_message = -1;
        }
        this->sub_menu->clear_flag_and_release();
        this->state = STATE_CHOICE_SEARCH_RESULT_LIST;
    case STATE_CHOICE_SEARCH_RESULT_LIST:
        this->set_selected_card(this->sub_menu->get_selected_value());
        if (this->sub_menu->is_cancelled()) {
            this->state = STATE_OPEN_MENU;
            return;
        }
        if (this->sub_menu->is_decided()) {
            this->state = STATE_OPEN_CHOICE_SEARCH_RESULT_MENU;
            return;
        }
        break;
    case STATE_OPEN_CHOICE_SEARCH_RESULT_MENU:
        if (this->message_window != NULL) {
            this->message_window->close();
            this->message_window = NULL;
        }
        if (this->com_card_menu == NULL) {
            selected_value = this->sub_menu->get_selected_value();
            ChoiceSearchResultList *results = get_choice_search_results();
            load_selected_guild_card_record(&results->entries[selected_value]);
            this->com_card_menu = this->create_menu_window();
        }
        this->state = STATE_CHOICE_SEARCH_RESULT_MENU;
    case STATE_CHOICE_SEARCH_RESULT_MENU:
        if (this->com_card_menu->is_cancelled()) {
            this->state = STATE_OPEN_CHOICE_SEARCH_RESULT_LIST;
            return;
        }
        if (this->com_card_menu->is_decided()) {
            this->state = this->com_card_menu->get_selected_value();
            return;
        }
        break;
    case STATE_OPEN_CHOICE_SETTING_LIST:
        if (this->com_card_menu != NULL) {
            this->com_card_menu->close();
            this->com_card_menu = NULL;
        }
        if (this->entry_list_window == NULL) {
            this->entry_list_window = this->create_entry_list_window();
        }
        this->entry_list_window->expand_to_height(148.0f);
        this->entry_list_window->clear_decided();
        this->state = STATE_CHOICE_SETTING_LIST;
    case STATE_CHOICE_SETTING_LIST:
        if (this->entry_list_window->is_cancelled() != 0) {
            this->state = STATE_OPEN_MENU;
            return;
        }
        if (this->entry_list_window->is_decided()) {
            this->state = STATE_OPEN_CHOICE_SETTING_OPTION_LIST;
            return;
        }
        break;
    case STATE_OPEN_CHOICE_SETTING_OPTION_LIST:
        this->entry_list_window->shrink_to_selected_entry();
        option_record = get_character_save_record(0xFFFF);
        this->com_card_menu = this->create_option_list_window(option_record->choice_search.entries,
                                                              this->entry_list_window->get_selected_entry_id());
        this->state = STATE_CHOICE_SETTING_OPTION_LIST;
    case STATE_CHOICE_SETTING_OPTION_LIST:
        if (this->com_card_menu->is_cancelled()) {
            this->state = STATE_OPEN_CHOICE_SETTING_LIST;
            return;
        }
        if (this->com_card_menu->is_decided()) {
            chosen_record = get_character_save_record(0xFFFF);
            this->set_choice_search_option(chosen_record->choice_search.entries,
                                           (this->entry_list_window->get_selected_entry_id()),
                                           (this->com_card_menu->get_selected_value()));
            this->state = STATE_OPEN_CHOICE_SETTING_LIST;
            return;
        }
        break;
    case STATE_OPEN_BLOCK_SENDER_MENU:
        if (this->sub_menu != NULL) {
            this->sub_menu->close();
            this->sub_menu = NULL;
        }
        if (this->com_card_window != NULL) {
            this->com_card_window->close();
            this->com_card_window = NULL;
        }
        if (this->card_list != NULL) {
            this->card_list->close();
            this->card_list = NULL;
        }
        if (this->com_card_menu == NULL) {
            this->com_card_menu = this->create_block_sender_menu();
        }
        this->com_card_menu->clear_flag_and_release();
        this->state = STATE_BLOCK_SENDER_MENU;
    case STATE_BLOCK_SENDER_MENU:
        if (this->com_card_menu->is_cancelled()) {
            this->state = STATE_OPEN_MENU;
            return;
        }
        if (this->com_card_menu->is_decided()) {
            this->state = this->com_card_menu->get_selected_value();
            return;
        }
        break;
    case STATE_OPEN_BLOCKED_SENDERS_LIST:
        if (this->confirm_window != NULL) {
            this->confirm_window->close();
            this->confirm_window = NULL;
        }
        if (this->com_card_menu != NULL) {
            this->com_card_menu->close();
            this->com_card_menu = NULL;
        }
        if (this->message_window != NULL) {
            this->message_window->close();
            this->message_window = NULL;
        }
        if (this->card_list == NULL) {
            this->card_list = init_layout();
        }
        if (this->com_card_window == NULL) {
            this->selected_card = this->card_list->get_selected_value();
            this->com_card_window = apply_selection(this->selected_card);
        }
        this->card_list->clear_flag_and_release();
        this->state = STATE_BLOCKED_SENDERS_LIST;
    case STATE_BLOCKED_SENDERS_LIST:
        update_selection(this->card_list, this->com_card_window, &this->selected_card);
        if (this->card_list->is_cancelled()) {
            this->state = STATE_OPEN_BLOCK_SENDER_MENU;
            return;
        }
        if (this->card_list->is_decided()) {
            this->state = STATE_OPEN_DELETE_ENTRY_PROMPT;
            return;
        }
        break;
    case STATE_OPEN_DELETE_ENTRY_PROMPT:
        if (this->com_card_window != NULL) {
            this->com_card_window->close();
            this->com_card_window = NULL;
        }
        if (this->confirm_window == NULL) {
            this->confirm_window = this->create_delete_entry_prompt();
        }
        this->state = STATE_DELETE_ENTRY_PROMPT;
    case STATE_DELETE_ENTRY_PROMPT:
        if (this->confirm_window->is_cancelled()) {
            this->state = STATE_OPEN_BLOCKED_SENDERS_LIST;
            return;
        }
        if (this->confirm_window->is_child_visible()) {
            if (this->confirm_window->get_selected_value() == 0) {
                remove_entry(this->card_list->get_selected_value());
                this->dirty_flags |= 2;
                this->state = STATE_OPEN_MENU;
                return;
            }
            this->state = STATE_OPEN_BLOCKED_SENDERS_LIST;
            return;
        }
        break;
    case STATE_OPEN_ADD_TO_LIST_MENU:
        this->sub_menu = create_card_action_window();
        this->state = STATE_ADD_TO_LIST_MENU;
    case STATE_ADD_TO_LIST_MENU:
        if (this->sub_menu->is_cancelled()) {
            this->state = STATE_OPEN_BLOCK_SENDER_MENU;
            return;
        }
        if (this->sub_menu->is_decided()) {
            this->state = this->sub_menu->get_selected_value();
            return;
        }
        break;
    case STATE_OPEN_ADD_BY_GUILD_CARD_LIST:
        if (this->confirm_window != NULL) {
            this->confirm_window->close();
            this->confirm_window = NULL;
        }
        if (this->sub_menu != NULL) {
            this->sub_menu->close();
            this->sub_menu = NULL;
        }
        if (this->com_card_menu != NULL) {
            this->com_card_menu->close();
            this->com_card_menu = NULL;
        }
        if (this->card_list == NULL) {
            this->card_list = open_all_cards_list();
        }
        if (this->com_card_window == NULL) {
            this->selected_card = this->card_list->get_selected_value();
            this->com_card_window = send_command(this->selected_card);
        }
        this->card_list->clear_flag_and_release();
        this->state = STATE_ADD_BY_GUILD_CARD_LIST;
    case STATE_ADD_BY_GUILD_CARD_LIST:
        update_display_value(this->card_list, this->com_card_window, &this->selected_card);
        if (this->card_list->is_cancelled()) {
            this->state = STATE_OPEN_MENU;
            return;
        }
        if (this->card_list->is_decided()) {
            this->state = STATE_OPEN_ADD_BY_GUILD_CARD_PROMPT;
            return;
        }
        break;
    case STATE_OPEN_ADD_BY_GUILD_CARD_PROMPT:
        if (this->com_card_window != NULL) {
            this->com_card_window->close();
            this->com_card_window = NULL;
        }
        if (this->confirm_window == NULL) {
            this->confirm_window = this->create_add_card_prompt();
        }
        this->state = STATE_ADD_BY_GUILD_CARD_PROMPT;
    case STATE_ADD_BY_GUILD_CARD_PROMPT:
        if (this->confirm_window->is_cancelled()) {
            this->state = STATE_OPEN_ADD_BY_GUILD_CARD_LIST;
            return;
        }
        if (this->confirm_window->is_child_visible()) {
            if (this->confirm_window->get_selected_value() == 0) {
                update_press(this->card_list->get_selected_value());
                this->dirty_flags |= 2;
                this->state = STATE_OPEN_MENU;
                return;
            }
            this->state = STATE_OPEN_ADD_BY_GUILD_CARD_LIST;
            return;
        }
        break;
    case STATE_ADD_ONLINE_PLAYER:
        if (this->com_card_menu != NULL) {
            this->com_card_menu->close();
            this->com_card_menu = NULL;
        }
    case STATE_OPEN_ADD_ONLINE_PLAYER_LIST:
        if (this->confirm_window != NULL) {
            this->confirm_window->close();
            this->confirm_window = NULL;
        }
        if (this->sub_menu != NULL) {
            this->sub_menu->close();
            this->sub_menu = NULL;
        }
        if (this->com_card_menu == NULL) {
            this->com_card_menu = this->create_player_select_window();
        }
        this->com_card_menu->clear_flag_and_release();
        this->state = STATE_ADD_ONLINE_PLAYER_LIST;
    case STATE_ADD_ONLINE_PLAYER_LIST:
        if (this->com_card_menu->is_cancelled()) {
            this->state = STATE_OPEN_MENU;
            return;
        }
        if (this->com_card_menu->is_decided()) {
            this->state = STATE_OPEN_ADD_ONLINE_PLAYER_PROMPT;
            return;
        }
        break;
    case STATE_OPEN_ADD_ONLINE_PLAYER_PROMPT:
        if (this->confirm_window == NULL) {
            this->confirm_window = this->create_add_card_prompt();
        }
        this->state = STATE_ADD_ONLINE_PLAYER_PROMPT;
    case STATE_ADD_ONLINE_PLAYER_PROMPT:
        if (this->confirm_window->is_cancelled()) {
            this->state = STATE_OPEN_ADD_ONLINE_PLAYER_LIST;
            return;
        }
        if (this->confirm_window->is_child_visible()) {
            if (this->confirm_window->get_selected_value() == 0) {
                init_and_press_b(this->com_card_menu->get_selected_value());
                this->dirty_flags |= 2;
                this->state = STATE_OPEN_MENU;
                return;
            }
            this->state = STATE_OPEN_ADD_ONLINE_PLAYER_LIST;
            return;
        }
        break;
    case STATE_ADD_FROM_MAIL:
        if (this->com_card_menu != NULL) {
            this->com_card_menu->close();
            this->com_card_menu = NULL;
        }
    case STATE_OPEN_ADD_FROM_MAIL_LIST:
        if (this->confirm_window != NULL) {
            this->confirm_window->close();
            this->confirm_window = NULL;
        }
        if (this->sub_menu != NULL) {
            this->sub_menu->close();
            this->sub_menu = NULL;
        }
        if (this->com_card_menu == NULL) {
            this->com_card_menu = this->create_short_mail_list_menu();
        }
        this->com_card_menu->clear_flag_and_release();
        this->state = STATE_ADD_FROM_MAIL_LIST;
    case STATE_ADD_FROM_MAIL_LIST:
        if (this->com_card_menu->is_cancelled()) {
            this->state = STATE_OPEN_MENU;
            return;
        }
        if (this->com_card_menu->is_decided()) {
            this->state = STATE_OPEN_ADD_FROM_MAIL_PROMPT;
            return;
        }
        break;
    case STATE_OPEN_ADD_FROM_MAIL_PROMPT:
        if (this->confirm_window == NULL) {
            this->confirm_window = this->create_add_card_prompt();
        }
        this->state = STATE_ADD_FROM_MAIL_PROMPT;
    case STATE_ADD_FROM_MAIL_PROMPT:
        if (this->confirm_window->is_cancelled()) {
            this->state = STATE_OPEN_ADD_FROM_MAIL_LIST;
            return;
        }
        if (this->confirm_window->is_child_visible()) {
            if (this->confirm_window->get_selected_value() == 0) {
                init_and_press_a(this->com_card_menu->get_selected_value());
                this->dirty_flags |= 2;
                this->state = STATE_OPEN_MENU;
                return;
            }
            this->state = STATE_OPEN_ADD_FROM_MAIL_LIST;
        }
        break;
    case STATE_CLOSED:
        break;
    }
}

void TWindowSubComCard::render() {}

TWindowMenu *TWindowSubComCard::create_menu() {
    TWindowMenu *list;

    list = create_titled_window_menu_default(get_window_layout_position(127), 6,
                                             TWindowSubStatusDisp::get_message_10(TEXT_MENU_SELECT_TITLE));
    list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MY_CARD), 6, STATE_OPEN_MY_CARD_MENU);
    list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CARD_LIST), 6, STATE_OPEN_CARD_LIST);
    list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SEARCH_RESULT), 6,
                         STATE_OPEN_SEARCH_RESULT_LIST);
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        list->add_text_entry(get_message_text(TEXT_GAME_MESSAGES_CHOICE_SEARCH), 6,
                             STATE_REQUEST_CHOICE_SEARCH_OPTIONS);
        list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CHOICE_SETTING), 6,
                             STATE_REQUEST_CHOICE_SETTING_OPTIONS);
        list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_BLOCK_SENDER), 6,
                             STATE_OPEN_BLOCK_SENDER_MENU);
    } else {
        list->add_gray_text_entry(get_message_text(TEXT_GAME_MESSAGES_CHOICE_SEARCH), 6,
                                  STATE_REQUEST_CHOICE_SEARCH_OPTIONS);
        list->add_gray_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CHOICE_SETTING), 6,
                                  STATE_REQUEST_CHOICE_SETTING_OPTIONS);
        list->add_gray_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_BLOCK_SENDER), 6,
                                  STATE_OPEN_BLOCK_SENDER_MENU);
    }
    list->set_cursor_ignores_main_stick();
    list->update_layout_height(179.0f);
    list->align_menu_entry_positions();
    return list;
}

TWindowMenu *TWindowSubComCard::create_send_action_menu() {
    TWindowMenu *menu;
    menu = create_titled_window_menu_default(get_window_layout_position(130), 2,
                                             TWindowSubStatusDisp::get_message_10(TEXT_MENU_ACTION_TITLE));
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SEND), 6, STATE_OPEN_SEND_PLAYER_LIST);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_WRITE_COMMENT), 6, STATE_OPEN_WRITE_MY_COMMENT);
    menu->set_cursor_ignores_main_stick();
    menu->update_layout_height(213.0f);
    menu->align_menu_entry_positions();
    return menu;
}

TWindowMenu *TWindowSubComCard::create_contact_menu() {
    TWindowMenu *list;
    list = create_titled_window_menu_default(get_window_layout_position(139), 2,
                                             TWindowSubStatusDisp::get_message_10(TEXT_MENU_SELECT_TITLE));
    list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SEND_MAIL), 6, STATE_OPEN_MAIL_KEYBOARD);
    if (get_current_floor_area() == AREA_LOBBY) {
        list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MEET_THE_USER), 6, STATE_MEET_USER);
    } else {
        list->add_gray_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MEET_THE_USER), 6, STATE_MEET_USER);
    }
    list->set_cursor_ignores_main_stick();
    list->update_layout_height(186.0f);
    list->align_menu_entry_positions();
    return list;
}

TWindowMenu *TWindowSubComCard::create_player_list_menu() {
    s32 i;
    TObjPlayer *player;
    TWindowMenu *w;
    char *name;
    w = create_titled_window_menu_default(get_window_layout_position(131), 12,
                                          TWindowSubStatusDisp::get_message_10(TEXT_MENU_TO_TITLE));
    i = 0;
    do {
        if (i != local_client_id && (player = get_player_by_client_id(i)) != NULL && !player->is_script_controlled() &&
            !player->is_local_npc() && (name = player->appearance.name) != NULL) {
            w->add_text_entry(name, 7, i);
        }
        i++;
    } while (i < 12);
    if (w->get_entry_count() <= 0) {
        w->add_gray_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_NO_PLAYER), 7, 0);
    }
    w->set_cursor_ignores_main_stick();
    w->set_scroll_target(213.0f, 124.0f);
    return w;
}

TWindowMenu *TWindowSubComCard::create_single_entry_window() {
    TWindowMenu *menu = create_window_menu_default(get_window_layout_position(132), 1);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_GUILD_CARD_SENT), 3, 0);
    menu->disable_input();
    menu->set_scroll_target(213.0f, 64.0f);
    return menu;
}

TWindowMenu *TWindowSubComCard::open_menu() {
    TWindowMenu *list;

    list = create_titled_window_menu_default(get_window_layout_position(135), 5,
                                             TWindowSubStatusDisp::get_message_10(TEXT_MENU_SELECT_TITLE));
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SEARCH), 6, STATE_SEARCH);
    } else {
        list->add_gray_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SEARCH), 6, STATE_SEARCH);
    }
    list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_VIEW_COMMENT), 6, STATE_OPEN_VIEW_COMMENT);
    list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CARD_WRITE_COMMENT), 6,
                         STATE_OPEN_WRITE_COMMENT);
    list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SORT), 6, STATE_SORT_MARK_CARD);
    list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_DELETE), 6, STATE_OPEN_DELETE_PROMPT);
    list->set_cursor_ignores_main_stick();
    list->update_layout_height(206.0f);
    list->align_menu_entry_positions();
    return list;
}

TWindowMessageYesNo *TWindowSubComCard::create_delete_card_prompt() {
    TWindowMessageYesNo *dialog;

    dialog = TWindowMessageYesNo::create(this, this->client_id, 0, 0);
    dialog->open_yes_no_prompt(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CONFIRM_TITLE),
                               TWindowSubStatusDisp::get_message_10(TEXT_MENU_DELETE_GUILD_CARD_PROMPT),
                               get_window_layout_position(136), 205.0f);
    dialog->set_menu_selected_index(1);
    dialog->set_choice_cursor_ignores_main_stick();
    return dialog;
}

TWindowMessageYesNo *TWindowSubComCard::create_delete_entry_prompt() {
    TWindowMessageYesNo *window = TWindowMessageYesNo::create(this, this->client_id, 0, 0);
    window->open_yes_no_prompt_with_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_DELETE_ENTRY),
                                         get_window_layout_position(150), 213.0f);
    window->set_menu_selected_index(1);
    window->set_choice_cursor_ignores_main_stick();
    return window;
}

TWindowMessageYesNo *TWindowSubComCard::create_add_card_prompt() {
    TWindowMessageYesNo *dialog;

    dialog = TWindowMessageYesNo::create(this, this->client_id, 0, 0);
    dialog->open_yes_no_prompt(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CONFIRM_TITLE),
                               TWindowSubStatusDisp::get_message_10(TEXT_MENU_ADD_TO_LIST_PROMPT),
                               get_window_layout_position(151), 213.0f);
    dialog->set_menu_selected_index(1);
    dialog->set_choice_cursor_ignores_main_stick();
    return dialog;
}

TWindowMenu *TWindowSubComCard::create_result_list_menu() {
    TWindowMenu *r = create_titled_window_menu_default(
        get_window_layout_position(137), 8, TWindowSubStatusDisp::get_message_10(TEXT_MENU_RESULT_LIST_TITLE));
    r->set_cursor_ignores_main_stick();
    return r;
}

void TWindowSubComCard::rebuild_com_card_list(TWindowMenu *list_window) {
    s32 n;
    u32 cur = list_window->get_selected_value();
    s32 i;
    s16 sel = -1;
    s16 pos;
    GuildCardRecord *e;
    clear_com_card_active();
    pos = list_window->get_cursor_pos();
    list_window->reset_entries();
    n = get_com_card_data();
    for (i = n - 1; i >= 0; i--) {
        e = get_com_card_entry(i);
        list_window->add_text_entry(e->get_sub_obj(), 7, e->get_serial());
        if (cur == e->get_serial()) {
            sel = (n - 1) - i;
        }
    }
    if (n <= 0) {
        list_window->add_gray_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_NO_DATA), 6, -1);
    }
    list_window->update_layout_height(243.0f);
    if (sel == -1) {
        list_window->set_selected_index(pos);
    } else {
        list_window->set_selected_index(sel);
    }
}

TWindowMessage *TWindowSubComCard::open_layout_window() {
    return TWindowMessage::create(get_window_layout_position(128), com_card_layout_message_size, 1);
}

TWindowChoiceSetting *TWindowSubComCard::create_choice_search_window() {
    s32 i;
    s32 count;
    s32 idx;
    TWindowChoiceSetting *w;
    ChoiceSearchOption *e;
    TRecvChoiceSearchOptions *l;
    w = TWindowChoiceSetting::create_choice_setting_window(get_window_layout_position(140),
                                                           (const NJS_POINT2 *)com_card_choice_list_size, 6);
    w->create_sub_window(get_message_text(TEXT_GAME_MESSAGES_CHOICE_SEARCH));
    l = this->search_options;
    idx = 0;
    count = l->header.flags;
    e = l->entries;
    for (i = 0; i < count; i++, e++) {
        if (e->choice.parent_choice_id == 0) {
            w->update_next_entry(e->text, this->find_option_text(choice_selections.entries, idx), e->choice.choice_id);
            idx++;
        }
    }
    w->add_text_entry(get_message_text(TEXT_GAME_MESSAGES_SEARCH), 0);
    w->set_cursor_ignores_main_stick();
    return w;
}

TWindowChoiceSetting *TWindowSubComCard::create_entry_list_window() {
    s32 i;
    CharacterSaveRecord *card = get_character_save_record(0xFFFF);
    u16 id;
    s32 n;
    s32 idx;
    s32 disabled = is_choice_search_disabled(client_id);
    TWindowChoiceSetting *w;
    ChoiceSearchOption *e;
    TRecvChoiceSearchOptions *l;
    w = TWindowChoiceSetting::create_choice_setting_window(get_window_layout_position(140),
                                                           (const NJS_POINT2 *)com_card_entry_list_size, 6);
    w->create_sub_window(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CHOICE_SETTING));
    w->update_next_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CHOICE_SETTING), this->get_message_10(disabled),
                         0);
    l = this->search_options;
    idx = -1;
    n = l->header.flags;
    e = l->entries;
    for (i = 0; i < n; i++, e++) {
        if (e->choice.parent_choice_id == 0) {
            idx++;
            if (e->choice.choice_id >= 500) {
                w->update_next_entry(e->text, this->find_option_text(card->choice_search.entries, idx),
                                     e->choice.choice_id);
                if (disabled != 0) {
                    w->disable_entry_by_id(e->choice.choice_id);
                }
            }
        }
    }
    w->set_cursor_ignores_main_stick();
    return w;
}

TWindowMenu *TWindowSubComCard::create_option_list_window(ChoiceSearchSelection *selections, s32 key) {
    s32 i;
    s32 count;
    s32 idx;
    u16 val;
    u16 sel;
    TWindowMenu *win;
    ChoiceSearchOption *e;
    TRecvChoiceSearchOptions *cs;
    win = create_titled_window_menu_default(get_window_layout_position(141), 32,
                                            this->entry_list_window->find_entry_value_by_id(key));
    if (key == 0) {
        win->add_text_entry(this->get_message_10(0), 6, 0);
        win->add_text_entry(this->get_message_10(1), 6, 1);
        win->set_selected_index(is_choice_search_disabled(client_id));
    } else {
        sel = find_choice_search_value(selections, key);
        cs = get_choice_search_options();
        count = cs->header.flags;
        e = cs->entries;
        idx = 0;
        i = 0;
        while (i < count) {
            if (e->choice.parent_choice_id == key) {
                val = e->choice.choice_id;
                win->add_text_entry(e->text, 6, val);
                if (sel == val) {
                    win->set_selected_index(idx);
                }
                idx++;
            }
            i++;
            e++;
        }
    }
    win->set_cursor_ignores_main_stick();
    win->set_scroll_target(405.0f, 124.0f);
    win->align_menu_entry_positions();
    return win;
}

TWindowMenu *TWindowSubComCard::create_choice_search_result_menu() {
    s32 i;
    s32 count;
    TWindowMenu *w;
    ChoiceSearchResult *e;
    ChoiceSearchResultList *l;
    w = create_titled_window_menu_default(get_window_layout_position(142), 32,
                                          TWindowSubStatusDisp::get_message_10(TEXT_MENU_SEARCH_RESULT));
    l = get_choice_search_results();
    count = l->header.flags;
    e = l->entries;
    for (i = 0; i < count; i++, e++) {
        w->add_text_entry(e->name, 6, i);
    }
    if (w->get_entry_count() <= 0) {
        w->add_gray_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_NO_PLAYER), 7, 0);
    }
    w->set_cursor_ignores_main_stick();
    w->set_scroll_target(223.0f, 124.0f);
    return w;
}

TWindowMessage *TWindowSubComCard::create_choice_search_result_message() {
    return TWindowMessage::create(get_window_layout_position(143), choice_search_result_message_size, 1);
}

TWindowMenu *TWindowSubComCard::create_menu_window() {
    TWindowMenu *list;
    list = create_titled_window_menu_default(get_window_layout_position(143), 2,
                                             TWindowSubStatusDisp::get_message_10(TEXT_MENU_SELECT_TITLE));
    list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SEND_MAIL), 6, STATE_OPEN_MAIL_KEYBOARD);
    if (get_current_floor_area() == AREA_LOBBY) {
        list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MEET_THE_USER), 6, STATE_MEET_USER);
    } else {
        list->add_gray_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MEET_THE_USER), 6, STATE_MEET_USER);
    }
    list->set_cursor_ignores_main_stick();
    list->update_layout_height(206.0f);
    list->align_menu_entry_positions();
    return list;
}

TWindowMenu *TWindowSubComCard::create_block_sender_menu() {
    TWindowMenu *w;
    w = create_titled_window_menu_default(get_window_layout_position(144), 2,
                                          TWindowSubStatusDisp::get_message_10(TEXT_MENU_BLOCK_SENDER));
    w->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_BLOCKED_SENDERS_LIST), 6,
                      STATE_OPEN_BLOCKED_SENDERS_LIST);
    if (init_card() != 0) {
        w->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ADD_TO_LIST), 6, STATE_OPEN_ADD_TO_LIST_MENU);
    } else {
        w->add_gray_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ADD_TO_LIST), 6,
                               STATE_OPEN_ADD_TO_LIST_MENU);
    }
    w->set_cursor_ignores_main_stick();
    w->update_layout_height(233.0f);
    return w;
}

TWindowMenu *TWindowSubComCard::create_card_action_window() {
    TWindowMenu *menu;
    menu = create_titled_window_menu_default(get_window_layout_position(147), 3,
                                             TWindowSubStatusDisp::get_message_10(TEXT_MENU_SELECT_TITLE));
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ADD_BY_GUILD_CARD), 6,
                         STATE_OPEN_ADD_BY_GUILD_CARD_LIST);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ADD_ONLINE_PLAYER), 6, STATE_ADD_ONLINE_PLAYER);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ADD_FROM_MAIL), 6, STATE_ADD_FROM_MAIL);
    menu->set_cursor_ignores_main_stick();
    menu->update_layout_height(193.0f);
    return menu;
}

TWindowMenu *TWindowSubComCard::create_player_select_window() {
    s32 i;
    TObjPlayer *p;
    TWindowMenu *w;
    w = create_titled_window_menu_default(get_window_layout_position(148), 12,
                                          TWindowSubStatusDisp::get_message_10(TEXT_MENU_LIST_TITLE));
    i = 0;
    do {
        if (i != local_client_id && (p = get_player_by_client_id(i)) != NULL && !p->is_script_controlled() &&
            !p->is_local_npc()) {
            w->add_text_entry(p->get_name(), 7, i);
        }
        i++;
    } while (i < 12);
    if (w->get_entry_count() <= 0) {
        w->add_gray_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_NO_PLAYER), 7, 0);
    }
    w->set_cursor_ignores_main_stick();
    w->set_scroll_target(223.0f, 184.0f);
    return w;
}

TWindowMenu *TWindowSubComCard::create_short_mail_list_menu() {
    s32 n;
    s32 i;
    ShortMailEntry *e;
    TWindowMenu *w = create_titled_window_menu_default(
        get_window_layout_position(149), 8, TWindowSubStatusDisp::get_message_10(TEXT_MENU_MESSAGE_LIST_TITLE));
    n = get_short_mail_entry_count();
    for (i = n - 1; i >= 0; i--) {
        e = get_short_mail_entry(i);
        w->add_text_entry(e->get_sender_name(), 7, e->get_id());
    }
    if (n <= 0) {
        w->add_gray_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_NO_MAIL), 7, 0);
    }
    w->set_cursor_ignores_main_stick();
    w->set_scroll_target(223.0f, 184.0f);
    return w;
}

TWindowMessage *TWindowSubComCard::create() {
    TWindowMessage *window;

    window = TWindowMessage::create(get_window_layout_position(152), com_card_message_size, 1);
    window->set_depth(50090.0f);
    return window;
}

// Opens the keyboard over the text of the com card being written.
TKeyBoardControl *TWindowSubComCard::create_keyboard() {
    GuildCardEntry *own_card;
    TKeyBoardControl *control;

    own_card = get_own_guild_card();
    control = new TKeyBoardControl(this, 198, 3, 4, local_client_id);
    control->set_text(own_card->get_text());
    control->set_sub_position(get_window_layout_position(187));
    control->show_window_frame();
    control->set_soft_cursor_ignores_main_stick();
    return control;
}

// Opens the keyboard over the note of the guild card `card_index`.
TKeyBoardControl *TWindowSubComCard::create_keyboard(s32 card_index) {
    TKeyBoardControl *control;

    control = new TKeyBoardControl(this, 198, 3, 4, local_client_id);
    control->set_text(get_card_note_text(card_index));
    control->set_sub_position(get_window_layout_position(187));
    control->show_window_frame();
    control->set_soft_cursor_ignores_main_stick();
    return control;
}

void TWindowSubComCard::update_display_value(TWindowMenu *list_window, TWindowComCard *card_window,
                                             s32 *last_selected) {
    GuildCardSlot *cards;
    s32 selected_value;

    cards = get_card_entry(0);
    if (list_window != NULL && card_window != NULL) {
        selected_value = list_window->get_selected_value();
        if (selected_value != *last_selected) {
            *last_selected = selected_value;
            card_window->set_display_value(selected_value, cards);
        }
    }
}

void TWindowSubComCard::update_selection(TWindowMenu *list_window, TWindowComCard *card_window, s32 *last_selected) {
    GuildCardEntry *cards = get_card_slot(0);
    update_selection(list_window, card_window, last_selected, cards);
}

void TWindowSubComCard::update_selection(TWindowMenu *list_window, TWindowComCard *card_window, s32 *last_selected,
                                         GuildCardEntry *cards) {
    s32 selected_value;

    if (list_window != NULL && card_window != NULL) {
        selected_value = list_window->get_selected_value();
        if (selected_value != *last_selected) {
            *last_selected = selected_value;
            card_window->set_display_entry(selected_value, cards);
        }
    }
}

void TWindowSubComCard::set_help_message(s32 help_index) {
    if (this->shown_message != help_index) {
        this->shown_message = help_index;
        this->message_window->append_line(TWindowSubStatusDisp::get_message_10(com_card_help_message_ids[help_index]),
                                          0x80);
    }
}

void TWindowSubComCard::set_selected_card(s32 card_index) {
    ChoiceSearchResult *result;
    GuildCardRecord *guild_card_record;
    if (this->shown_message != card_index) {
        this->shown_message = card_index;
        result = &get_choice_search_results()->entries[card_index];
        load_selected_guild_card_record(result);
        guild_card_record = get_selected_guild_card_record();
        text_builder_reset();
        text_builder_append(result->info);
        text_builder_append(guild_card_record->get_ship_name());
        text_builder_append("\n");
        text_builder_append(get_guild_card_block_name(guild_card_record));
        text_builder_append("\n");
        text_builder_append(guild_card_record->get_team_name());
        this->message_window->append_line(get_shared_text_buffer(), 0x82);
    }
}

void TWindowSubComCard::set_card_index(s32 card_index) {
    if (this->shown_message != card_index) {
        this->shown_message = card_index;
        this->message_window->append_line(get_card_note_text(card_index), 0x82);
    }
}

void TWindowSubComCard::send_short_mail() {
    char *text = this->keyboard->realloc_buffer();
    GuildCardRecord *record = get_selected_guild_card_record();
    mask_profanity_words(text, get_shared_text_buffer());
    send_simple_mail(record->get_id(), (u8 *)get_shared_text_buffer());
    delete[] text;
}

void TWindowSubComCard::send_find_user_for_selected_card() {
    const GuildCardSlot *slot = get_card_entry(card_list->get_selected_value());
    send_find_user_self_tag(slot->get_card_id());
}

TWindowSubComCardList *TWindowSubComCard::open_all_cards_list() {
    return create_all_cards_list(get_window_layout_position(133));
}

TWindowSubComCardList *TWindowSubComCard::init_layout() {
    GuildCardEntry *cards;

    cards = get_card_slot(0);
    return create_card_list(get_window_layout_position(145), cards, 28, 1);
}

TWindowComCard *TWindowSubComCard::send_command(s32 index) {
    return TWindowComCard::create(get_window_layout_position(134), index);
}

TWindowComCard *TWindowSubComCard::apply_selection(s32 index) {
    GuildCardEntry *cards;

    cards = get_card_slot(0);
    return TWindowComCard::create_for_card(get_window_layout_position(146), index, cards);
}

const char *TWindowSubComCard::get_message_10(s32 index) {
    return TWindowSubStatusDisp::get_message_10(index + TEXT_MENU_ON);
}

char *TWindowSubComCard::find_option_text(ChoiceSearchSelection *selections, s32 index) {
    TRecvChoiceSearchOptions *options = this->search_options;
    ChoiceSearchOption *e;
    ChoiceSearchSelection *k = selections + index;
    s32 i;
    e = options->entries;
    for (i = 0; i < options->header.flags; i++, e++) {
        if (e->choice.parent_choice_id == k->parent_choice_id && e->choice.choice_id == k->choice_id)
            return e->text;
    }
    return 0;
}

void TWindowSubComCard::set_choice_search_option(ChoiceSearchSelection *selections, s32 key, s32 val) {
    s32 i;
    if (key == 0) {
        if (val != is_choice_search_disabled(client_id)) {
            this->dirty_flags |= 1;
            set_choice_search_disabled(client_id, val);
            this->entry_list_window->set_entry_string_by_id(this->get_message_10(val), 0);
            if (val != 0) {
                for (i = 0; i < 5; i++) {
                    if (selections[i].parent_choice_id != 0) {
                        this->entry_list_window->disable_entry_by_id(selections[i].parent_choice_id);
                    }
                }
            } else {
                for (i = 0; i < 5; i++) {
                    if (selections[i].parent_choice_id != 0) {
                        this->entry_list_window->mark_entry_by_id(selections[i].parent_choice_id);
                    }
                }
            }
        }
    } else if (val != find_choice_search_value(selections, key)) {
        this->dirty_flags |= 1;
        set_value_by_key(selections, key, val);
        this->entry_list_window->set_entry_string_by_id(
            static_cast<TWindowItemString *>(this->com_card_menu->get_selected_entry())->get_text(), key);
    }
}

void TWindowSubComCard::send_state_if_dirty() {
    if (this->dirty_flags & 1) {
        send_card_window_state();
        this->dirty_flags = (s8)(this->dirty_flags & ~1);
    }
}

void TWindowSubComCard::handle_close_flag() {
    if (this->dirty_flags & 2) {
        TLobby::send_blocked_senders();
        this->dirty_flags &= ~2;
    }
}

void TWindowSubComCard::send_choice_search(ChoiceSearchSelection *selections) {
    TPlyChoiceSearchConfig parameters;

    copy_choice_search_selections(selections, &parameters);
    TLobby::protocol_instance->send_choice_search(parameters);
}

#include "pso/system/SoundEffect.h"
#include "pso/ui/window/TWindowSubEquipKind.h"
#include "types.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/network/TradeSession.h"
#include "pso/ui/chat/ChatShortcuts.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowHelpItem.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/frontend/TAdChrSelASlotGC.h"
#include "pso/ui/window/TWindowInputNumber.h"
#include "pso/ui/window/TWindowLockOn.h"
#include "pso/ui/window/TWindowSubTradeMain.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowMessageYesNo.h"
#include "pso/ui/window/TWindowMenuIconLine.h"

#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/window/TWindowSubLog.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include "pso/system/ControllerInput.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/system/ControllerInputState.h"
#include "pso/system/TextGroup.h"

const char *TWindowSubTradeMain::class_name = "TWindowSubTradeMain";

// Screen positions of the trade windows, named after the function that opens each one
// (create_equip_kind_window takes the position, like short_list_window_pos in TWindowShortListCtrl).
static const NJS_POINT2 trade_window_pos = { 326.0f, 84.0f };
static const NJS_POINT2 trade_equip_window_pos = { 326.0f, 84.0f };
static const NJS_POINT2 trade_list_window_pos = { 326.0f, 104.0f };

#include "pso/ui/city/TShopEquipmentSellWindow.h"
#include "pso/ui/chat/TWindowChat.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/player/PlayerSlots.h"
#include "pso/network/TradeModeQuery.h"

// Child-window flag helpers; their only callers are TWindowSubTradeMain's
// set_child_windows_enabled and run_task, and they follow its dtor/ctor here.
void TWindowMenuIconLine::clear_flag4() {
    state_flags &= ~4;
}

void TWindowInputNumber::enable_input() {
    inputFlags &= ~0x40;
}

void TWindowInputNumber::disable_input() {
    inputFlags |= 0x40;
}

TWindowSubTradeMain::TWindowSubTradeMain(TWindowMainMenu *parent, s32 client) : TObject(parent) {
    TObjPlayer *player;
    this->m_name = TWindowSubTradeMain::class_name;
    this->state = TRADE_MAIN_STATE_INIT;
    this->flags = 0;
    this->timer = 0;
    client_id = client;
    parent_menu = parent;
    this->menu = NULL;
    this->confirm = NULL;
    dialog = 0;
    this->offer = NULL;
    this->request = NULL;
    this->list = NULL;
    this->input_number = NULL;
    this->help_item = NULL;
    this->displayed_item = -1;
    TWindowCtrl::lock_client_main_menu(client_id);
    TWindowCtrl::hide_client_status_window(client_id);
    claim_trade_main_window(this);
    snapshot_trade_inventories();
    parent_menu->hide_for_subwindow();
    chat = new TWindowChat(this, &submission);
    chat->set_flag1e_bit200();
    player = get_player_by_client_id(client_id);
    if (player != NULL) {
        player->start_freeze();
    }
}

TWindowSubTradeMain::~TWindowSubTradeMain() {
    TObjPlayer *player;

    release_trade_main_window(this);
    check_flags_and_proceed();
    if ((player = get_player_by_client_id(this->client_id)) != NULL) {
        player->end_camera_pan();
    }
    if (chat != NULL) {
        chat->queue_destruction();
        chat = NULL;
    }
    if (this->help_item != NULL) {
        this->help_item->close();
        this->help_item = NULL;
    }
    if (this->input_number != NULL) {
        this->input_number->close();
        this->input_number = NULL;
    }
    if (this->list != NULL) {
        this->list->close();
        this->list = NULL;
    }
    if (this->request != NULL) {
        this->request->close();
        this->request = NULL;
    }
    if (this->offer != NULL) {
        this->offer->close();
        this->offer = NULL;
    }
    if (dialog != NULL) {
        reinterpret_cast<TWindowMessageYesNo *>(dialog)->close();
        dialog = 0U;
    }
    if (this->confirm != NULL) {
        this->confirm->close();
        this->confirm = NULL;
    }
    if (this->menu != NULL) {
        this->menu->close();
        this->menu = NULL;
    }
    if (parent_menu != NULL) {
        parent_menu->restore_after_subwindow();
    }
    TWindowCtrl::show_client_status_window(this->client_id);
    TWindowCtrl::unlock_client_main_menu(this->client_id);
}

void TWindowSubTradeMain::run_task() {
    s32 player;
    s32 entry;
    s32 n;
    const char *error_text;
    player = is_player_input_active(this->client_id);
    if (this->chat->is_mode_bit4() && chat_accept_submission(&this->submission) != 0) {
        consume_active_flag(this->chat);
    }
    if (this->chat->is_visible()) {
        consume_input_active_flag(this->chat);
    }
    if (this->chat->is_chat_in_use()) {
        this->set_labels(10);
        this->set_child_windows_enabled(0);
        this->flags |= 1;
    } else {
        this->set_labels(0);
        this->set_child_windows_enabled(1);
        this->flags &= ~1;
    }
    switch (this->state) {
    case TRADE_MAIN_STATE_INIT:
    case TRADE_MAIN_STATE_OPEN_MENU:
        if (this->offer == NULL) {
            this->offer = this->create_trade_window();
        }
        if (this->request == NULL) {
            this->request = this->open_trade_equip_window();
        }
        if (this->menu == NULL) {
            this->menu = build_trade_menu();
        }
        this->menu->request_show();
        this->menu->clear_flag_and_release();
        this->menu->clear_cancelled();
        this->state = TRADE_MAIN_STATE_MENU;
    case TRADE_MAIN_STATE_MENU:
        if (this->menu->is_cancelled()) {
            this->state = TRADE_MAIN_STATE_CANCEL_TRADE;
        } else if (this->menu->is_decided()) {
            this->state = this->menu->get_selected_value();
        }
        break;
    case TRADE_MAIN_STATE_ADD_ITEM:
        if (this->menu != NULL) {
            this->menu->request_close();
        }
        if (this->offer != NULL) {
            this->offer->slide_to((f32 *)get_window_layout_position(98));
        }
        if (this->request != NULL) {
            this->request->slide_to((f32 *)get_window_layout_position(99));
        }
        if (this->list == NULL) {
            this->list = this->create_list();
        }
        if (this->help_item == NULL) {
            this->help_item = this->create_help_item();
        }
        this->list->clear_decided();
        this->state = TRADE_MAIN_STATE_ADD_ITEM_LIST;
    case TRADE_MAIN_STATE_ADD_ITEM_LIST:
        this->set_displayed_item(this->list->get_cursor_value());
        if (this->list->is_cancelled()) {
            this->state = TRADE_MAIN_STATE_CLOSE_ADD_ITEM_LIST;
        } else if (this->list->is_decided()) {
            this->state = TRADE_MAIN_STATE_ADD_ITEM_DECIDED;
        }
        break;
    case TRADE_MAIN_STATE_CLOSE_ADD_ITEM_LIST:
        if (this->help_item != NULL) {
            this->help_item->close();
            this->help_item = NULL;
        }
        if (this->list != NULL) {
            this->list->close();
            this->list = NULL;
        }
        if (this->offer != NULL) {
            this->offer->slide_to((f32 *)get_window_layout_position(96));
        }
        if (this->request != NULL) {
            this->request->slide_to((f32 *)get_window_layout_position(97));
        }
        this->state = TRADE_MAIN_STATE_OPEN_MENU;
        break;
    case TRADE_MAIN_STATE_ADD_ITEM_DECIDED:
        if (this->help_item != NULL) {
            this->help_item->close();
            this->help_item = NULL;
        }
        entry = this->list->get_cursor_value();
        n = get_trade_list_items()->get_item_count(entry);
        if (n <= 1) {
            TWindowSubTradeMain::draw_request(entry, 1);
            this->state = TRADE_MAIN_STATE_ADD_ITEM_DONE;
            break;
        }
        if (this->input_number == NULL) {
            this->input_number = this->create_input_number(n);
        }
        this->state = TRADE_MAIN_STATE_ADD_ITEM_AMOUNT;
    case TRADE_MAIN_STATE_ADD_ITEM_AMOUNT:
        if (this->input_number->is_cancelled()) {
            this->state = TRADE_MAIN_STATE_ADD_ITEM_AMOUNT_CANCELLED;
        }
        if (this->input_number->is_confirmed()) {
            n = this->input_number->get_value();
            TWindowSubTradeMain::draw_request(this->list->get_cursor_value(), n);
            this->state = TRADE_MAIN_STATE_ADD_ITEM_DONE;
        }
        break;
    case TRADE_MAIN_STATE_ADD_ITEM_AMOUNT_CANCELLED:
        if (this->input_number != NULL) {
            this->input_number->close();
            this->input_number = NULL;
        }
        this->state = TRADE_MAIN_STATE_ADD_ITEM;
        break;
    case TRADE_MAIN_STATE_ADD_ITEM_DONE:
        if (this->input_number != NULL) {
            this->input_number->close();
            this->input_number = NULL;
        }
        this->state = TRADE_MAIN_STATE_CLOSE_ADD_ITEM_LIST;
        break;
    case TRADE_MAIN_STATE_CANCEL_CANDIDATE:
        if (this->menu != NULL) {
            this->menu->request_close();
        }
        if (this->request != NULL) {
            this->request->activate();
        }
        if (this->help_item == NULL) {
            this->help_item = this->create_help_item();
        }
        this->request->clear_decided();
        this->state = TRADE_MAIN_STATE_CANCEL_CANDIDATE_LIST;
    case TRADE_MAIN_STATE_CANCEL_CANDIDATE_LIST:
        this->set_displayed_item(this->request->get_cursor_value());
        if (this->request->is_cancelled()) {
            this->state = TRADE_MAIN_STATE_CLOSE_CANCEL_CANDIDATE_LIST;
        } else if (this->request->is_decided()) {
            this->state = TRADE_MAIN_STATE_CANCEL_CANDIDATE_DECIDED;
        }
        break;
    case TRADE_MAIN_STATE_CLOSE_CANCEL_CANDIDATE_LIST:
        if (this->help_item != NULL) {
            this->help_item->close();
            this->help_item = NULL;
        }
        if (this->request != NULL) {
            this->request->clear_decided();
            this->request->clear_flag4();
            this->request->deactivate();
        }
        this->state = TRADE_MAIN_STATE_OPEN_MENU;
        break;
    case TRADE_MAIN_STATE_CANCEL_CANDIDATE_DECIDED:
        if (this->help_item != NULL) {
            this->help_item->close();
            this->help_item = NULL;
        }
        entry = this->request->get_cursor_value();
        n = get_trade_window_state()->get_item_count(entry);
        if (n <= 1) {
            TWindowSubTradeMain::draw_offer(entry, 1);
            this->state = TRADE_MAIN_STATE_CANCEL_CANDIDATE_DONE;
            break;
        }
        if (this->input_number == NULL) {
            this->input_number = this->create_input_number(n);
        }
        this->state = TRADE_MAIN_STATE_CANCEL_CANDIDATE_AMOUNT;
    case TRADE_MAIN_STATE_CANCEL_CANDIDATE_AMOUNT:
        if (this->input_number->is_cancelled()) {
            this->state = TRADE_MAIN_STATE_CANCEL_CANDIDATE_AMOUNT_CANCELLED;
        }
        if (this->input_number->is_confirmed()) {
            n = this->input_number->get_value();
            TWindowSubTradeMain::draw_offer(this->request->get_cursor_value(), n);
            this->state = TRADE_MAIN_STATE_CANCEL_CANDIDATE_DONE;
        }
        break;
    case TRADE_MAIN_STATE_CANCEL_CANDIDATE_AMOUNT_CANCELLED:
        if (this->input_number != NULL) {
            this->input_number->close();
            this->input_number = NULL;
        }
        this->state = TRADE_MAIN_STATE_CANCEL_CANDIDATE;
        break;
    case TRADE_MAIN_STATE_CANCEL_CANDIDATE_DONE:
        if (this->input_number != NULL) {
            this->input_number->close();
            this->input_number = NULL;
        }
        this->state = TRADE_MAIN_STATE_CLOSE_CANCEL_CANDIDATE_LIST;
        break;
    case TRADE_MAIN_STATE_VERIFY_ITEMS:
        if (this->menu != NULL) {
            this->menu->request_close();
        }
        if (this->offer != NULL) {
            this->offer->activate();
        }
        if (this->help_item == NULL) {
            this->help_item = this->create_help_item();
        }
        this->state = TRADE_MAIN_STATE_VERIFY_ITEMS_LIST;
    case TRADE_MAIN_STATE_VERIFY_ITEMS_LIST:
        this->set_displayed_item(this->offer->get_cursor_value());
        if (this->offer->is_cancelled()) {
            this->state = TRADE_MAIN_STATE_CLOSE_VERIFY_ITEMS_LIST;
        } else if (this->offer->is_decided()) {
            this->state = TRADE_MAIN_STATE_CLOSE_VERIFY_ITEMS_LIST;
        }
        break;
    case TRADE_MAIN_STATE_CLOSE_VERIFY_ITEMS_LIST:
        if (this->help_item != NULL) {
            this->help_item->close();
            this->help_item = NULL;
        }
        if (this->offer != NULL) {
            this->offer->clear_decided();
            this->offer->clear_flag4();
            this->offer->deactivate();
        }
        if (is_local_trade_offer_confirmation_requested()) {
            this->state = TRADE_MAIN_STATE_CONFIRMED;
        } else {
            this->state = TRADE_MAIN_STATE_OPEN_MENU;
        }
        break;
    case TRADE_MAIN_STATE_CONFIRMED:
        if (this->menu != NULL) {
            this->menu->open();
        }
        this->menu->request_show();
        if (this->confirm == NULL) {
            this->confirm = create_trade_menu();
        }
        this->confirm->request_show();
        this->confirm->clear_flag_and_release();
        set_local_trade_offer_confirmation();
        this->state = TRADE_MAIN_STATE_CONFIRMED_MENU;
    case TRADE_MAIN_STATE_CONFIRMED_MENU:
        if (are_both_trade_offers_confirmed()) {
            this->confirm->enable_row(2, 0xFFEE946E);
        } else {
            this->confirm->disable_row(2);
        }
        if (this->confirm->is_cancelled()) {
            this->state = TRADE_MAIN_STATE_CANCEL_CONFIRMATION;
        } else if (this->confirm->is_decided()) {
            this->state = this->confirm->get_selected_value();
            if (this->confirm != NULL) {
                this->confirm->request_close();
            }
            if (this->menu != NULL) {
                this->menu->clear_transition_flag();
            }
        }
        break;
    case TRADE_MAIN_STATE_CANCEL_CONFIRMATION:
        if (this->confirm != NULL) {
            this->confirm->close();
            this->confirm = NULL;
        }
        if (this->menu != NULL) {
            this->menu->clear_transition_flag();
        }
        clear_local_trade_offer_confirmation();
        this->state = TRADE_MAIN_STATE_OPEN_MENU;
        break;
    case TRADE_MAIN_STATE_CANCEL_TRADE:
        if (this->menu != NULL) {
            this->menu->request_close();
        }
        if (this->dialog == NULL) {
            this->dialog = this->open_confirm_prompt();
        }
        this->state = TRADE_MAIN_STATE_CANCEL_TRADE_PROMPT;
    case TRADE_MAIN_STATE_CANCEL_TRADE_PROMPT:
        if (this->dialog->is_cancelled()) {
            this->state = TRADE_MAIN_STATE_CLOSE_CANCEL_TRADE_PROMPT;
        } else if (this->dialog->is_child_visible()) {
            if (this->dialog->get_selected_value() == 0) {
                this->parent_menu->on_submenu_closed();
                this->state = TRADE_MAIN_STATE_CLOSED;
            } else {
                this->state = TRADE_MAIN_STATE_CLOSE_CANCEL_TRADE_PROMPT;
            }
        }
        break;
    case TRADE_MAIN_STATE_CLOSE_CANCEL_TRADE_PROMPT:
        if (this->dialog != NULL) {
            this->dialog->close();
            this->dialog = NULL;
        }
        if (is_local_trade_offer_confirmation_requested()) {
            this->state = TRADE_MAIN_STATE_CONFIRMED;
        } else {
            this->state = TRADE_MAIN_STATE_OPEN_MENU;
        }
        break;
    case TRADE_MAIN_STATE_FINAL_CONFIRMATION:
        if (this->menu != NULL) {
            this->menu->request_close();
        }
        if ((error_text = check_trade_items_and_show_error()) != 0) {
            if (this->dialog == NULL) {
                this->dialog = open_option_dialog_thunk(error_text);
            }
            this->state = TRADE_MAIN_STATE_WAIT_FOR_FINAL_CONFIRMATION;
        } else {
            if (this->dialog == NULL) {
                this->dialog = open_confirm_yes_no();
            }
            this->state = TRADE_MAIN_STATE_FINAL_CONFIRMATION_PROMPT;
        }
    case TRADE_MAIN_STATE_FINAL_CONFIRMATION_PROMPT:
        if (!are_both_trade_offers_confirmed()) {
            this->state = TRADE_MAIN_STATE_CLOSE_FINAL_CONFIRMATION_DIALOG;
        }
        if (this->dialog->is_cancelled()) {
            this->state = TRADE_MAIN_STATE_CLOSE_FINAL_CONFIRMATION_DIALOG;
        } else if (this->dialog->is_child_visible()) {
            if (this->dialog->get_selected_value() == 0) {
                this->dialog->close();
                this->dialog = update_from_lobby();
                set_local_trade_final_confirmation();
                this->state = TRADE_MAIN_STATE_WAIT_FOR_FINAL_CONFIRMATION;
            } else {
                this->state = TRADE_MAIN_STATE_CLOSE_FINAL_CONFIRMATION_DIALOG;
            }
        }
        break;
    case TRADE_MAIN_STATE_WAIT_FOR_FINAL_CONFIRMATION:
        if (!are_both_trade_offers_confirmed() ||
            (!(this->flags & 1) &&
             (test_pressed_buttons_packed(&controller_input_state.controllers[player], BUTTON_B) ||
              test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)))) {
            play_sound_effect(0x52F16, 0, 0, 0);
            clear_local_trade_final_confirmation();
            this->state = TRADE_MAIN_STATE_CLOSE_FINAL_CONFIRMATION_DIALOG;
        }
        break;
    case TRADE_MAIN_STATE_CLOSE_FINAL_CONFIRMATION_DIALOG:
        if (this->dialog != NULL) {
            this->dialog->close();
            this->dialog = NULL;
        }
        this->state = TRADE_MAIN_STATE_CONFIRMED;
        break;
    case TRADE_MAIN_STATE_OPEN_TRADE_STATUS:
        if (this->dialog != NULL) {
            this->dialog->close();
            this->dialog = NULL;
        }
        this->dialog = open_status_window();
        this->timer = 900;
        this->state = TRADE_MAIN_STATE_TRADE_STATUS;
    case TRADE_MAIN_STATE_TRADE_STATUS:
        if (this->timer > 0) {
            this->timer--;
        } else if (!(this->flags & 1) &&
                   (test_pressed_buttons_packed(&controller_input_state.controllers[player], BUTTON_B) ||
                    test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B))) {
            play_sound_effect(0x52F16, 0, 0, 0);
            TLobby::clear_flag400();
            this->timer = 900;
            this->state = TRADE_MAIN_STATE_RESET_TRADE_SESSION;
        }
        break;
    case TRADE_MAIN_STATE_RESET_TRADE_SESSION:
        if (this->timer > 0) {
            this->timer--;
        } else {
            reset_trade_session();
            this->state = TRADE_MAIN_STATE_CLOSED;
        }
        break;
    case 33:
    case TRADE_MAIN_STATE_CLOSED:
        break;
    }
}

void TWindowSubTradeMain::render() {}

TWindowMenu *TWindowSubTradeMain::build_trade_menu() {
    TWindowMenu *titled_window_menu;
    titled_window_menu =
        create_titled_window_menu(get_window_layout_position(92), 5,
                                  (0, TWindowSubStatusDisp::get_message_10(TEXT_MENU_PURPOSE_TITLE)), client_id);
    titled_window_menu->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRADE_ADD_ITEM)), 6,
                                       TRADE_MAIN_STATE_ADD_ITEM);
    titled_window_menu->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRADE_CANCEL_CANDIDATE)), 6,
                                       TRADE_MAIN_STATE_CANCEL_CANDIDATE);
    titled_window_menu->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRADE_VERIFY_ITEMS)), 6,
                                       TRADE_MAIN_STATE_VERIFY_ITEMS);
    titled_window_menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRADE_CONFIRMED), 6,
                                       TRADE_MAIN_STATE_CONFIRMED, (int)0xFFEE946E);
    titled_window_menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRADE_CANCEL_TRADE), 6,
                                       TRADE_MAIN_STATE_CANCEL_TRADE, (int)0xFFEE6ED8);
    titled_window_menu->update_layout_height(282.0f);
    titled_window_menu->align_menu_entry_positions();
    return titled_window_menu;
}

TWindowMenu *TWindowSubTradeMain::create_trade_menu() {
    TWindowMenu *titled_window_menu;
    titled_window_menu =
        create_titled_window_menu(get_window_layout_position(94), 4,
                                  (0, TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRADE_CONFIRMED)), client_id);
    titled_window_menu->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRADE_VERIFY_ITEMS)), 6,
                                       TRADE_MAIN_STATE_VERIFY_ITEMS);
    titled_window_menu->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRADE_CANCEL_CONFIRMATION)), 6,
                                       TRADE_MAIN_STATE_CANCEL_CONFIRMATION);
    titled_window_menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRADE_FINAL_CONFIRMATION), 6,
                                       TRADE_MAIN_STATE_FINAL_CONFIRMATION, (int)0xFFEE946E);
    titled_window_menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRADE_CANCEL_TRADE), 6,
                                       TRADE_MAIN_STATE_CANCEL_TRADE, (int)0xFFEE6ED8);
    titled_window_menu->update_layout_height(282.0f);
    titled_window_menu->align_menu_entry_positions();
    return titled_window_menu;
}

TWindowMessageYesNo *TWindowSubTradeMain::open_confirm_yes_no() {
    TWindowMessageYesNo *window = TWindowMessageYesNo::create(this, client_id, NULL, NULL);
    open_yes_no_prompt(window, TWindowSubStatusDisp::get_message_10(TEXT_MENU_CONFIRM_TITLE),
                       TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRADE_BOTH_CONFIRMED_PROMPT),
                       get_window_layout_position(95), 282.0f);
    window->set_menu_selected_index(1);
    return window;
}

TWindowMessageYesNo *TWindowSubTradeMain::update_from_lobby() {
    return open_option_dialog(build_trade_partner_status_text());
}

TWindowMessageYesNo *TWindowSubTradeMain::open_status_window() {
    return open_option_dialog(TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRADE_EXCHANGING_ITEMS));
}

TWindowMessageYesNo *TWindowSubTradeMain::open_option_dialog_thunk(const char *message) {
    return open_option_dialog(message);
}

TWindowMessageYesNo *TWindowSubTradeMain::open_option_dialog(const char *message) {
    TWindowMessageYesNo *dialog = TWindowMessageYesNo::create(this, client_id, NULL, NULL);
    initialize_option_dialog(dialog, message, get_window_layout_position(95), 282.0f);
    return dialog;
}

TWindowMessageYesNo *TWindowSubTradeMain::open_confirm_prompt() {
    TWindowMessageYesNo *window = TWindowMessageYesNo::create(this, client_id, NULL, NULL);
    open_yes_no_prompt(window, TWindowSubStatusDisp::get_message_10(TEXT_MENU_CONFIRM_TITLE),
                       TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRADE_CANCEL_PROMPT),
                       get_window_layout_position(95), 282.0f);
    window->set_menu_selected_index(1);
    return window;
}

TWindowSubEquipKind *TWindowSubTradeMain::create_trade_window() {
    TObjPlayer *p;
    TWindowSubEquipKind *w;
    p = get_player_by_client_id((s8)get_trade_mode());
    if (p == NULL) {
        return 0;
    }
    w = create_equip_kind_window(get_window_layout_position(96), &trade_window_pos, client_id);
    w->ensure_status_display(p->get_name());
    w->set_trade_state(0);
    w->refresh_trade_item_list(get_trade_offer_items()->entries);
    w->deactivate();
    w->set_depth(get_main_menu_layer_depth(reinterpret_cast<u8 *>(parent_menu), 0));
    return w;
}

TWindowSubEquipKind *TWindowSubTradeMain::open_trade_equip_window() {
    TObjPlayer *p;
    TWindowSubEquipKind *w;
    p = get_player_by_client_id(client_id);
    if (p == NULL) {
        return 0;
    }
    w = create_equip_kind_window(get_window_layout_position(97), &trade_equip_window_pos, client_id);
    w->ensure_status_display(p->get_name());
    w->set_trade_state(0);
    w->refresh_trade_item_list(get_trade_window_state()->entries);
    w->deactivate();
    w->set_depth(get_main_menu_layer_depth(reinterpret_cast<u8 *>(parent_menu), 1));
    return w;
}

TWindowSubEquipKind *TWindowSubTradeMain::create_list() {
    TWindowSubEquipKind *equip_kind_window;

    equip_kind_window =
        create_equip_kind_window(get_window_layout_position(100), &trade_list_window_pos, this->client_id);
    equip_kind_window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ITEM_LIST_TITLE));
    equip_kind_window->refresh_trade_item_list(get_trade_list_items()->entries);
    equip_kind_window->set_depth(get_main_menu_layer_depth(reinterpret_cast<u8 *>(parent_menu), 2));
    return equip_kind_window;
}

TWindowInputNumber *TWindowSubTradeMain::create_input_number(s32 maximum) {
    TWindowInputNumber *window = new TWindowInputNumber(get_window_layout_position(93), 1, maximum, 1, (s16)client_id);
    window->create(TWindowSubStatusDisp::get_message_10(TEXT_MENU_AMOUNT_TITLE));
    window->set_value(282.0f);
    return window;
}

TWindowHelpItem *TWindowSubTradeMain::create_help_item() {
    TWindowHelpItem *window = new TWindowHelpItem(get_window_layout_position(2), client_id);
    displayed_item = -1;
    return window;
}

void TWindowSubTradeMain::set_displayed_item(s32 id) {
    if ((this->help_item != NULL) && (id != (s32)this->displayed_item)) {
        this->displayed_item = id;
        this->help_item->set_displayed_item_by_id(id);
    }
}

void TWindowSubTradeMain::set_labels(s32 labels) {
    if (this->menu != NULL) {
        update_position_if_changed(this->menu, (NJS_POINT2 *)get_window_layout_position(labels + 92));
    }
    if (this->confirm != NULL) {
        update_position_if_changed(this->confirm, (NJS_POINT2 *)get_window_layout_position(labels + 94));
    }
    if (dialog != NULL) {
        dialog->move_to(reinterpret_cast<const NJS_POINT2 *>(get_window_layout_position(labels + 95)));
    }
    if (this->offer != NULL) {
        if (this->list != NULL) {
            update_position_if_changed(this->offer, (NJS_POINT2 *)get_window_layout_position(labels + 98));
        } else {
            update_position_if_changed(this->offer, (NJS_POINT2 *)get_window_layout_position(labels + 96));
        }
    }
    if (this->request != NULL) {
        if (this->list != NULL) {
            update_position_if_changed(this->request, (NJS_POINT2 *)get_window_layout_position(labels + 99));
        } else {
            update_position_if_changed(this->request, (NJS_POINT2 *)get_window_layout_position(labels + 97));
        }
    }
    if (this->list != NULL) {
        update_position_if_changed(this->list, (NJS_POINT2 *)get_window_layout_position(labels + 100));
    }
    if (this->input_number != NULL) {
        update_position_if_changed(this->input_number, (NJS_POINT2 *)get_window_layout_position(labels + 93));
    }
    if (this->help_item != NULL) {
        update_position_if_changed(this->help_item, (NJS_POINT2 *)get_window_layout_position(labels + 101));
    }
}

void TWindowSubTradeMain::set_child_windows_enabled(s32 on) {
    switch (this->state) {
    case TRADE_MAIN_STATE_MENU:
        if (this->menu != NULL) {
            if (on != 0) {
                this->menu->enable_input();
            } else {
                this->menu->disable_input();
            }
        }
        break;
    case TRADE_MAIN_STATE_ADD_ITEM_LIST:
        if (this->help_item != NULL) {
            if (on != 0) {
                this->help_item->unlock_page_flip();
            } else {
                this->help_item->lock_page_flip();
            }
        }
        if (this->list != NULL) {
            if (on != 0) {
                this->list->enable_input();
            } else {
                this->list->disable_input();
            }
        }
        break;
    case TRADE_MAIN_STATE_ADD_ITEM_AMOUNT:
    case TRADE_MAIN_STATE_CANCEL_CANDIDATE_AMOUNT:
        if (this->input_number != NULL) {
            if (on != 0) {
                this->input_number->enable_input();
            } else {
                this->input_number->disable_input();
            }
        }
        break;
    case TRADE_MAIN_STATE_CANCEL_CANDIDATE_LIST:
        if (this->help_item != NULL) {
            if (on != 0) {
                this->help_item->unlock_page_flip();
            } else {
                this->help_item->lock_page_flip();
            }
        }
        if (this->request != NULL) {
            if (on != 0) {
                this->request->enable_input();
            } else {
                this->request->disable_input();
            }
        }
        break;
    case TRADE_MAIN_STATE_VERIFY_ITEMS_LIST:
        if (this->help_item != NULL) {
            if (on != 0) {
                this->help_item->unlock_page_flip();
            } else {
                this->help_item->lock_page_flip();
            }
        }
        if (this->offer != NULL) {
            if (on != 0) {
                this->offer->enable_input();
            } else {
                this->offer->disable_input();
            }
        }
        break;
    case TRADE_MAIN_STATE_CONFIRMED_MENU:
        if (this->confirm != NULL) {
            if (on != 0) {
                this->confirm->enable_input();
            } else {
                this->confirm->disable_input();
            }
        }
        break;
    case TRADE_MAIN_STATE_CANCEL_TRADE_PROMPT:
    case TRADE_MAIN_STATE_FINAL_CONFIRMATION_PROMPT:
        if (this->dialog != NULL) {
            if (on != 0) {
                this->dialog->enable_choice_input();
            } else {
                this->dialog->disable_choice_input();
            }
        }
        break;
    case TRADE_MAIN_STATE_CLOSED:
        break;
    }
}

void TWindowSubTradeMain::update_position_if_changed(TWindowBase *window, NJS_POINT2 *position) {
    if (window->target_position[0] != position->x || window->target_position[1] != position->y) {
        window->slide_to((f32 *)position);
    }
}

void TWindowSubTradeMain::update_trade_window() {
    if (this->offer != NULL) {
        this->offer->refresh_trade_item_list(get_trade_offer_items()->entries);
        this->offer->set_trade_state(3);
    }
}

void TWindowSubTradeMain::draw_item_slot() {
    if (this->request != NULL) {
        this->request->refresh_trade_item_list(get_trade_window_state()->entries);
    }
}

void TWindowSubTradeMain::notify_child_if_present(s32 trade_state) {
    TWindowSubEquipKind *window = this->offer;
    if (window != NULL) {
        window->set_trade_state(trade_state);
    }
}

void TWindowSubTradeMain::forward_to_child(s32 trade_state) {
    TWindowSubEquipKind *window = this->request;
    if (window != NULL) {
        window->set_trade_state(trade_state);
    }
}

void TWindowSubTradeMain::show_trade_status() {
    state = TRADE_MAIN_STATE_OPEN_TRADE_STATUS;
}

void TWindowSubTradeMain::finish() {
    parent_menu->on_submenu_closed();
    state = TRADE_MAIN_STATE_CLOSED;
}

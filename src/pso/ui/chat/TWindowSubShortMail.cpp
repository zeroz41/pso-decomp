#include "pso/system/task/TMainTask.h"
#include "pso/player/GuildCardEntry.h"
#include "pso/system/TextGroup.h"

#include "types.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowComCard.h"
#include "pso/quest/TQuestThread.h"
#include "pso/ui/chat/TWindowSubShortMail.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowMessageYesNo.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/network/TLobby.h"
#include "pso/network/TLobbyAutoReply.h"
#include "pso/ui/city/TShopArmorListWindow.h"
#include "pso/ui/window/TWindowMakeTeam.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowShortListCtrl.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/ui/frontend/TAdChrSelASlotGC.h"
#include "pso/system/task/TObject.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/chat/ShortMail.h"
#include "pso/network/client_id.h"
#include "pso/enemy/BattleParamTables.h"

class TChCrTagPlBack;
const char *TWindowSubShortMail::class_name = "TWindowSubShortMail";

// Size arguments of the mail list item and the mail text window.
static const NJS_POINT2 short_mail_item_size = { 218.0f, 184.0f };
static const f32 short_mail_text_window_size[2] = { 206.0f, 120.0f };

s8 ShortMailEntry::get_flags() {
    return flags;
}

char *ShortMailEntry::get_body() {
    return body;
}

void ShortMailEntry::set_replied() {
    flags &= ~0xA;
    flags |= 4;
}

TWindowSubShortMail::TWindowSubShortMail(TWindowMainMenu *parent, s32 client_id) : TObject(parent) {
    m_name = class_name;
    this->parent = parent;
    this->client_id = client_id;
    main_menu = NULL;
    card_list = NULL;
    card_window = NULL;
    mail_list = NULL;
    message_window = NULL;
    action_menu = NULL;
    auto_reply_window = NULL;
    auto_reply_menu = NULL;
    keyboard = NULL;
    confirm_window = NULL;
    mail_id = -1;
    card_index = -1;
    target_card_id = 0;
    reply_mail_id = 0;
    state = SHORT_MAIL_INIT;
}

TWindowSubShortMail::~TWindowSubShortMail() {
    if (confirm_window != NULL) {
        confirm_window->close();
        confirm_window = NULL;
    }
    if (keyboard != NULL) {
        keyboard->queue_destruction();
        keyboard = NULL;
    }
    if (auto_reply_menu != NULL) {
        auto_reply_menu->close();
        auto_reply_menu = NULL;
    }
    if (auto_reply_window != NULL) {
        auto_reply_window->close();
        auto_reply_window = NULL;
    }
    if (action_menu != NULL) {
        action_menu->close();
        action_menu = NULL;
    }
    if (message_window != NULL) {
        message_window->close();
        message_window = NULL;
    }
    if (mail_list != NULL) {
        mail_list->close();
        mail_list = NULL;
    }
    if (card_window != NULL) {
        card_window->close();
        card_window = NULL;
    }
    if (card_list != NULL) {
        card_list->close();
        card_list = NULL;
    }
    if (main_menu != NULL) {
        main_menu->close();
        main_menu = NULL;
    }
    clear_unread_flags();
    sync_auto_reply_state();
}

void TWindowSubShortMail::run_task() {
    switch (state) {
    case SHORT_MAIL_INIT:
    case SHORT_MAIL_OPEN_MAIN_MENU:
        if (auto_reply_window != NULL) {
            auto_reply_window->close();
            auto_reply_window = NULL;
        }
        if (action_menu != NULL) {
            action_menu->close();
            action_menu = NULL;
        }
        if (confirm_window != NULL) {
            confirm_window->close();
            confirm_window = NULL;
        }
        if (keyboard != NULL) {
            keyboard->queue_destruction();
            keyboard = NULL;
        }
        if (mail_list != NULL) {
            mail_list->close();
            mail_list = NULL;
        }
        if (card_window != NULL) {
            card_window->close();
            card_window = NULL;
        }
        if (card_list != NULL) {
            card_list->close();
            card_list = NULL;
        }
        if (main_menu == NULL) {
            main_menu = create_menu();
        }
        main_menu->clear_flag_and_release();
        state = SHORT_MAIL_MAIN_MENU;
    case SHORT_MAIL_MAIN_MENU:
        if (main_menu->is_cancelled()) {
            parent->on_submenu_closed();
            state = SHORT_MAIL_CLOSED;
        } else if (main_menu->is_decided()) {
            state = main_menu->get_selected_value();
        }
        break;
    case SHORT_MAIL_OPEN_CARD_LIST:
        if (action_menu != NULL) {
            action_menu->close();
            action_menu = NULL;
        }
        if (card_list == NULL) {
            card_list = TWindowSubComCard::open_all_cards_list();
        }
        if (card_window == NULL) {
            card_index = card_list->get_selected_value();
            card_window = TWindowSubComCard::send_command(card_index);
        }
        card_list->clear_flag_and_release();
        state = SHORT_MAIL_CARD_LIST;
    case SHORT_MAIL_CARD_LIST:
        TWindowSubComCard::update_display_value(card_list, card_window, &card_index);
        if (card_list->is_cancelled()) {
            state = SHORT_MAIL_OPEN_MAIN_MENU;
        } else if (card_list->is_decided()) {
            GuildCardEntry *p;
            reply_mail_id = -1;
            p = TWindowSubComCard::get_card_entry(card_list->get_selected_value());
            if (p != NULL) {
                target_card_id = p->get_card_id();
            }
            state = SHORT_MAIL_OPEN_KEYBOARD;
        }
        break;
    case SHORT_MAIL_OPEN_MAIL_LIST:
        if (confirm_window != NULL) {
            confirm_window->close();
            confirm_window = NULL;
        }
        if (keyboard != NULL) {
            keyboard->queue_destruction();
            keyboard = NULL;
        }
        if (action_menu != NULL) {
            action_menu->close();
            action_menu = NULL;
        }
        if (mail_list == NULL) {
            mail_list = create_list_item();
            mail_list->advance_line(-1);
        }
        refresh_mail_list(mail_list);
        mail_list->clear_decided();
        state = SHORT_MAIL_MAIL_LIST;
    case SHORT_MAIL_MAIL_LIST:
        if (TWindowSubShortMail::is_active()) {
            refresh_mail_list(mail_list);
        }
        update_mail_count();
        if (mail_list->is_cancelled()) {
            parent->on_submenu_closed();
            state = SHORT_MAIL_CLOSED;
        } else if (mail_list->is_decided()) {
            state = SHORT_MAIL_OPEN_ACTION_MENU;
        }
        break;
    case SHORT_MAIL_OPEN_ACTION_MENU:
        if (confirm_window != NULL) {
            confirm_window->close();
            confirm_window = NULL;
        }
        if (message_window != NULL) {
            message_window->close();
            message_window = NULL;
        }
        if (action_menu == NULL) {
            action_menu = build_menu();
        }
        action_menu->clear_flag_and_release();
        action_menu->clear_transition_flag();
        state = SHORT_MAIL_ACTION_MENU;
    case SHORT_MAIL_ACTION_MENU:
        if (TWindowSubShortMail::is_active() && refresh_mail_list(mail_list) == 0) {
            state = SHORT_MAIL_OPEN_MAIL_LIST;
        } else if (action_menu->is_cancelled()) {
            state = SHORT_MAIL_OPEN_MAIL_LIST;
        } else if (action_menu->is_decided()) {
            ShortMailEntry *mail;
            reply_mail_id = mail_list->get_cursor_value();
            mail = find_short_mail_by_id(reply_mail_id);
            if (mail != NULL) {
                target_card_id = mail->get_sender_card_id();
            }
            state = action_menu->get_selected_value();
        }
        break;
    case SHORT_MAIL_OPEN_KEYBOARD:
        if (confirm_window != NULL) {
            confirm_window->close();
            confirm_window = NULL;
        }
        if (action_menu != NULL) {
            action_menu->close();
            action_menu = NULL;
        }
        if (message_window != NULL) {
            message_window->close();
            message_window = NULL;
        }
        if (mail_list != NULL) {
            mail_list->close();
            mail_list = NULL;
        }
        if (card_window != NULL) {
            card_window->close();
            card_window = NULL;
        }
        if (card_list != NULL) {
            card_list->close();
            card_list = NULL;
        }
        if (main_menu != NULL) {
            main_menu->close();
            main_menu = NULL;
        }
        if (keyboard == NULL) {
            keyboard = create_keyboard();
        }
        keyboard->set_position(const_cast<NJS_POINT2 *>(get_window_layout_position(187)));
        keyboard->clear_keyboard_flag60_bit1();
        keyboard->show();
        state = SHORT_MAIL_KEYBOARD;
    case SHORT_MAIL_KEYBOARD:
        if (keyboard->is_cancelled()) {
            state = SHORT_MAIL_OPEN_MAIN_MENU;
        } else if (keyboard->is_confirmed()) {
            state = SHORT_MAIL_OPEN_SEND_CONFIRM;
        }
        break;
    case SHORT_MAIL_OPEN_SEND_CONFIRM:
        keyboard->set_position(const_cast<NJS_POINT2 *>(get_window_layout_position(188)));
        keyboard->hide();
        confirm_window = open_confirm_prompt(this, client_id);
        state = SHORT_MAIL_SEND_CONFIRM;
    case SHORT_MAIL_SEND_CONFIRM:
        if (confirm_window->is_cancelled()) {
            state = SHORT_MAIL_OPEN_KEYBOARD;
        } else if (confirm_window->is_child_visible()) {
            if (confirm_window->get_selected_value() == 0) {
                close();
                state = SHORT_MAIL_OPEN_MAIN_MENU;
            } else {
                state = SHORT_MAIL_OPEN_KEYBOARD;
            }
        }
        break;
    case SHORT_MAIL_SEARCH:
        find_target_user();
        state = SHORT_MAIL_SEARCH_DONE;
    case SHORT_MAIL_SEARCH_DONE:
        state = SHORT_MAIL_OPEN_MAIN_MENU;
        break;
    case SHORT_MAIL_OPEN_DELETE_CONFIRM:
        action_menu->open();
        confirm_window = open_confirm_dialog();
        state = SHORT_MAIL_DELETE_CONFIRM;
    case SHORT_MAIL_DELETE_CONFIRM:
        if (TWindowSubShortMail::is_active() && refresh_mail_list(mail_list) == 0) {
            state = SHORT_MAIL_OPEN_MAIL_LIST;
        } else if (confirm_window->is_cancelled()) {
            state = SHORT_MAIL_OPEN_ACTION_MENU;
        } else if (confirm_window->is_child_visible()) {
            if (confirm_window->get_selected_value() == 0) {
                remove_short_mail_by_id(mail_list->get_cursor_value());
                state = SHORT_MAIL_OPEN_MAIL_LIST;
            } else {
                state = SHORT_MAIL_OPEN_ACTION_MENU;
            }
        }
        break;
    case SHORT_MAIL_ANSWER_SERVICE:
        if (::is_active()) {
            state = SHORT_MAIL_OPEN_ANSWER_MENU;
        } else {
            state = SHORT_MAIL_OPEN_RESPONSE_KEYBOARD;
        }
        break;
    case SHORT_MAIL_OPEN_ANSWER_MENU:
        if (auto_reply_menu != NULL) {
            auto_reply_menu->close();
            auto_reply_menu = NULL;
        }
        if (action_menu == NULL) {
            action_menu = create_confirm_menu_window();
        }
        if (auto_reply_window == NULL) {
            auto_reply_window = create_window();
        }
        action_menu->clear_flag_and_release();
        state = SHORT_MAIL_ANSWER_MENU;
    case SHORT_MAIL_ANSWER_MENU:
        if (action_menu->is_cancelled()) {
            state = SHORT_MAIL_OPEN_MAIN_MENU;
        } else if (action_menu->is_decided()) {
            state = action_menu->get_selected_value();
        }
        break;
    case SHORT_MAIL_OPEN_ANSWER_ON_OFF:
        if (auto_reply_menu == NULL) {
            auto_reply_menu = open_menu();
        }
        state = SHORT_MAIL_ANSWER_ON_OFF;
    case SHORT_MAIL_ANSWER_ON_OFF:
        if (auto_reply_menu->is_cancelled()) {
            state = SHORT_MAIL_OPEN_ANSWER_MENU;
        } else if (auto_reply_menu->is_decided()) {
            if (set_flag_bit0(auto_reply_menu->get_selected_value()) != 0) {
                if (auto_reply_window != NULL) {
                    auto_reply_window->close();
                    auto_reply_window = NULL;
                }
            }
            state = SHORT_MAIL_OPEN_ANSWER_MENU;
        }
        break;
    case SHORT_MAIL_OPEN_RESPONSE_KEYBOARD:
        if (confirm_window != NULL) {
            confirm_window->close();
            confirm_window = NULL;
        }
        if (auto_reply_window != NULL) {
            auto_reply_window->close();
            auto_reply_window = NULL;
        }
        if (action_menu != NULL) {
            action_menu->close();
            action_menu = NULL;
        }
        if (main_menu != NULL) {
            main_menu->close();
            main_menu = NULL;
        }
        if (keyboard == NULL) {
            keyboard = create_keyboard();
            keyboard->set_text(get_card_window_area());
        }
        keyboard->set_position(const_cast<NJS_POINT2 *>(get_window_layout_position(187)));
        keyboard->clear_keyboard_flag60_bit1();
        keyboard->show();
        state = SHORT_MAIL_RESPONSE_KEYBOARD;
    case SHORT_MAIL_RESPONSE_KEYBOARD:
        if (keyboard->is_cancelled()) {
            state = SHORT_MAIL_OPEN_MAIN_MENU;
        } else if (keyboard->is_confirmed()) {
            state = SHORT_MAIL_OPEN_RESPONSE_CONFIRM;
        }
        break;
    case SHORT_MAIL_OPEN_RESPONSE_CONFIRM:
        keyboard->set_position(const_cast<NJS_POINT2 *>(get_window_layout_position(188)));
        keyboard->hide();
        if (confirm_window == NULL) {
            confirm_window = open_delete_confirm_dialog();
        }
        state = SHORT_MAIL_RESPONSE_CONFIRM;
    case SHORT_MAIL_RESPONSE_CONFIRM:
        if (confirm_window->is_cancelled()) {
            state = SHORT_MAIL_OPEN_RESPONSE_KEYBOARD;
        } else if (confirm_window->is_child_visible()) {
            if (confirm_window->get_selected_value() == 0) {
                void *b = keyboard->realloc_buffer();
                set_short_mail_text((char *)b);
                ::operator delete[](b);
                state = SHORT_MAIL_OPEN_MAIN_MENU;
            } else {
                state = SHORT_MAIL_OPEN_RESPONSE_KEYBOARD;
            }
        }
        break;
    case 5:
    case 6:
    case SHORT_MAIL_CLOSED:
        break;
    }
}

void TWindowSubShortMail::render() {}

TWindowMenuIconLine *TWindowSubShortMail::create_list_item() {
    const NJS_POINT2 *position = get_window_layout_position(155);
    TWindowMenuIconLine *list = create_menu_icon_line(position, &short_mail_item_size, 8, static_cast<s16>(client_id));
    list->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MESSAGE_LIST_TITLE));
    list->set_flag70_bit10();
    return list;
}

s32 TWindowSubShortMail::refresh_mail_list(TWindowMenuIconLine *mail_list) {
    s32 n;
    u32 id;
    s32 i;
    s16 sel;
    ShortMailEntry *e;
    id = mail_list->get_cursor_value();
    sel = -1;
    TLobby::clear_lobby_flag();
    mail_list->save_cursor_selection();
    mail_list->reset_list();
    n = TLobby::get_short_mail_ctrl();
    i = n - 1;
    while (i >= 0) {
        e = get_short_mail_entry(i);
        mail_list->add_status_entry(e->get_flags(), e->get_sender_name(), e->get_id());
        if (id == e->get_id()) {
            sel = (n - 1) - i;
        }
        i--;
    }
    if (n <= 0) {
        mail_list->advance_line(-1);
        if (this->message_window != 0) {
            this->message_window->close();
            this->message_window = 0;
        }
    } else if (this->message_window == 0) {
        this->message_window = reinterpret_cast<TWindowMessage *>(
            TWindowMessage::create(get_window_layout_position(156), short_mail_text_window_size, 1));
        this->mail_id = -1;
    }
    if (sel == -1) {
        mail_list->clamp_selection_to_valid_entry();
        return 0;
    }
    mail_list->set_cursor_index(sel);
    return 1;
}

TWindowMenu *TWindowSubShortMail::create_menu(void) {
    TWindowMenu *list;

    list = create_titled_window_menu_default(get_window_layout_position(154), 3,
                                             TWindowSubStatusDisp::get_message_10(TEXT_MENU_SELECT_TITLE));
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        list->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_SEND_MAIL)), 6, SHORT_MAIL_OPEN_CARD_LIST);
    } else {
        add_gray_text_entry(list, (const char *)(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SEND_MAIL)), 6,
                            SHORT_MAIL_OPEN_CARD_LIST);
    }
    if (TLobby::get_short_mail_ctrl() > 0) {
        list->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_RECEIVED_MAIL)), 6,
                             SHORT_MAIL_OPEN_MAIL_LIST);
    } else {
        add_gray_text_entry(list, (const char *)(TWindowSubStatusDisp::get_message_10(TEXT_MENU_RECEIVED_MAIL)), 6,
                            SHORT_MAIL_OPEN_MAIL_LIST);
    }
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        list->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_ANSWER_SERVICE)), 6,
                             SHORT_MAIL_ANSWER_SERVICE);
    } else {
        add_gray_text_entry(list, (const char *)(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ANSWER_SERVICE)), 6,
                            SHORT_MAIL_ANSWER_SERVICE);
    }
    list->set_flag70_bit10();
    list->update_layout_height(179.0f);
    list->align_menu_entry_positions();
    return list;
}

TWindowMenu *TWindowSubShortMail::build_menu(void) {
    TWindowMenu *list;
    s32 msg;
    list = create_titled_window_menu_default(get_window_layout_position(157), 3,
                                             TWindowSubStatusDisp::get_message_10(TEXT_MENU_ACTION_TITLE));
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        list->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_REPLY)), 6, SHORT_MAIL_OPEN_KEYBOARD);
        list->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_SEARCH)), 6, SHORT_MAIL_SEARCH);
    } else {
        add_gray_text_entry(list, (const char *)(TWindowSubStatusDisp::get_message_10(TEXT_MENU_REPLY)), 6,
                            SHORT_MAIL_OPEN_KEYBOARD);
        add_gray_text_entry(list, (const char *)(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SEARCH)), 6,
                            SHORT_MAIL_SEARCH);
    }
    list->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_DELETE)), 6, SHORT_MAIL_OPEN_DELETE_CONFIRM);
    list->set_flag70_bit10();
    list->update_layout_height(206.0f);
    list->align_menu_entry_positions();
    return list;
}

TKeyBoardControl *TWindowSubShortMail::create_keyboard() {
    TKeyBoardControl *keyboard = new TKeyBoardControl(tl_00, 198, 5, 4, local_client_id);
    keyboard->set_composer_flag62_bit4();
    keyboard->set_sub_position(reinterpret_cast<u8 *>(const_cast<NJS_POINT2 *>(get_window_layout_position(187))));
    keyboard->set_flag62_bit2();
    keyboard->set_soft_flag60_bit1();
    return keyboard;
}

TWindowMessageYesNo *TWindowSubShortMail::open_confirm_prompt(TObject *parent, int client_id) {
    TWindowMessageYesNo *dialog;
    dialog = TWindowMessageYesNo::create(parent, client_id, 0, 0);
    open_yes_no_prompt(dialog, (TWindowSubStatusDisp::get_message_10(TEXT_MENU_CONFIRM_TITLE)),
                       (TWindowSubStatusDisp::get_message_10(TEXT_MENU_SEND_MAIL_PROMPT)),
                       get_window_layout_position(158), 205.0f);
    dialog->set_menu_selected_index(0);
    dialog->set_choice_menu_flag70_bit10();
    return dialog;
}

TWindowMenu *TWindowSubShortMail::create_confirm_menu_window(void) {
    TWindowMenu *menu;
    menu = create_window_menu_default(get_window_layout_position(160), 2);
    menu->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_ANSWER_ON_OFF)), 6,
                         SHORT_MAIL_OPEN_ANSWER_ON_OFF);
    menu->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_CHANGE_RESPONSE)), 6,
                         SHORT_MAIL_OPEN_RESPONSE_KEYBOARD);
    menu->set_flag70_bit10();
    menu->update_layout_height(206.0f);
    return menu;
}

TWindowMenu *TWindowSubShortMail::create_window(void) {
    const NJS_POINT2 *window_layout_position;
    TWindowMenu *list;

    window_layout_position = get_window_layout_position(161);
    list = create_window_menu_default(window_layout_position, 2);
    if (get_flag_bit0() != 0) {
        list->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_ANSWER_SERVICE_ON)), 0, 0);
        list->add_text_entry(get_card_window_area(), 0, 0);
    } else {
        list->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_ANSWER_SERVICE_OFF)), 0, 0);
        add_gray_text_entry(list, (const char *)(get_card_window_area()), 0, 0);
    }
    list->disable_input();
    list->set_status_flag_80();
    list->set_scroll_target(206.0f, 140.0f);
    return list;
}

TWindowMenu *TWindowSubShortMail::open_menu(void) {
    const NJS_POINT2 *window_layout_position;
    TWindowMenu *menu;

    window_layout_position = get_window_layout_position(162);
    menu = create_window_menu_default(window_layout_position, 2);
    menu->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_ANSWER_SERVICE_ON)), 6, 1);
    menu->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_ANSWER_SERVICE_OFF)), 6, 0);
    if (get_flag_bit0() == 0) {
        menu->set_selected_index(1);
    }
    menu->set_flag70_bit10();
    menu->update_layout_height(206.0f);
    return menu;
}

TWindowMessageYesNo *TWindowSubShortMail::open_confirm_dialog() {
    TWindowMessageYesNo *dialog;

    dialog = (TWindowMessageYesNo *)TWindowMessageYesNo::create(this, this->client_id, 0, 0);
    open_yes_no_prompt(dialog, (TWindowSubStatusDisp::get_message_10(TEXT_MENU_CONFIRM_TITLE)),
                       (TWindowSubStatusDisp::get_message_10(TEXT_MENU_DELETE_PROMPT)), get_window_layout_position(159),
                       206.0f);
    dialog->set_menu_selected_index(0);
    dialog->set_choice_menu_flag70_bit10();
    return dialog;
}

TWindowMessageYesNo *TWindowSubShortMail::open_delete_confirm_dialog() {
    TWindowMessageYesNo *dialog;

    dialog = (TWindowMessageYesNo *)TWindowMessageYesNo::create(this, this->client_id, 0, 0);
    open_yes_no_prompt(dialog, (TWindowSubStatusDisp::get_message_10(TEXT_MENU_CONFIRM_TITLE)),
                       (TWindowSubStatusDisp::get_message_10(TEXT_MENU_RESPONSE_OK_PROMPT)),
                       get_window_layout_position(163), 206.0f);
    dialog->set_menu_selected_index(0);
    dialog->set_choice_menu_flag70_bit10();
    return dialog;
}

void TWindowSubShortMail::update_mail_count() {
    s32 cursor_id;
    ShortMailEntry *mail;

    if (message_window != NULL) {
        cursor_id = mail_list->get_cursor_value();
        if ((s32)mail_id != cursor_id) {
            mail_id = cursor_id;
            mail = find_short_mail_by_id(mail_id);
            if (mail != NULL) {
                message_window->append_line(mail->get_body(), 0x482);
            }
        }
    }
}

void TWindowSubShortMail::close() {
    char *src;
    s32 short_mail_ctrl;
    ShortMailEntry *mail;
    s32 i;

    src = this->keyboard->realloc_buffer();
    mask_profanity_words(src, get_shared_text_buffer());
    TLobby::send_simple_mail(this->target_card_id, (get_shared_text_buffer()));
    delete[] src;
    short_mail_ctrl = TLobby::get_short_mail_ctrl();
    for (i = 0; i < short_mail_ctrl; i += 1) {
        mail = get_short_mail_entry(i);
        if (reply_mail_id == mail->get_id()) {
            mail->set_replied();
            return;
        }
    }
}

void TWindowSubShortMail::find_target_user() {
    TWindowSubComCard::get_card_entry(mail_list->get_cursor_value());
    TLobby::send_find_user_self_tag(target_card_id);
}

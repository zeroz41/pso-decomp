#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/boss/dragon/TBoss1Dragon.h"
#include "pso/ui/chat/SymbolChatPreset.h"
#include "pso/system/vector.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/chat/TWindowSubSymbolChat.h"
#include "pso/ui/window/TWindowKeyBoardHard.h"
#include "pso/ui/chat/TWindowChat.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowKeyBoardSoft.h"
#include "pso/ui/window/TWindowKeyBoardBase.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerSlots.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/TWindowMenu.h"
#include "types.h"

#include <stddef.h>
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubShortCut.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/chat/TSymbolChatMenu.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/network/client_id.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/chat/ChatShortcuts.h"
#include "pso/system/ControllerInputState.h"

const char *TWindowChat::class_name = "TWindowChat";

void TWindowKeyBoardSoft::set_flag60_bit1() {
    state_flags |= 0x2;
}

s32 TWindowChat::closes_after_send() {
    return (u8)((this->flags & 0x240) != 0);
}

int TWindowChat::is_open() {
    return this->flags & 0x1;
}

int TWindowChat::is_mode_bit4() {
    return (this->flags >> 4) & 0x1;
}

void consume_active_flag(TWindowChat *window_chat) {
    if (window_chat->is_mode_bit4()) {
        window_chat->flags = (u16)(window_chat->flags & 0xFFFFFFEF);
        if (window_chat->composer != NULL) {
            window_chat->composer->flush_if_flagged();
        }
        window_chat->open_next_input_window();
    }
}

int TWindowChat::is_visible() {
    return (this->flags >> 5) & 0x1;
}

void consume_input_active_flag(TWindowChat *window_chat) {
    if (window_chat->is_visible()) {
        window_chat->flags = (u16)(window_chat->flags & 0xFFFFFFDF);
        window_chat->open_next_input_window();
    }
}

int TWindowChat::is_mode_bit6() {
    return (this->flags >> 6) & 0x1;
}

void TWindowChat::set_input_active() {
    this->flags |= 0x20;
}

void TWindowChat::set_active_flag() {
    this->flags |= 0x10;
}

int TSymbolChatMenu::is_cancelled() {
    return preset_list->is_cancelled();
}

int TSymbolChatMenu::is_decided() {
    return preset_list->is_decided();
}

int TSymbolChatMenu::get_selected_index() {
    return preset_list->get_selected_value();
}

s32 TWindowKeyBoardHard::is_status_text_shown() {
    return mode_label_timer > 0;
}

int TWindowKeyBoardBase::get_flag() {
    return (state_flags >> 6) & 1;
}

u8 TWindowKeyBoardBase::get_input_mode() {
    return active_input_mode;
}

void TWindowKeyBoardBase::set_flag62_bit4() {
    request_flags |= 0x4;
}

TWindowChat::TWindowChat(TObject *object, ChatShortcut *result) : TObject(object) {
    m_name = class_name;
    this->inputMode = CHAT_INPUT_MODE_KEYBOARD;
    this->flags = 2;
    this->composer = new TWindowKeyBoardBase;
    composer->init_keyboard_text_field(200, 2);
    this->hardKeyboard = new TWindowKeyBoardHard(composer);
    softKeyboard = NULL;
    auxiliaryWindow = NULL;
    wordSelectWindow = NULL;
    symbolChatWindow = NULL;
    this->result = result;
    this->open_next_input_window();
}

TWindowChat::~TWindowChat() {
    TObjPlayer *player;
    player = get_player_by_client_id(local_client_id);
    if (player != NULL) {
        if (!(this->flags & 2)) {
            if (this->is_mode_bit6()) {
                player->init_parts();
                TWindowCtrl::end_client_keyboard_hold(local_client_id);
            }
        }
    }
    if (symbolChatWindow != NULL) {
        this->symbolChatWindow->queue_destruction();
        symbolChatWindow = NULL;
    }
    if (wordSelectWindow != NULL) {
        this->wordSelectWindow->queue_destruction();
        wordSelectWindow = NULL;
    }
    if (auxiliaryWindow != NULL) {
        this->auxiliaryWindow->close();
        auxiliaryWindow = NULL;
    }
    if (softKeyboard != NULL) {
        this->softKeyboard->close();
        softKeyboard = NULL;
    }
    if (hardKeyboard != NULL) {
        this->hardKeyboard->close();
        hardKeyboard = NULL;
    }
    if (composer != NULL) {
        this->composer->close();
        composer = NULL;
    }
}

void TWindowChat::run_task() {
    if (!this->is_open() && !this->is_mode_bit4() && !this->is_visible()) {
        this->handle_chat_input();
        this->handle_input();
        if (composer->has_text()) {
            flags = (u16)(flags | 4);
            return;
        }
        flags = (u16)(flags & 0xFFFFFFFB);
    }
}

void TWindowChat::render() {}

void TWindowChat::open_next_input_window() {
    if (flags & 2) {
        result->kind.value = CHAT_SHORTCUT_KIND_TEXT;
        copy_vec2(composer->target_position, (void *)(get_window_layout_position(183)));
        composer->tween_ticks = 3;
        return;
    }
    switch (static_cast<s8>(inputMode)) {
    case CHAT_INPUT_MODE_KEYBOARD:
        result->kind.value = CHAT_SHORTCUT_KIND_TEXT;
        softKeyboard = new TWindowKeyBoardSoft(composer, local_client_id);
        softKeyboard->set_flag60_bit1();
        copy_vec2(composer->target_position, (void *)(get_window_layout_position(184)));
        composer->tween_ticks = 3;
        hardKeyboard->reset_status_text();
        return;
    case CHAT_INPUT_MODE_WORD_SELECT: {
        composer->reset_input();
        result->kind.value = CHAT_SHORTCUT_KIND_WORD_SELECT;
        wordSelectWindow = new TWindowDD(this, &result->body.message);
        hardKeyboard->reset_status_text();
        return;
    }
    case CHAT_INPUT_MODE_SYMBOL_CHAT:
        composer->reset_input();
        result->kind.value = CHAT_SHORTCUT_KIND_SYMBOL_CHAT;
        symbolChatWindow = new TSymbolChatMenu(this);
        hardKeyboard->reset_status_text();
        return;
    }
}

void TWindowChat::handle_chat_input() {
    u8 mode;
    ControllerInputContext *context;
    TObjPlayer *player;
    player = get_player_by_client_id(local_client_id);
    if (player != 0) {
        if (flags & 2) {
            context = &controller_input_state.controllers[0];
            if (test_pressed_buttons_packed(context, BUTTON_Y) &&
                !test_previous_buttons_packed((context), get_control_button_mask(local_client_id))) {
                flags = (u16)(flags & 0xFFFFFFFD);
                close_all_children();
                open_next_input_window();
                if (is_mode_bit6()) {
                    TWindowCtrl::begin_client_keyboard_hold(local_client_id);
                    player->reset_equip_slots();
                }
            }
        } else if (!hardKeyboard->is_key_held() ||
                   ((closes_after_send() != 0) &&
                    test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_Y))) {
            if ((closes_after_send() != 0) &&
                test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_Y)) {
                composer->reset_input();
            }
            close_all_children();
            flags = (u16)(flags | 2);
            open_next_input_window();
            if (is_mode_bit6()) {
                player->init_parts();
                TWindowCtrl::end_client_keyboard_hold(local_client_id);
            }
        } else if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_X) &&
                   !composer->has_text()) {
            close_all_children();
            inputMode = (inputMode + 1);
            mode = inputMode;
            if (((s8)mode) >= CHAT_INPUT_MODE_COUNT) {
                inputMode = (mode - CHAT_INPUT_MODE_COUNT);
            }
            open_next_input_window();
        }
    }
}

void TWindowChat::handle_input() {
    TObjPlayer *player;
    player = get_player_by_client_id(local_client_id);
    if (player != 0) {
        if (this->flags & 2) {
            this->handle_dpad_shortcuts();
            if (this->submit_keyboard_input() != 0) {
                this->close_all_children();
            }
        } else {
            switch ((s8)this->inputMode) {
            case CHAT_INPUT_MODE_KEYBOARD:
                if ((this->submit_keyboard_input() != 0) && (closes_after_send() != 0)) {
                    if (is_mode_bit6()) {
                        player->init_parts();
                        TWindowCtrl::end_client_keyboard_hold(local_client_id);
                    }
                    this->close_all_children();
                    this->flags = (u16)(this->flags | 2);
                    return;
                }
                break;
            case CHAT_INPUT_MODE_WORD_SELECT:
                if ((update_word_select_window() != 0) && (closes_after_send() != 0)) {
                    if (is_mode_bit6()) {
                        player->init_parts();
                        TWindowCtrl::end_client_keyboard_hold(local_client_id);
                    }
                    this->close_all_children();
                    this->flags = (u16)(this->flags | 2);
                    return;
                }
                break;
            case CHAT_INPUT_MODE_SYMBOL_CHAT:
                if ((update_symbol_chat_window() != 0) && (closes_after_send() != 0)) {
                    if (is_mode_bit6()) {
                        player->init_parts();
                        TWindowCtrl::end_client_keyboard_hold(local_client_id);
                    }
                    this->close_all_children();
                    this->flags = (u16)(this->flags | 2);
                }
                break;
            }
        }
    }
}

void TWindowChat::close_all_children() {
    hardKeyboard->reset_status_text();
    if (symbolChatWindow != NULL) {
        symbolChatWindow->queue_destruction();
        symbolChatWindow = NULL;
    }
    if (wordSelectWindow != NULL) {
        wordSelectWindow->queue_destruction();
        wordSelectWindow = NULL;
    }
    if (auxiliaryWindow != NULL) {
        auxiliaryWindow->close();
        auxiliaryWindow = NULL;
    }
    if (softKeyboard != NULL) {
        softKeyboard->TWindowBase::close();
        softKeyboard = NULL;
    }
}

void TWindowChat::handle_dpad_shortcuts() {
    ControllerInputContext *pad;
    if (flags & 8) {
        return;
    }
    pad = &controller_input_state.controllers[0];
    if (!test_pressed_buttons_packed(pad, BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT)) {
        return;
    }
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if (player == NULL) {
        return;
    }
    if (player->is_controls_locked()) {
        return;
    }
    if (!test_previous_buttons_packed(pad, get_control_button_mask(local_client_id))) {
        if (test_pressed_buttons_packed(pad, BUTTON_UP)) {
            send_chat_shortcut(CHAT_SHORTCUT_UP);
        }
        if (test_pressed_buttons_packed(pad, BUTTON_DOWN)) {
            send_chat_shortcut(CHAT_SHORTCUT_DOWN);
        }
        if (test_pressed_buttons_packed(pad, BUTTON_RIGHT)) {
            send_chat_shortcut(CHAT_SHORTCUT_RIGHT);
        }
        if (test_pressed_buttons_packed(pad, BUTTON_LEFT)) {
            send_chat_shortcut(CHAT_SHORTCUT_LEFT);
        }
    } else {
        if (test_pressed_buttons_packed(pad, BUTTON_UP)) {
            send_chat_shortcut(CHAT_SHORTCUT_CONTROL_UP);
        }
        if (test_pressed_buttons_packed(pad, BUTTON_DOWN)) {
            send_chat_shortcut(CHAT_SHORTCUT_CONTROL_DOWN);
        }
        if (test_pressed_buttons_packed(pad, BUTTON_RIGHT)) {
            send_chat_shortcut(CHAT_SHORTCUT_CONTROL_RIGHT);
        }
        if (test_pressed_buttons_packed(pad, BUTTON_LEFT)) {
            send_chat_shortcut(CHAT_SHORTCUT_CONTROL_LEFT);
        }
    }
}

void TWindowChat::open_input() {
    if (is_open()) {
        consume_active_flag(this);
        consume_input_active_flag(this);
        flags = (u16)(flags & 0xFFFE);
        flags = (u16)(flags | 2);
        hardKeyboard->clear_flag60_bit200();
        open_next_input_window();
    }
}

void TWindowChat::update() {
    TObjPlayer *player;
    if (!is_open()) {
        this->flags = (u16)(this->flags | 1);
        consume_active_flag(this);
        consume_input_active_flag(this);
        player = get_player_by_client_id(local_client_id);
        if ((player != NULL) && !(this->flags & 2) && is_mode_bit6()) {
            if (!TWindowCtrl::has_player_active_menu(local_client_id)) {
                player->init_parts();
            }
            TWindowCtrl::end_client_keyboard_hold(local_client_id);
        }
        composer->reset_input();
        this->close_all_children();
        hardKeyboard->set_flag60_bit200();
    }
}

s32 TWindowChat::submit_keyboard_input() {
    TWindowKeyBoardBase *kb = this->composer;
    if (kb == NULL) {
        return 0;
    }
    if (kb->is_cancelled()) {
        composer->reset_input();
        this->set_input_active();
        return 1;
    }
    if (!this->composer->is_confirmed()) {
        return 0;
    }
    this->set_active_flag();
    if (composer->get_flag() != 0) {
        *this->result = *get_chat_shortcut((s8)composer->get_input_mode());
        if ((this->result->kind.value == CHAT_SHORTCUT_KIND_SYMBOL_CHAT) && !this->is_mode_bit6()) {
            TWindowChat::open_symbol_chat(&this->result->body.symbol_chat_preset)->update_selected_symbol();
        }
    } else {
        this->composer->export_text(this->result->body.text);
    }
    composer->reset_input();
    return 1;
}

extern "C" {

s32 TWindowChat::update_word_select_window() {
    s32 mode_code;
    TWindowDD *word_window;
    word_window = this->wordSelectWindow;
    if (word_window == NULL) {
        return 0;
    }
    mode_code = word_window->get_mode_code();
    if (mode_code == WORD_SELECT_RESULT_NONE) {
        return 0;
    }
    if (mode_code == WORD_SELECT_RESULT_CLOSED) {
        this->set_input_active();
        return 1;
    }
    if (mode_code != WORD_SELECT_RESULT_FINISHED) {
        return 0;
    }
    this->set_active_flag();
    return 1;
}

s32 TWindowChat::update_symbol_chat_window() {
    s32 *preset_index;
    if (this->symbolChatWindow == NULL) {
        return 0;
    }
    if (this->symbolChatWindow->is_cancelled()) {
        this->set_input_active();
        return 1;
    }
    if (!this->symbolChatWindow->is_decided()) {
        return 0;
    }
    this->set_active_flag();
    preset_index = &this->result->body.symbol_chat_preset;
    *preset_index = this->symbolChatWindow->get_selected_index();
    if (this->flags & 0x80) {
        TWindowChat::open_symbol_chat(preset_index)->update_selected_symbol();
    }
    return 1;
}

s32 TWindowChat::is_chat_in_use() {
    if (composer->has_text()) {
        return 1;
    }
    if (!(flags & 2)) {
        return 1;
    }
    return hardKeyboard->is_status_text_shown() ? 1 : 0;
}
}

void TWindowChat::set_keyboard_flag62_bit4() {
    TWindowKeyBoardBase *keyboard = static_cast<TWindowKeyBoardBase *>(composer);
    if (keyboard != NULL) {
        keyboard->set_flag62_bit4();
    }
}

void TWindowChat::close_and_clear_flag() {
    close_all_children();
    flags &= ~2;
    open_next_input_window();
}

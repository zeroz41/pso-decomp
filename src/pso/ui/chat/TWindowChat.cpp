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
#include "pso/ui/chat/TWindowChatSymbolCtrl.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/network/client_id.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/chat/ChatShortcuts.h"
#include "pso/system/ControllerInputState.h"

const char *TWindowChat::class_name = "TWindowChat";

void TWindowKeyBoardSoft::set_cursor_ignores_main_stick() {
    state_flags |= 0x2;
}

s32 TWindowChat::closes_after_send() {
    return (u8)((this->flags & (FLAG_PLAYER_HOLD | FLAG_CLOSE_AFTER_SEND)) != 0);
}

int TWindowChat::is_suspended() {
    return this->flags & FLAG_SUSPENDED;
}

int TWindowChat::has_submission() {
    return (this->flags & FLAG_SUBMITTED) != 0;
}

void TWindowChat::consume_submission() {
    if (has_submission()) {
        flags &= ~FLAG_SUBMITTED;
        if (composer != NULL) {
            composer->flush_if_flagged();
        }
        open_next_input_window();
    }
}

int TWindowChat::is_input_cancelled() {
    return (this->flags & FLAG_INPUT_CANCELLED) != 0;
}

void TWindowChat::consume_input_cancelled() {
    if (is_input_cancelled()) {
        flags &= ~FLAG_INPUT_CANCELLED;
        open_next_input_window();
    }
}

int TWindowChat::holds_player() {
    return (this->flags & FLAG_PLAYER_HOLD) != 0;
}

void TWindowChat::set_input_cancelled() {
    this->flags |= FLAG_INPUT_CANCELLED;
}

void TWindowChat::set_submitted() {
    this->flags |= FLAG_SUBMITTED;
}

int TWindowChatSymbolCtrl::is_cancelled() {
    return preset_list->is_cancelled();
}

int TWindowChatSymbolCtrl::is_decided() {
    return preset_list->is_decided();
}

int TWindowChatSymbolCtrl::get_selected_index() {
    return preset_list->get_selected_value();
}

s32 TWindowKeyBoardHard::is_status_text_shown() {
    return mode_label_timer > 0;
}

int TWindowKeyBoardBase::has_chosen_chat_shortcut() {
    return (state_flags & STATE_FLAG_SHORTCUT_CHOSEN) != 0;
}

u8 TWindowKeyBoardBase::get_active_chat_shortcut() {
    return active_chat_shortcut;
}

void TWindowKeyBoardBase::reject_blank_text() {
    request_flags |= REQUEST_FLAG_REJECT_BLANK_TEXT;
}

TWindowChat::TWindowChat(TObject *object, ChatShortcut *result) : TObject(object) {
    m_name = class_name;
    this->inputMode = INPUT_MODE_KEYBOARD;
    this->flags = FLAG_INPUT_CLOSED;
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
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if (player != NULL) {
        if (!(this->flags & FLAG_INPUT_CLOSED)) {
            if (this->holds_player()) {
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
    if (this->is_suspended()) {
        return;
    }
    if (this->has_submission()) {
        return;
    }
    if (this->is_input_cancelled()) {
        return;
    }
    this->handle_input_window_buttons();
    this->update_input_window();
    if (composer->has_text()) {
        flags |= FLAG_HAS_TEXT;
        return;
    }
    flags &= ~FLAG_HAS_TEXT;
}

void TWindowChat::render() {}

void TWindowChat::open_next_input_window() {
    if (flags & FLAG_INPUT_CLOSED) {
        result->value = CHAT_SHORTCUT_KIND_TEXT;
        copy_vec2(composer->target_position, get_window_layout_position(183));
        composer->tween_ticks = 3;
        return;
    }
    switch (static_cast<s8>(inputMode)) {
    case INPUT_MODE_KEYBOARD:
        result->value = CHAT_SHORTCUT_KIND_TEXT;
        softKeyboard = new TWindowKeyBoardSoft(composer, local_client_id);
        softKeyboard->set_cursor_ignores_main_stick();
        copy_vec2(composer->target_position, get_window_layout_position(184));
        composer->tween_ticks = 3;
        hardKeyboard->reset_status_text();
        return;
    case INPUT_MODE_WORD_SELECT: {
        composer->reset_input();
        result->value = CHAT_SHORTCUT_KIND_WORD_SELECT;
        wordSelectWindow = new TWindowDD(this, &result->body.message);
        hardKeyboard->reset_status_text();
        return;
    }
    case INPUT_MODE_SYMBOL_CHAT:
        composer->reset_input();
        result->value = CHAT_SHORTCUT_KIND_SYMBOL_CHAT;
        symbolChatWindow = new TWindowChatSymbolCtrl(this);
        hardKeyboard->reset_status_text();
        return;
    }
}

void TWindowChat::handle_input_window_buttons() {
    u8 mode;
    ControllerInputContext *context;
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if (player != 0) {
        if (flags & FLAG_INPUT_CLOSED) {
            context = &controller_input_state.controllers[0];
            if (test_pressed_buttons_with_cstick(context, BUTTON_Y) &&
                !test_held_buttons_with_cstick(context, get_palette_button(local_client_id))) {
                flags &= ~FLAG_INPUT_CLOSED;
                close_all_children();
                open_next_input_window();
                if (holds_player()) {
                    TWindowCtrl::begin_client_keyboard_hold(local_client_id);
                    player->reset_equip_slots();
                }
            }
        } else if (!hardKeyboard->is_key_held() ||
                   ((closes_after_send() != 0) &&
                    test_pressed_buttons_with_cstick(&controller_input_state.controllers[0], BUTTON_Y))) {
            if ((closes_after_send() != 0) &&
                test_pressed_buttons_with_cstick(&controller_input_state.controllers[0], BUTTON_Y)) {
                composer->reset_input();
            }
            close_all_children();
            flags |= FLAG_INPUT_CLOSED;
            open_next_input_window();
            if (holds_player()) {
                player->init_parts();
                TWindowCtrl::end_client_keyboard_hold(local_client_id);
            }
        } else if (test_pressed_buttons_with_cstick(&controller_input_state.controllers[0], BUTTON_X) &&
                   !composer->has_text()) {
            close_all_children();
            inputMode = (inputMode + 1);
            mode = inputMode;
            if (((s8)mode) >= INPUT_MODE_COUNT) {
                inputMode = (mode - INPUT_MODE_COUNT);
            }
            open_next_input_window();
        }
    }
}

void TWindowChat::update_input_window() {
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if (player != 0) {
        if (this->flags & FLAG_INPUT_CLOSED) {
            this->handle_dpad_shortcuts();
            if (this->submit_keyboard_input() != 0) {
                this->close_all_children();
            }
        } else {
            switch ((s8)this->inputMode) {
            case INPUT_MODE_KEYBOARD:
                if ((this->submit_keyboard_input() != 0) && (closes_after_send() != 0)) {
                    if (holds_player()) {
                        player->init_parts();
                        TWindowCtrl::end_client_keyboard_hold(local_client_id);
                    }
                    this->close_all_children();
                    this->flags |= FLAG_INPUT_CLOSED;
                    return;
                }
                break;
            case INPUT_MODE_WORD_SELECT:
                if ((update_word_select_window() != 0) && (closes_after_send() != 0)) {
                    if (holds_player()) {
                        player->init_parts();
                        TWindowCtrl::end_client_keyboard_hold(local_client_id);
                    }
                    this->close_all_children();
                    this->flags |= FLAG_INPUT_CLOSED;
                    return;
                }
                break;
            case INPUT_MODE_SYMBOL_CHAT:
                if ((update_symbol_chat_window() != 0) && (closes_after_send() != 0)) {
                    if (holds_player()) {
                        player->init_parts();
                        TWindowCtrl::end_client_keyboard_hold(local_client_id);
                    }
                    this->close_all_children();
                    this->flags |= FLAG_INPUT_CLOSED;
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
    if (flags & FLAG_DPAD_SHORTCUTS_OFF) {
        return;
    }
    pad = &controller_input_state.controllers[0];
    if (!test_pressed_buttons_with_cstick(pad, BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT)) {
        return;
    }
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if (player == NULL) {
        return;
    }
    if (player->is_controls_locked()) {
        return;
    }
    if (!test_held_buttons_with_cstick(pad, get_palette_button(local_client_id))) {
        if (test_pressed_buttons_with_cstick(pad, BUTTON_UP)) {
            send_chat_shortcut(CHAT_SHORTCUT_UP);
        }
        if (test_pressed_buttons_with_cstick(pad, BUTTON_DOWN)) {
            send_chat_shortcut(CHAT_SHORTCUT_DOWN);
        }
        if (test_pressed_buttons_with_cstick(pad, BUTTON_RIGHT)) {
            send_chat_shortcut(CHAT_SHORTCUT_RIGHT);
        }
        if (test_pressed_buttons_with_cstick(pad, BUTTON_LEFT)) {
            send_chat_shortcut(CHAT_SHORTCUT_LEFT);
        }
    } else {
        if (test_pressed_buttons_with_cstick(pad, BUTTON_UP)) {
            send_chat_shortcut(CHAT_SHORTCUT_CONTROL_UP);
        }
        if (test_pressed_buttons_with_cstick(pad, BUTTON_DOWN)) {
            send_chat_shortcut(CHAT_SHORTCUT_CONTROL_DOWN);
        }
        if (test_pressed_buttons_with_cstick(pad, BUTTON_RIGHT)) {
            send_chat_shortcut(CHAT_SHORTCUT_CONTROL_RIGHT);
        }
        if (test_pressed_buttons_with_cstick(pad, BUTTON_LEFT)) {
            send_chat_shortcut(CHAT_SHORTCUT_CONTROL_LEFT);
        }
    }
}

void TWindowChat::resume() {
    if (is_suspended()) {
        consume_submission();
        consume_input_cancelled();
        flags &= ~FLAG_SUSPENDED;
        flags |= FLAG_INPUT_CLOSED;
        hardKeyboard->resume_input();
        open_next_input_window();
    }
}

void TWindowChat::suspend() {
    TObjPlayer *player;
    if (!is_suspended()) {
        this->flags |= FLAG_SUSPENDED;
        consume_submission();
        consume_input_cancelled();
        player = get_player_by_client_id(local_client_id);
        if ((player != NULL) && !(this->flags & FLAG_INPUT_CLOSED) && holds_player()) {
            if (!TWindowCtrl::has_player_active_menu(local_client_id)) {
                player->init_parts();
            }
            TWindowCtrl::end_client_keyboard_hold(local_client_id);
        }
        composer->reset_input();
        this->close_all_children();
        hardKeyboard->pause_input();
    }
}

s32 TWindowChat::submit_keyboard_input() {
    TWindowKeyBoardBase *kb = this->composer;
    if (kb == NULL) {
        return 0;
    }
    if (kb->is_cancelled()) {
        composer->reset_input();
        this->set_input_cancelled();
        return 1;
    }
    if (!this->composer->is_confirmed()) {
        return 0;
    }
    this->set_submitted();
    if (composer->has_chosen_chat_shortcut() != 0) {
        *this->result = *get_chat_shortcut((s8)composer->get_active_chat_shortcut());
        if ((this->result->value == CHAT_SHORTCUT_KIND_SYMBOL_CHAT) && !this->holds_player()) {
            open_symbol_chat(&this->result->body.symbol_chat_preset)->update_selected_symbol();
        }
    } else {
        this->composer->export_text(this->result->body.text);
    }
    composer->reset_input();
    return 1;
}

s32 TWindowChat::update_word_select_window() {
    s32 mode_code;
    TWindowDD *word_window = this->wordSelectWindow;
    if (word_window == NULL) {
        return 0;
    }
    mode_code = word_window->get_mode_code();
    if (mode_code == WORD_SELECT_RESULT_NONE) {
        return 0;
    }
    if (mode_code == WORD_SELECT_RESULT_CLOSED) {
        this->set_input_cancelled();
        return 1;
    }
    if (mode_code != WORD_SELECT_RESULT_FINISHED) {
        return 0;
    }
    this->set_submitted();
    return 1;
}

s32 TWindowChat::update_symbol_chat_window() {
    s32 *preset_index;
    if (this->symbolChatWindow == NULL) {
        return 0;
    }
    if (this->symbolChatWindow->is_cancelled()) {
        this->set_input_cancelled();
        return 1;
    }
    if (!this->symbolChatWindow->is_decided()) {
        return 0;
    }
    this->set_submitted();
    preset_index = &this->result->body.symbol_chat_preset;
    *preset_index = this->symbolChatWindow->get_selected_index();
    if (this->flags & FLAG_SYMBOL_CHAT_PREVIEW) {
        open_symbol_chat(preset_index)->update_selected_symbol();
    }
    return 1;
}

s32 TWindowChat::is_chat_in_use() {
    if (composer->has_text()) {
        return 1;
    }
    if (!(flags & FLAG_INPUT_CLOSED)) {
        return 1;
    }
    return hardKeyboard->is_status_text_shown() ? 1 : 0;
}

void TWindowChat::reject_blank_keyboard_text() {
    TWindowKeyBoardBase *keyboard = static_cast<TWindowKeyBoardBase *>(composer);
    if (keyboard != NULL) {
        keyboard->reject_blank_text();
    }
}

void TWindowChat::start_input() {
    close_all_children();
    flags &= ~FLAG_INPUT_CLOSED;
    open_next_input_window();
}

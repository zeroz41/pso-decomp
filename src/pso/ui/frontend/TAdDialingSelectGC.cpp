#pragma defer_codegen off
#include "pso/system/CharacterSaveRecordLookup.h"
#include "types.h"
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/ui/frontend/TAdDialingSelectGC.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowShortListCtrl.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/frontend/TAdTitleGC.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/save/TCheckMemoryCard.h"
#include "pso/system/task/TObject.h"
#include "pso/network/client_id.h"
#include "pso/network/TLobby.h"
#include "pso/network/TLobbyIdleTimer.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/system/task/TMainTask.h"
#include "pso/audio/MusicControl.h"
#include "pso/ui/frontend/CardLoadSequenceState.h"
#include "pso/system/TextGroup.h"

void TAdDialingSelectGC::run_task() {
    Vec pos = { 0.0f, 0.0f, 0.0f };
    Vec target = { 0.0f, 0.0f, -100.0f };
    activate_camera_mode(CAMERA_MODE_FIXED);
    set_active_camera_pose(&pos, &target);
    switch (this->state) {
    case STATE_START:
        this->state = STATE_WAIT_CHOICE;
    case STATE_WAIT_CHOICE:
        if (this->option_window != NULL) {
            if (this->option_window->is_finished()) {
                this->state = STATE_CLOSE_OPTION_WINDOW;
            } else {
                this->selection = this->option_window->get_dial_selection();
                if (this->selection != TWindowOptionCtrl::DIAL_SELECTION_NONE) {
                    this->state = STATE_CLOSE_OPTION_WINDOW;
                }
            }
        }
        break;
    case STATE_CLOSE_OPTION_WINDOW:
        if (this->option_window != NULL) {
            this->option_window->queue_destruction();
            this->option_window = NULL;
        }
        this->state = STATE_WAIT_CARD_IDLE;
    case STATE_WAIT_CARD_IDLE:
        if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
            this->state = STATE_START_SYSTEM_FILE_CHECK;
        }
        break;
    case STATE_START_SYSTEM_FILE_CHECK:
        if (this->card == NULL) {
            this->card = TCheckMemoryCard::create_system_file_check(this, NULL, 0);
        }
        this->state = STATE_WAIT_SYSTEM_FILE_CHECK;
    case STATE_WAIT_SYSTEM_FILE_CHECK:
        if (this->card != NULL && this->card->is_card_ready() == 1) {
            this->card->queue_destruction();
            this->card = NULL;
            if (TAdSinglePlyChrSelectGC::verify_system_file() != 0) {
                pso_system_load_gc();
            }
            this->timer = 0;
            this->state = STATE_CHECK_SAVING;
        }
        break;
    case STATE_CHECK_SAVING:
        if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
            this->state = STATE_EXIT_DELAY;
        } else {
            DialingWindowPos a = { 80.0f, 176.0f };
            DialingWindowPos b = { 479.0f, 207.0f };
            this->window = create_message_window_for_size((NJS_POINT2 *)&a, (NJS_POINT2 *)&b);
            (this->window)->append_line(get_message_text(TEXT_GAME_MESSAGES_SAVING), 1);
            this->state = STATE_WAIT_SAVING;
        }
        break;
    case STATE_WAIT_SAVING:
        if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
            this->window->close();
            this->window = NULL;
            this->state = STATE_EXIT_DELAY;
        }
        break;
    case STATE_EXIT_DELAY:
        this->timer++;
        if ((f32)this->timer > 7.5f) {
            this->update_dial_image();
            this->state = STATE_DONE;
            TAdMultiChgGameModeGC::open_time_set_scene();
        }
        break;
    case STATE_DONE:
        break;
    }
}

TAdDialingSelectGC::~TAdDialingSelectGC() {
    stop_audio_streams();
    if (this->card != NULL) {
        this->card->queue_destruction();
        this->card = NULL;
    }
    if (this->window != NULL) {
        this->window->queue_destruction();
        this->window = NULL;
    }
    if (this->option_window != NULL) {
        this->option_window->queue_destruction();
        this->option_window = NULL;
    }
}

TAdDialingSelectGC::TAdDialingSelectGC() : TObject(tl_00) {
    void *o = new TAdBackGC(this);
    void *o2 = new TAdBackTxtGC(this);
    new TAdTitleGC(this, 3);
    set_fallback_main_phase(MAIN_PHASE_TIME_SET);
    this->selection = TWindowOptionCtrl::DIAL_SELECTION_NONE;
    this->state = STATE_START;
    this->timer = 0;
    this->option_window = new TWindowOptionCtrl(this);
    this->window = NULL;
    this->card = NULL;
}

s32 TWindowOptionCtrl::get_dial_selection() {
    return dial_selection;
}

int TWindowOptionCtrl::is_finished() {
    return flags & 0x1;
}

// Bits 16-17 of the client's character save record word at +0x10 (the short list's saved page).
s32 TWindowShortListCtrl::get_saved_page(s32 client_id) {
    CharacterSaveRecord *record = get_character_save_record(client_id);
    if (record == NULL) {
        return 0;
    }
    return ((u32)record->card_window_flags >> 16) & 3;
}

// Bits 13-15 of the client's character save record word at +0x10.
s32 get_player_status_text_mode(s32 client_id) {
    CharacterSaveRecord *record = get_character_save_record(client_id);
    if (record == NULL) {
        return 0;
    }
    return ((u32)record->card_window_flags >> 13) & 7;
}

// Text reveal step per frame for each message speed value (0 = show the text at once).
const f32 text_reveal_step_table[4] = { 34.0f, 51.0f, 68.0f, 0.0f };

// Idle time allowed for each auto-disconnect option value.
const s32 auto_disconnect_time_table[6] = { 900, 1800, 2700, 3600, 0, 0 };

s32 get_idle_timeout_limit(u32 client_id) {
    return auto_disconnect_time_table[get_auto_disconnect_option(client_id)];
}

// Bits 10-12 of the client's character save record word at +0x10 (the auto-disconnect option).
s32 get_auto_disconnect_option(u32 client) {
    CharacterSaveRecord *record = get_character_save_record(client);
    if (record == NULL) {
        return 0;
    }
    return ((u32)record->card_window_flags >> 10) & 7;
}

f32 TWindowSubStatusDisp::get_text_reveal_step(s32 client_id) {
    return text_reveal_step_table[get_message_speed_option(client_id)];
}

// Bits 8-9 of the client's character save record word at +0x10 (1 when the slot has no record).
s32 TWindowSubStatusDisp::get_message_speed_option(s32 client_id) {
    if (client_id >= 4) {
        client_id = local_client_id;
    }
    CharacterSaveRecord *record = get_character_save_record(client_id);
    if (record == NULL) {
        return 1;
    }
    return ((u32)record->card_window_flags >> 8) & 3;
}

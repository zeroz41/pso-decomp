#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/system/save/CardSaveFile.h"
#include "pso/system/save/CardFileInfo.h"
#include "types.h"
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/system/save/TSaveChCr.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/charcreate/CreationInput.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/charcreate/TChCrCharSelect.h"

#include <stddef.h>
#include "pso/system/NinjaTypes.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/task/TMainTask.h"
#include "pso/player/PlayerCharacterRecord.h"
#include "pso/system/ControllerInputState.h"
#include "pso/system/TextGroup.h"

#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

extern TSaveChCrStateActions save_chcr_state_actions[];

const char *TSaveChCr::class_name = "TSaveChCr";

// Message window position and size passed to the window create in open_message_window.
static const NJS_POINT2 save_ch_cr_message_window_pos = { 46.0f, 131.0f };
static const NJS_POINT2 save_ch_cr_message_window_size = { 548.0f, 220.0f };

TSaveChCr *TSaveChCr::create(s32 mode) {
    return new TSaveChCr(tl_03, mode);
}

TSaveChCr::TSaveChCr(TObject *parent, s32 mode) : TObject(parent) {
    m_name = TSaveChCr::class_name;
    this->mode = mode;
    read_fail_count = 0;
    status_checked = 0;
    card_status = poll_memcard_status();
    owned_window = NULL;
    timer = 0;
    create_backgrounds();
    set_state(TSAVECHCR_STATE_CHECK_CARD);
}

TSaveChCr::~TSaveChCr() {
    if (owned_window != NULL) {
        delete owned_window;
        owned_window = NULL;
    }
}

#pragma push
#pragma opt_common_subs off

void TSaveChCr::run_task() {
    TSaveChCrStateActions *entry;
    TChCrCharSelect::reset_proportions();
    card_status = poll_memcard_status();
    if (card_status & TSAVECHCR_CARD_NO_CARD) {
        set_state(TSAVECHCR_STATE_CHECK_CARD);
    }
    entry = &save_chcr_state_actions[state_index];
    TSaveChCrStateAction action = (*entry).task;
    if (action != 0) {
        (this->*action)();
    }
    --timer;
    if (timer < 0) {
        timer = 0;
    }
}

#pragma pop

void TSaveChCr::set_state(TSaveChCr_state next_state) {
    if (state_index != next_state) {
        state_index = next_state;
        TSaveChCrStateAction action = save_chcr_state_actions[state_index].first;
        if (action != NULL) {
            (this->*action)();
        }
    }
}

s32 TSaveChCr::save_character() {
    begin_action_from_char_select();
    return TAdSinglePlyChrSelectGC::load_character_from_card(1);
}

s32 TSaveChCr::load_card_character() {
    return TAdSinglePlyChrSelectGC::load_character_from_card(0);
}

void TSaveChCr::create_backgrounds() {
    backdrop = new TAdBackGC(this);
    backdrop_text = new TAdBackTxtGC(this);
}

void TSaveChCr::close_window() {
    if (owned_window != NULL) {
        owned_window->close();
        owned_window = NULL;
        this->timer = 7;
    }
}

void TSaveChCr::open_message_window(const char *text) {
    if (owned_window == NULL) {
        owned_window = create_message_window_for_size((NJS_POINT2 *)&save_ch_cr_message_window_pos,
                                                      (NJS_POINT2 *)&save_ch_cr_message_window_size);
        if (owned_window != NULL) {
            if (text != NULL) {
                owned_window->append_line(text, 3);
            }
            owned_window->complete_reveal();
        }
    }
}

void TSaveChCr::set_message_by_index(TSaveChCr_message message) {
    SaveChCrMessageText texts[TSAVECHCR_MESSAGE_COUNT] = {
        { TEXT_GROUP_MULTI_SAVE, TEXT_MULTI_SAVE_NO_CARD_IN_SLOT_A },
        { TEXT_GROUP_GAME_MESSAGES, TEXT_GAME_MESSAGES_SAVE_FILE_MISSING },
        { TEXT_GROUP_GAME_MESSAGES, TEXT_GAME_MESSAGES_SAVING },
        { TEXT_GROUP_GAME_MESSAGES, TEXT_GAME_MESSAGES_SAVE_FAILED }
    };
    SaveChCrMessageText *text = &texts[message];
    open_message_window(get_localized_text_entry(text->group, text->entry));
}

void TSaveChCr::close_and_advance(TSaveChCr_message message) {
    close_window();
    set_message_by_index(message);
}

s32 TSaveChCr::is_confirm_pressed() {
    return creation_buttons_pressed(BUTTON_A) ? 1 : 0;
}

s32 TSaveChCr::poll_memcard_status() {
    s32 status;

    if (TAdPlayerLoadGC::probe_card_slot(0) == 0) {
        this->status_checked = 0;
        return TSAVECHCR_CARD_NO_CARD;
    }
    if (TAdPlayerLoadGC::probe_and_check_card(0) == 0) {
        this->status_checked = 0;
        return TSAVECHCR_CARD_CHECK_FAILED;
    }
    if (poll_memcard_result(0) != 0) {
        this->read_fail_count = (this->read_fail_count + 1);
        this->status_checked = 0;
        return TSAVECHCR_CARD_BUSY;
    }
    this->read_fail_count = 0;
    if (TAdPlayerLoadGC::check_memcard_status(0) != 0) {
        this->status_checked = 0;
        return TSAVECHCR_CARD_CHECK_FAILED;
    }
    if ((s32)this->status_checked != 0) {
        return this->card_status;
    }
    status = 0;
    this->status_checked = 1;
    if (TAdSinglePlyChrSelectGC::poll_memcard_status() == 0) {
        status |= TSAVECHCR_CARD_CHECK_FAILED;
    }
    if (has_no_save_files() == 0) {
        status |= TSAVECHCR_CARD_CHECK_FAILED;
    }
    return status;
}

s32 TSaveChCr::has_no_save_files() {
    if ((TAdPlayerLoadGC::find_card_file(0, pso_system_card_filename) != MEMCARD_RESULT_OK) ||
        (TAdPlayerLoadGC::find_card_file(0, pso_character_card_filename.filename) != MEMCARD_RESULT_OK) ||
        (TAdPlayerLoadGC::find_card_file(0, pso_guildcard_card_filename.filename) != MEMCARD_RESULT_OK)) {
        return 0;
    }
    return 1;
}

void TSaveChCr::enter_check_state() {
    close_window();
    if (card_status & TSAVECHCR_CARD_NO_CARD) {
        close_and_advance(TSAVECHCR_MESSAGE_NO_CARD);
    }
}

void TSaveChCr::update_save_state() {
    s32 card_status;

    card_status = this->card_status;
    if (!(card_status & TSAVECHCR_CARD_BUSY)) {
        if (card_status & TSAVECHCR_CARD_NO_CARD) {
            if (owned_window == NULL) {
                close_and_advance(TSAVECHCR_MESSAGE_NO_CARD);
            }
        } else {
            if (card_status & TSAVECHCR_CARD_CHECK_FAILED) {
                set_state(TSAVECHCR_STATE_SAVE_FILE_MISSING);
                return;
            }
            if (card_status == 0) {
                set_state(TSAVECHCR_STATE_SAVING);
            }
        }
    }
}

void TSaveChCr::save_1() {
    close_and_advance(TSAVECHCR_MESSAGE_SAVE_FILE_MISSING);
}

void TSaveChCr::update_saving() {}

void TSaveChCr::close_and_advance_step2() {
    close_and_advance(TSAVECHCR_MESSAGE_SAVING);
}

void TSaveChCr::update_save_status() {
    s32 result;

    if ((s32)this->timer <= 0) {
        this->status_checked = 0;
        this->card_status = poll_memcard_status();
        if ((s32)this->card_status != 0) {
            set_state(TSAVECHCR_STATE_SAVE_FILE_MISSING);
            return;
        }
        if (this->mode == 0) {
            result = save_character();
        } else {
            result = load_card_character();
        }
        if (result == 7) {
            set_state(TSAVECHCR_STATE_CLOSE);
            return;
        }
        queue_destruction();
        request_main_phase(MAIN_PHASE_TIME_SET);
    }
}

void TSaveChCr::close_and_advance_to_3() {
    close_and_advance(TSAVECHCR_MESSAGE_SAVE_FAILED);
}

void TSaveChCr::save_if_dirty() {
    if (is_confirm_pressed()) {
        set_state(TSAVECHCR_STATE_CLOSE);
    }
}

void TSaveChCr::enter_close_state() {
    close_window();
}

void TSaveChCr::destroy_if_keyboard_idle() {
    if (this->timer == 0) {
        queue_destruction();
        request_queued_main_phase();
    }
}

// Per-state actions of TSaveChCr: the first runs when set_state enters the
// state, the task runs every frame from run_task.
TSaveChCrStateActions save_chcr_state_actions[TSAVECHCR_STATE_COUNT] = {
    { &TSaveChCr::enter_check_state, &TSaveChCr::update_save_state },
    { &TSaveChCr::save_1, &TSaveChCr::update_saving },
    { &TSaveChCr::close_and_advance_step2, &TSaveChCr::update_save_status },
    { &TSaveChCr::close_and_advance_to_3, &TSaveChCr::save_if_dirty },
    { &TSaveChCr::enter_close_state, &TSaveChCr::destroy_if_keyboard_idle },
};

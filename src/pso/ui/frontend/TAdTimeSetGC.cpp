#include "pso/system/save/CardSaveFile.h"
#include "pso/system/save/CardFileInfo.h"
#include "types.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include <stdio.h>
#include <string.h>
#include "pso/system/ControllerInputState.h"
#include "pso/system/TLanguage.h"
#include "pso/system/date.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/Language.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/frontend/TAdTimeSetGC.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/font/MenuFontGlyphs.h"
#include "pso/network/TLobby.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/audio/SoundRequests.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/vector.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"
#include "pso/ui/frontend/TAdPlyStatusGC.h"
#include "pso/ui/charcreate/CharacterPreview.h"
#include "pso/audio/MusicControl.h"
#include "pso/ui/frontend/CardLoadSequenceState.h"
#include "fused.h"
#include "pso/system/TextGroup.h"

// The CharacterPreview/TAdPlyStatusGC accessors come first in .text, ahead of the deferred rest of the file.
#pragma push
#pragma defer_codegen off

NJS_OBJECT *CharacterPreview::get_hair_model() {
    return part_models[0];
}

NJS_TEXLIST *CharacterPreview::get_chara_making_data() {
    return &head_textures.list;
}

NJS_OBJECT *CharacterPreview::get_head_model() {
    return part_models[1];
}

NJS_OBJECT *CharacterPreview::get_attachment_model() {
    return part_models[2];
}

NJS_TEXLIST *CharacterPreview::get_status_data() {
    return &other_textures.list;
}

NJS_OBJECT *CharacterPreview::get_body_model() {
    return body_model;
}

NJS_TEXLIST *CharacterPreview::get_status_sub() {
    return &body_textures.list;
}

void TAdPlyStatusGC::set_status_param(CharacterPreview *preview) {
    ply_status_preview = preview;
}

TAdPlyStatusGC *TAdPlyStatusGC::get_index() {
    return ply_status_gc_instance;
}

void TAdPlyStatusGC::set_status_index(int index) {
    ply_status_index = index;
}

void TAdPlyStatusGC::close_window(s32 index) {
    window_offset_index = index;
    if (window != NULL) {
        window->close();
        window = NULL;
    }
}

#pragma pop

LAYOUT_ASSERT(TAdTimeSetGCState_size, sizeof(TAdTimeSetGCState) == 24);
LAYOUT_ASSERT(TAdTimeSetGCState_run_offset, offsetof(TAdTimeSetGCState, run) == 12);

const char *TAdTimeSetGC_class_name = "TAdTimeSetGC";

static const f32 time_set_message_size[2] = { 540.0f, 260.0f };

const char *T_ATS_DrawCalendar::name = "T_ATS_DrawCalendar";

static const f32 time_set_message_pos[2] = {
    0.5f * (640.0f - time_set_message_size[0]),
    90.0f,
};
static const NJS_POINT2 time_set_menu_pos = {
    20.0f + time_set_message_pos[0],
    10.0f + (time_set_message_pos[1] + time_set_message_size[1]),
};
static const f32 time_set_menu_width = time_set_message_size[0] - 40.0f;
static f32 time_set_calendar_pos[2] = {
    FUSED_ADD_MUL(time_set_message_pos[0], 0.5f, time_set_message_size[0]),
    (time_set_message_pos[1] + time_set_message_size[1]) - 85.0f,
};
static TAdTimeSetGCState time_set_state_table[TAdTimeSetGC::STATE_COUNT] = {
    { &TAdTimeSetGC::enter_check_card, &TAdTimeSetGC::update_check_card },
    { &TAdTimeSetGC::enter_load_system_file, &TAdTimeSetGC::update_load_system_file },
    { &TAdTimeSetGC::enter_wait_system_file_load, &TAdTimeSetGC::update_wait_system_file_load },
    { &TAdTimeSetGC::enter_load_guild_card_file, &TAdTimeSetGC::update_load_guild_card_file },
    { &TAdTimeSetGC::enter_wait_guild_card_file_load, &TAdTimeSetGC::update_wait_guild_card_file_load },
    { &TAdTimeSetGC::enter_format_prompt, &TAdTimeSetGC::update_format_prompt },
    { &TAdTimeSetGC::enter_formatting, &TAdTimeSetGC::update_formatting },
    { &TAdTimeSetGC::enter_format_finished, &TAdTimeSetGC::update_format_finished },
    { &TAdTimeSetGC::enter_delete_character_file, &TAdTimeSetGC::update_delete_character_file },
    { &TAdTimeSetGC::enter_character_file_deleted, &TAdTimeSetGC::update_character_file_deleted },
    { &TAdTimeSetGC::enter_delete_guild_card_file, &TAdTimeSetGC::update_delete_guild_card_file },
    { &TAdTimeSetGC::enter_guild_card_file_deleted, &TAdTimeSetGC::update_guild_card_file_deleted },
    { &TAdTimeSetGC::enter_create_system_file, &TAdTimeSetGC::update_create_system_file },
    { &TAdTimeSetGC::enter_create_character_file, &TAdTimeSetGC::update_create_character_file },
    { &TAdTimeSetGC::enter_create_guild_card_file, &TAdTimeSetGC::update_create_guild_card_file },
    { NULL, &TAdTimeSetGC::update_wait_guild_card_file_write },
    { &TAdTimeSetGC::enter_calendar_prompt, &TAdTimeSetGC::update_calendar_prompt },
    { &TAdTimeSetGC::enter_unsupported_device, &TAdTimeSetGC::update_retry_prompt },
    { &TAdTimeSetGC::enter_card_damaged, &TAdTimeSetGC::update_retry_prompt },
    { &TAdTimeSetGC::enter_card_incompatible, &TAdTimeSetGC::update_corrupt_files_prompt },
    { &TAdTimeSetGC::enter_card_unusable, &TAdTimeSetGC::update_corrupt_files_prompt },
    { &TAdTimeSetGC::enter_corrupt_files_prompt, &TAdTimeSetGC::update_corrupt_files_prompt },
    { &TAdTimeSetGC::enter_format_failed, &TAdTimeSetGC::update_format_failed },
    { &TAdTimeSetGC::enter_no_space_prompt, &TAdTimeSetGC::update_no_space_prompt },
    { &TAdTimeSetGC::enter_leave, &TAdTimeSetGC::update_leave },
};

void TAdTimeSetGC::load_scene_resources() {}

void TAdTimeSetGC::free_scene_resources() {}

TAdTimeSetGC::TAdTimeSetGC(TObject *parent) : TObject(parent) {
    m_name = TAdTimeSetGC_class_name;
    init();
    stop_audio_streams();
}

TAdTimeSetGC::~TAdTimeSetGC() {
    if (message_window != NULL) {
        delete message_window;
        message_window = NULL;
    }
    if (menu_window != NULL) {
        menu_window->close();
        menu_window = NULL;
    }
    if (calendar != NULL) {
        calendar->queue_destruction();
        calendar = NULL;
    }
}

void TAdTimeSetGC::run_task() {
    load_status = poll_load_status();
    if (load_status & TIME_SET_LOAD_STATUS_NO_CARD) {
        change_state(STATE_CHECK_CARD);
    }
    TAdTimeSetGCState *entry = &time_set_state_table[state_index];
    void (TAdTimeSetGC::*run)() = entry->run;
    if (run != NULL) {
        (this->*run)();
    }
    timer--;
    if (timer < 0) {
        timer = 0;
    }
}

void TAdTimeSetGC::enter_check_card() {
    create_backgrounds();
    close_windows();
    if (load_status & TIME_SET_LOAD_STATUS_NO_CARD) {
        close_and_next(TEXT_SYSTEM_CARD_CHECK_INSERT_CARD, -1, -1, -1);
    }
}

void TAdTimeSetGC::update_check_card() {
    s32 flags;

    flags = load_status;
    if (flags & TIME_SET_LOAD_STATUS_CARD_BUSY) {
        return;
    }
    if (flags & TIME_SET_LOAD_STATUS_NO_CARD) {
        if (message_window == NULL) {
            close_and_next(TEXT_SYSTEM_CARD_CHECK_INSERT_CARD, -1, -1, -1);
        }
        return;
    }
    if (flags & TIME_SET_LOAD_STATUS_UNSUPPORTED_DEVICE) {
        change_state(STATE_UNSUPPORTED_DEVICE);
        return;
    }
    if (flags & TIME_SET_LOAD_STATUS_CARD_DAMAGED) {
        change_state(STATE_CARD_DAMAGED);
        return;
    }
    if (flags & TIME_SET_LOAD_STATUS_CARD_INCOMPATIBLE) {
        change_state(STATE_CARD_INCOMPATIBLE);
        return;
    }
    if (flags & TIME_SET_LOAD_STATUS_CARD_ERROR) {
        change_state(STATE_CARD_UNUSABLE);
        return;
    }
    if (flags & TIME_SET_LOAD_STATUS_CARD_CORRUPT) {
        if (format_finished_message_closed != 0) {
            change_state(STATE_CARD_UNUSABLE);
            return;
        }
        change_state(STATE_FORMAT_PROMPT);
        return;
    }
    if (flags & (TIME_SET_LOAD_STATUS_SYSTEM_FILE_DAMAGED | TIME_SET_LOAD_STATUS_CHARACTER_FILE_DAMAGED |
                 TIME_SET_LOAD_STATUS_GUILD_CARD_FILE_DAMAGED)) {
        change_state(STATE_CORRUPT_FILES_PROMPT);
        return;
    }
    if (system_file_loaded == 0 && !(flags & TIME_SET_LOAD_STATUS_NO_SYSTEM_FILE)) {
        change_state(STATE_LOAD_SYSTEM_FILE);
        return;
    }
    if (load_status == 0) {
        change_state(STATE_LOAD_GUILD_CARD_FILE);
        return;
    }
    if (flags & TIME_SET_LOAD_STATUS_NO_SYSTEM_FILE) {
        switch (flags & (TIME_SET_LOAD_STATUS_NO_CHARACTER_FILE | TIME_SET_LOAD_STATUS_NO_GUILD_CARD_FILE)) {
        case TIME_SET_LOAD_STATUS_NO_CHARACTER_FILE:
            change_state(STATE_DELETE_GUILD_CARD_FILE);
            return;
        case TIME_SET_LOAD_STATUS_NO_CHARACTER_FILE | TIME_SET_LOAD_STATUS_NO_GUILD_CARD_FILE:
            break;
        case TIME_SET_LOAD_STATUS_NO_GUILD_CARD_FILE:
        default:
            change_state(STATE_DELETE_CHARACTER_FILE);
            return;
        }
    }
    if (check_capacity() == 0) {
        change_state(STATE_NO_SPACE_PROMPT);
        return;
    }
    flags = load_status;
    if (flags & TIME_SET_LOAD_STATUS_NO_SYSTEM_FILE) {
        if (create_system_file_message_closed != 0) {
            change_state(STATE_CARD_UNUSABLE);
            return;
        }
        change_state(STATE_CALENDAR_PROMPT);
        return;
    }
    if (flags & TIME_SET_LOAD_STATUS_NO_CHARACTER_FILE) {
        if (create_character_file_message_closed != 0) {
            change_state(STATE_CARD_UNUSABLE);
            return;
        }
        change_state(STATE_CREATE_CHARACTER_FILE);
        return;
    }
    if (flags & TIME_SET_LOAD_STATUS_NO_GUILD_CARD_FILE) {
        if (guild_card_file_write_ended != 0) {
            change_state(STATE_CARD_UNUSABLE);
            return;
        }
        change_state(STATE_CREATE_GUILD_CARD_FILE);
    }
}

void TAdTimeSetGC::enter_load_system_file() {
    close_windows();
}

void TAdTimeSetGC::update_load_system_file() {
    if (!(load_status & TIME_SET_LOAD_STATUS_CARD_BUSY)) {
        load_system_file(0);
        change_state(STATE_WAIT_SYSTEM_FILE_LOAD);
    }
}

void TAdTimeSetGC::enter_wait_system_file_load() {}

void TAdTimeSetGC::update_wait_system_file_load() {
    if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
        system_file_loaded = 1;
        if (load_status == 0) {
            change_state(STATE_LOAD_GUILD_CARD_FILE);
            return;
        }
        change_state(STATE_CHECK_CARD);
    }
}

void TAdTimeSetGC::enter_load_guild_card_file() {
    close_windows();
}

void TAdTimeSetGC::update_load_guild_card_file() {
    if (!(load_status & TIME_SET_LOAD_STATUS_CARD_BUSY)) {
        load_guild_card_save();
        change_state(STATE_WAIT_GUILD_CARD_FILE_LOAD);
    }
}

void TAdTimeSetGC::enter_wait_guild_card_file_load() {}

void TAdTimeSetGC::update_wait_guild_card_file_load() {
    if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
        skip_apply_options = 0;
        change_state(STATE_LEAVE);
    }
}

void TAdTimeSetGC::enter_format_prompt() {
    create_backgrounds();
    strcpy(text, get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_FORMAT_PROMPT));
    close_and_dispatch(text, 1, get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_FORMAT),
                       get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_RETRY));
}

void TAdTimeSetGC::update_format_prompt() {
    if (menu_window == NULL || !menu_window->is_decided()) {
        return;
    }
    switch (menu_window->get_selected_value()) {
    case 0:
        change_state(STATE_FORMATTING);
        break;
    case 1:
        state_index = STATE_NONE;
        change_state(STATE_FORMAT_PROMPT);
        break;
    }
}

void TAdTimeSetGC::enter_formatting() {
    close_and_next(TEXT_SYSTEM_CARD_CHECK_FORMATTING, -1, -1, -1);
}

void TAdTimeSetGC::update_formatting() {
    if (is_load_complete() != 0) {
        if (TAdPlayerLoadGC::check_card_result_code(0) == 0) {
            change_state(STATE_FORMAT_FAILED);
            return;
        }
        change_state(STATE_FORMAT_FINISHED);
    }
}

void TAdTimeSetGC::enter_format_finished() {
    message_frames = 30;
}

void TAdTimeSetGC::update_format_finished() {
    if (TAdPlayerLoadGC::check_card_result_code(0) == 0) {
        change_state(STATE_FORMAT_FAILED);
        return;
    }
    message_frames--;
    if (message_frames < 0) {
        message_frames = 0;
    }
    if (!(load_status & TIME_SET_LOAD_STATUS_CARD_BUSY)) {
        if (message_frames < 15 && is_decide_pressed()) {
            message_frames = 0;
        }
        if (message_frames == 0) {
            format_finished_message_closed = 1;
            close_windows();
            if (timer == 0) {
                change_state(STATE_CHECK_CARD);
            }
        }
    }
}

void TAdTimeSetGC::enter_delete_character_file() {
    create_backgrounds();
    close_and_dispatch(get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK,
                                                TEXT_SYSTEM_CARD_CHECK_NEW_SYSTEM_FILE_DELETES_CHARACTER_FILE),
                       -1, 0, 0);
}

void TAdTimeSetGC::update_delete_character_file() {
    if (TAdPlayerLoadGC::delete_memcard_file(0, pso_character_card_filename.filename) == 0) {
        change_state(STATE_CHARACTER_FILE_DELETED);
    }
}

void TAdTimeSetGC::enter_character_file_deleted() {
    message_frames = 30;
}

void TAdTimeSetGC::update_character_file_deleted() {
    message_frames--;
    if (message_frames < 0) {
        message_frames = 0;
    }
    if (!(load_status & TIME_SET_LOAD_STATUS_CARD_BUSY)) {
        if (message_frames < 15 && is_decide_pressed()) {
            message_frames = 0;
        }
        if (message_frames == 0) {
            close_windows();
            if (timer == 0) {
                change_state(STATE_CHECK_CARD);
            }
        }
    }
}

void TAdTimeSetGC::enter_delete_guild_card_file() {
    create_backgrounds();
    close_and_dispatch(get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK,
                                                TEXT_SYSTEM_CARD_CHECK_NEW_SYSTEM_FILE_DELETES_GUILD_CARD_FILE),
                       -1, 0, 0);
}

void TAdTimeSetGC::update_delete_guild_card_file() {
    if (TAdPlayerLoadGC::delete_memcard_file(0, pso_guildcard_card_filename.filename) == 0) {
        change_state(STATE_GUILD_CARD_FILE_DELETED);
    }
}

void TAdTimeSetGC::enter_guild_card_file_deleted() {
    message_frames = 30;
}

void TAdTimeSetGC::update_guild_card_file_deleted() {
    message_frames--;
    if (message_frames < 0) {
        message_frames = 0;
    }
    if (!(load_status & TIME_SET_LOAD_STATUS_CARD_BUSY)) {
        if (message_frames < 15 && is_decide_pressed()) {
            message_frames = 0;
        }
        if (message_frames == 0) {
            close_windows();
            if (timer == 0) {
                change_state(STATE_CHECK_CARD);
            }
        }
    }
}

void TAdTimeSetGC::enter_create_system_file() {
    TAdSinglePlyChrSelectGC::reset_save_header();
    if (TAdSinglePlyChrSelectGC::try_confirm_selection() == 0) {
        change_state(STATE_CHECK_CARD);
        return;
    }
    start_system_file_write((s8)TAdSinglePlyChrSelectGC::get_chr_select_state());
    TAdSinglePlyChrSelectGC::set_card_load_sequence_state(CARD_LOAD_SEQUENCE_WAIT_SYSTEM_FILE_WRITE);
    create_backgrounds();
    close_and_next(TEXT_SYSTEM_CARD_CHECK_CREATING_SYSTEM_FILE, -1, -1, -1);
    message_frames = 30;
}

void TAdTimeSetGC::update_create_system_file() {
    message_frames--;
    if (message_frames < 0) {
        message_frames = 0;
    }
    if (!(load_status & TIME_SET_LOAD_STATUS_CARD_BUSY) && get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
        if (message_frames < 15 && is_decide_pressed()) {
            message_frames = 0;
        }
        if (message_frames == 0) {
            close_windows();
            if (timer == 0) {
                create_system_file_message_closed = 1;
                change_state(STATE_CHECK_CARD);
            }
        }
    }
}

void TAdTimeSetGC::enter_create_character_file() {
    TAdSinglePlyChrSelectGC::start_load();
    create_backgrounds();
    close_and_next(TEXT_SYSTEM_CARD_CHECK_CREATING_CHARACTER_FILE, -1, -1, -1);
    message_frames = 30;
}

void TAdTimeSetGC::update_create_character_file() {
    message_frames--;
    if (message_frames < 0) {
        message_frames = 0;
    }
    if (!(load_status & TIME_SET_LOAD_STATUS_CARD_BUSY) && get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
        if (message_frames < 15 && is_decide_pressed()) {
            message_frames = 0;
        }
        if (message_frames == 0) {
            close_windows();
            if (timer == 0) {
                create_character_file_message_closed = 1;
                change_state(STATE_CHECK_CARD);
            }
        }
    }
}

void TAdTimeSetGC::enter_create_guild_card_file() {
    init_timestamped_data();
    if (TAdSinglePlyChrSelectGC::check_ready() == 0) {
        change_state(STATE_CHECK_CARD);
        return;
    }
    create_backgrounds();
    close_and_next(TEXT_SYSTEM_CARD_CHECK_CREATING_GUILD_CARD_FILE, -1, -1, -1);
}

void TAdTimeSetGC::update_create_guild_card_file() {
    if (TAdSinglePlyChrSelectGC::setup((s8)TAdSinglePlyChrSelectGC::get_chr_select_state()) == 0) {
        TAdSinglePlyChrSelectGC::set_card_load_sequence_state(CARD_LOAD_SEQUENCE_WAIT_GUILD_CARD_WRITE);
        change_state(STATE_WAIT_GUILD_CARD_FILE_WRITE);
    }
}

void TAdTimeSetGC::update_wait_guild_card_file_write() {
    if (!(load_status & TIME_SET_LOAD_STATUS_CARD_BUSY) && get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
        close_windows();
        if (timer == 0) {
            guild_card_file_write_ended = 1;
            change_state(STATE_CHECK_CARD);
        }
    }
}

void TAdTimeSetGC::enter_calendar_prompt() {
    create_backgrounds();
    close_and_dispatch(get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_SET_DATE_AND_TIME),
                       1, 0, 0);
    if (calendar != NULL) {
        calendar->enable_calendar_draw();
    }
}

void TAdTimeSetGC::update_calendar_prompt() {
    if (menu_window == NULL || !menu_window->is_decided()) {
        return;
    }
    switch (menu_window->get_selected_value()) {
    case 0:
        skip_apply_options = 1;
        change_state(STATE_LEAVE);
        return;
    case 1:
        change_state(STATE_CREATE_SYSTEM_FILE);
        break;
    }
}

void TAdTimeSetGC::enter_unsupported_device() {
    create_backgrounds();
    strcpy(text, get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_DEVICE_NOT_SUPPORTED));
    close_and_dispatch(text, -2, get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_RETRY),
                       0);
}

void TAdTimeSetGC::update_retry_prompt() {
    if (menu_window == NULL || !menu_window->is_decided()) {
        return;
    }
    menu_window->get_selected_value();
    TAdPlayerLoadGC::poll_card_load(0);
    reset_check_state();
    change_state(STATE_CHECK_CARD);
}

void TAdTimeSetGC::enter_card_damaged() {
    create_backgrounds();
    strcpy(text, get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_CARD_DAMAGED_2));
    close_and_dispatch(text, -2, get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_RETRY),
                       0);
}

void TAdTimeSetGC::enter_card_incompatible() {
    create_backgrounds();
    strcpy(text, get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_CARD_INCOMPATIBLE));
    close_and_dispatch(text, -2, get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_RETRY),
                       0);
}

void TAdTimeSetGC::enter_card_unusable() {
    create_backgrounds();
    strcpy(text, get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_CARD_DAMAGED));
    strcat(text, "\n");
    close_and_dispatch(text, -2, get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_RETRY),
                       0);
}

void TAdTimeSetGC::update_corrupt_files_prompt() {
    if (menu_window == NULL || !menu_window->is_decided()) {
        return;
    }
    switch (menu_window->get_selected_value()) {
    case 0:
        if (load_status & TIME_SET_LOAD_STATUS_SYSTEM_FILE_DAMAGED) {
            TAdSinglePlyChrSelectGC::try_load_system_file();
        }
        if (load_status & TIME_SET_LOAD_STATUS_CHARACTER_FILE_DAMAGED) {
            delete_character_save_file();
        }
        if (load_status & TIME_SET_LOAD_STATUS_GUILD_CARD_FILE_DAMAGED) {
            delete_guild_card_save_file();
        }
        TAdPlayerLoadGC::poll_card_load(0);
        reset_check_state();
        change_state(STATE_CHECK_CARD);
        break;
    case 1:
        TAdPlayerLoadGC::poll_card_load(0);
        reset_check_state();
        change_state(STATE_CHECK_CARD);
        break;
    }
}

void TAdTimeSetGC::enter_corrupt_files_prompt() {
    create_backgrounds();
    text[0] = 0;
    if (load_status & TIME_SET_LOAD_STATUS_SYSTEM_FILE_DAMAGED) {
        strcat(text,
               get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_SYSTEM_FILE_CORRUPT));
        strcat(text, "\n");
    }
    if (load_status & TIME_SET_LOAD_STATUS_CHARACTER_FILE_DAMAGED) {
        strcat(text,
               get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_CHARACTER_FILE_CORRUPT));
        strcat(text, "\n");
    }
    if (load_status & TIME_SET_LOAD_STATUS_GUILD_CARD_FILE_DAMAGED) {
        strcat(text,
               get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_GUILD_CARD_FILE_CORRUPT));
        strcat(text, "\n");
    }
    close_and_dispatch(text, 1, get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_YES),
                       get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_NO));
}

void TAdTimeSetGC::enter_format_failed() {
    create_backgrounds();
    close_and_dispatch(get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_FORMAT_FAILED), -1,
                       0, 0);
}

void TAdTimeSetGC::update_format_failed() {}

void TAdTimeSetGC::enter_no_space_prompt() {
    const char *files;
    s32 flags;

    files = get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_REQUIRES_ALL_FILES);
    flags = load_status;
    if (!(flags & TIME_SET_LOAD_STATUS_NO_SYSTEM_FILE)) {
        switch (flags & (TIME_SET_LOAD_STATUS_NO_CHARACTER_FILE | TIME_SET_LOAD_STATUS_NO_GUILD_CARD_FILE)) {
        case TIME_SET_LOAD_STATUS_NO_CHARACTER_FILE | TIME_SET_LOAD_STATUS_NO_GUILD_CARD_FILE:
            files = get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK,
                                             TEXT_SYSTEM_CARD_CHECK_REQUIRES_CHARACTER_AND_GUILD_CARD_FILES);
            break;
        case TIME_SET_LOAD_STATUS_NO_CHARACTER_FILE:
            files =
                get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_REQUIRES_CHARACTER_FILE);
            break;
        case TIME_SET_LOAD_STATUS_NO_GUILD_CARD_FILE:
            files =
                get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_REQUIRES_GUILD_CARD_FILE);
            break;
        }
    }
    sprintf(text, "%s\n%s\n%s",
            get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_NO_FREE_SPACE), files,
            get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_MANAGE_OR_RETRY));
    create_backgrounds();
    close_and_dispatch(
        text, 1, get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_MANAGE_MEMORY_CARD),
        get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_RETRY));
}

void TAdTimeSetGC::update_no_space_prompt() {
    if (menu_window == NULL || !menu_window->is_decided()) {
        return;
    }
    switch (menu_window->get_selected_value()) {
    case 0:
        skip_apply_options = 1;
        change_state(STATE_LEAVE);
        break;
    case 1:
        reset_check_state();
        change_state(STATE_CHECK_CARD);
        break;
    }
}

void TAdTimeSetGC::enter_leave() {
    close_windows();
}

void TAdTimeSetGC::update_leave() {
    if (timer <= 0) {
        switch (skip_apply_options) {
        case 0:
            apply_settings();
            return;
        default:
        case 1:
            restart_main_phase();
            break;
        }
    }
}

void TAdTimeSetGC::reset_check_state() {
    system_file_check = -1;
    character_file_check = -1;
    guild_card_file_check = -1;
    format_finished_message_closed = 0;
    create_system_file_message_closed = 0;
    create_character_file_message_closed = 0;
    guild_card_file_write_ended = 0;
}

void TAdTimeSetGC::init() {
    reset_check_state();
    back = NULL;
    back_text = NULL;
    message_window = NULL;
    menu_window = NULL;
    calendar = T_ATS_DrawCalendar::create();
    system_file_loaded = 0;
    skip_apply_options = 0;
    timer = 0;
    busy_count = 0;
    load_status = poll_load_status();
    state_index = STATE_NONE;
    if (load_status == 0) {
        change_state(STATE_LOAD_SYSTEM_FILE);
        return;
    }
    change_state(STATE_CHECK_CARD);
}

void TAdTimeSetGC::change_state(state_id new_state) {
    if (state_index != new_state) {
        state_index = new_state;
        TAdTimeSetGCState *entry = &time_set_state_table[state_index];
        void (TAdTimeSetGC::*enter)() = entry->enter;
        if (enter != NULL) {
            (this->*enter)();
        }
    }
}

s32 TAdTimeSetGC::count_flags() {
    s32 count = 0;

    if (load_status & TIME_SET_LOAD_STATUS_NO_SYSTEM_FILE) {
        count = 1;
    }
    if (load_status & TIME_SET_LOAD_STATUS_NO_CHARACTER_FILE) {
        count++;
    }
    if (load_status & TIME_SET_LOAD_STATUS_NO_GUILD_CARD_FILE) {
        count++;
    }
    return count;
}

s32 TAdTimeSetGC::count_selected_flags() {
    s32 count = 0;

    if (load_status & TIME_SET_LOAD_STATUS_NO_SYSTEM_FILE) {
        count = TAdSinglePlyChrSelectGC::get_selected_count();
    }
    if (load_status & TIME_SET_LOAD_STATUS_NO_CHARACTER_FILE) {
        count += TAdSinglePlyChrSelectGC::get_flag_count();
    }
    if (load_status & TIME_SET_LOAD_STATUS_NO_GUILD_CARD_FILE) {
        count += get_guild_card_file_block_count();
    }
    return count;
}

s32 TAdTimeSetGC::check_capacity() {
    s32 files = count_flags();
    s32 blocks = count_selected_flags();
    s32 free_files = get_memcard_free_files(0);
    s32 free_blocks = TAdPlayerLoadGC::query_memcard_capacity(0, 0);

    if (files > free_files || blocks > free_blocks) {
        return 0;
    }
    return 1;
}

void TAdTimeSetGC::create_backgrounds() {
    if (back == NULL) {
        back = new TAdBackGC(this);
    }
    if (back_text == NULL) {
        back_text = new TAdBackTxtGC(this);
    }
}

void TAdTimeSetGC::close_windows() {
    if (message_window != NULL) {
        message_window->close();
        message_window = NULL;
        timer = 7;
    }
    if (menu_window != NULL) {
        menu_window->close();
        menu_window = NULL;
        timer = 7;
    }
    if (calendar != NULL) {
        calendar->disable_calendar_draw();
    }
}

// sel -1: message only; -2: one menu entry; otherwise two entries with entry sel selected.
void TAdTimeSetGC::open_message_choice(const char *text, s32 sel, const char *first_text, const char *second_text) {
    const char *entry_text;

    if (message_window != NULL || menu_window != NULL) {
        return;
    }
    message_window =
        create_message_window_for_size((NJS_POINT2 *)time_set_message_pos, (NJS_POINT2 *)time_set_message_size);
    if (message_window == NULL) {
        return;
    }
    if (text != 0) {
        message_window->append_line(text, 3);
    }
    message_window->complete_reveal();
    if (sel == -1) {
        return;
    }
    menu_window = create_window_menu_default(&time_set_menu_pos, 2);
    if (message_window == NULL) {
        return;
    }
    entry_text = first_text;
    if (first_text == 0) {
        entry_text = TWindowSubStatusDisp::get_message_10(TEXT_MENU_YES);
    }
    if (sel != -2) {
        menu_window->add_text_entry(entry_text, 5, 0);
        entry_text = second_text;
        if (second_text == 0) {
            entry_text = TWindowSubStatusDisp::get_message_10(TEXT_MENU_NO);
        }
        menu_window->add_text_entry(entry_text, 5, 1);
    } else {
        menu_window->add_text_entry(entry_text, 5, 1);
    }
    menu_window->update_layout_height(time_set_menu_width);
    (reinterpret_cast<TWindowMenu *>(menu_window))->align_menu_entry_positions();
    if (sel == -2) {
        menu_window->set_selected_index(0);
    } else {
        menu_window->set_selected_index(sel);
    }
    menu_window->clear_cancelled();
}

void TAdTimeSetGC::open_message_choice_by_entries(s32 entry, s32 sel, s32 first_entry, s32 second_entry) {
    const char *text;
    const char *first_text;

    text = get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, entry);
    first_text = 0;
    if (first_entry >= 0) {
        first_text = get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, first_entry);
    }
    if (second_entry >= 0) {
        first_text = get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, second_entry);
    }
    open_message_choice(text, sel, first_text, 0);
}

void TAdTimeSetGC::close_and_dispatch(const char *text, s32 sel, const char *first_text, const char *second_text) {
    close_windows();
    open_message_choice(text, sel, first_text, second_text);
}

void TAdTimeSetGC::close_and_next(s32 entry, s32 sel, s32 first_entry, s32 second_entry) {
    close_windows();
    open_message_choice_by_entries(entry, sel, first_entry, second_entry);
}

void TAdTimeSetGC::apply_settings() {
    SystemSaveData *state = TAdSinglePlyChrSelectGC::get_global_state();

    if (state == NULL) {
        change_state(STATE_LOAD_SYSTEM_FILE);
        return;
    }
    TLanguage::set_language(state->language);
    update_music_stream_gain(state->music_stream_gain);
    set_cue_stream_user_gain(state->cue_stream_gain);
    init_sound_mode();
    unload_lobby_scene_resources();
    load_lobby_scene_resources();
    TAdMultiChgGameModeGC::open_title_scene();
}

void TAdTimeSetGC::restart_main_phase() {
    request_main_phase(MAIN_PHASE_RESET);
}

s32 TAdTimeSetGC::is_decide_pressed() {
    if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_A) ||
        test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_A)) {
        return 1;
    }
    return 0;
}

// Returns time_set_load_status bits.
s32 TAdTimeSetGC::poll_load_status() {
    s32 damaged;
    s32 failed;
    s32 absent;

    if (poll_memcard_result(0) != 0) {
        busy_count++;
        return TIME_SET_LOAD_STATUS_CARD_BUSY;
    }
    busy_count = 0;
    if (TAdPlayerLoadGC::probe_card_slot(0) == 0) {
        reset_check_state();
        return TIME_SET_LOAD_STATUS_NO_CARD;
    }
    if (TAdPlayerLoadGC::probe_and_check_card(0) == 0) {
        switch (TAdPlayerLoadGC::get_load_result(0)) {
        case MEMCARD_RESULT_UNSUPPORTED_DEVICE:
            return TIME_SET_LOAD_STATUS_UNSUPPORTED_DEVICE;
        case MEMCARD_RESULT_DAMAGED:
            return TIME_SET_LOAD_STATUS_CARD_DAMAGED;
        case MEMCARD_RESULT_INCOMPATIBLE:
            return TIME_SET_LOAD_STATUS_CARD_INCOMPATIBLE;
        default:
            return TIME_SET_LOAD_STATUS_CARD_ERROR;
        }
    } else {
        if (TAdPlayerLoadGC::check_memcard_status(0) != MEMCARD_RESULT_OK) {
            return TIME_SET_LOAD_STATUS_CARD_CORRUPT;
        }
        if (is_system_card_file_missing() != 0) {
            return TIME_SET_LOAD_STATUS_SYSTEM_FILE_DAMAGED;
        }
        damaged = 0;
        if (is_card_file_missing_b() != 0) {
            damaged |= TIME_SET_LOAD_STATUS_CHARACTER_FILE_DAMAGED;
        }
        if (is_card_file_missing_a() != 0) {
            damaged |= TIME_SET_LOAD_STATUS_GUILD_CARD_FILE_DAMAGED;
        }
        if (damaged != 0) {
            return damaged;
        }
        if (system_file_check == -1) {
            system_file_check = 0;
            if (TAdSinglePlyChrSelectGC::load_system_file_blocking() != 0) {
                system_file_check = 1;
            }
        }
        if (system_file_check == 1) {
            return TIME_SET_LOAD_STATUS_SYSTEM_FILE_DAMAGED;
        }
        if (is_system_card_file_absent() != 0) {
            if (character_file_check == -1) {
                character_file_check = 0;
                if (TAdSinglePlyChrSelectGC::load_character_and_wait() != 0) {
                    character_file_check = 1;
                }
            }
            if (guild_card_file_check == -1) {
                guild_card_file_check = 0;
                if (TAdSinglePlyChrSelectGC::load_player_and_wait() != 0) {
                    guild_card_file_check = 1;
                }
            }
            failed = 0;
            if (character_file_check == 1) {
                failed |= TIME_SET_LOAD_STATUS_CHARACTER_FILE_DAMAGED;
            }
            if (guild_card_file_check == 1) {
                failed |= TIME_SET_LOAD_STATUS_GUILD_CARD_FILE_DAMAGED;
            }
            if (failed != 0) {
                return failed;
            }
        }
        absent = 0;
        if (is_system_card_file_absent() == 0) {
            absent |= TIME_SET_LOAD_STATUS_NO_SYSTEM_FILE;
        }
        if (is_card_file_absent_b() == 0) {
            absent |= TIME_SET_LOAD_STATUS_NO_CHARACTER_FILE;
        }
        if (is_card_file_absent_a() == 0) {
            absent |= TIME_SET_LOAD_STATUS_NO_GUILD_CARD_FILE;
        }
        return absent;
    }
}

s32 TAdTimeSetGC::is_load_complete() {
    if (start_memcard_format(0, 0, 0, 0, 0) == 0) {
        return 1;
    }
    return 0;
}

s32 TAdTimeSetGC::is_system_card_file_absent() {
    return TAdPlayerLoadGC::find_card_file(0, pso_system_card_filename) == MEMCARD_RESULT_OK;
}

s32 TAdTimeSetGC::is_card_file_absent_b() {
    return TAdPlayerLoadGC::find_card_file(0, pso_character_card_filename.filename) == MEMCARD_RESULT_OK;
}

s32 TAdTimeSetGC::is_card_file_absent_a() {
    return TAdPlayerLoadGC::find_card_file(0, pso_guildcard_card_filename.filename) == MEMCARD_RESULT_OK;
}

s32 TAdTimeSetGC::is_system_card_file_missing() {
    return TAdPlayerLoadGC::find_card_file(0, pso_system_card_filename) == MEMCARD_RESULT_FILE_CORRUPT;
}

s32 TAdTimeSetGC::is_card_file_missing_b() {
    return TAdPlayerLoadGC::find_card_file(0, pso_character_card_filename.filename) == MEMCARD_RESULT_FILE_CORRUPT;
}

s32 TAdTimeSetGC::is_card_file_missing_a() {
    return TAdPlayerLoadGC::find_card_file(0, pso_guildcard_card_filename.filename) == MEMCARD_RESULT_FILE_CORRUPT;
}

T_ATS_DrawCalendar *T_ATS_DrawCalendar::create() {
    return new T_ATS_DrawCalendar(tl_clipout);
}

T_ATS_DrawCalendar::T_ATS_DrawCalendar(TObject *parent) : TObject(parent) {
    m_name = name;
    visible = 0;
    copy_vec2(&pos, time_set_calendar_pos);
}

T_ATS_DrawCalendar::~T_ATS_DrawCalendar() {}

#pragma pool_data off

void T_ATS_DrawCalendar::render() {
    char buf[36];
    DateStamp date;
    const char *s;
    f32 w;
    s32 wd;

    if (visible != 0) {
        T_ATS_DrawCalendarPos p = pos;
        s = get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_CALENDAR);
        draw_menu_font_string_white(s, __fnmsubs(0.5f, (f32)calc_text_width(s), p.x), p.y);
        p.y += 30.0f;
        getDateStamp(&date);
        wd = date.weekday + 13;
        switch (current_language) {
        case LANGUAGE_JAPANESE:
            sprintf(buf, "%d/%02d/%02d %s", date.year, date.month, date.day,
                    get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, wd));
            s = buf;
            w = -0.5f * (f32)calc_text_width(s);
            break;
        default:
            sprintf(buf, "%02d/%02d/%d %s", date.month, date.day, date.year,
                    get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, wd));
            s = buf;
            w = -0.5f * (f32)calc_fullwidth_text_width(s);
            break;
        }
        draw_menu_font_string_white(s, p.x + w, p.y);
        p.y += 22.0f;
        sprintf(buf, "%02d:%02d:%02d", date.hour, date.minute, date.second);
        draw_menu_font_string_white(buf, __fnmsubs(0.5f, (f32)calc_text_width(buf), p.x), p.y);
    }
}

#pragma pool_data reset

void T_ATS_DrawCalendar::enable_calendar_draw() {
    visible = 1;
}

void T_ATS_DrawCalendar::disable_calendar_draw() {
    visible = 0;
}

// The static initialisers are compiled here, at the end of the file.
#pragma fp_contract on

#include "pso/system/save/CardSaveFile.h"
#include "pso/system/save/CardFileInfo.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdChrSelBSlotGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "types.h"
#include "pso/ui/frontend/CardLoadSequenceState.h"
const char *TAdPlayerLoadGC::class_name = "TAdPlayerLoadGC";

void publish_card_check_state(card_check_state state) {
    TAdChrSelBSlotGC::published_card_check_state = state;
}

int get_player_load_state(void) {
    return TAdPlayerLoadGC::load_state;
}

TAdPlayerLoadGC::TAdPlayerLoadGC(TObject *parent, TAdPlayerLoadGC_mode mode) : TObject(parent) {
    m_name = TAdPlayerLoadGC::class_name;
    state = CARD_CHECK_STATE_A_NO_CARD;
    this->mode = mode;
    set_state(0);
}

TAdPlayerLoadGC::~TAdPlayerLoadGC() {}

void TAdPlayerLoadGC::run_task() {
    publish_card_check_state(state);
    if (probe_card_slot(0) == 0) {
        state = CARD_CHECK_STATE_A_NO_CARD;
    }
    switch (state) {
    case CARD_CHECK_STATE_A_NO_CARD:
        if (mode == PLAYER_LOAD_MODE_OPTION_WINDOW) {
            if ((poll_memcard_result(1) == 0) && (probe_card_slot(0) != 0)) {
                state = CARD_CHECK_STATE_A_UNSUPPORTED_DEVICE;
            }
        } else if (probe_card_slot(0) != 0) {
            state = CARD_CHECK_STATE_A_UNSUPPORTED_DEVICE;
        }
        break;
    case CARD_CHECK_STATE_A_UNSUPPORTED_DEVICE:
        if ((probe_and_check_card(0) != 0) || ((u32)get_load_result(0) != (u32)MEMCARD_RESULT_UNSUPPORTED_DEVICE)) {
            state = CARD_CHECK_STATE_A_INCOMPATIBLE;
        }
        break;
    case CARD_CHECK_STATE_A_INCOMPATIBLE:
        if ((probe_and_check_card(0) != 0) || ((u32)get_load_result(0) != (u32)MEMCARD_RESULT_INCOMPATIBLE)) {
            state = CARD_CHECK_STATE_A_DAMAGED;
        }
    case CARD_CHECK_STATE_A_DAMAGED:
        if (probe_and_check_card(0) != 0) {
            state = CARD_CHECK_STATE_A_CORRUPT;
        }
        break;
    case CARD_CHECK_STATE_A_CORRUPT:
        if (check_memcard_status(0) == MEMCARD_RESULT_OK) {
            state = CARD_CHECK_STATE_A_CHARACTER_FILE_CORRUPT;
        }
        break;
    case CARD_CHECK_STATE_A_CHARACTER_FILE_CORRUPT:
        if ((u32)find_card_file(0, pso_character_card_filename.filename) != (u32)MEMCARD_RESULT_FILE_CORRUPT) {
            state = CARD_CHECK_STATE_A_NO_CHARACTER_FILE;
        }
        break;
    case CARD_CHECK_STATE_A_NO_CHARACTER_FILE:
        if ((find_card_file(0, pso_character_card_filename.filename) == MEMCARD_RESULT_OK) &&
            (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE)) {
            state = CARD_CHECK_STATE_A_SYSTEM_FILE_CORRUPT;
        }
        break;
    case CARD_CHECK_STATE_A_SYSTEM_FILE_CORRUPT:
        if ((u32)find_card_file(0, pso_system_card_filename) != (u32)MEMCARD_RESULT_FILE_CORRUPT) {
            state = CARD_CHECK_STATE_A_NO_SYSTEM_FILE;
        }
        break;
    case CARD_CHECK_STATE_A_NO_SYSTEM_FILE:
        if ((u32)TAdSinglePlyChrSelectGC::load_system_file_flag() != (u32)MEMCARD_RESULT_NO_FILE) {
            state = CARD_CHECK_STATE_A_LOAD_SEQUENCE;
        }
        break;
    case CARD_CHECK_STATE_A_LOAD_SEQUENCE:
        if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
            state = CARD_CHECK_STATE_A_CHARACTER_DATA_CORRUPT;
        }
        break;
    case CARD_CHECK_STATE_A_CHARACTER_DATA_CORRUPT:
        if (check_slot_a_card_save() != CARD_SAVE_CHECK_CORRUPT) {
            state = CARD_CHECK_STATE_A_PSO12_CHARACTER_FILE;
        }
        break;
    case CARD_CHECK_STATE_A_PSO12_CHARACTER_FILE:
        if (check_slot_a_card_save() != CARD_SAVE_CHECK_BAD_MAGIC) {
            state = CARD_CHECK_STATE_A_READY;
        }
        break;
    case CARD_CHECK_STATE_A_READY:
        if (mode == PLAYER_LOAD_MODE_SLOTS_A_AND_B) {
            state = CARD_CHECK_STATE_B_NO_CARD;
        }
        break;
    case CARD_CHECK_STATE_B_NO_CARD:
        if (probe_card_slot(1) == 0) {
            state = CARD_CHECK_STATE_B_NO_CARD;
        } else {
            state = CARD_CHECK_STATE_B_UNSUPPORTED_DEVICE;
        }
        break;
    case CARD_CHECK_STATE_B_UNSUPPORTED_DEVICE:
        if (probe_card_slot(1) == 0) {
            state = CARD_CHECK_STATE_B_NO_CARD;
        } else if ((probe_and_check_card(1) != 0) ||
                   ((u32)get_load_result(1) != (u32)MEMCARD_RESULT_UNSUPPORTED_DEVICE)) {
            state = CARD_CHECK_STATE_B_INCOMPATIBLE;
        }
        break;
    case CARD_CHECK_STATE_B_INCOMPATIBLE:
        if (probe_card_slot(1) == 0) {
            state = CARD_CHECK_STATE_B_NO_CARD;
        } else if ((probe_and_check_card(1) != 0) || ((u32)get_load_result(1) != (u32)MEMCARD_RESULT_INCOMPATIBLE)) {
            state = CARD_CHECK_STATE_B_DAMAGED;
        }
    case CARD_CHECK_STATE_B_DAMAGED:
        if (probe_card_slot(1) == 0) {
            state = CARD_CHECK_STATE_B_NO_CARD;
        } else if (probe_and_check_card(1) != 0) {
            state = CARD_CHECK_STATE_B_CORRUPT;
        }
        break;
    case CARD_CHECK_STATE_B_CORRUPT:
        if (probe_card_slot(1) == 0) {
            state = CARD_CHECK_STATE_B_NO_CARD;
        } else if (check_memcard_status(1) == MEMCARD_RESULT_OK) {
            state = CARD_CHECK_STATE_B_CHARACTER_FILE_CORRUPT;
        }
        break;
    case CARD_CHECK_STATE_B_CHARACTER_FILE_CORRUPT:
        if (probe_card_slot(1) == 0) {
            state = CARD_CHECK_STATE_B_NO_CARD;
        } else if ((u32)find_card_file(1, pso_character_card_filename.filename) != (u32)MEMCARD_RESULT_FILE_CORRUPT) {
            state = CARD_CHECK_STATE_B_NO_CHARACTER_FILE;
        }
        break;
    case CARD_CHECK_STATE_B_NO_CHARACTER_FILE:
        if (probe_card_slot(1) == 0) {
            state = CARD_CHECK_STATE_B_NO_CARD;
        } else if ((find_card_file(1, pso_character_card_filename.filename) == MEMCARD_RESULT_OK) &&
                   (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE)) {
            state = CARD_CHECK_STATE_B_SYSTEM_FILE_CORRUPT;
        }
        break;
    case CARD_CHECK_STATE_B_SYSTEM_FILE_CORRUPT:
        if (probe_card_slot(1) == 0) {
            state = CARD_CHECK_STATE_B_NO_CARD;
        } else if ((u32)find_card_file(1, pso_system_card_filename) != (u32)MEMCARD_RESULT_FILE_CORRUPT) {
            state = CARD_CHECK_STATE_B_NO_SYSTEM_FILE;
        }
        break;
    case CARD_CHECK_STATE_B_NO_SYSTEM_FILE:
        if (probe_card_slot(1) == 0) {
            state = CARD_CHECK_STATE_B_NO_CARD;
        } else if ((find_card_file(1, pso_character_card_filename.filename) == MEMCARD_RESULT_OK) &&
                   ((u32)TAdSinglePlyChrSelectGC::check_system_load_result() != (u32)MEMCARD_RESULT_NO_FILE)) {
            state = CARD_CHECK_STATE_B_LOAD_SEQUENCE;
        }
        break;
    case CARD_CHECK_STATE_B_LOAD_SEQUENCE:
        if (probe_card_slot(1) == 0) {
            state = CARD_CHECK_STATE_B_NO_CARD;
        } else if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
            state = CARD_CHECK_STATE_B_CHARACTER_DATA_CORRUPT;
        }
        break;
    case CARD_CHECK_STATE_B_CHARACTER_DATA_CORRUPT:
        if (probe_card_slot(1) == 0) {
            state = CARD_CHECK_STATE_B_NO_CARD;
        } else if (check_slot_b_card_save() != CARD_SAVE_CHECK_CORRUPT) {
            state = CARD_CHECK_STATE_B_PSO12_CHARACTER_FILE;
        }
        break;
    case CARD_CHECK_STATE_B_PSO12_CHARACTER_FILE:
        if (probe_card_slot(1) == 0) {
            state = CARD_CHECK_STATE_B_NO_CARD;
        } else if (check_slot_b_card_save() != CARD_SAVE_CHECK_BAD_MAGIC) {
            state = CARD_CHECK_STATE_B_READY;
        }
        break;
    case CARD_CHECK_STATE_B_READY:
        if (probe_card_slot(1) == 0) {
            state = CARD_CHECK_STATE_B_NO_CARD;
        }
        break;
    }
    if (get_player_load_state() != 0) {
        set_state(0);
        state = CARD_CHECK_STATE_A_NO_CARD;
    }
}

void TAdPlayerLoadGC::render() {}

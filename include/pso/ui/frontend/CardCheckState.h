#ifndef PSO_UI_FRONTEND_CARDCHECKSTATE_H
#define PSO_UI_FRONTEND_CARDCHECKSTATE_H

// The check TAdPlayerLoadGC::run_task is waiting on. A state is left when its check passes; while it lasts, the
// character select shows the slot message of TEXT_GROUP_CHARACTER_CARD_ERRORS quoted below (text 2 * state for
// slot A and 2 * (state - CARD_CHECK_STATE_B_NO_CARD) + 1 for slot B, up to CHARACTER_DATA_CORRUPT;
// PSO12_CHARACTER_FILE shows the CHARACTER_FILE_INCOMPATIBLE text, LOAD_SEQUENCE none).
// Slot B is only checked in TAdPlayerLoadGC::MODE_SLOTS_A_AND_B.
enum card_check_state {
    CARD_CHECK_STATE_A_NO_CARD,                // "No Memory Card detected. ..."
    CARD_CHECK_STATE_A_UNSUPPORTED_DEVICE,     // "The device in Slot A is not supported."
    CARD_CHECK_STATE_A_INCOMPATIBLE,           // "The Memory Card in Slot A is not compatible."
    CARD_CHECK_STATE_A_DAMAGED,                // "... is damaged and cannot be used."
    CARD_CHECK_STATE_A_CORRUPT,                // "... is corrupt or formatted for another market."
    CARD_CHECK_STATE_A_CHARACTER_FILE_CORRUPT, // "The Character Data file in Slot A is corrupted and must be deleted."
    CARD_CHECK_STATE_A_NO_CHARACTER_FILE,      // "... does not contain PSO character information."
    CARD_CHECK_STATE_A_SYSTEM_FILE_CORRUPT,    // "The system file in Slot A is corrupt and must be deleted."
    CARD_CHECK_STATE_A_NO_SYSTEM_FILE,         // "... contains no PSO System file."
    CARD_CHECK_STATE_A_LOAD_SEQUENCE,          // waits for the card load sequence to end
    CARD_CHECK_STATE_A_CHARACTER_DATA_CORRUPT, // "The Character Data file in Slot A is corrupted and must be deleted."
    CARD_CHECK_STATE_A_PSO12_CHARACTER_FILE,   // "The Character File is incompatible ... created using PSO 1&2."
    CARD_CHECK_STATE_A_READY,
    CARD_CHECK_STATE_B_NO_CARD,
    CARD_CHECK_STATE_B_UNSUPPORTED_DEVICE,
    CARD_CHECK_STATE_B_INCOMPATIBLE,
    CARD_CHECK_STATE_B_DAMAGED,
    CARD_CHECK_STATE_B_CORRUPT,
    CARD_CHECK_STATE_B_CHARACTER_FILE_CORRUPT,
    CARD_CHECK_STATE_B_NO_CHARACTER_FILE,
    CARD_CHECK_STATE_B_SYSTEM_FILE_CORRUPT,
    CARD_CHECK_STATE_B_NO_SYSTEM_FILE,
    CARD_CHECK_STATE_B_LOAD_SEQUENCE,
    CARD_CHECK_STATE_B_CHARACTER_DATA_CORRUPT,
    CARD_CHECK_STATE_B_PSO12_CHARACTER_FILE,
    CARD_CHECK_STATE_B_READY,
};

#endif

#ifndef PSO_UI_FRONTEND_CARDSAVECHECK_H
#define PSO_UI_FRONTEND_CARDSAVECHECK_H

// Results of the character file checks: check_slot_a_card_save / check_slot_b_card_save (a loaded file on its
// own) and TAdSinglePlyChrSelectGC::compare_save_headers (the file on the card against the game in memory).
enum card_save_check {
    CARD_SAVE_CHECK_NO_DATA = 0,                // no file buffer / no save record
    CARD_SAVE_CHECK_CORRUPT = 1,                // bad checksum, or saved under another serial number
    CARD_SAVE_CHECK_CARD_SAVE_COUNT_AHEAD = 2,  // the card's record was saved more often than the one in memory
    CARD_SAVE_CHECK_CREATION_TIME_MISMATCH = 4, // the records were created at different times
    CARD_SAVE_CHECK_BAD_MAGIC = 5,              // a record without this version's magic ("created using PSO 1&2")
    CARD_SAVE_CHECK_FILE_SAVE_COUNT_MISMATCH = 6,
    CARD_SAVE_CHECK_OK = 7,
};

#endif

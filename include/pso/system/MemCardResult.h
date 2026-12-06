#ifndef PSO_SYSTEM_MEMCARDRESULT_H
#define PSO_SYSTEM_MEMCARDRESULT_H

// The game's own memory card result codes (card_result_code, TAdPlayerLoadGC::get_load_result and the returns of
// the TAdPlayerLoadGC_MemCard.cpp functions); not the SDK's CARD_RESULT_* values. The quoted texts are the slot
// messages of TEXT_GROUP_CHARACTER_CARD_ERRORS that the character select shows while a check stops on the code.
enum memcard_result {
    MEMCARD_RESULT_OK = 0,
    MEMCARD_RESULT_BUSY = -1,
    MEMCARD_RESULT_UNSUPPORTED_DEVICE = -0x7D, // "The device in Slot A is not supported."
    MEMCARD_RESULT_DAMAGED = -0x7F,            // I/O error: "... is damaged and cannot be used."
    MEMCARD_RESULT_FILE_CORRUPT = -0xBF,       // the file has no icon address: "... is corrupted and must be deleted."
    MEMCARD_RESULT_INCOMPATIBLE = -0xDF,       // sector size other than 0x2000: "... is not compatible."
    MEMCARD_RESULT_BAD_HEADER_CRC = -0xE0,     // verify_card_save_header
    MEMCARD_RESULT_READ_ERROR = -0xF9,         // start_memcard_read: CARDReadAsync failed
    MEMCARD_RESULT_NO_FILE = -0xFB,
    // broken or wrong encoding ("corrupt or formatted for another market"); write errors
    MEMCARD_RESULT_CORRUPT = -0xFD,
    MEMCARD_RESULT_NO_CARD = -0xFF,
    MEMCARD_RESULT_BAD_CHANNEL = -0x100, // init_memcard
};

#endif

#ifndef PSO_SYSTEM_SAVE_PSO3_CHARACTER_FILE_H
#define PSO_SYSTEM_SAVE_PSO3_CHARACTER_FILE_H

#include "types.h"
#include <stddef.h>
#include "pso/player/TPlyCharData.h"
#include "pso/ui/city/BankItemRecord.h"
#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/system/save/CharacterFile.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"

// The save record of a PSO3_CHARACTER slot: the CharacterSaveRecord layout with four bank rows.
struct Pso3CharacterSaveRecord {
    Pso3CharacterSaveRecord() {
        ((TAdSinglePlyChrSelectGC *)guild_card)->init_guild_card_tag();
    }

    s32 flags;
    s32 creation_seconds;
    u32 magic;
    s32 play_time;
    s32 card_window_flags;
    u32 save_count;
    u8 account[28];
    u8 user_name[16];
    u8 pad_44[0x444 - 0x44];
    s32 death_count;
    s32 bank_item_count;
    s32 bank_meseta;
    BankItemRecord bank_items[4];
    // Set up by init_guild_card_tag.
    u8 guild_card[144];
    SymbolChatPreset symbol_chat_presets[12];
    ChatShortcut chat_shortcuts[20];
    char short_mail_text[172];
    char info_board_text[172];
    BattleRecord online_battle;
    ChallengeRecord challenge;
    s16 short_list_order[20];
    ChoiceSearchSelections choice_search;
    u8 pad_12B4[0x1374 - 0x12B4];
    BattleRecord split_screen_battle;
    u8 pad_1390[0x358C - 0x1390];
};

LAYOUT_ASSERT(Pso3CharacterSaveRecord_chat_shortcuts, offsetof(Pso3CharacterSaveRecord, chat_shortcuts) == 0x960);
LAYOUT_ASSERT(Pso3CharacterSaveRecord_split_screen_battle,
              offsetof(Pso3CharacterSaveRecord, split_screen_battle) == 0x1374);
LAYOUT_ASSERT(Pso3CharacterSaveRecord_size, sizeof(Pso3CharacterSaveRecord) == 0x358C);

struct Pso3CharacterFileSlot {
    Pso3CharacterFileSlot() {}

    ~Pso3CharacterFileSlot();

    TPlyCharData chardata;
    Pso3CharacterSaveRecord record;
    CharacterCopyStamp copy_stamp;
    u8 pad_39B0[0x39B4 - 0x39B0];
};

// The PSO3_CHARACTER memory card file: seven character slots behind a CRC32.
struct Pso3CharacterFile {
    Pso3CharacterFile() {}

    ~Pso3CharacterFile();
    // The seed of the cipher over the file, kept in its last word.
    s32 get_cipher_seed();

    s32 checksum;
    Pso3CharacterFileSlot slots[7];
    // Laid out as CharacterFile's last members, whose names these are (the compiler's copy shows only that
    // none of them is longer than 16 bytes). load_and_verify_character_save hands the first two to the
    // serial-number and access-key entry.
    char serial_number[16];
    char access_key[16];
    char password[16];
    u32 music_flags[2];
    u32 save_count;
    u8 pad_1942C[0x194AC - 0x1942C];
    // Seeds the cipher over everything before it.
    s32 cipher_seed;
};

LAYOUT_ASSERT(Pso3CharacterFileSlot_record_offset, offsetof(Pso3CharacterFileSlot, record) == 0x41C);
LAYOUT_ASSERT(Pso3CharacterFileSlot_size, sizeof(Pso3CharacterFileSlot) == 0x39B4);
LAYOUT_ASSERT(Pso3CharacterFile_size, sizeof(Pso3CharacterFile) == 0x194B0);

#endif

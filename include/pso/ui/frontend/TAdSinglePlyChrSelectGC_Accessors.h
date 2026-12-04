#ifndef PSO_UI_FRONTEND_TADSINGLEPLYCHRSELECTGC_ACCESSORS_H
#define PSO_UI_FRONTEND_TADSINGLEPLYCHRSELECTGC_ACCESSORS_H

#include "types.h"
#include <stddef.h>
#include "pso/player/TPlyCharData.h"
#include "pso/ui/city/BankItemRecord.h"
#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/system/save/CharacterFile.h"

// The save record of a PSO3_CHARACTER slot: the CharacterSaveRecord layout with four bank rows.
struct Pso3CharacterSaveRecord {
    Pso3CharacterSaveRecord();
    Pso3CharacterSaveRecord &operator=(Pso3CharacterSaveRecord &source);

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
    Pso3CharacterFileSlot();
    ~Pso3CharacterFileSlot();

    TPlyCharData chardata;
    Pso3CharacterSaveRecord record;
    CharacterCopyStamp copy_stamp;
    s32 pad_39B0;
};

struct CardWordBlock {
    u32 a;
    u32 b[32];
};

struct CardWordPair {
    u32 a;
    u32 b;
};

// load_and_verify_character_save hands both strings to the serial-number and access-key entry.
struct CardTailPairs {
    char serial_number[16];
    char access_key[16];
    CardWordPair p4, p5, p6;
};

// The PSO3_CHARACTER memory card file: seven character slots behind a CRC32.
struct Pso3CharacterFile {
    Pso3CharacterFile();
    ~Pso3CharacterFile();
    Pso3CharacterFile &operator=(Pso3CharacterFile &from);
    // The seed of the cipher over the file, kept in its last word.
    s32 get_cipher_seed();

    s32 checksum;
    Pso3CharacterFileSlot slots[7];
    CardTailPairs tail;
    CardWordBlock blk;
    // Seeds the cipher over everything before it.
    s32 cipher_seed;
};

LAYOUT_ASSERT(Pso3CharacterFileSlot_record_offset, offsetof(Pso3CharacterFileSlot, record) == 0x41C);
LAYOUT_ASSERT(Pso3CharacterFileSlot_size, sizeof(Pso3CharacterFileSlot) == 0x39B4);
LAYOUT_ASSERT(Pso3CharacterFile_size, sizeof(Pso3CharacterFile) == 0x194B0);

Pso3CharacterFileSlot *copy_character_file_slot(Pso3CharacterFileSlot *to, Pso3CharacterFileSlot *from);

struct BattleRecordBlock {
    u32 w[7];
};

struct CardAccountBlock {
    u32 w[7];
};

struct CardUserNameBlock {
    u32 w[4];
};

struct CardPaddingBlock {
    u32 w[256];
};

struct GuildCardBlock {
    u32 w[36];
};

struct SymbolChatBlock {
    u32 w[264];
};

struct MailTextBlock {
    u32 w[43];
};

struct ChallengeBlock {
    u32 w[64];
};

struct ListSettingsBlock {
    u32 w[10];
};

struct Pso3SettingsBlock {
    u32 w[48];
};

struct Pso3TailBlock {
    u32 w[2175];
};

struct Pso3SaveRecordView {
    s32 flags, creation_seconds, magic, play_time, card_window_flags, save_count;
    CardAccountBlock account;
    CardUserNameBlock user_name;
    CardPaddingBlock padding;
    s32 death_count, bank_item_count, bank_meseta;
    BankItemRecord items[4];
    GuildCardBlock guild_card;
    SymbolChatBlock symbol_chat_presets;
    ChatShortcut chat_shortcuts[20];
    MailTextBlock short_mail_text;
    MailTextBlock info_board_text;
    BattleRecordBlock online_battle;
    ChallengeBlock challenge;
    ListSettingsBlock short_list_order;
    ListSettingsBlock choice_search;
    Pso3SettingsBlock settings;
    BattleRecordBlock split_screen_battle;
    Pso3TailBlock tail;
};

#endif

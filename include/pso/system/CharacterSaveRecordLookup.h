#ifndef PSO_SYSTEM_CHARACTER_SAVE_RECORD_LOOKUP_H
#define PSO_SYSTEM_CHARACTER_SAVE_RECORD_LOOKUP_H

#include "types.h"
#include <stddef.h>
#include "pso/quest/challenge/ChallengeRecord.h"
#include "pso/ui/city/BankItemRecord.h"
#include "pso/system/ChoiceSearchSelection.h"
#include "pso/system/Difficulty.h"
#include "pso/ui/chat/SymbolChatPreset.h"
#include "pso/ui/chat/ChatShortcut.h"
#include "pso/player/GuildCardEntry.h"

// A character's battle mode results: wins in each place (first to fourth) and battles left early.
// The client keeps the remaining counts and values only to send them on.
struct BattleRecord {
    u16 place_counts[4];
    u16 disconnect_count;
    u16 reserved_counts[3];
    u32 reserved_values[2];
    u8 pad_18[0x1C - 0x18];
};

LAYOUT_ASSERT(BattleRecord_size, sizeof(BattleRecord) == 0x1C);

// A short mail (and the auto-reply, which is one) or an info board text: up to 171 characters and
// a terminator.
enum ShortMailTextSize { SHORT_MAIL_TEXT_SIZE = 172 };

// The parts of a character's save record that are read by name.
struct CharacterSaveRecord {
    CharacterSaveRecord();
    // Whether every row of bank_items is in use.
    s32 is_bank_full();
    // Whether the bank holds an item of the same kind as item.
    s32 find_bank_item(TItemData *item);
    // Puts item in the first free bank row; 0 when the bank is full.
    s32 register_in_free_room_slot(TItemData *item);
    // Fills symbol_chat_presets from symbolchat.dat: six named presets, the rest cleared.
    void load_symbol_chat_data();

    s32 flags;            // set_global_flags / clear_flags / check_flag
    u32 creation_seconds; // when the character was made; tells two records of one slot apart
    u32 magic;            // 0xA205B064 once the slot holds a character
    // Seconds played; update_elapsed_time adds the time since the character was selected.
    s32 play_time;
    s32 saved_options; // saved_option_id; test_saved_option/set_saved_option_bits
    u32 save_count;    // raised before every save; the copy with the higher count is newer
    u8 account[28];    // the account's entry, copied in when the character is created
    u8 user_name[16];
    // The story flags of each difficulty; save_quest_story_flags and load_quest_story_flags copy
    // quest_story_flags_by_difficulty to and from here.
    u8 quest_story_flags[DIFFICULTY_COUNT][0x80];
    s32 death_count;     // raised when a local player dies (enter_death_state)
    s32 bank_item_count; // rows of bank_items in use
    s32 bank_meseta;     // meseta kept in the bank
    BankItemRecord bank_items[200];
    SavedGuildCard guild_card; // the player's own card (set_com_card_window fills it)
    SymbolChatPreset symbol_chat_presets[12];
    ChatShortcut chat_shortcuts[CHAT_SHORTCUT_COUNT];
    char short_mail_text[SHORT_MAIL_TEXT_SIZE]; // the auto-reply text
    char info_board_text[SHORT_MAIL_TEXT_SIZE];
    // Battle results sent with the character data (61/98) and shown in the lobby.
    BattleRecord online_battle;
    // Challenge mode records; the 6x7C packet carries a copy.
    ChallengeRecord challenge;
    s16 short_list_order[20]; // filled by init_default_short_list_order
    // Choice search settings, sent in C2/C3 and with the character data.
    ChoiceSearchSelections choice_search;
    s32 quest_counters[16]; // the quest counter opcodes (write_counter, read_counter) read and write these
    // Split-screen battles finished in each place (first to fourth), and battles left early.
    BattleRecord split_screen_battle;
};

LAYOUT_ASSERT(CharacterSaveRecord_online_battle, offsetof(CharacterSaveRecord, online_battle) == 0x21A8);
LAYOUT_ASSERT(CharacterSaveRecord_challenge, offsetof(CharacterSaveRecord, challenge) == 0x21C4);
LAYOUT_ASSERT(CharacterSaveRecord_choice_search, offsetof(CharacterSaveRecord, choice_search) == 0x22EC);
LAYOUT_ASSERT(CharacterSaveRecord_quest_counters, offsetof(CharacterSaveRecord, quest_counters) == 0x2314);
LAYOUT_ASSERT(CharacterSaveRecord_symbol_chat_presets, offsetof(CharacterSaveRecord, symbol_chat_presets) == 0x15A0);
LAYOUT_ASSERT(CharacterSaveRecord_chat_shortcuts, offsetof(CharacterSaveRecord, chat_shortcuts) == 0x19C0);
LAYOUT_ASSERT(CharacterSaveRecord_split_screen_battle, offsetof(CharacterSaveRecord, split_screen_battle) == 0x2354);
LAYOUT_ASSERT(CharacterSaveRecord_size, sizeof(CharacterSaveRecord) == 0x2370);

// Marks record as holding a character and empties its bank; 0 for a NULL record.
s32 init_char_slot_record(CharacterSaveRecord *record);

// In split screen the record of player `client` (0xFFFF: the first player), otherwise the active
// character's record.
CharacterSaveRecord *get_character_save_record(u32 client);

// The decoded challenge rank title of the record get_character_save_record(0xFFFF) returns, in a
// shared buffer.
char *get_active_challenge_title();

#endif

#pragma defer_codegen off
#include "pso/ui/frontend/TAdEnterSerialAccessGC.h"
#include "pso/item/item_create.h"
#include "pso/system/ControllerInputState.h"
#define PSO_SDK_COMPACT_MATH
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/system/save/CardFileInfo.h"
#include <string.h>
#include <dolphin/os/OSThread.h>
#include <dolphin/card.h>
#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/ui/city/TCheckRoomSequence.h"
#include "pso/ui/frontend/CharacterSelectionRequest.h"
#include "pso/system/save/CardSaveFile.h"
#include "pso/system/save/CharacterFile.h"
#include "pso/player/PlayerCharacterRecord.h"
#include "pso/player/TPlyCharData.h"
#include "types.h"
#include "pso/system/ControllerInput.h"
#include <ginja/gjSystem.h>
#include "pso/ui/window/DeferredPackets.h"
#include "pso/ui/window/TWindowShortListCtrl.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/technique/TTecCtrl.h"
#include "pso/system/PadRumble.h"
#include "pso/system/date.h"
#include "pso/system/main_loop.h"
#include "pso/system/memory.h"
#include "pso/system/save/TCheckMemoryCard.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/player/GuildCardSaveData.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"
#include "pso/system/task/TMainTask.h"
#include "pso/network/client_id.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/network/TProtocol.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/chat/TWindowSubSymbolChat.h"
#include "pso/ui/chat/SymbolChatPreset.h"
#include "pso/quest/challenge/ChallengeTaskQuery.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/TLanguage.h"
#include "pso/ui/Language.h"
#include "pso/map/FloorArea.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/system/ControllerInput.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/network/NetworkConnect.h"
#include "pso/player/PlayerSlots.h"
#include "pso/system/GameModeQueries.h"
#include "pso/player/StartingInventory.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_Accessors.h"
#include "pso/ui/chat/ChatShortcuts.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/charcreate/TCharaMaking.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/system/SubtractiveRng.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/ui/window/TWindowKeyBoardHard.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/frontend/CardLoadSequenceState.h"
#include "pso/ui/frontend/CardFileAccess.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/system/TextGroup.h"

s32 is_card_flag_set(s32 client_id) {
    return test_card_flag(client_id, 1);
}

void draw_ginja_box_tree(NJS_OBJECT *node) {
    u32 flags;
    NJS_OBJECT *child;
    do {
        flags = node->evalflags;
        push_matrix();
        if (!(flags & 1)) {
            post_translate_matrix(node->pos);
        }
        if (!(flags & 2)) {
            rotate_matrix_by_node_angles(node->ang, flags & 0x20);
        }
        if (!(flags & 4)) {
            scale_current_matrix(node->scl);
        }
        if (!(flags & 0x100000)) {
            end_effect_render();
        } else {
            begin_effect_render();
        }
        if (!(flags & 8)) {
            draw_ginja_model(node->model);
        }
        if (!(flags & 0x10)) {
            child = node->child;
            if (child != NULL) {
                draw_ginja_box_tree(child);
            }
        }
        pop_matrix();
        node = node->sibling;
    } while (node != NULL);
}

void delete_character_save_file(void) {
    s32 r;
    if (TAdPlayerLoadGC::probe_and_check_card(0) != 0) {
        r = TAdPlayerLoadGC::find_card_file(0, pso_character_card_filename.filename);
        if (r == MEMCARD_RESULT_OK || (u32)r == (u32)MEMCARD_RESULT_FILE_CORRUPT) {
            TAdPlayerLoadGC::delete_memcard_file(0, pso_character_card_filename.filename);
        }
    }
}

void delete_guild_card_save_file(void) {
    s32 r;
    if (TAdPlayerLoadGC::probe_and_check_card(0) != 0) {
        r = TAdPlayerLoadGC::find_card_file(0, pso_guildcard_card_filename.filename);
        if (r == MEMCARD_RESULT_OK || (u32)r == (u32)MEMCARD_RESULT_FILE_CORRUPT) {
            TAdPlayerLoadGC::delete_memcard_file(0, pso_guildcard_card_filename.filename);
        }
    }
}

void TAdSinglePlyChrSelectGC::try_load_system_file() {
    s32 r;
    if (TAdPlayerLoadGC::probe_and_check_card(0) != 0) {
        r = TAdPlayerLoadGC::find_card_file(0, pso_system_card_filename);
        if (r == MEMCARD_RESULT_OK || (u32)r == (u32)MEMCARD_RESULT_FILE_CORRUPT) {
            TAdPlayerLoadGC::delete_memcard_file(0, pso_system_card_filename);
        }
    }
}

void decrypt_character_save(Pso3CharacterFile *save_data) {
    Pso3CharacterFile *plain;
    Pso3CharacterFile *unshuffled;
    plain = new Pso3CharacterFile;
    unshuffled = new Pso3CharacterFile;
    *plain = *save_data;
    chr_select_rng_state.set_seed(chr_select_serial_seeds[1]);
    chr_select_rng_state.make_shuffle();
    chr_select_rng_state.unshuffle((const u8 *)plain, (u8 *)unshuffled, (u32)(0x194B0));
    *save_data = *unshuffled;
    delete unshuffled;
    delete plain;
    chr_select_rng_state.set_seed(chr_select_serial_seeds[0]);
    chr_select_rng_state.apply_rng_cipher(save_data, 0x194B0);
    chr_select_rng_state.set_seed(save_data->get_cipher_seed());
    chr_select_rng_state.xor_buffer(save_data, 0x194AC);
}

s32 load_and_verify_character_save(char *serial_number, char *access_key) {
    s32 sum;
    u8 *buf;
    s32 res;
    Pso3CharacterFile *data;
    s32 saved;
    buf = (u8 *)alloc(0x214B0);
    res = TAdPlayerLoadGC::find_card_file(0, memory_card_character_dir_name);
    if (res == 0) {
        memcard_access_active = 1;
        TAdSinglePlyChrSelectGC::set_card_disk_id(0);
        res = read_card_file(0, memory_card_character_dir_name, buf);
        TAdSinglePlyChrSelectGC::wait_for_card_load(0);
        TAdSinglePlyChrSelectGC::copy_name(0);
    }
    if (res != 0) {
        memcard_access_active = 0;
        safe_free(buf);
        return (u8)(0);
    }
    if (TAdSinglePlyChrSelectGC::load_system_file(0, &sum) == 0) {
        memcard_access_active = 0;
        safe_free(buf);
        return (u8)(0);
    }
    memcard_access_active = 0;
    chr_select_serial_seeds[0] = chr_select_serial_seeds[1] = sum;
    data = (Pso3CharacterFile *)alloc(sizeof(Pso3CharacterFile));
    memcpy(data, buf + sizeof(CardSaveHeader), sizeof(Pso3CharacterFile));
    decrypt_character_save(data);
    saved = data->checksum;
    data->checksum = 0;
    res = calc_crc32_bitwise((u8 *)data, sizeof(Pso3CharacterFile));
    strncpy(serial_number, data->tail.serial_number, sizeof(data->tail.serial_number));
    strncpy(access_key, data->tail.access_key, sizeof(data->tail.access_key));
    safe_free(data);
    safe_free(buf);
    return (u8)(saved == res);
}

s32 TAdSinglePlyChrSelectGC::wait_for_card_load(s32 chan) {
    while (poll_memcard_result(chan) != 0) {
        if (TAdPlayerLoadGC::probe_card_slot(chan) != 1) {
            return 0;
        }
        TAdSinglePlyChrSelectGC::render_frame();
        render_tick();
    }
    return 1;
}

CharacterFile *card_character_save_buffer;
CharacterFile *secondary_card_character_save_buffer;
TPlyCharData *selected_character_data;
CharacterSaveRecord *active_character_save_record;
GuildCardSaveData *guild_card_save_payload;
SystemSaveData *system_save_payload;
SystemSaveData *secondary_card_system_save_payload;
s32 TAdSinglePlyChrSelectGC::selection_index;
card_load_sequence_state_id card_load_sequence_state;
s32 character_save_card_slot;
s32 card_load_channel;
s32 character_save_file_block_count;
s32 guild_card_save_file_block_count;
s32 system_save_card_channel;
s32 system_save_file_block_count;
u8 *character_save_file_buffer;
u8 *guild_card_save_file_buffer;
u8 *system_save_file_buffer;
s32 chr_select_scene_state;
s32 chr_select_game_mode;
s32 card_load_followup_pending;
s32 chr_select_save_slot;
char chr_select_game_name_buffer[4];
CharacterCardMetadata pso_character_card_filename = {
    "PSO_CHARACTER",
    "CHARACTER_FILE",
    0,
    { 0x35, 0x04, 0x08, 0x1A, 0x0A, 0x07, 'T', 'T', 'T', 'U' },
};
char pso_system_card_filename[32] = "PSO_SYSTEM";
char memory_card_system_dir_name[32] = "PSO3_SYSTEM";
char memory_card_character_dir_name[32] = "PSO3_CHARACTER";
EpisodeCardMetadata episode_i_and_ii_card_filename = {
    "EPISODE I & II",
    "SYSTEM_FILE",
    0,
    { 0x35, 0x04, 0x08, 0x1A, 0x0A, 0x07, 'U', 'T', 'T', 'T' },
};
GuildCardFile pso_guildcard_card_filename = {
    "PSO_GUILDCARD", "GUILDCARD_FILE", 0, "PSO______000", "PSOV2/DOWNLOAD", 0,
};
u8 quest_memcard_key[16] = {
    0x35, 0x04, 0x08, 0x1A, 0x0A, 0x07, 'V', 'T', 'T', 'T',
};
const char memcard_default_banner[4] = "\xF0\x04";
const char memcard_default_icon[4] = "\x04";

CardSlotSummary card_slot_summary;
CharacterBufferTable chr_select_buffer_ptr_table;
CharacterSelectionRequest chr_select_request_buffer;
SubtractiveRng chr_select_rng_state;

CharSelectDate char_select_date_stamp;
s32 chr_select_serial_seeds[2];
s32 lbl_80513918[2];

extern "C" {

// Save-message window position and size (the same rect as TSaveChCr's message window).
static const NJS_POINT2 chr_select_save_message_window_pos = { 46.0f, 131.0f };
static const NJS_POINT2 chr_select_save_message_window_size = { 548.0f, 220.0f };
// Game code written over the memory card disk ID.
static const char card_disk_game_code[] = "GPSE";
}

void TAdSinglePlyChrSelectGC::copy_name(s32 chan) {
    if (chan >= 0) {
        // The character screen replaces the game code in the active disk ID.
        DVDDiskID *disk_id = const_cast<DVDDiskID *>(CARDGetDiskID(chan));
        if (disk_id != NULL) {
            strncpy(disk_id->gameName, chr_select_game_name_buffer, sizeof(disk_id->gameName));
        }
    }
}

void TAdSinglePlyChrSelectGC::set_card_disk_id(s32 chan) {
    if (chan >= 0) {
        // The character screen replaces the game code in the active disk ID.
        DVDDiskID *disk_id = const_cast<DVDDiskID *>(CARDGetDiskID(chan));
        if (disk_id != NULL) {
            strncpy(disk_id->gameName, card_disk_game_code, sizeof(disk_id->gameName));
        }
    }
}

s32 TAdSinglePlyChrSelectGC::load_system_file(s32 chan, s32 *out_value) {
    s32 ok;
    u8 *buf;
    u32 sum;
    s32 v;
    u32 r;
    SystemSaveData *h;
    if (poll_memcard_result(chan) != 0) {
        return 0;
    }
    if (TAdPlayerLoadGC::find_card_file(chan, memory_card_system_dir_name) != MEMCARD_RESULT_OK) {
        return 0;
    }
    memcard_access_active = 1;
    TAdSinglePlyChrSelectGC::set_card_disk_id(chan);
    ok = 0;
    buf = (u8 *)alloc(0x6000);
    if (read_card_file(chan, memory_card_system_dir_name, buf) == 0 &&
        TAdSinglePlyChrSelectGC::wait_for_card_load(chan) == 1) {
        h = (SystemSaveData *)(buf + sizeof(CardSaveHeader));
        v = h->serial_seed;
        ok = 1;
        *out_value = v;
        sum = h->checksum;
        h->checksum = 0;
        r = calc_crc32_bitwise((u8 *)h, 300U);
        if (r != sum) {
            ok = 0;
        }
    }
    safe_free(buf);
    TAdSinglePlyChrSelectGC::copy_name(chan);
    memcard_access_active = 0;
    return ok;
}

s32 CharacterSaveRecord::init_char_slot_record() {
    s32 i;
    if (this == NULL) {
        return 0;
    }
    magic = 0xA205B064;
    bank_item_count = 0;
    bank_meseta = 0;
    for (i = 0; i < ARRAY_COUNT(bank_items); i++) {
        bank_items[i].init();
    }
    return 1;
}

void TPlyInventory::unequip_units() {
    s32 i;
    s32 n;
    TPlyInventoryItem *e;
    n = get_item_count();
    for (i = 0; i < n; i++) {
        e = get_item(i);
        if (e->m_data.is_unit()) {
            e->clear_equipped();
        }
    }
}

s32 CharacterSaveRecord::is_bank_full() {
    return (u8)(bank_item_count >= 200);
}

s32 CharacterSaveRecord::find_bank_item(TItemData *item) {
    BankItemRecord *entry;
    s32 i;

    entry = bank_items;
    i = 0;
    do {
        if (!entry->is_empty() && item_identity_matches((u8 *)item, (u8 *)entry->item.data1.data_u8)) {
            return 1;
        }
        i++;
        entry++;
    } while (i < ARRAY_COUNT(bank_items));
    return 0;
}

s32 CharacterSaveRecord::register_in_free_room_slot(TItemData *item) {
    BankItemRecord *entry;
    s32 i;

    i = 0;
    entry = bank_items;
    do {
        if (entry->is_empty()) {
            TCheckRoomSequence::copy_item_to_bank_entry(entry, item);
            bank_item_count++;
            return 1;
        }
        i++;
        entry++;
    } while (i < ARRAY_COUNT(bank_items));
    return 0;
}

s32 TAdSinglePlyChrSelectGC::is_ready() {
    if (get_game_play_mode() == GAME_PLAY_MODE_NORMAL) {
        return 1;
    }
    if (is_challenge_quest_active()) {
        return 0;
    }
    return (u32)__cntlzw(is_game_quest_active()) >> 5;
}

u16 TAdSinglePlyChrSelectGC::get_split_fourth_place_count(int client) {
    CharacterSaveRecord *character_save_record;

    character_save_record = get_character_save_record((u16)client);
    if (character_save_record != NULL) {
        return character_save_record->split_screen_battle.place_counts[3];
    }
    return 0U;
}

u16 TAdSinglePlyChrSelectGC::get_split_third_place_count(int client) {
    CharacterSaveRecord *character_save_record;

    character_save_record = get_character_save_record((u16)client);
    if (character_save_record != NULL) {
        return character_save_record->split_screen_battle.place_counts[2];
    }
    return 0U;
}

u16 TAdSinglePlyChrSelectGC::get_split_second_place_count(int client) {
    CharacterSaveRecord *character_save_record;

    character_save_record = get_character_save_record((u16)client);
    if (character_save_record != NULL) {
        return character_save_record->split_screen_battle.place_counts[1];
    }
    return 0U;
}

u16 TAdSinglePlyChrSelectGC::get_split_first_place_count(int client) {
    CharacterSaveRecord *character_save_record;

    character_save_record = get_character_save_record((u16)client);
    if (character_save_record != NULL) {
        return character_save_record->split_screen_battle.place_counts[0];
    }
    return 0U;
}

u16 TAdSinglePlyChrSelectGC::get_online_disconnect_count(int client) {
    CharacterSaveRecord *character_save_record;

    character_save_record = get_character_save_record((u16)client);
    if (character_save_record != NULL) {
        return character_save_record->online_battle.disconnect_count;
    }
    return 0U;
}

u16 TAdSinglePlyChrSelectGC::get_online_fourth_place_count(int client) {
    CharacterSaveRecord *character_save_record;

    character_save_record = get_character_save_record((u16)client);
    if (character_save_record != NULL) {
        return character_save_record->online_battle.place_counts[3];
    }
    return 0U;
}

u16 TAdSinglePlyChrSelectGC::get_online_third_place_count(int client) {
    CharacterSaveRecord *character_save_record;

    character_save_record = get_character_save_record((u16)client);
    if (character_save_record != NULL) {
        return character_save_record->online_battle.place_counts[2];
    }
    return 0U;
}

u16 TAdSinglePlyChrSelectGC::get_online_second_place_count(int client) {
    CharacterSaveRecord *character_save_record;

    character_save_record = get_character_save_record((u16)client);
    if (character_save_record != NULL) {
        return character_save_record->online_battle.place_counts[1];
    }
    return 0U;
}

u16 TAdSinglePlyChrSelectGC::get_online_first_place_count(int client) {
    CharacterSaveRecord *character_save_record;

    character_save_record = get_character_save_record((u16)client);
    if (character_save_record != NULL) {
        return character_save_record->online_battle.place_counts[0];
    }
    return 0U;
}

s32 TPlyInventory::append_item(TItemData *item) {
    u8 n = m_num_items;

    if (n < 30) {
        clear_item(n);
        memcpy(get_item_data(n), item, sizeof(TItemData));
        m_num_items += 1;
        return 1;
    }
    return 0;
}

s32 TAdSinglePlyChrSelectGC::load_player_by_slot(s32 chan) {
    s32 card_file;
    card_file = -1;
    card_load_channel = chan;
    if ((chan >= 0) && (chan <= 7)) {
        card_file = TAdPlayerLoadGC::find_card_file(chan, (const char *)&pso_guildcard_card_filename);
        if (card_file == 0) {
            TAdSinglePlyChrSelectGC::set_quest_download_server(card_load_channel);
            memcard_access_active = 1;
            card_file = read_card_file(card_load_channel, (const char *)&pso_guildcard_card_filename,
                                       guild_card_save_file_buffer);
        }
    }
    return card_file;
}

s32 TAdSinglePlyChrSelectGC::verify_system_file() {
    SystemSaveData *buffer;
    s32 equal;
    equal = 0;
    buffer = new SystemSaveData;
    if (buffer == NULL) {
        return 0;
    }
    if (TAdPlayerLoadGC::find_card_file(system_save_card_channel, pso_system_card_filename) == MEMCARD_RESULT_OK) {
        memcard_access_active = 1;
        read_card_file(system_save_card_channel, pso_system_card_filename, system_save_file_buffer);
        stop_pad_rumble();
        for (;;) {
            if (poll_memcard_result(system_save_card_channel) == 0) {
                break;
            }
            TAdSinglePlyChrSelectGC::render_frame();
            render_tick();
        }
        memcard_access_active = 0;
        memcpy(buffer, system_save_file_buffer + sizeof(CardSaveHeader), sizeof(SystemSaveData));
        equal = buffer->fields_equal(system_save_payload);
    }
    delete buffer;
    return equal;
}

s32 TAdSinglePlyChrSelectGC::load_save_from_card() {
    u8 *buf;
    s32 size;
    CharacterFile *p;
    s32 g;
    if (TAdPlayerLoadGC::find_card_file(character_save_card_slot, pso_character_card_filename.filename) ==
        MEMCARD_RESULT_OK) {
        size = character_save_file_block_count << 13;
        buf = (u8 *)alloc(size);
        if (buf == NULL) {
            return 0;
        }
        memset(buf, 0, size);
        while (start_memcard_read(character_save_card_slot, pso_character_card_filename.filename, buf,
                                  character_save_file_block_count) != 0) {
            if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                xfree(buf);
                return 0;
            }
        }
        while (poll_memcard_result(character_save_card_slot) != 0) {
            if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                safe_free(buf);
                return 0;
            }
        }
        g = TAdEnterSerialAccessGC::get_serial_seed();
        chr_select_serial_seeds[0] = chr_select_serial_seeds[1] = g;
        p = new CharacterFile;
        if (p == NULL) {
            safe_free(buf);
            return 0;
        }
        memset(p, 0, sizeof(*p));
        memcpy(p, buf + sizeof(CardSaveHeader), sizeof(CharacterFile));
        TAdSinglePlyChrSelectGC::decrypt_char_data(p);
        if (card_character_save_buffer->save_count != p->save_count) {
            delete p;
            safe_free(buf);
            return 0;
        }
        delete p;
        safe_free(buf);
        return 1;
    }
    return 0;
}

CharacterFile::~CharacterFile() {}

CharacterFileSlot::~CharacterFileSlot() {}

CharacterFile::CharacterFile() {}

CharacterFileSlot::CharacterFileSlot() {}

CharacterSaveRecord::CharacterSaveRecord() {
    ((TAdSinglePlyChrSelectGC *)guild_card)->init_guild_card_tag();
}

s32 SystemSaveData::fields_equal(SystemSaveData *other) {
    return (u32)__cntlzw(other->serial_seed - serial_seed) >> 5;
}

s32 TAdSinglePlyChrSelectGC::verify_card_player_data() {
    SystemSaveData *buf;
    s32 ret;
    u32 sum;
    u32 r;
    ret = 0;
    buf = new SystemSaveData;
    if (buf == NULL) {
        return -3;
    }
    if (TAdPlayerLoadGC::find_card_file(system_save_card_channel, pso_system_card_filename) == MEMCARD_RESULT_OK) {
        memcard_access_active = 1;
        read_card_file(system_save_card_channel, pso_system_card_filename, system_save_file_buffer);
        stop_pad_rumble();
        for (;;) {
            if (poll_memcard_result(system_save_card_channel) == 0)
                break;
            TAdSinglePlyChrSelectGC::render_frame();
            render_tick();
        }
        memcard_access_active = 0;
        memcpy(buf, system_save_file_buffer + sizeof(CardSaveHeader), sizeof(SystemSaveData));
        sum = buf->checksum;
        if (buf->fields_equal(system_save_payload) == 0) {
            ret = -1;
        }
        buf->checksum = 0;
        r = calc_crc32_bitwise((u8 *)buf, sizeof(SystemSaveData));
        if (r != sum) {
            ret = -2;
        }
    }
    delete buf;
    return ret;
}

s32 TAdSinglePlyChrSelectGC::poll_memcard_status() {
    return verify_system_file();
}

s32 CharacterFile::has_valid_slot() {
    s32 i;
    if (this != NULL) {
        for (i = 0; i < ARRAY_COUNT(slots); i++) {
            u32 m = slots[i].record.magic;
            if (m != 0 && m != 0xA205B064) {
                return 1;
            }
        }
    }
    return 0;
}

void load_tables(int a0) {
    TAdSinglePlyChrSelectGC::selection_index = a0;
    memcpy(selected_character_data, card_character_save_buffer->get_selected_slot(), sizeof(*selected_character_data));
    memcpy(active_character_save_record, card_character_save_buffer->get_selected_record(),
           sizeof(*active_character_save_record));
    game_state_load();
}

void TAdSinglePlyChrSelectGC::free_char_data_slots(CharacterBufferTable *table) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(table->char_data); i++) {
        if (table->char_data[i] != NULL) {
            delete table->char_data[i];
        }
        if (table->records[i] != NULL) {
            delete table->records[i];
        }
        table->char_data[i] = NULL;
        table->records[i] = NULL;
    }
}

void TAdSinglePlyChrSelectGC::alloc_char_records(CharacterBufferTable *table) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(table->char_data); i++) {
        table->char_data[i] = new TPlyCharData;
        table->records[i] = new CharacterSaveRecord;
        memset(table->char_data[i], 0, sizeof(TPlyCharData));
        memset(table->records[i], 0, sizeof(CharacterSaveRecord));
    }
}

void CharacterFile::set_cipher_seed(s32 value) {
    cipher_seed = value;
}

s32 CharacterFile::get_cipher_seed() {
    return cipher_seed;
}

void CharacterFile::set_checksum(s32 value) {
    checksum = value;
}

s32 CharacterFile::get_checksum() {
    return checksum;
}

s32 CharacterFile::is_entry_valid(int i) {
    if (i >= ARRAY_COUNT(slots))
        return 0;
    return slots[i].record.creation_seconds ? 1 : 0;
}

CharacterFileSlot *CharacterFile::get_selected_slot() {
    return &slots[TAdSinglePlyChrSelectGC::get_selection()];
}

CharacterSaveRecord *CharacterFile::get_selected_record() {
    return &slots[TAdSinglePlyChrSelectGC::get_selection()].record;
}

void TAdSinglePlyChrSelectGC::render_frame() {
    if (camera_ctrl_instance != NULL) {
        main_task.begin_frame();
        if (is_split_screen()) {
            TCameraCtrl::set_mode(0);
            forward_clear_split_screen_fog();
            if (camera_ctrl_instance != NULL) {
                camera_ctrl_instance->run_task();
            }
            TCameraCtrl::set_split_viewport(1, 0);
            main_task.render();
            TCameraCtrl::set_mode(CAMERA_VIEW_FULL_SCREEN);
            TCameraCtrl::set_fullscreen_viewport();
        } else {
            update_controller_input();
            main_task.run_tl_camera_tasks();
            main_task.render();
        }
        main_task.render_screen_overlay();
    }
}

s32 TAdSinglePlyChrSelectGC::forward_to_global_instance(TItemData *item) {
    if (selected_character_data != NULL) {
        selected_character_data->m_inventory.append_item(item);
        return 1;
    }
    return 0;
}

s32 save_active_character_to_card(void) {
    CharacterFile *file;
    s32 cw;
    s32 ret;
    u32 obj;
    u8 *buf;
    if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME || TLobby::connection_lost == 1 || !is_technique_ready()) {
        return 0xFFFF0000;
    }
    stop_pad_rumble();
    ret = 0xFFFF0000;
    if (selected_character_data != NULL && active_character_save_record != NULL && card_character_save_buffer != NULL) {
        character_save_card_slot = (s8)TAdSinglePlyChrSelectGC::get_chr_select_state();
        if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
            TLobby::disconnect_protocol();
            return 0xFFFF0000;
        }
        while (poll_memcard_result(character_save_card_slot) != 0) {
            if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                TLobby::disconnect_protocol();
                return 0xFFFF0000;
            }
            TAdSinglePlyChrSelectGC::render_frame();
            render_tick();
        }
        if ((obj = TAdPlayerLoadGC::find_card_file(character_save_card_slot,
                                                   (const char *)&pso_character_card_filename)) != 0) {
            TLobby::disconnect_protocol();
            return obj;
        }
        obj = character_save_file_block_count << 13;
        buf = (u8 *)alloc(obj);
        memset(buf, 0, obj);
        while (start_memcard_read(character_save_card_slot, pso_character_card_filename.filename, buf,
                                  character_save_file_block_count) != 0) {
            if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                if (buf != 0) {
                    safe_free(buf);
                }
                TLobby::disconnect_protocol();
                return 0xFFFF0000;
            }
            TAdSinglePlyChrSelectGC::render_frame();
            render_tick();
        }
        while (poll_memcard_result(character_save_card_slot) != 0) {
            if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                if (buf != 0) {
                    safe_free(buf);
                }
                TLobby::disconnect_protocol();
                return 0xFFFF0000;
            }
            TAdSinglePlyChrSelectGC::render_frame();
            render_tick();
        }
        chr_select_serial_seeds[0] = chr_select_serial_seeds[1] = TAdEnterSerialAccessGC::get_serial_seed();
        file = new CharacterFile;
        memset(file, 0, sizeof(*file));
        memcpy(file, buf + sizeof(CardSaveHeader), sizeof(CharacterFile));
        TAdSinglePlyChrSelectGC::decrypt_char_data(file);
        ret = TAdSinglePlyChrSelectGC::compare_save_headers(file->get_selected_record(),
                                                            get_character_save_record(0xFFFF), file,
                                                            TAdSinglePlyChrSelectGC::get_instance());
        if (ret != CARD_SAVE_CHECK_OK) {
            if (buf != 0) {
                safe_free(buf);
            }
            if (file != NULL) {
                delete file;
            }
            TLobby::disconnect_protocol();
            return ret;
        }
        memcpy(card_character_save_buffer->get_selected_slot(), file->get_selected_slot(), 1052);
        if (buf != 0) {
            safe_free(buf);
        }
        if (file != NULL) {
            delete file;
        }
        if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE &&
            (ret = poll_memcard_result(character_save_card_slot)) == 0) {
            TAdSinglePlyChrSelectGC::update_play_time();
            TAdSinglePlyChrSelectGC::set_global_flags(1);
            memcpy(card_character_save_buffer->get_selected_record(), active_character_save_record,
                   sizeof(*active_character_save_record));
            chr_select_serial_seeds[0] = chr_select_serial_seeds[1] = TAdEnterSerialAccessGC::get_serial_seed();
            TAdSinglePlyChrSelectGC::encrypt_save_data(card_character_save_buffer);
            TAdSinglePlyChrSelectGC::save_character_file(1);
            while (start_character_file_write() != 0) {
                TAdSinglePlyChrSelectGC::run_save_load_sequence();
                if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                    TLobby::disconnect_protocol();
                    return 0xFFFF0000;
                }
                TAdSinglePlyChrSelectGC::render_frame();
                render_tick();
            }
            card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_CHARACTER_WRITE;
            while (get_card_load_sequence_state() != CARD_LOAD_SEQUENCE_IDLE) {
                TAdSinglePlyChrSelectGC::run_save_load_sequence();
                if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                    TLobby::disconnect_protocol();
                    return 0xFFFF0000;
                }
                TAdSinglePlyChrSelectGC::render_frame();
                render_tick();
            }
            return 7;
        }
    }
    return ret;
}

s32 TAdSinglePlyChrSelectGC::load_character_from_card() {
    CharacterFile *file;
    s32 cw;
    s32 ret;
    u32 obj;
    u8 *buf;
    if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME || TLobby::connection_lost == 1 || is_technique_ready() ||
        is_challenge_task_running() == 1 || TAdSinglePlyChrSelectGC::get_game_mode() == 0) {
        return 0xFFFF0000;
    }
    stop_pad_rumble();
    ret = 0xFFFF0000;
    if (selected_character_data != NULL && active_character_save_record != NULL && card_character_save_buffer != NULL) {
        character_save_card_slot = (s8)TAdSinglePlyChrSelectGC::get_chr_select_state();
        if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
            if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                TLobby::disconnect_protocol();
            }
            return 0xFFFF0000;
        }
        while (poll_memcard_result(character_save_card_slot) != 0) {
            if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                    TLobby::disconnect_protocol();
                }
                return 0xFFFF0000;
            }
            TAdSinglePlyChrSelectGC::render_frame();
            render_tick();
        }
        if ((obj = TAdPlayerLoadGC::find_card_file(character_save_card_slot,
                                                   (const char *)&pso_character_card_filename)) != 0) {
            if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                TLobby::disconnect_protocol();
            }
            return obj;
        }
        obj = character_save_file_block_count << 13;
        buf = (u8 *)alloc(obj);
        memset(buf, 0, obj);
        while (start_memcard_read(character_save_card_slot, pso_character_card_filename.filename, buf,
                                  character_save_file_block_count) != 0) {
            if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                if (buf != 0) {
                    safe_free(buf);
                }
                if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                    TLobby::disconnect_protocol();
                }
                return 0xFFFF0000;
            }
            TAdSinglePlyChrSelectGC::render_frame();
            render_tick();
        }
        while (poll_memcard_result(character_save_card_slot) != 0) {
            if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                if (buf != 0) {
                    safe_free(buf);
                }
                if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                    TLobby::disconnect_protocol();
                }
                return 0xFFFF0000;
            }
            TAdSinglePlyChrSelectGC::render_frame();
            render_tick();
        }
        chr_select_serial_seeds[0] = chr_select_serial_seeds[1] = TAdEnterSerialAccessGC::get_serial_seed();
        file = new CharacterFile;
        memset(file, 0, sizeof(*file));
        memcpy(file, buf + sizeof(CardSaveHeader), sizeof(CharacterFile));
        TAdSinglePlyChrSelectGC::decrypt_char_data(file);
        ret = TAdSinglePlyChrSelectGC::compare_save_headers(file->get_selected_record(),
                                                            get_character_save_record(0xFFFF), file,
                                                            TAdSinglePlyChrSelectGC::get_instance());
        if (ret != CARD_SAVE_CHECK_OK) {
            if (buf != 0) {
                safe_free(buf);
            }
            if (file != NULL) {
                delete file;
            }
            if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                TLobby::disconnect_protocol();
            }
            return ret;
        }
        if (active_character_save_record->save_count != file->get_selected_record()->save_count) {
            if (buf != 0) {
                safe_free(buf);
            }
            if (file != NULL) {
                delete file;
            }
            if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                TLobby::disconnect_protocol();
            }
            return 2;
        }
        if (buf != 0) {
            safe_free(buf);
        }
        if (file != NULL) {
            delete file;
        }
        if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE &&
            (ret = poll_memcard_result(character_save_card_slot)) == 0) {
            char_select_check_stub();
            TAdSinglePlyChrSelectGC::update_play_time();
            TAdSinglePlyChrSelectGC::set_global_flags(1);
            memcpy(card_character_save_buffer->get_selected_slot(), selected_character_data,
                   sizeof(*selected_character_data));
            memcpy(card_character_save_buffer->get_selected_record(), active_character_save_record,
                   sizeof(*active_character_save_record));
            *(s32 *)((s8 *)(card_character_save_buffer->get_selected_slot()) + 0x36C) = 0;
            chr_select_serial_seeds[0] = chr_select_serial_seeds[1] = TAdEnterSerialAccessGC::get_serial_seed();
            TAdSinglePlyChrSelectGC::encrypt_save_data(card_character_save_buffer);
            TAdSinglePlyChrSelectGC::save_character_file(1);
            ret = start_character_file_write();
            if (ret == 0) {
                card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_CHARACTER_WRITE;
            }
            for (;;) {
                TAdSinglePlyChrSelectGC::run_save_load_sequence();
                if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                    if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                        TLobby::disconnect_protocol();
                    }
                    return 0xFFFF0000;
                }
                TAdSinglePlyChrSelectGC::run_save_load_sequence();
                if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
                    break;
                }
                TAdSinglePlyChrSelectGC::render_frame();
                render_tick();
            }
        }
    }
    return ret;
}

s32 TAdSinglePlyChrSelectGC::all_players_loaded() {
    s32 i;
    u32 v;
    if (card_character_save_buffer != 0) {
        for (i = 0; i < ARRAY_COUNT(card_character_save_buffer->slots); i++) {
            v = card_character_save_buffer->slots[i].record.magic;
            if (v != 0 && v + 0x5DFB0000 != 0xB064)
                return 0;
        }
    }
    return 1;
}

void TAdSinglePlyChrSelectGC::refresh_char_slots() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(card_character_save_buffer->slots); i++) {
        if (card_character_save_buffer->slots[i].record.magic == 0xA205B064) {
            if (card_character_save_buffer->slots[i].copy_stamp.copied == 0) {
                init_fresh_character_slot(i);
            } else {
                card_character_save_buffer->slots[i].record.init_char_slot_record();
            }
        }
    }
}

void init_fresh_character_slot(s32 slot) {
    init_new_character_data(&card_character_save_buffer->slots[slot].chardata);
    card_character_save_buffer->slots[slot].record.init_char_slot_record();
}

card_save_check check_slot_a_card_save(void) {
    u64 serial_number;
    s32 i;
    if (card_character_save_buffer == 0)
        return CARD_SAVE_CHECK_NO_DATA;
    if (TAdSinglePlyChrSelectGC::init_and_register(card_character_save_buffer) == 0)
        return CARD_SAVE_CHECK_CORRUPT;
    TAdPlayerLoadGC::reset_load_state(0, &serial_number);
    for (i = 0; i < ARRAY_COUNT(system_save_payload->serial_number); i++) {
        u8 b = ((u8 *)&serial_number)[i];
        u8 a = system_save_payload->serial_number[i];
        if (a != b)
            return CARD_SAVE_CHECK_CORRUPT;
    }
    if (card_character_save_buffer->has_valid_slot())
        return CARD_SAVE_CHECK_BAD_MAGIC;
    return CARD_SAVE_CHECK_OK;
}

card_save_check check_slot_b_card_save(void) {
    u64 serial_number;
    s32 i;
    CharacterFile *p = secondary_card_character_save_buffer;
    if (p == 0)
        return CARD_SAVE_CHECK_NO_DATA;
    if (TAdSinglePlyChrSelectGC::init_and_register(p) == 0)
        return CARD_SAVE_CHECK_CORRUPT;
    TAdPlayerLoadGC::reset_load_state(1, &serial_number);
    for (i = 0; i < ARRAY_COUNT(secondary_card_system_save_payload->serial_number); i++) {
        u8 b = ((u8 *)&serial_number)[i];
        u8 a = secondary_card_system_save_payload->serial_number[i];
        if (a != b)
            return CARD_SAVE_CHECK_CORRUPT;
    }
    if (secondary_card_character_save_buffer->has_valid_slot())
        return CARD_SAVE_CHECK_BAD_MAGIC;
    return CARD_SAVE_CHECK_OK;
}

s32 TAdSinglePlyChrSelectGC::compare_save_headers(CharacterSaveRecord *record_a, CharacterSaveRecord *record_b,
                                                  CharacterFile *file_a, CharacterFile *file_b) {
    if (record_a == NULL || record_b == NULL)
        return CARD_SAVE_CHECK_NO_DATA;
    if (record_a->save_count > record_b->save_count)
        return CARD_SAVE_CHECK_CARD_SAVE_COUNT_AHEAD;
    if ((u32)record_a->creation_seconds != (u32)record_b->creation_seconds)
        return CARD_SAVE_CHECK_CREATION_TIME_MISMATCH;
    if (record_a->magic != 0xA205B064 || record_b->magic != 0xA205B064)
        return CARD_SAVE_CHECK_BAD_MAGIC;
    return file_a->save_count != file_b->save_count ? (s32)CARD_SAVE_CHECK_FILE_SAVE_COUNT_MISMATCH
                                                    : (s32)CARD_SAVE_CHECK_OK;
}

s32 TAdSinglePlyChrSelectGC::setup(int quest_download_server) {
    card_load_channel = quest_download_server;
    TAdSinglePlyChrSelectGC::set_quest_download_server(quest_download_server);
    memcard_access_active = 1;
    return write_card_file_protected(card_load_channel, pso_guildcard_card_filename.filename,
                                     guild_card_save_file_buffer, guild_card_save_file_block_count);
}

int start_system_file_write(s32 chan) {
    system_save_card_channel = chan;
    memcard_access_active = 1;
    return write_card_file_protected(chan, pso_system_card_filename, system_save_file_buffer,
                                     system_save_file_block_count);
}

s32 pso_system_load_gc(void) {
    s32 card_file;

    card_file = 0xFFFF0000;
    if ((system_save_payload != NULL) && (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE)) {
        card_file = TAdPlayerLoadGC::find_card_file(system_save_card_channel, pso_system_card_filename);
        if (card_file == 0) {
            if (TAdSinglePlyChrSelectGC::try_confirm_selection() != 0) {
                card_file = start_system_file_write(system_save_card_channel);
                if (card_file == 0) {
                    TAdSinglePlyChrSelectGC::set_card_load_sequence_state(CARD_LOAD_SEQUENCE_WAIT_SYSTEM_FILE_WRITE);
                }
            }
        }
    }
    return card_file;
}

s32 start_character_file_write(void) {
    s32 result;
    s8 chr_select_state;
    chr_select_state = TAdSinglePlyChrSelectGC::get_chr_select_state();
    result = -1;
    character_save_card_slot = (s32)chr_select_state;
    if (chr_select_state < 2) {
        TAdSinglePlyChrSelectGC::set_quest_download_server((int)((int)((s32)chr_select_state)));
        memcard_access_active = 1;
        result = ((s32)write_card_file_protected(character_save_card_slot, pso_character_card_filename.filename,
                                                 character_save_file_buffer, character_save_file_block_count));
    }
    return result;
}

s32 begin_character_card_save(void) {
    s32 result;
    s8 chr_select_state;
    chr_select_state = TAdSinglePlyChrSelectGC::get_chr_select_state();
    result = -1;
    character_save_card_slot = (s32)chr_select_state;
    if (chr_select_state < 2) {
        TAdSinglePlyChrSelectGC::set_quest_download_server((int)((s32)chr_select_state));
        memcard_access_active = 1;
        result = ((s32)write_card_file_protected(character_save_card_slot, pso_character_card_filename.filename,
                                                 character_save_file_buffer, character_save_file_block_count));
    }
    card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_SLOT_A_CHARACTER_WRITE;
    return result;
}

#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline on
s32 copy_character_between_files(CharacterFile *src_file, s32 src_slot, CharacterFile *dst_file, s32 dst_slot);

void TAdSinglePlyChrSelectGC::open_confirm_window() {
    memcard_access_active = 1;
    write_card_file_protected(1, pso_character_card_filename.filename, character_save_file_buffer,
                              character_save_file_block_count);
    card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_SLOT_B_CHARACTER_WRITE;
}

s32 TAdSinglePlyChrSelectGC::load_pso_system(int chan) {
    s32 r = -1;
    system_save_card_channel = chan;
    if (chan >= 0 && chan <= 7) {
        r = TAdPlayerLoadGC::find_card_file(chan, pso_system_card_filename);
        if (r == 0) {
            memcard_access_active = 1;
            r = ((s32)read_card_file(system_save_card_channel, pso_system_card_filename, (system_save_file_buffer)));
        }
    }
    return r;
}

s32 TAdSinglePlyChrSelectGC::load_pso_system_slot() {
    s32 r = TAdPlayerLoadGC::find_card_file(1, pso_system_card_filename);
    if (r == 0) {
        memcard_access_active = 1;
        r = read_card_file(1, pso_system_card_filename, system_save_file_buffer);
    }
    return r;
}

s32 load_character_file_slot_b(s32) {
    s32 r = TAdPlayerLoadGC::find_card_file(1, pso_character_card_filename.filename);
    if (r == 0) {
        memcard_access_active = 1;
        r = read_card_file(1, pso_character_card_filename.filename, character_save_file_buffer);
    }
    return r;
}

s32 TAdSinglePlyChrSelectGC::swap_characters(s32 src_slot, s32 i) {
    s32 result;
    if ((src_slot >= 7) || (i >= 7)) {
        return 0;
    }
    if (card_character_save_buffer == NULL) {
        goto return_zero;
    }
    if (secondary_card_character_save_buffer == NULL) {
        goto return_zero;
    }
    if (!TAdSinglePlyChrSelectGC::check_page_cross(secondary_card_character_save_buffer, src_slot,
                                                   card_character_save_buffer, i)) {
        goto return_zero;
    }
    TAdSinglePlyChrSelectGC::increment_counters();
    copy_character_between_files(secondary_card_character_save_buffer, src_slot, card_character_save_buffer, i);
    return 1;
return_zero:
    return 0;
}

s32 TAdSinglePlyChrSelectGC::try_move_char(int src_slot, int dst_slot) {
    if ((src_slot >= 7) || (dst_slot >= 7)) {
        return 0;
    }
    if (dst_slot > 3) {
        return 0;
    }
    if (src_slot <= 3) {
        return 0;
    }
    if ((card_character_save_buffer != 0U) && (secondary_card_character_save_buffer != 0U) &&
        TAdSinglePlyChrSelectGC::check_page_cross(card_character_save_buffer, src_slot,
                                                  secondary_card_character_save_buffer, dst_slot)) {
        TAdSinglePlyChrSelectGC::increment_counters();
        TAdSinglePlyChrSelectGC::copy_character_to_slot(card_character_save_buffer, src_slot,
                                                        secondary_card_character_save_buffer, dst_slot);
        return 1;
    }
    return 0;
}

s32 TAdSinglePlyChrSelectGC::check_slot_swap_allowed(CharacterFile *src_file, int src_slot, CharacterFile *dst_file,
                                                     int dst_slot) {
    if (src_slot < 4) {
        return 0;
    }
    if (src_file->slots[src_slot].record.creation_seconds != 0U) {
        return 0;
    }
    if (dst_slot >= 4) {
        return 0;
    }
    if (dst_file->slots[dst_slot].record.creation_seconds == 0U) {
        return 0;
    }
    return (u32)__cntlzw(dst_file->slots[dst_slot].copy_stamp.copied) >> 5;
}

s32 TAdSinglePlyChrSelectGC::is_same_slot_entry(CharacterFile *src_file, int src_slot, CharacterFile *dst_file,
                                                int dst_slot) {
    u32 vb;
    u32 va;
    u32 kb;
    if (dst_slot <= 3) {
        return 0;
    }
    vb = dst_file->slots[dst_slot].record.creation_seconds;
    if (vb == 0) {
        return 0;
    }
    kb = dst_file->slots[dst_slot].copy_stamp.copy_time;
    if (src_slot > 3) {
        return 0;
    }
    va = src_file->slots[src_slot].record.creation_seconds;
    if (va == 0) {
        return 0;
    }
    if (src_file->slots[src_slot].copy_stamp.copy_time != kb) {
        return 0;
    }
    return (u32)__cntlzw(vb - va) >> 5;
}

s32 TAdSinglePlyChrSelectGC::check_page_cross(CharacterFile *src_file, int src_slot, CharacterFile *dst_file,
                                              int dst_slot) {
    if ((src_slot >= 4) && (dst_slot <= 3)) {
        return TAdSinglePlyChrSelectGC::check_slot_swap_allowed(src_file, src_slot, dst_file, dst_slot);
    }
    if ((src_slot <= 3) && (dst_slot >= 4)) {
        return TAdSinglePlyChrSelectGC::is_same_slot_entry(src_file, src_slot, dst_file, dst_slot);
    }
    return 0;
}

s32 TAdSinglePlyChrSelectGC::copy_character_to_slot(CharacterFile *src_file, int src_slot, CharacterFile *dst_file,
                                                    int dst_slot) {
    s32 secs;
    DateStamp ds;
    CharacterFileSlot *slot;
    s32 i;
    s32 j;
    getDateStamp(&ds);
    DateToSeconds(&ds, (int *)&secs);
    dst_file->slots[dst_slot].copy_stamp.copy_time = secs;
    slot = &dst_file->slots[dst_slot];
    src_file->slots[src_slot] = *slot;
    for (i = 0; i < 30; i++) {
        slot->chardata.m_inventory.get_item(i)->clear();
    }
    dst_file->slots[dst_slot].chardata.m_stats.meseta = 0;
    dst_file->slots[dst_slot].record.bank_item_count = 0;
    dst_file->slots[dst_slot].record.bank_meseta = 0;
    for (j = 0; j < ARRAY_COUNT(dst_file->slots[0].record.bank_items); j++) {
        dst_file->slots[dst_slot].record.bank_items[j].init();
    }
    dst_file->slots[dst_slot].copy_stamp.copied = 1;
    return 1;
}

void TAdSinglePlyChrSelectGC::clear_entry(int i) {
    if (card_character_save_buffer == NULL)
        return;
    if (i >= 4)
        return;
    card_character_save_buffer->slots[i].copy_stamp.copied = 0;
    card_character_save_buffer->slots[i].copy_stamp.copy_time = 0;
}

void TAdSinglePlyChrSelectGC::clear_slot_entry(int i) {
    if (secondary_card_character_save_buffer == NULL)
        return;
    if (i >= 4)
        return;
    secondary_card_character_save_buffer->slots[i].copy_stamp.copied = 0;
    secondary_card_character_save_buffer->slots[i].copy_stamp.copy_time = 0;
}

void TAdSinglePlyChrSelectGC::clear_slot_body(int i) {
    if (card_character_save_buffer == NULL)
        return;
    if (i < 4)
        return;
    memset(&card_character_save_buffer->slots[i], 0, sizeof(card_character_save_buffer->slots[i]));
}

s32 copy_character_between_files(CharacterFile *src_file, s32 src_slot, CharacterFile *dst_file, s32 dst_slot) {
    dst_file->slots[dst_slot].copy_stamp.copied = 0;
    dst_file->slots[dst_slot].copy_stamp.copy_time = 0;
    src_file->slots[src_slot] = dst_file->slots[dst_slot];
    TAdSinglePlyChrSelectGC::clear_slot_body(dst_slot);
    return 1;
}

CardSlotSummary *get_secondary_slot_summary(u32 i) {
    CharacterFile *view;
    if (i >= 7U) {
        return NULL;
    }
    if (!secondary_card_character_save_buffer->is_entry_valid(i)) {
        return NULL;
    }
    // A file-shaped view that starts at slot i: its slots[0] is slot i of the file.
    view = (CharacterFile *)((u8 *)secondary_card_character_save_buffer + i * sizeof(CharacterFileSlot));
    card_slot_summary.name = view->slots[0].chardata.m_disp_part2.name;
    card_slot_summary.level = view->slots[0].chardata.m_stats.level;
    card_slot_summary.copied = view->slots[0].copy_stamp.copied;
    card_slot_summary.play_time = view->slots[0].record.play_time;
    return &card_slot_summary;
}

#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

TPlyCharData *TAdSinglePlyChrSelectGC::get_entry(int i) {
    if (secondary_card_character_save_buffer->is_entry_valid(i)) {
        return &secondary_card_character_save_buffer->slots[i].chardata;
    }
    return 0;
}

CardSlotSummary *get_card_slot_summary(u32 i) {
    CharacterFile *view;
    if (i >= 7U) {
        return NULL;
    }
    if (!card_character_save_buffer->is_entry_valid(i)) {
        return NULL;
    }
    // A file-shaped view that starts at slot i: its slots[0] is slot i of the file.
    view = (CharacterFile *)((u8 *)card_character_save_buffer + i * sizeof(CharacterFileSlot));
    card_slot_summary.name = view->slots[0].chardata.m_disp_part2.name;
    card_slot_summary.level = view->slots[0].chardata.m_stats.level;
    card_slot_summary.copied = view->slots[0].copy_stamp.copied;
    return &card_slot_summary;
}

void TAdSinglePlyChrSelectGC::copy_chr_slots_from_request() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(chr_select_request_buffer.card_slots); i++) {
        if (chr_select_request_buffer.card_slots[i] < 7 && chr_select_request_buffer.card_slots[i] >= 0) {
            memcpy(&card_character_save_buffer->slots[chr_select_request_buffer.card_slots[i]].chardata,
                   chr_select_buffer_ptr_table.char_data[chr_select_request_buffer.player_ids[i]],
                   sizeof(card_character_save_buffer->slots[chr_select_request_buffer.card_slots[i]].chardata));
            memcpy(&card_character_save_buffer->slots[chr_select_request_buffer.card_slots[i]].record,
                   chr_select_buffer_ptr_table.records[chr_select_request_buffer.player_ids[i]],
                   sizeof(card_character_save_buffer->slots[chr_select_request_buffer.card_slots[i]].record));
        }
    }
}

void copy_selected_characters(const CharacterSelectionRequest *request) {
    s32 i;
    if (request->count <= ARRAY_COUNT(request->card_slots)) {
        copy_character_selection_request(&chr_select_request_buffer, request);
        for (i = 0; i < ARRAY_COUNT(chr_select_buffer_ptr_table.char_data); i++) {
            memset(chr_select_buffer_ptr_table.char_data[i], 0, sizeof(*chr_select_buffer_ptr_table.char_data[i]));
            memset(chr_select_buffer_ptr_table.records[i], 0, sizeof(*chr_select_buffer_ptr_table.records[i]));
        }
        for (i = 0; i < ARRAY_COUNT(request->card_slots); i++) {
            if (request->card_slots[i] < ARRAY_COUNT(card_character_save_buffer->slots) &&
                request->player_ids[i] != -1) {
                memcpy(chr_select_buffer_ptr_table.char_data[request->player_ids[i]],
                       &card_character_save_buffer->slots[request->card_slots[i]].chardata,
                       sizeof(*chr_select_buffer_ptr_table.char_data[request->player_ids[i]]));
                memcpy(chr_select_buffer_ptr_table.records[request->player_ids[i]],
                       &card_character_save_buffer->slots[request->card_slots[i]].record,
                       sizeof(*chr_select_buffer_ptr_table.records[request->player_ids[i]]));
            }
        }
    }
}

void copy_character_selection_request(CharacterSelectionRequest *destination, const CharacterSelectionRequest *source) {
    *destination = *source;
}

s32 TAdSinglePlyChrSelectGC::load_chr_select_slot() {
    s32 card_file;
    s8 chr_select_state;
    chr_select_state = TAdSinglePlyChrSelectGC::get_chr_select_state();
    card_file = -1;
    character_save_card_slot = (s32)chr_select_state;
    if ((chr_select_state >= 0) && (chr_select_state <= 7)) {
        card_file = TAdPlayerLoadGC::find_card_file((s32)chr_select_state, pso_character_card_filename.filename);
        if (card_file == 0) {
            TAdSinglePlyChrSelectGC::set_quest_download_server(character_save_card_slot);
            memcard_access_active = 1;
            card_file = read_card_file(character_save_card_slot, pso_character_card_filename.filename,
                                       character_save_file_buffer);
        }
    }
    return card_file;
}

CharacterSaveRecord *get_split_screen_character_save_record(int client) {
    return chr_select_buffer_ptr_table.records[client];
}

TPlyCharData *TAdSinglePlyChrSelectGC::get_char_table_entry(int index) {
    return chr_select_buffer_ptr_table.char_data[index];
}

s32 is_secondary_slot_active(u32 i) {
    if (i >= 7U) {
        return 0;
    }
    if ((secondary_card_character_save_buffer != NULL) && secondary_card_character_save_buffer->is_entry_valid(i)) {
        return 1;
    }
    return 0;
}

s32 TAdSinglePlyChrSelectGC::is_slot_active(unsigned int slot) {
    u32 i = slot;
    CharacterFile *result;
    if (i >= 7U) {
        return 0;
    }
    result = card_character_save_buffer;
    if ((result != NULL) && result->is_entry_valid(i)) {
        return 1;
    }
    return 0;
}

s32 TAdSinglePlyChrSelectGC::load_player_data() {
    s32 card_file;

    card_file = 0xFFFF0000;
    if ((guild_card_save_payload != NULL) && (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) &&
        (TAdPlayerLoadGC::probe_and_check_card(card_load_channel) != 0)) {
        card_file = TAdPlayerLoadGC::find_card_file(card_load_channel, pso_guildcard_card_filename.filename);
        if ((card_file == 0) && (TAdSinglePlyChrSelectGC::check_ready() != 0)) {
            card_file = TAdSinglePlyChrSelectGC::setup(card_load_channel);
            if (card_file == 0) {
                TAdSinglePlyChrSelectGC::set_card_load_sequence_state(CARD_LOAD_SEQUENCE_WAIT_GUILD_CARD_WRITE);
            }
        }
    }
    return card_file;
}

s32 load_guild_card_save(void) {
    s32 card_file;
    s32 result;
    s8 chr_select_state;

    TAdSinglePlyChrSelectGC::set_save_slot(0);
    card_file = 0xFFFF0000;
    if ((guild_card_save_payload != NULL) && (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE)) {
        chr_select_state = TAdSinglePlyChrSelectGC::get_chr_select_state();
        card_load_channel = chr_select_state;
        card_file = poll_memcard_result(card_load_channel);
        if (card_file == 0) {
            card_file = TAdPlayerLoadGC::find_card_file(card_load_channel, pso_guildcard_card_filename.filename);
            if (card_file == 0) {
                result = TAdSinglePlyChrSelectGC::load_player_by_slot(card_load_channel);
                if (result == 0) {
                    card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_GUILD_CARD_READ;
                }
                return result;
            }
        }
    }
    return card_file;
}

s32 load_system_file(s32 mode) {
    s32 card_file;
    s32 result;
    s32 chr_select_state;

    card_file = 0xFFFF0000;
    if ((system_save_payload != NULL) && (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE)) {
        chr_select_state = (s8)TAdSinglePlyChrSelectGC::get_chr_select_state();
        system_save_card_channel = chr_select_state;
        card_file = poll_memcard_result(chr_select_state);
        if (card_file == 0) {
            card_file = TAdPlayerLoadGC::find_card_file(system_save_card_channel, pso_system_card_filename);
            if (card_file == 0) {
                result = TAdSinglePlyChrSelectGC::load_pso_system(system_save_card_channel);
                if (result == 0) {
                    if (mode != 0) {
                        card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_SYSTEM_FILE_READ_KEEP;
                    } else {
                        card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_SYSTEM_FILE_READ;
                    }
                }
                return result;
            }
        }
    }
    result = card_file;
    return result;
}

s32 load_pso_system(void) {
    s32 card_file;
    s32 result;

    card_file = 0xFFFF0000;
    if ((secondary_card_system_save_payload != NULL) && (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE)) {
        card_file = poll_memcard_result(1);
        if (card_file == 0) {
            card_file = TAdPlayerLoadGC::find_card_file(1, pso_system_card_filename);
            if (card_file == 0) {
                result = TAdSinglePlyChrSelectGC::load_pso_system_slot();
                if (result == 0) {
                    card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_SLOT_B_SYSTEM_FILE_READ;
                }
                return result;
            }
        }
    }
    result = card_file;
    return result;
}

s32 TAdSinglePlyChrSelectGC::check_ready() {
    s32 result;

    stop_pad_rumble();
    result = 0;
    if ((guild_card_save_payload != NULL) && (guild_card_save_file_buffer != NULL)) {
        rebuild_guild_card_save_file();
        result = 1;
    }
    return result;
}

s32 TAdSinglePlyChrSelectGC::try_confirm_selection() {
    s32 result;

    stop_pad_rumble();
    result = 0;
    if ((system_save_payload != NULL) && (system_save_file_buffer != NULL)) {
        TAdSinglePlyChrSelectGC::create_instance();
        result = 1;
    }
    return result;
}

s32 TAdSinglePlyChrSelectGC::check_system_load_result() {
    s32 r = ::load_pso_system();
    card_load_followup_pending = 0;
    if (r == 0)
        card_load_followup_pending = 1;
    return r;
}

s32 poll_secondary_card_load(void) {
    s32 result;
    result = 0xFFFF0000;
    if ((secondary_card_character_save_buffer != NULL) &&
        (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_WAIT_SLOT_B_SYSTEM_FILE_READ)) {
        result = poll_memcard_result(1);
        if (result == 0) {
            result = load_character_file_slot_b(1);
            if (result == 0) {
                card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_SLOT_B_CHARACTER_READ;
                getDateStamp(&char_select_date_stamp.stamp);
            }
        }
    }
    return result;
}

s32 TAdSinglePlyChrSelectGC::load_selected_char() {
    s32 result;

    character_save_card_slot = (s32)(s8)TAdSinglePlyChrSelectGC::get_chr_select_state();
    result = 0xFFFF0000;
    if ((selected_character_data != NULL) && (active_character_save_record != NULL) &&
        (card_character_save_buffer != 0) &&
        (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_WAIT_SYSTEM_FILE_READ) &&
        (character_save_card_slot >= 0) && (character_save_card_slot <= 7)) {
        result = poll_memcard_result(character_save_card_slot);
        if (result == 0) {
            result = TAdSinglePlyChrSelectGC::load_chr_select_slot();
            if (result == 0) {
                card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_CHARACTER_READ;
                getDateStamp(&char_select_date_stamp.stamp);
            }
        }
    }
    return result;
}

s32 TAdSinglePlyChrSelectGC::load_selected_character() {
    s32 result;

    character_save_card_slot = (s32)(s8)TAdSinglePlyChrSelectGC::get_chr_select_state();
    result = 0xFFFF0000;
    if ((selected_character_data != NULL) && (active_character_save_record != NULL) &&
        (card_character_save_buffer != 0) && (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) &&
        (character_save_card_slot >= 0) && (character_save_card_slot <= 7)) {
        result = poll_memcard_result(character_save_card_slot);
        if (result == 0) {
            result = TAdSinglePlyChrSelectGC::load_chr_select_slot();
            if (result == 0) {
                card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_CHARACTER_READ;
                getDateStamp(&char_select_date_stamp.stamp);
            }
        }
    }
    return result;
}

s32 TAdSinglePlyChrSelectGC::start_load() {
    character_save_card_slot = (s32)(s8)TAdSinglePlyChrSelectGC::get_chr_select_state();
    if ((selected_character_data != NULL) && (active_character_save_record != NULL) &&
        (card_character_save_buffer != 0) && (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) &&
        (character_save_card_slot >= 0) && (character_save_card_slot <= 7)) {
        TAdSinglePlyChrSelectGC::clear_load_buffers();
        init_buffer();
        TAdSinglePlyChrSelectGC::prepare_save_data();
        start_character_file_write();
        card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_CHARACTER_WRITE;
        return 7;
    }
    return 0xFFFF0000;
}

s32 TAdSinglePlyChrSelectGC::save_character_to_card() {
    TCheckMemoryCard *check;
    TWindowMessage *w;
    s32 result;
    s32 v;
    check = TCheckMemoryCard::create((TObject *)tl_01, NULL, 1);
    if (check == NULL) {
        return 0;
    }
    if (check != NULL) {
        check->select_main_window_controller();
        while (1) {
            begin_gx_frame();
            check->run_task();
            if (check->is_card_ready()) {
                break;
            }
            update_controller_input();
            wait_ready_loop();
            TAdSinglePlyChrSelectGC::render_frame();
            if (static_cast<s8>(poll_reset_request()) != 0 ||
                test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_START)) {
                if (check != NULL) {
                    delete check;
                }
                return 0;
            }
            render_tick();
        }
        if (check != NULL) {
            delete check;
        }
    }
    // Message text origin and width inside the save message window; the original computes them and never
    // reads them.
    static NJS_POINT2 message_text_pos = { 20.0f + chr_select_save_message_window_pos.x,
                                           10.0f + (chr_select_save_message_window_pos.y +
                                                    chr_select_save_message_window_size.y) };
    static f32 message_text_width = chr_select_save_message_window_size.x - 40.0f;
    if (TAdSinglePlyChrSelectGC::load_save_from_card() == 0) {
        w = TWindowMessage::create(&chr_select_save_message_window_pos, &chr_select_save_message_window_size.x, 1, 4);
        if (w != NULL) {
            w->append_line(get_localized_text_entry(TEXT_GROUP_MULTI_SAVE, TEXT_MULTI_SAVE_SAVE_FILE_MISSING_2), 3);
            w->reparent_to_main_ctrl();
        }
        w->complete_reveal();
        while (1) {
            begin_gx_frame();
            update_controller_input();
            wait_ready_loop();
            TAdSinglePlyChrSelectGC::render_frame();
            if (static_cast<s8>(poll_reset_request()) != 0) {
                break;
            }
            render_tick();
        }
        if (w != NULL) {
            delete w;
        }
        return 0;
    }
    TAdSinglePlyChrSelectGC::increment_counter();
    v = TAdEnterSerialAccessGC::get_serial_seed();
    chr_select_serial_seeds[1] = v;
    chr_select_serial_seeds[0] = v;
    TAdSinglePlyChrSelectGC::encrypt_save_data(card_character_save_buffer);
    TAdSinglePlyChrSelectGC::save_character_file(1);
    start_character_file_write();
    card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_CHARACTER_WRITE;
    while (1) {
        begin_gx_frame();
        update_controller_input();
        TAdSinglePlyChrSelectGC::run_save_load_sequence();
        TAdSinglePlyChrSelectGC::render_frame();
        if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
            result = 0;
            break;
        }
        if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
            result = 1;
            if (TAdPlayerLoadGC::get_load_result(0) == (u32)MEMCARD_RESULT_DAMAGED ||
                TAdPlayerLoadGC::get_load_result(0) == (u32)MEMCARD_RESULT_UNSUPPORTED_DEVICE) {
                result = 0;
            }
            break;
        }
        render_tick();
    }
    set_message_window_flags(0x23);
    w = TWindowMessage::create(&chr_select_save_message_window_pos, &chr_select_save_message_window_size.x, 1, 4);
    set_message_window_default_flags();
    if (w != NULL) {
        if (TAdPlayerLoadGC::get_load_result(0) == (u32)MEMCARD_RESULT_DAMAGED ||
            TAdPlayerLoadGC::get_load_result(0) == (u32)MEMCARD_RESULT_UNSUPPORTED_DEVICE) {
            w->append_line(get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, TEXT_SYSTEM_CARD_CHECK_CARD_DAMAGED),
                           3);
        } else {
            w->append_line(get_localized_text_entry(TEXT_GROUP_MULTI_SAVE, TEXT_MULTI_SAVE_CARD_REMOVED_DURING_SAVE),
                           3);
        }
        w->reparent_to_main_ctrl();
    }
    w->complete_reveal();
    if (result == 0) {
        while (1) {
            begin_gx_frame();
            update_controller_input();
            wait_ready_loop();
            TAdSinglePlyChrSelectGC::render_frame();
            if (static_cast<s8>(poll_reset_request()) != 0 ||
                test_pressed_buttons_packed(&controller_input_state.controllers[0],
                                            BUTTON_B | BUTTON_A | BUTTON_START | BUTTON_Y | BUTTON_X)) {
                break;
            }
            render_tick();
        }
    }
    if (w != NULL) {
        delete w;
    }
    return result;
}

s32 TAdSinglePlyChrSelectGC::encrypt_save_and_write() {
    s32 seed;
    seed = TAdEnterSerialAccessGC::get_serial_seed();
    chr_select_serial_seeds[1] = seed;
    chr_select_serial_seeds[0] = seed;
    TAdSinglePlyChrSelectGC::encrypt_save_data(card_character_save_buffer);
    TAdSinglePlyChrSelectGC::save_character_file(1);
    if (((s32)start_character_file_write()) != 0) {
        return 0;
    }
    card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_CHARACTER_WRITE;
    return 1;
}

void TAdSinglePlyChrSelectGC::increment_counter() {
    CharacterFile *instance;

    instance = TAdSinglePlyChrSelectGC::get_instance();
    if (instance != NULL) {
        instance->save_count++;
    }
}

void TAdSinglePlyChrSelectGC::increment_counters() {
    if ((void *)card_character_save_buffer != NULL) {
        card_character_save_buffer->save_count++;
    }
    if ((void *)secondary_card_character_save_buffer != NULL) {
        secondary_card_character_save_buffer->save_count++;
    }
}

s32 TAdSinglePlyChrSelectGC::load_system_file_flag() {
    s32 r = ::load_system_file(0);
    card_load_followup_pending = 0;
    if (r == 0)
        card_load_followup_pending = 1;
    return r;
}

s32 TAdSinglePlyChrSelectGC::load_system_file_blocking() {
    s32 r = ::load_system_file(1);
    card_load_followup_pending = 0;
    if (r == 0) {
        card_load_followup_pending = 1;
    } else {
        return 0;
    }
    for (;;) {
        if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE)
            break;
        TAdSinglePlyChrSelectGC::run_save_load_sequence();
    }
    card_load_followup_pending = 0;
    return TAdSinglePlyChrSelectGC::verify_save_checksum(1) == 0;
}

s32 TAdSinglePlyChrSelectGC::load_character_and_wait() {
    s32 r = TAdSinglePlyChrSelectGC::load_selected_character();
    card_load_followup_pending = 0;
    if (r == 0) {
        card_load_followup_pending = 1;
    } else {
        return 0;
    }
    for (;;) {
        if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE)
            break;
        TAdSinglePlyChrSelectGC::run_save_load_sequence();
    }
    card_load_followup_pending = 0;
    return TAdSinglePlyChrSelectGC::apply_loaded_character(1) == 0;
}

s32 TAdSinglePlyChrSelectGC::load_player_and_wait() {
    s32 r = load_guild_card_save();
    card_load_followup_pending = 0;
    if (r == 0) {
        card_load_followup_pending = 1;
    } else {
        return 0;
    }
    for (;;) {
        if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE)
            break;
        TAdSinglePlyChrSelectGC::run_save_load_sequence();
    }
    card_load_followup_pending = 0;
    return load_and_verify_data(1) == 0;
}

#pragma inline_depth(1)
#pragma auto_inline on
#pragma dont_inline off

s32 TAdSinglePlyChrSelectGC::init(void) {
    stop_pad_rumble();
    if ((selected_character_data != NULL) && (active_character_save_record != NULL) &&
        (card_character_save_buffer != 0)) {
        if ((get_player_by_client_id(local_client_id) != NULL) && !is_technique_ready() &&
            (is_challenge_task_running() != 1)) {
            init_battle_selection();
            char_select_check_stub();
        }
        TAdSinglePlyChrSelectGC::clear_flags(3);
        TAdSinglePlyChrSelectGC::update_play_time();
        save_quest_story_flags();
        TAdSinglePlyChrSelectGC::prepare_save_data();
    }
    return 0xFFFF0000;
}

s32 TAdSinglePlyChrSelectGC::setup_player_battle_ctrls(void) {
    TPlyCharData *char_data;
    u32 i;
    CharacterSaveRecord *character_save_record;
    stop_pad_rumble();
    get_character_select_request_buffer();
    i = 0;
    do {
        if (((get_player_by_client_id((s32)((int)i)) != NULL) && (((volatile long)is_technique_ready()) == 0)) &&
            !is_challenge_quest_active()) {
            char_data = TAdSinglePlyChrSelectGC::get_char_index(i);
            if (char_data != NULL) {
                char_data->capture_client_player((u16)i);
            }
            character_save_record = get_character_save_record(i);
            if (character_save_record != 0) {
                TAdSinglePlyChrSelectGC::update_elapsed_time(character_save_record);
            }
        }
        TAdSinglePlyChrSelectGC::clear_flags(3);
        i += 1;
    } while (((s32)i) < 4);
    return 0xFFFF0000;
}

void TAdSinglePlyChrSelectGC::clear_load_buffers(void) {
    if (card_character_save_buffer != 0) {
        memset(card_character_save_buffer, 0, sizeof(*card_character_save_buffer));
        memset(selected_character_data, 0, sizeof(*selected_character_data));
        memset(active_character_save_record, 0, sizeof(*active_character_save_record));
    }
}

s32 TAdSinglePlyChrSelectGC::load_character_from_card(int card_file) {
    CharacterFile *file;
    s32 ret;
    u8 *buf;
    s32 t;
    s32 i;
    TPlyInventoryItem *p;
    u32 size;
    if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME || (get_current_floor_area() == AREA_LOBBY && card_file != 1) ||
        TLobby::connection_lost == 1 || is_technique_ready() || is_challenge_task_running() == 1) {
        return 0xFFFF0000;
    }
    stop_pad_rumble();
    ret = 0xFFFF0000;
    if (selected_character_data != 0 && active_character_save_record != NULL && card_character_save_buffer != 0) {
        character_save_card_slot = (s8)TAdSinglePlyChrSelectGC::get_chr_select_state();
        if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
            if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                TLobby::disconnect_protocol();
            }
            return 0xFFFF0000;
        }
        while (poll_memcard_result(character_save_card_slot) != 0) {
            if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                    TLobby::disconnect_protocol();
                }
                return 0xFFFF0000;
            }
            TAdSinglePlyChrSelectGC::render_frame();
            render_tick();
        }
        if (card_file != 1) {
            card_file = TAdPlayerLoadGC::find_card_file(character_save_card_slot, pso_character_card_filename.filename);
            if (card_file != 0) {
                if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                    TLobby::disconnect_protocol();
                }
                return card_file;
            }
            size = character_save_file_block_count << 13;
            buf = (u8 *)alloc(size);
            memset(buf, 0, size);
            while (start_memcard_read(character_save_card_slot, pso_character_card_filename.filename, buf,
                                      character_save_file_block_count) != 0) {
                if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                    if (buf != 0) {
                        safe_free(buf);
                    }
                    if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                        TLobby::disconnect_protocol();
                    }
                    return 0xFFFF0000;
                }
                TAdSinglePlyChrSelectGC::render_frame();
                render_tick();
            }
            while (poll_memcard_result(character_save_card_slot) != 0) {
                if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                    if (buf != 0) {
                        safe_free(buf);
                    }
                    if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                        TLobby::disconnect_protocol();
                    }
                    return 0xFFFF0000;
                }
                TAdSinglePlyChrSelectGC::render_frame();
                render_tick();
            }
            t = TAdEnterSerialAccessGC::get_serial_seed();
            chr_select_serial_seeds[1] = t;
            chr_select_serial_seeds[0] = t;
            file = new CharacterFile;
            memset(file, 0, sizeof(*file));
            memcpy(file, buf + sizeof(CardSaveHeader), sizeof(CharacterFile));
            TAdSinglePlyChrSelectGC::decrypt_char_data(file);
            ret = TAdSinglePlyChrSelectGC::compare_save_headers(file->get_selected_record(),
                                                                get_character_save_record(0xFFFF), file,
                                                                TAdSinglePlyChrSelectGC::get_instance());
            if (ret != CARD_SAVE_CHECK_OK) {
                if (buf != 0) {
                    safe_free(buf);
                }
                if (file != NULL) {
                    delete file;
                }
                if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                    TLobby::disconnect_protocol();
                }
                return ret;
            }
            if (active_character_save_record->save_count != file->get_selected_record()->save_count) {
                if (buf != 0) {
                    safe_free(buf);
                }
                if (file != NULL) {
                    delete file;
                }
                if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                    TLobby::disconnect_protocol();
                }
                return 2;
            }
            if (buf != 0) {
                safe_free(buf);
            }
            if (file != NULL) {
                delete file;
            }
        }
        if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE &&
            (ret = poll_memcard_result(character_save_card_slot)) == 0) {
            sync_char_select_state();
            char_select_check_stub();
            TAdSinglePlyChrSelectGC::update_play_time();
            TAdSinglePlyChrSelectGC::increment_counter();
            switch (get_main_phase()) {
            case MAIN_PHASE_ONLINE:
                TAdSinglePlyChrSelectGC::set_global_flags(1);
                memcpy(card_character_save_buffer->get_selected_slot(), selected_character_data,
                       sizeof(*selected_character_data));
                memcpy(card_character_save_buffer->get_selected_record(), active_character_save_record,
                       sizeof(*active_character_save_record));
                if (TAdSinglePlyChrSelectGC::get_game_mode() == 0) {
                    p = reinterpret_cast<TPlyCharData *>(card_character_save_buffer->get_selected_slot())
                            ->m_inventory.get_items();
                    for (i = 0; i < 30; i++) {
                        p->clear();
                        p++;
                    }
                    *(u8 *)card_character_save_buffer->get_selected_slot() = 0;
                    memset(card_character_save_buffer->get_selected_record()->bank_items, 0,
                           sizeof(card_character_save_buffer->get_selected_record()->bank_items));
                    card_character_save_buffer->get_selected_record()->bank_item_count = 0;
                    card_character_save_buffer->get_selected_record()->bank_meseta = 0;
                }
                *(s32 *)((u8 *)card_character_save_buffer->get_selected_slot() + 0x36C) = 0;
                break;
            default:
                save_quest_story_flags();
                memcpy(card_character_save_buffer->get_selected_slot(), selected_character_data,
                       sizeof(*selected_character_data));
                memcpy(card_character_save_buffer->get_selected_record(), active_character_save_record,
                       sizeof(*active_character_save_record));
                break;
            }
            t = TAdEnterSerialAccessGC::get_serial_seed();
            chr_select_serial_seeds[1] = t;
            chr_select_serial_seeds[0] = t;
            TAdSinglePlyChrSelectGC::encrypt_save_data(card_character_save_buffer);
            TAdSinglePlyChrSelectGC::save_character_file(1);
            while (start_character_file_write() != 0) {
                TAdSinglePlyChrSelectGC::run_save_load_sequence();
                if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                    if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                        TLobby::disconnect_protocol();
                    }
                    return 0xFFFF0000;
                }
                TAdSinglePlyChrSelectGC::render_frame();
                render_tick();
            }
            card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_CHARACTER_WRITE;
            while (get_card_load_sequence_state() != CARD_LOAD_SEQUENCE_IDLE) {
                TAdSinglePlyChrSelectGC::run_save_load_sequence();
                if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                    if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                        TLobby::disconnect_protocol();
                    }
                    return 0xFFFF0000;
                }
                TAdSinglePlyChrSelectGC::render_frame();
                render_tick();
            }
            if (TAdPlayerLoadGC::get_load_result(0) == (u32)MEMCARD_RESULT_DAMAGED ||
                TAdPlayerLoadGC::get_load_result(0) == (u32)MEMCARD_RESULT_UNSUPPORTED_DEVICE) {
                ret = 1;
            } else {
                ret = 7;
            }
        }
    }
    return ret;
}

s32 load_and_verify_data(s32 verify_only) {
    s32 serial;
    GuildCardSaveData *copy;
    u32 sum;

    TAdSinglePlyChrSelectGC::set_save_slot(0);
    serial = TAdSinglePlyChrSelectGC::get_serial_seed();
    chr_select_serial_seeds[1] = serial;
    chr_select_serial_seeds[0] = serial;
    memcpy(guild_card_save_payload, guild_card_save_file_buffer + sizeof(CardSaveHeader),
           sizeof(*guild_card_save_payload));
    decrypt_guild_card_payload(guild_card_save_payload);
    copy = new GuildCardSaveData;
    *copy = *guild_card_save_payload;
    sum = copy->checksum;
    copy->checksum = 0U;
    if (sum != calc_crc32_bitwise((u8 *)copy, (u32)(0xE28C))) {
        if (verify_only != 0) {
            ::operator delete(copy);
            return 0;
        }
        init_timestamped_data();
    } else {
        if (verify_only != 0) {
            ::operator delete(copy);
            return 1;
        }
        TAdSinglePlyChrSelectGC::set_save_slot(1);
    }
    ::operator delete(copy);
    return 1;
}

GuildCardSaveData::GuildCardSaveData() {}

GuildCardTags::GuildCardTags() {}

GuildCardList::GuildCardList() {}

#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

s32 TAdSinglePlyChrSelectGC::verify_save_checksum(int keep_on_mismatch) {
    u32 stored_sum;
    u32 actual_sum;
    memcpy(system_save_payload, system_save_file_buffer + sizeof(CardSaveHeader), sizeof(*system_save_payload));
    stored_sum = system_save_payload->checksum;
    system_save_payload->checksum = 0U;
    actual_sum = ((u32)calc_crc32_bitwise((u8 *)system_save_payload, 284));
    if (actual_sum != stored_sum) {
        if (keep_on_mismatch == 0) {
            TAdSinglePlyChrSelectGC::reset_save_header();
        }
        return 0;
    }
    return 1;
}

void TAdSinglePlyChrSelectGC::verify_save_checksum(void) {
    u32 sum;
    u32 r;
    memcpy(secondary_card_system_save_payload, system_save_file_buffer + sizeof(CardSaveHeader),
           sizeof(*secondary_card_system_save_payload));
    sum = secondary_card_system_save_payload->checksum;
    secondary_card_system_save_payload->checksum = 0;
    r = (u32)calc_crc32_bitwise((u8 *)secondary_card_system_save_payload, 284);
    if (r != sum) {
        return;
    }
}

void rebuild_guild_card_save_file(void) {
    s32 serial_seed;
    serial_seed = TAdSinglePlyChrSelectGC::get_serial_seed();
    chr_select_serial_seeds[1] = serial_seed;
    chr_select_serial_seeds[0] = serial_seed;
    encrypt_guild_card_payload(guild_card_save_payload, chr_select_serial_seeds);
    TAdSinglePlyChrSelectGC::build_save_file();
    decrypt_guild_card_payload(guild_card_save_payload);
}

void TAdSinglePlyChrSelectGC::create_instance(void) {
    system_save_payload->checksum = 0;
    system_save_payload->checksum = calc_crc32_bitwise((u8 *)system_save_payload, 284);
    TAdSinglePlyChrSelectGC::build_default_save_file();
}

void decrypt_guild_card_payload(GuildCardSaveData *data) {
    GuildCardSaveData *a;
    GuildCardSaveData *b;
    a = new GuildCardSaveData;
    b = new GuildCardSaveData;
    *a = *data;
    *b = *data;
    chr_select_rng_state.set_seed(chr_select_serial_seeds[1]);
    chr_select_rng_state.make_shuffle();
    chr_select_rng_state.unshuffle((const u8 *)a, (u8 *)b, 0xE28C);
    *data = *b;
    ::operator delete(b);
    ::operator delete(a);
    chr_select_rng_state.set_seed(chr_select_serial_seeds[0]);
    chr_select_rng_state.apply_rng_cipher(data, 0xE28C);
    chr_select_rng_state.set_seed(data->cipher_seed);
    chr_select_rng_state.xor_buffer(data, 0xE288);
}

#pragma push
#pragma opt_common_subs off

void encrypt_guild_card_payload(GuildCardSaveData *data, void *) {
    GuildCardSaveData *a;
    GuildCardSaveData *b;
    data->cipher_seed = chr_select_rng_state.next();
    data->checksum = 0;
    data->checksum = calc_crc32_bitwise((u8 *)data, 0xE28C);
    chr_select_rng_state.set_seed(data->cipher_seed);
    chr_select_rng_state.xor_buffer(data, 0xE288);
    chr_select_rng_state.set_seed(chr_select_serial_seeds[0]);
    chr_select_rng_state.apply_rng_cipher(data, 0xE28C);
    a = new GuildCardSaveData;
    b = new GuildCardSaveData;
    *a = *data;
    *b = *data;
    chr_select_rng_state.set_seed(chr_select_serial_seeds[1]);
    chr_select_rng_state.make_shuffle();
    chr_select_rng_state.permute_save_blocks((const u8 *)a, (u8 *)b, (u32)0xE28C);
    *data = *b;
    ::operator delete(b);
    ::operator delete(a);
}

#pragma pop

void game_state_load(void) {
    memcpy(selected_character_data, card_character_save_buffer->get_selected_slot(), sizeof(*selected_character_data));
    memcpy(active_character_save_record, card_character_save_buffer->get_selected_record(),
           sizeof(*active_character_save_record));
    load_quest_story_flags(0);
    if (TAdSinglePlyChrSelectGC::get_game_mode() == 0) {
        if (TAdSinglePlyChrSelectGC::check_flag(1) != 0U) {
            TAdSinglePlyChrSelectGC::reset_character_data();
        } else {
            TPlyCharData *chr = selected_character_data;
            if (chr->m_inventory.m_num_items == 0 && chr->m_stats.meseta == 0 &&
                active_character_save_record->bank_item_count == 0 && active_character_save_record->bank_meseta == 0) {
                init_class_starting_inventory(chr);
            }
        }
    }
    selected_character_data->m_inventory.m_language = current_language;
}

s32 TAdSinglePlyChrSelectGC::apply_loaded_character(int verify_only) {
    s32 r = TAdEnterSerialAccessGC::get_serial_seed();
    chr_select_serial_seeds[1] = r;
    chr_select_serial_seeds[0] = r;
    memcpy(card_character_save_buffer, character_save_file_buffer + sizeof(CardSaveHeader),
           sizeof(*card_character_save_buffer));
    TAdSinglePlyChrSelectGC::decrypt_char_data(card_character_save_buffer);
    if (check_slot_a_card_save() != CARD_SAVE_CHECK_OK) {
        return 0;
    }
    if (verify_only != 0) {
        return 1;
    }
    memcpy(selected_character_data, card_character_save_buffer->get_selected_slot(), sizeof(*selected_character_data));
    memcpy(active_character_save_record, card_character_save_buffer->get_selected_record(),
           sizeof(*active_character_save_record));
    load_quest_story_flags(0);
    if (TAdSinglePlyChrSelectGC::get_game_mode() == 0) {
        if (TAdSinglePlyChrSelectGC::check_flag(1) != 0U) {
            TAdSinglePlyChrSelectGC::reset_character_data();
        } else {
            TPlyCharData *chr = selected_character_data;
            if (chr->m_inventory.m_num_items == 0 && chr->m_stats.meseta == 0 &&
                active_character_save_record->bank_item_count == 0 && active_character_save_record->bank_meseta == 0) {
                init_class_starting_inventory(chr);
            }
        }
    }
    selected_character_data->m_inventory.m_language = current_language;
    TAdSinglePlyChrSelectGC::set_state(0);
    return 1;
}

void decrypt_secondary_card_buffer(void) {
    s32 r = TAdEnterSerialAccessGC::get_serial_result();
    chr_select_serial_seeds[1] = r;
    chr_select_serial_seeds[0] = r;
    memcpy(secondary_card_character_save_buffer, character_save_file_buffer + sizeof(CardSaveHeader),
           sizeof(*secondary_card_character_save_buffer));
    TAdSinglePlyChrSelectGC::decrypt_char_data(secondary_card_character_save_buffer);
    if (check_slot_b_card_save() == CARD_SAVE_CHECK_OK) {
        return;
    }
}

void TAdSinglePlyChrSelectGC::prepare_save_data(void) {
    s32 r = TAdEnterSerialAccessGC::get_serial_seed();
    chr_select_serial_seeds[1] = r;
    chr_select_serial_seeds[0] = r;
    memcpy(card_character_save_buffer->get_selected_slot(), selected_character_data, sizeof(*selected_character_data));
    memcpy(card_character_save_buffer->get_selected_record(), active_character_save_record,
           sizeof(*active_character_save_record));
    TAdSinglePlyChrSelectGC::encrypt_save_data(card_character_save_buffer);
    TAdSinglePlyChrSelectGC::save_character_file(1);
}

s32 TAdSinglePlyChrSelectGC::encrypt_and_save(void) {
    s32 seed;
    seed = TAdEnterSerialAccessGC::get_serial_result();
    chr_select_serial_seeds[1] = seed;
    chr_select_serial_seeds[0] = seed;
    TAdSinglePlyChrSelectGC::encrypt_save_data(secondary_card_character_save_buffer);
    TAdSinglePlyChrSelectGC::save_character_file(0);
    return 1;
}

s32 TAdSinglePlyChrSelectGC::write_encrypted_save(void) {
    s32 seed;
    seed = TAdEnterSerialAccessGC::get_serial_seed();
    chr_select_serial_seeds[1] = seed;
    chr_select_serial_seeds[0] = seed;
    TAdSinglePlyChrSelectGC::encrypt_save_data(card_character_save_buffer);
    TAdSinglePlyChrSelectGC::save_character_file(1);
    return 1;
}

void TAdSinglePlyChrSelectGC::decrypt_char_data(CharacterFile *file) {
    CharacterFile *a = new CharacterFile;
    CharacterFile *b = new CharacterFile;
    *a = *file;
    chr_select_rng_state.set_seed(chr_select_serial_seeds[1]);
    chr_select_rng_state.make_shuffle();
    chr_select_rng_state.unshuffle((const u8 *)a, (u8 *)b, 0x1156C);
    *file = *b;
    delete b;
    delete a;
    chr_select_rng_state.set_seed(chr_select_serial_seeds[0]);
    chr_select_rng_state.apply_rng_cipher(file, 0x1156C);
    chr_select_rng_state.set_seed(file->get_cipher_seed());
    chr_select_rng_state.xor_buffer(file, 0x11568);
}

void TAdSinglePlyChrSelectGC::encrypt_save_data(CharacterFile *file) {
    CharacterFile *a;
    CharacterFile *b;
    file->set_cipher_seed((s32)(chr_select_rng_state.next()));
    file->set_checksum(0);
    file->set_checksum((s32)(calc_crc32_bitwise((u8 *)file, 0x1156C)));
    chr_select_rng_state.set_seed(file->get_cipher_seed());
    chr_select_rng_state.xor_buffer(file, 0x11568);
    chr_select_rng_state.set_seed(chr_select_serial_seeds[0]);
    chr_select_rng_state.apply_rng_cipher(file, 0x1156C);
    a = new CharacterFile;
    b = new CharacterFile;
    *a = *file;
    chr_select_rng_state.set_seed(chr_select_serial_seeds[1]);
    chr_select_rng_state.make_shuffle();
    chr_select_rng_state.permute_save_blocks((const u8 *)a, (u8 *)b, (u32)0x1156C);
    *file = *b;
    delete b;
    delete a;
}

void TAdSinglePlyChrSelectGC::build_save_file() {
    const CardSaveMetadataBlock *metadata =
        reinterpret_cast<const CardSaveMetadataBlock *>(&pso_character_card_filename);
    CardSaveDescriptor f;
    memset(&f, 0, sizeof(f));
    strcpy(f.filename, metadata->episode.game_name);
    strcpy(f.title, metadata->guild_card.comment);
    memcpy(f.key, metadata->episode.icon, sizeof(f.key));
    set_card_banner_and_icon(&f, 1);
    f.pad_4c = 1;
    f.pad_4e = 1;
    f.pad_50 = 0;
    f.omit_title_space = 0;
    f.data = (u8 *)guild_card_save_payload;
    f.size = 0xE28C;
    TAdPlayerLoadGC::build_save_file_image(guild_card_save_file_buffer, &f);
    release_card_banner_and_icon(&f);
}

void TAdSinglePlyChrSelectGC::build_default_save_file() {
    const CardSaveMetadataBlock *metadata =
        reinterpret_cast<const CardSaveMetadataBlock *>(&pso_character_card_filename);
    CardSaveDescriptor f;
    memset(&f, 0, sizeof(f));
    strcpy(f.filename, metadata->episode.game_name);
    strcpy(f.title, metadata->episode.comment);
    memcpy(f.key, metadata->episode.icon, sizeof(f.key));
    set_card_banner_and_icon(&f, 0);
    f.pad_4c = 1;
    f.pad_4e = 1;
    f.pad_50 = 0;
    f.omit_title_space = 0;
    f.data = (u8 *)system_save_payload;
    f.size = 284;
    TAdPlayerLoadGC::build_save_file_image(system_save_file_buffer, &f);
    release_card_banner_and_icon(&f);
}

void TAdSinglePlyChrSelectGC::save_character_file(int use_primary) {
    const CardSaveMetadataBlock *metadata =
        reinterpret_cast<const CardSaveMetadataBlock *>(&pso_character_card_filename);
    CardSaveDescriptor f;
    memset(&f, 0, sizeof(f));
    strcpy(f.filename, metadata->episode.game_name);
    strcpy(f.title, metadata->character.comment);
    memcpy(f.key, metadata->character.icon, sizeof(f.key));
    set_card_banner_and_icon(&f, 2);
    f.pad_4c = 1;
    f.pad_4e = 1;
    f.pad_50 = 0;
    f.omit_title_space = 0;
    if (use_primary != 0) {
        f.data = (u8 *)card_character_save_buffer;
    } else {
        f.data = (u8 *)secondary_card_character_save_buffer;
    }
    f.size = 0x1156C;
    TAdPlayerLoadGC::build_save_file_image(character_save_file_buffer, &f);
    release_card_banner_and_icon(&f);
    if (use_primary != 0) {
        TAdSinglePlyChrSelectGC::decrypt_char_data(card_character_save_buffer);
    } else {
        TAdSinglePlyChrSelectGC::decrypt_char_data(secondary_card_character_save_buffer);
    }
}

void TAdSinglePlyChrSelectGC::reset_character_data(void) {
    s32 i;
    TPlyInventoryItem *result;

    if (selected_character_data != NULL) {
        result = card_character_save_buffer->get_selected_slot()->chardata.m_inventory.get_items();
        i = 0;
        do {
            result->clear();
            i += 1;
            result++;
        } while (i < 30);
        selected_character_data->m_inventory.m_num_items = 0;
        init_class_starting_inventory(selected_character_data);
        TPlyCharData *character = selected_character_data;
        init_character_stats_for_level(character->m_disp_part2.char_class, character, character->m_stats.level);
        selected_character_data->reset_technique_levels();
        selected_character_data->m_stats.meseta = 0;
    }
    if (active_character_save_record != NULL) {
        memset(active_character_save_record->bank_items, 0, sizeof(active_character_save_record->bank_items));
        active_character_save_record->bank_item_count = 0;
        active_character_save_record->bank_meseta = 0;
        memset(&active_character_save_record->challenge, 0, sizeof(active_character_save_record->challenge));
    }
}

s32 TAdSinglePlyChrSelectGC::save_online_character(void) {
    CharacterFile *file;
    s32 cw;
    s32 inst;
    s32 obj;
    u8 *buf;
    if (TLobby::connection_lost == 1) {
        if (active_character_save_record != NULL) {
            active_character_save_record->save_count++;
            return active_character_save_record->save_count;
        }
        return 0;
    }
    if (selected_character_data != NULL && active_character_save_record != NULL && card_character_save_buffer != NULL) {
        stop_pad_rumble();
        character_save_card_slot = (s8)TAdSinglePlyChrSelectGC::get_chr_select_state();
        if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
            if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                TLobby::disconnect_protocol();
            }
            return 0;
        }
        while (poll_memcard_result(character_save_card_slot) != 0) {
            if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                    TLobby::disconnect_protocol();
                }
                return 0;
            }
            TAdSinglePlyChrSelectGC::render_frame();
            render_tick();
        }
        if (TAdPlayerLoadGC::find_card_file(character_save_card_slot, pso_character_card_filename.filename) !=
            MEMCARD_RESULT_OK) {
            if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                TLobby::disconnect_protocol();
            }
            return 0;
        }
        obj = character_save_file_block_count << 13;
        buf = (u8 *)alloc(obj);
        memset(buf, 0, obj);
        while (start_memcard_read(character_save_card_slot, pso_character_card_filename.filename, buf,
                                  character_save_file_block_count) != 0) {
            if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                    TLobby::disconnect_protocol();
                }
                if (buf != 0) {
                    safe_free(buf);
                }
                return 0;
            }
            TAdSinglePlyChrSelectGC::render_frame();
            render_tick();
        }
        while (poll_memcard_result(character_save_card_slot) != 0) {
            if (TAdPlayerLoadGC::probe_card_slot(character_save_card_slot) != 1) {
                if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                    TLobby::disconnect_protocol();
                }
                if (buf != 0) {
                    safe_free(buf);
                }
                return 0;
            }
            TAdSinglePlyChrSelectGC::render_frame();
            render_tick();
        }
        chr_select_serial_seeds[0] = chr_select_serial_seeds[1] = TAdEnterSerialAccessGC::get_serial_seed();
        file = new CharacterFile;
        memset(file, 0, sizeof(*file));
        memcpy(file, buf + sizeof(CardSaveHeader), sizeof(CharacterFile));
        TAdSinglePlyChrSelectGC::decrypt_char_data(file);
        if (TAdSinglePlyChrSelectGC::compare_save_headers(
                file->get_selected_record(), get_character_save_record(0xFFFF), file,
                TAdSinglePlyChrSelectGC::get_instance()) != CARD_SAVE_CHECK_OK) {
            if (buf != 0) {
                safe_free(buf);
            }
            if (file != NULL) {
                delete file;
            }
            if (TAdSinglePlyChrSelectGC::get_game_mode() == 1) {
                TLobby::disconnect_protocol();
            }
            return 0;
        }
        if (buf != 0) {
            safe_free(buf);
        }
        if (file != NULL) {
            delete file;
        }
        if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE &&
            poll_memcard_result(character_save_card_slot) == 0) {
            sync_char_select_state();
            char_select_check_stub();
            TAdSinglePlyChrSelectGC::update_play_time();
            TAdSinglePlyChrSelectGC::set_global_flags(1);
            active_character_save_record->save_count++;
            TAdSinglePlyChrSelectGC::increment_counter();
            memcpy(card_character_save_buffer->get_selected_slot(), selected_character_data,
                   sizeof(*selected_character_data));
            memcpy(card_character_save_buffer->get_selected_record(), active_character_save_record,
                   sizeof(*active_character_save_record));
            if (TAdSinglePlyChrSelectGC::get_game_mode() == 0) {
                s32 i;
                TPlyInventoryItem *p;
                p = reinterpret_cast<TPlyCharData *>(card_character_save_buffer->get_selected_slot())
                        ->m_inventory.get_items();
                for (i = 0; i < 30; i++) {
                    p->clear();
                    p++;
                }
                {
                    u8 *s = (u8 *)card_character_save_buffer->get_selected_slot();
                    *s = 0;
                }
                {
                    CharacterSaveRecord *q = card_character_save_buffer->get_selected_record();
                    memset(q->bank_items, 0, sizeof(q->bank_items));
                    q->bank_item_count = 0;
                    q->bank_meseta = 0;
                }
            }
            *(s32 *)((u8 *)card_character_save_buffer->get_selected_slot() + 0x36C) = 0;
            chr_select_serial_seeds[0] = chr_select_serial_seeds[1] = TAdEnterSerialAccessGC::get_serial_seed();
            TAdSinglePlyChrSelectGC::encrypt_save_data(card_character_save_buffer);
            TAdSinglePlyChrSelectGC::save_character_file(1);
            if (start_character_file_write() == 0) {
                card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_CHARACTER_WRITE;
            }
        }
        return active_character_save_record->save_count;
    }
    return 0;
}

s32 TAdSinglePlyChrSelectGC::increment_frame() {
    if (active_character_save_record != NULL) {
        active_character_save_record->save_count = (s32)(active_character_save_record->save_count + 1);
        return active_character_save_record->save_count;
    }
    return 0;
}

s32 TAdSinglePlyChrSelectGC::get_player_count() {
    if (active_character_save_record != NULL) {
        return active_character_save_record->creation_seconds;
    }
    return 0;
}

s32 TAdSinglePlyChrSelectGC::update_elapsed_time(CharacterSaveRecord *record) {
    DateStamp date;
    s32 start_seconds;
    s32 end_seconds;

    if (record != NULL) {
        DateToSeconds(&char_select_date_stamp.stamp, (int *)(&start_seconds));
        getDateStamp(&date);
        DateToSeconds(&date, (int *)(&end_seconds));
        record->play_time += end_seconds - start_seconds;
        return record->play_time;
    }
    return 0;
}

s32 TAdSinglePlyChrSelectGC::update_play_time() {
    s32 start_seconds;
    s32 end_seconds;
    if ((void *)(*(u8 **)&active_character_save_record) != NULL) {
        DateToSeconds(&char_select_date_stamp.stamp, (int *)(&start_seconds));
        getDateStamp(&char_select_date_stamp.stamp);
        DateToSeconds(&char_select_date_stamp.stamp, (int *)(&end_seconds));
        *(s32 *)((s8 *)(*(u8 **)&active_character_save_record) + 0xC) =
            (s32)(*(s32 *)((s8 *)(*(u8 **)&active_character_save_record) + 0xC) + (end_seconds - start_seconds));
        return *(s32 *)((s8 *)(*(u8 **)&active_character_save_record) + 0xC);
    }
    return 0;
}

s32 TAdSinglePlyChrSelectGC::init_and_register(CharacterFile *source) {
    CharacterFile *allocation;
    u32 type;
    u32 actual_sum;

    allocation = new CharacterFile;
    *allocation = *source;
    type = allocation->get_checksum();
    allocation->set_checksum(0);
    actual_sum = calc_crc32_bitwise((u8 *)allocation, 0x1156C);
    delete allocation;
    if (type == actual_sum) {
        return 1;
    }
    return 0;
}

u32 calc_crc32_bitwise(u8 *data, u32 size) {
    u32 crc = -1;
    u32 i;
    for (i = 0; i < size; i++) {
        s32 j;
        crc ^= data[i];
        for (j = 0; j < 8; j++) {
            u32 bit0 = crc & 1;
            crc >>= 1;
            if (bit0 != 0) {
                crc ^= 0xEDB88320;
            }
        }
    }
    return crc ^ 0xFFFFFFFF;
}

void init_timestamped_data(void) {
    DateStamp date;

    stop_pad_rumble();
    memset(guild_card_save_payload, 0, sizeof(*guild_card_save_payload));
    getDateStamp(&date);
    DateToSeconds(&date, (int *)&guild_card_save_payload->timestamp_seconds);
    TAdSinglePlyChrSelectGC::set_save_slot(0);
}

void TAdSinglePlyChrSelectGC::reset_save_header() {
    DateStamp now;
    u64 serial_number;
    memset(system_save_payload, 0, sizeof(*system_save_payload));
    system_save_payload->music_stream_gain = -50;
    system_save_payload->cue_stream_gain = 0;
    system_save_payload->language = TLanguage::get_default_language();
    system_save_payload->clock_offset_frames = default_clock_offset_frames();
    system_save_payload->udp_option = 0;
    system_save_payload->surround_sound = 0;
    TAdPlayerLoadGC::reset_load_state(0, &serial_number);
    memmove(&system_save_payload->serial_number, &serial_number, sizeof(serial_number));
    getDateStamp(&now);
    DateToSeconds(&now, (int *)&system_save_payload->serial_seed);
}

void init_fresh_character_card(void) {
    TPlyCharData *chr;
    CharacterSaveRecord *card;
    s32 i;
    stop_pad_rumble();
    chr = TAdSinglePlyChrSelectGC::get_char_index(0xFFFF);
    card = get_character_save_record(0xFFFF);
    memset(chr, 0, sizeof(*chr));
    reset_char_appearance_callback();
    begin_action_from_char_select();
    memset(card, 0, sizeof(*card));
    getDateStamp(&char_select_date_stamp.stamp);
    DateToSeconds(&char_select_date_stamp.stamp, (int *)(&card->creation_seconds));
    card->magic = 0xA205B064;
    card->play_time = 0;
    card->flags = 0;
    card->save_count = 1;
    memcpy(card->account, get_account_entry(0), sizeof(card->account));
    memcpy(card->user_name, get_account_login_password(0), sizeof(card->user_name));
    clear_all_story_flags();
    card->bank_item_count = 0;
    card->bank_meseta = 0;
    for (i = 0; i < ARRAY_COUNT(card->bank_items); i++) {
        card->bank_items[i].init();
    }
    card->load_symbol_chat_data();
    set_default_card_window_flags(card);
    init_default_short_list_order(card->short_list_order);
}

s32 TAdSinglePlyChrSelectGC::free_buffer() {
    if (guild_card_save_file_buffer != NULL) {
        safe_free(guild_card_save_file_buffer);
        guild_card_save_file_buffer = NULL;
        return 1;
    }
    return 0;
}

s32 TAdSinglePlyChrSelectGC::free_data() {
    if (system_save_file_buffer != NULL) {
        safe_free(system_save_file_buffer);
        system_save_file_buffer = NULL;
        return 1;
    }
    return 0;
}

s32 buffer_init(void) {
    s32 size;

    if (guild_card_save_file_buffer == NULL) {
        size = guild_card_save_file_block_count << 13;
        guild_card_save_file_buffer = (u8 *)alloc(size);
        memset(guild_card_save_file_buffer, 0, size);
        return 1;
    }
    return 0;
}

s32 alloc_global_buffer(void) {
    s32 size;

    if (system_save_file_buffer == NULL) {
        size = system_save_file_block_count << 13;
        system_save_file_buffer = (u8 *)alloc(size);
        memset(system_save_file_buffer, 0, size);
        return 1;
    }
    return 0;
}

s32 TAdSinglePlyChrSelectGC::free() {
    if (character_save_file_buffer != NULL) {
        safe_free(character_save_file_buffer);
        character_save_file_buffer = NULL;
        return 1;
    }
    return 0;
}

s32 init_buffer(void) {
    s32 size;

    if (character_save_file_buffer == NULL) {
        size = character_save_file_block_count << 13;
        character_save_file_buffer = (u8 *)alloc(size);
        memset(character_save_file_buffer, 0, size);
        return 1;
    }
    return 0;
}

void TAdSinglePlyChrSelectGC::run_save_load_sequence(void) {
    switch (card_load_sequence_state) {
    case CARD_LOAD_SEQUENCE_INIT_FRESH_CHARACTER_CARD:
        init_fresh_character_card();
        card_load_sequence_state = CARD_LOAD_SEQUENCE_PREPARE_SAVE_DATA;
        break;
    case CARD_LOAD_SEQUENCE_INIT_BATTLE_SELECTION:
        init_battle_selection();
        char_select_check_stub();
        card_load_sequence_state = CARD_LOAD_SEQUENCE_PREPARE_SAVE_DATA;
        break;
    case CARD_LOAD_SEQUENCE_PREPARE_SAVE_DATA:
        TAdSinglePlyChrSelectGC::prepare_save_data();
        card_load_sequence_state = CARD_LOAD_SEQUENCE_START_CHARACTER_WRITE;
        break;
    case CARD_LOAD_SEQUENCE_START_CHARACTER_WRITE:
        if (start_character_file_write() == 0) {
            card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_CHARACTER_WRITE;
            break;
        }
    default:
        break;
    case CARD_LOAD_SEQUENCE_WAIT_CHARACTER_WRITE:
        stop_pad_rumble();
        if (poll_memcard_result(character_save_card_slot) == 0) {
            card_load_sequence_state = CARD_LOAD_SEQUENCE_IDLE;
            TAdSinglePlyChrSelectGC::reset_quest_id();
            memcard_access_active = 0;
            break;
        }
        break;
    case CARD_LOAD_SEQUENCE_START_CHARACTER_READ:
        if (TAdSinglePlyChrSelectGC::load_chr_select_slot() == 0) {
            card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_CHARACTER_READ;
            break;
        }
        break;
    case CARD_LOAD_SEQUENCE_WAIT_CHARACTER_READ:
        stop_pad_rumble();
        if (poll_memcard_result(character_save_card_slot) == 0) {
            card_load_sequence_state = CARD_LOAD_SEQUENCE_APPLY_LOADED_CHARACTER;
            break;
        }
        break;
    case CARD_LOAD_SEQUENCE_APPLY_LOADED_CHARACTER:
        TAdSinglePlyChrSelectGC::apply_loaded_character(0);
        card_load_sequence_state = CARD_LOAD_SEQUENCE_IDLE;
        TAdSinglePlyChrSelectGC::reset_quest_id();
        memcard_access_active = 0;
        break;
    case CARD_LOAD_SEQUENCE_START_CHARACTER_WRITE_UNUSED:
        if (start_character_file_write() == 0) {
            card_load_sequence_state = CARD_LOAD_SEQUENCE_WAIT_CHARACTER_WRITE;
            break;
        }
        break;
    case CARD_LOAD_SEQUENCE_WAIT_CHARACTER_WRITE_UNUSED:
        stop_pad_rumble();
        if (poll_memcard_result(character_save_card_slot) == 0) {
            card_load_sequence_state = CARD_LOAD_SEQUENCE_IDLE;
            TAdSinglePlyChrSelectGC::reset_quest_id();
            memcard_access_active = 0;
            break;
        }
        break;
    case CARD_LOAD_SEQUENCE_WAIT_GUILD_CARD_READ:
        stop_pad_rumble();
        if (poll_memcard_result(card_load_channel) == 0) {
            card_load_sequence_state = CARD_LOAD_SEQUENCE_VERIFY_GUILD_CARD;
            break;
        }
        break;
    case CARD_LOAD_SEQUENCE_VERIFY_GUILD_CARD:
        load_and_verify_data(0);
        card_load_sequence_state = CARD_LOAD_SEQUENCE_IDLE;
        TAdSinglePlyChrSelectGC::reset_quest_id();
        memcard_access_active = 0;
        break;
    case CARD_LOAD_SEQUENCE_WAIT_GUILD_CARD_WRITE:
        stop_pad_rumble();
        if (poll_memcard_result(card_load_channel) == 0) {
            card_load_sequence_state = CARD_LOAD_SEQUENCE_IDLE;
            TAdSinglePlyChrSelectGC::reset_quest_id();
            memcard_access_active = 0;
            break;
        }
        break;
    case CARD_LOAD_SEQUENCE_WAIT_SYSTEM_FILE_WRITE:
        if (poll_memcard_result(system_save_card_channel) == 0) {
            card_load_sequence_state = CARD_LOAD_SEQUENCE_IDLE;
            memcard_access_active = 0;
            break;
        }
        break;
    case CARD_LOAD_SEQUENCE_WAIT_SYSTEM_FILE_READ_KEEP:
        if (poll_memcard_result(system_save_card_channel) == 0) {
            TAdSinglePlyChrSelectGC::verify_save_checksum(1);
            if (card_load_followup_pending != 0) {
                card_load_followup_pending = 0;
                TAdSinglePlyChrSelectGC::load_selected_char();
                break;
            }
            card_load_sequence_state = CARD_LOAD_SEQUENCE_IDLE;
            memcard_access_active = 0;
            break;
        }
        break;
    case CARD_LOAD_SEQUENCE_WAIT_SYSTEM_FILE_READ:
        if (poll_memcard_result(system_save_card_channel) == 0) {
            TAdSinglePlyChrSelectGC::verify_save_checksum(0);
            if (card_load_followup_pending != 0) {
                card_load_followup_pending = 0;
                TAdSinglePlyChrSelectGC::load_selected_char();
                break;
            }
            card_load_sequence_state = CARD_LOAD_SEQUENCE_IDLE;
            memcard_access_active = 0;
            break;
        }
        break;
    case CARD_LOAD_SEQUENCE_WAIT_SLOT_B_CHARACTER_WRITE:
        stop_pad_rumble();
        if (poll_memcard_result(1) == 0) {
            card_load_sequence_state = CARD_LOAD_SEQUENCE_IDLE;
            memcard_access_active = 0;
            break;
        }
        break;
    case CARD_LOAD_SEQUENCE_WAIT_SLOT_A_CHARACTER_WRITE:
        stop_pad_rumble();
        if (poll_memcard_result(0) == 0) {
            card_load_sequence_state = CARD_LOAD_SEQUENCE_IDLE;
            memcard_access_active = 0;
            break;
        }
        break;
    case CARD_LOAD_SEQUENCE_WAIT_SLOT_B_CHARACTER_READ:
        stop_pad_rumble();
        if (poll_memcard_result(1) == 0) {
            card_load_sequence_state = CARD_LOAD_SEQUENCE_DECRYPT_SLOT_B_CHARACTER;
            break;
        }
        break;
    case CARD_LOAD_SEQUENCE_DECRYPT_SLOT_B_CHARACTER:
        decrypt_secondary_card_buffer();
        card_load_sequence_state = CARD_LOAD_SEQUENCE_IDLE;
        memcard_access_active = 0;
        break;
    case CARD_LOAD_SEQUENCE_WAIT_SLOT_B_SYSTEM_FILE_READ:
        if (poll_memcard_result(1) == 0) {
            TAdSinglePlyChrSelectGC::verify_save_checksum();
            if (card_load_followup_pending != 0) {
                card_load_followup_pending = 0;
                poll_secondary_card_load();
                break;
            }
            card_load_sequence_state = CARD_LOAD_SEQUENCE_IDLE;
            memcard_access_active = 0;
        }
        break;
    }
}

void TAdSinglePlyChrSelectGC::release_all() {
    TAdSinglePlyChrSelectGC::free_char_data_slots(&chr_select_buffer_ptr_table);
    chr_select_request_buffer.clear_slot_lists();
    if (selected_character_data != NULL) {
        delete selected_character_data;
    }
    if ((void *)(*(u8 **)&active_character_save_record) != NULL) {
        ::operator delete(((void *)((*(u8 **)&active_character_save_record))));
    }
    if ((void *)(*(u8 **)&guild_card_save_payload) != NULL) {
        ::operator delete(((void *)((*(u8 **)&guild_card_save_payload))));
    }
    if (card_character_save_buffer != NULL) {
        delete card_character_save_buffer;
    }
    TAdSinglePlyChrSelectGC::free();
    TAdSinglePlyChrSelectGC::free_buffer();
    TAdSinglePlyChrSelectGC::free_data();
}

void TAdSinglePlyChrSelectGC::init_char_select_globals() {
    u32 seconds;
    CharacterFile *card;
    CharacterSaveRecord *record;
    GuildCardSaveData *guild;

    TAdSinglePlyChrSelectGC::selection_index = 0;
    card_load_followup_pending = 0;
    TAdSinglePlyChrSelectGC::alloc_char_records(&chr_select_buffer_ptr_table);
    chr_select_request_buffer.reset_slot_lists();
    {
        DVDDiskID *id = DVDGetCurrentDiskID();
        strncpy(chr_select_game_name_buffer, id->gameName, sizeof(chr_select_game_name_buffer));
    }
    getDateStamp(&char_select_date_stamp.stamp);
    DateToSeconds(&char_select_date_stamp.stamp, (int *)&seconds);
    // The time varies the order in which the save buffers are allocated.
    switch (seconds % 24) {
    default:
        card = new CharacterFile;
        card_character_save_buffer = card;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        system_save_payload = new SystemSaveData;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        break;
    case 1:
        card = new CharacterFile;
        card_character_save_buffer = card;
        system_save_payload = new SystemSaveData;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        break;
    case 2:
        card = new CharacterFile;
        card_character_save_buffer = card;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        system_save_payload = new SystemSaveData;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 3:
        card = new CharacterFile;
        card_character_save_buffer = card;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        system_save_payload = new SystemSaveData;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 4:
        card = new CharacterFile;
        card_character_save_buffer = card;
        system_save_payload = new SystemSaveData;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 5:
        card = new CharacterFile;
        card_character_save_buffer = card;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        system_save_payload = new SystemSaveData;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 6:
        system_save_payload = new SystemSaveData;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        card = new CharacterFile;
        card_character_save_buffer = card;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 7:
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        system_save_payload = new SystemSaveData;
        card = new CharacterFile;
        card_character_save_buffer = card;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 8:
        card = new CharacterFile;
        card_character_save_buffer = card;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        system_save_payload = new SystemSaveData;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 9:
        card = new CharacterFile;
        card_character_save_buffer = card;
        system_save_payload = new SystemSaveData;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 10:
        card = new CharacterFile;
        card_character_save_buffer = card;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        system_save_payload = new SystemSaveData;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 11:
        card = new CharacterFile;
        card_character_save_buffer = card;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        system_save_payload = new SystemSaveData;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 12:
        system_save_payload = new SystemSaveData;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        card = new CharacterFile;
        card_character_save_buffer = card;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 13:
        system_save_payload = new SystemSaveData;
        card = new CharacterFile;
        card_character_save_buffer = card;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 14:
        system_save_payload = new SystemSaveData;
        card = new CharacterFile;
        card_character_save_buffer = card;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 15:
        system_save_payload = new SystemSaveData;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        card = new CharacterFile;
        card_character_save_buffer = card;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 16:
        system_save_payload = new SystemSaveData;
        card = new CharacterFile;
        card_character_save_buffer = card;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 17:
        system_save_payload = new SystemSaveData;
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        card = new CharacterFile;
        card_character_save_buffer = card;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 18:
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        card = new CharacterFile;
        card_character_save_buffer = card;
        system_save_payload = new SystemSaveData;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 19:
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        card = new CharacterFile;
        card_character_save_buffer = card;
        system_save_payload = new SystemSaveData;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 20:
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        system_save_payload = new SystemSaveData;
        card = new CharacterFile;
        card_character_save_buffer = card;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 21:
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        card = new CharacterFile;
        card_character_save_buffer = card;
        system_save_payload = new SystemSaveData;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 22:
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        system_save_payload = new SystemSaveData;
        card = new CharacterFile;
        card_character_save_buffer = card;
        selected_character_data = new TPlyCharData;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        break;
    case 23:
        guild = new GuildCardSaveData;
        guild_card_save_payload = guild;
        record = new CharacterSaveRecord;
        active_character_save_record = record;
        selected_character_data = new TPlyCharData;
        card = new CharacterFile;
        card_character_save_buffer = card;
        system_save_payload = new SystemSaveData;
        break;
    }
    memset(selected_character_data, 0, sizeof(*selected_character_data));
    memset(active_character_save_record, 0, sizeof(*active_character_save_record));
    memset(card_character_save_buffer, 0, sizeof(*card_character_save_buffer));
    memset(system_save_payload, 0, sizeof(*system_save_payload));
    TAdSinglePlyChrSelectGC::reset_save_header();
    init_timestamped_data();
    character_save_file_block_count = 11;
    guild_card_save_file_block_count = 10;
    system_save_file_block_count = 3;
    init_buffer();
    buffer_init();
    alloc_global_buffer();
    card_load_sequence_state = CARD_LOAD_SEQUENCE_IDLE;
    character_save_card_slot = (s32)(s8)TAdSinglePlyChrSelectGC::get_chr_select_state();
    card_load_channel = (s32)(s8)TAdSinglePlyChrSelectGC::get_chr_select_state();
    {
        s32 g = TAdEnterSerialAccessGC::get_serial_seed();
        chr_select_serial_seeds[0] = chr_select_serial_seeds[1] = g;
    }
    {
        s8 buf[6];
        s32 i;
        for (i = 0; i < ARRAY_COUNT(buf); i++) {
            buf[i] = 0;
        }
        lbl_80513918[0] = buf[3] | ((buf[2] << 8) | ((buf[0] << 24) | (buf[1] << 16)));
        lbl_80513918[1] = buf[5] | ((buf[4] << 8) | ((buf[2] << 24) | (buf[3] << 16)));
    }
    TAdSinglePlyChrSelectGC::set_state(0);
    TAdSinglePlyChrSelectGC::set_chr_select_state(1);
    TAdSinglePlyChrSelectGC::set_save_slot(0);
}

void TAdSinglePlyChrSelectGC::free_callbacks() {
    if (secondary_card_character_save_buffer != NULL) {
        delete secondary_card_character_save_buffer;
        secondary_card_character_save_buffer = NULL;
    }
    if (secondary_card_system_save_payload != NULL) {
        ::operator delete(secondary_card_system_save_payload);
        secondary_card_system_save_payload = NULL;
    }
}

void TAdSinglePlyChrSelectGC::alloc_char_buffers() {
    secondary_card_character_save_buffer = new CharacterFile;
    secondary_card_system_save_payload = new SystemSaveData;
    memset(secondary_card_character_save_buffer, 0, sizeof(CharacterFile));
    memset(secondary_card_system_save_payload, 0, sizeof(SystemSaveData));
}

int TAdSinglePlyChrSelectGC::get_serial_seed() {
    return TAdEnterSerialAccessGC::get_serial_seed();
}

s32 TAdEnterSerialAccessGC::get_serial_result() {
    return secondary_card_system_save_payload->serial_seed;
}

s32 TAdEnterSerialAccessGC::get_serial_seed() {
    return system_save_payload->serial_seed;
}

CharacterSaveRecord *get_character_save_record(u32 client) {
    if (is_split_screen()) {
        if (client == NO_ENTITY_ID) {
            return get_split_screen_character_save_record(0U);
        }
        return get_split_screen_character_save_record(client);
    }
    return active_character_save_record;
}

TPlyCharData *TAdSinglePlyChrSelectGC::get_char_index(unsigned int index) {
    if (is_split_screen()) {
        if (index == 0xFFFF) {
            return get_char_table_entry(0);
        }
        return get_char_table_entry(index);
    }
    return selected_character_data;
}

// render_frame calls this inline; OfflineGameScene defines it the same way, and its copy is the one linked.
inline void TCameraCtrl::set_mode(int mode) {
    camera_mode = mode;
}

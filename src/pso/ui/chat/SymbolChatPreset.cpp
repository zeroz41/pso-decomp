#include "pso/system/SoundEffect.h"
#include "pso/system/memory.h"
#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/system/ResourceFile.h"
#include "types.h"
#include "pso/ui/chat/SymbolChatCommand.h"
#include "pso/ui/chat/SymbolChatPreset.h"
#include <string.h>

#include "pso/network/protocol/subcmd_6x.h"
#include "pso/ui/chat/TWindowSubSymbolChat.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/chat/TWindowChat.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/network/TGameProtocol.h"
#include "pso/system/byteswap.h"
#include <ginja/MemoryMove.h>
#include "pso/network/client_id.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "ArrayCount.h"
#include "pso/system/TextGroup.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/TLanguage.h"
#include "pso/ui/chat/TSymbolChatCapture.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/network/protocol/subcmd_6x_player.h"

static const s32 symbol_chat_sound_ids[9] = {
    0x53507, 0x52608, 0x52A09, 0x5250A, 0x5230B, 0x5250C, 0x5280D, 0x5250E, 0x53719,
};

extern SymbolChatPreset *selected_symbol_chat_preset;

SymbolChatPreset *selected_symbol_chat_preset;
unsigned char pending_symbol_chat_count;

const char *TWindowSubStatusDisp::get_message_10(s32 index) {
    return get_localized_text_entry(TEXT_GROUP_MENU, index);
}

void SymbolChatPreset::bswap_entry() {
    bswap_32(&flags);
    payload.byteswap_entry();
}

int SymbolChatPreset::is_initialized() {
    return flags & 1;
}

SymbolChatPreset *TWindowSubSymbolChat::get_instance() {
    return selected_symbol_chat_preset;
}

void init_symbol_chat_header(G_SymbolChat_6x07 *cmd) {
    cmd->subcommand = SUBCMD_6x07_SYMBOL_CHAT;
    cmd->size = sizeof(G_SymbolChat_6x07) / 4;
}

void G_SymbolChat_6x07::send() {
    bswap();
    broadcast_subcommand(this);
}

void SymbolChatPayload::byteswap_entry() {
    bswap_32(&appearance);
    {
        int i;
        for (i = 0; i < ARRAY_COUNT(object_parts); i++) {
            bswap_16(&object_parts[i]);
        }
    }
}

void G_SymbolChat_6x07::bswap() {
    bswap_header();
    bswap_32(&client_id);
    data.byteswap_entry();
}

SymbolChatPayload *SymbolChatPreset::get_data_ptr() {
    return &payload;
}

void clear_received_symbol_chat(void) {
    pending_symbol_chat_count = 0;
    symbol_chat_receive_buffer.clear_entries();
}

void symbol_chat_on_floor_free_stub(void) {}

void CharacterSaveRecord::load_symbol_chat_data() {
    s32 i;
    SymbolChatPreset *preset;
    u8 *data;
    SymbolChatPreset *e = symbol_chat_presets;
    data = load_disc_file("symbolchat.dat");
    move_data(e, data, sizeof(symbol_chat_presets));
    safe_free(data);
    for (i = 0; i < 6; i++) {
        e[i].bswap_entry();
        preset = get_symbol_chat_preset(i);
        preset->set_entry_name(TWindowSubStatusDisp::get_message_10(i + TEXT_MENU_SYMBOL_PRESET_HELLO));
    }
    for (; i < 12; i++) {
        e[i].bswap_entry();
        get_symbol_chat_preset(i)->clear_entries();
    }
}

void SymbolChatPreset::clear_entries() {
    s32 i;
    flags = 0;
    name[0] = 0;
    payload.appearance = 0;
    for (i = 0; i < ARRAY_COUNT(payload.object_parts); i++) {
        payload.object_parts[i] = 0xFF;
    }
    for (i = 0; i < ARRAY_COUNT(payload.parts); i++) {
        payload.parts[i].id = -1;
        payload.parts[i].x = 0;
        payload.parts[i].y = 0;
        payload.parts[i].flags = 0;
    }
}

SymbolChatPreset *TWindowChat::open_symbol_chat(s32 *index) {
    return get_symbol_chat_preset(*index);
}

SymbolChatPreset *get_symbol_chat_preset(s32 i) {
    CharacterSaveRecord *record = get_character_save_record(0xFFFF);
    SymbolChatPreset *presets = record->symbol_chat_presets;
    return &presets[i];
}

s32 is_symbol_chat_preset_in_use(const SymbolChatPreset *preset) {
    u32 flags;
    flags = preset->flags;
    if (flags & 1) {
        return 1;
    }
    return (flags & 2) != 0;
}

const char *SymbolChatPreset::get_symbol_chat_data() {
    if (!is_symbol_chat_preset_in_use(this)) {
        return TWindowSubStatusDisp::get_message_10(TEXT_MENU_SYMBOL_NOT_IN_USE);
    }
    if (name[0] == 0) {
        return TWindowSubStatusDisp::get_message_10(TEXT_MENU_SYMBOL_UNTITLED);
    }
    return name;
}

void TWindowSubSymbolChat::play_symbol_sound(s32 sound_index) {
    if ((sound_index >= 0) && (sound_index < ARRAY_COUNT(symbol_chat_sound_ids))) {
        play_sound_effect(symbol_chat_sound_ids[sound_index], 0, 0, 0);
    }
}

void SymbolChatPreset::update_selected_symbol() {
    if (is_initialized()) {
        TWindowSubSymbolChat::play_symbol_sound((payload.appearance >> 5) & 0xF);
    }
}

void TWindowSubSymbolChat::update_symbol_chat_result(s32 index) {
    selected_symbol_chat_preset = get_symbol_chat_preset(index);
}

s32 TWindowSubSymbolChat::count_instance_object_parts() {
    return get_instance()->count_object_parts();
}

s32 TWindowSubSymbolChat::count_instance_empty_slots() {
    return get_instance()->count_empty_slots();
}

void SymbolChatPreset::set_symbol_flags(s32 low_bits, s32 mode) {
    payload.appearance &= ~0x1F;
    payload.appearance |= mode * 4;
    payload.appearance |= low_bits;
    flags |= 1;
}

void SymbolChatPreset::set_object_part(s32 part_id, s32 color, s32 corner, s32 flip_u, s32 flip_v) {
    u16 *p = &payload.object_parts[corner];
    *p = part_id;
    *p |= color << 8;
    *p |= flip_u << 11;
    *p |= flip_v << 12;
    flags |= 1;
}

void SymbolChatPreset::add(s32 part_id, s32 x, s32 y, s32 flip_u, s32 flip_v) {
    s32 temp = find_free_entry(0);
    if (temp < 12) {
        set_entry(temp, part_id, x, y, flip_u, flip_v);
        flags |= 1;
    }
}

void SymbolChatPreset::set_entry(s32 index, s32 part_id, s32 x, s32 y, s32 flip_u, s32 flip_v) {
    SymbolChatPart *p = &payload.parts[index];
    p->id = part_id;
    p->x = x;
    p->y = y;
    p->flags = flip_u;
    p->flags |= flip_v * 2;
}

s32 is_object_part_set(const SymbolChatPreset *preset, s32 index) {
    return ((u8)preset->payload.object_parts[index] - 0xFF) != 0 ? 1 : 0;
}

void clear_object_part(SymbolChatPreset *preset, s32 index) {
    preset->payload.object_parts[index] = 0xFF;
}

void SymbolChatPreset::remove_slot_shift_down(s32 i) {
    if (i < ARRAY_COUNT(payload.parts) - 1) {
        SymbolChatPart *p = &payload.parts[i];
        move_words(p, p + 1, (ARRAY_COUNT(payload.parts) - 1 - i) * sizeof(SymbolChatPart) / sizeof(u32));
    }
    payload.parts[ARRAY_COUNT(payload.parts) - 1].id = -1;
    payload.parts[ARRAY_COUNT(payload.parts) - 1].x = 0;
    payload.parts[ARRAY_COUNT(payload.parts) - 1].y = 0;
    payload.parts[ARRAY_COUNT(payload.parts) - 1].flags = 0;
}

s32 SymbolChatPreset::find_free_entry(s32 i) {
    for (; i < ARRAY_COUNT(payload.parts); i++) {
        if (payload.parts[i].id == -1) {
            return i;
        }
    }
    return i;
}

s32 SymbolChatPreset::count_object_parts() {
    s32 n = 0;
    s32 i;
    for (i = 0; i < ARRAY_COUNT(payload.object_parts); i++) {
        s32 v = (u8)payload.object_parts[i];
        if (v != 0xFF) {
            n++;
        }
    }
    return n;
}

s32 SymbolChatPreset::count_empty_slots() {
    s32 n = 0;
    s32 i;
    for (i = 0; i < ARRAY_COUNT(payload.parts); i++) {
        if (payload.parts[i].id == -1) {
            n++;
        }
    }
    return n;
}

void SymbolChatPreset::set_symbol_index(s32 symbol_index) {
    payload.appearance &= ~0x1E0;
    payload.appearance |= symbol_index << 5;
    flags |= 1;
}

void SymbolChatPreset::set_capture_allowed(s32 enable) {
    s32 bit = enable;
    if (bit != 0) {
        bit = 1;
    }
    payload.appearance &= ~0x200;
    payload.appearance |= bit << 9;
    flags |= 1;
}

void SymbolChatPreset::set_entry_name(const char *text) {
    strncpy(name, text, sizeof(name) - 1);
    name[sizeof(name) - 1] = 0;
    flags |= 1;
}

int is_preset_capture_allowed(const SymbolChatPreset *preset) {
    return (preset->payload.appearance & 0x200) != 0;
}

void send_selected_symbol_chat(s32 *preset_index) {
    G_SymbolChat_6x07 packet;
    SymbolChatPreset *preset;
    init_symbol_chat_header(&packet);
    preset = get_symbol_chat_preset(*preset_index);
    packet.client_id = local_client_id;
    packet.data = preset->payload;
    packet.send();
}

SymbolChatPreset symbol_chat_receive_buffer;

void handle_6x07_symbol_chat(game_subcommand *subcommand) {
    G_SymbolChat_6x07 *command = static_cast<G_SymbolChat_6x07 *>(subcommand);
    SymbolChatPayload *p;
    TObjPlayer *player;
    command->bswap();
    p = &command->data;
    player = get_player_by_client_id(command->client_id);
    if (player != NULL) {
        capture_slot_symbol_chat(command->client_id, p);
        TWindowCtrl::open_balloon(player->get_entity_id(), p, 2, local_client_id);
        if (p->appearance & 0x200) {
            for (; static_cast<s8>(pending_symbol_chat_count) >= 1; pending_symbol_chat_count--) {
            }
            pending_symbol_chat_count++;
            *symbol_chat_receive_buffer.get_data_ptr() = *p;
        }
    }
}

const char *get_technique_name(u32 id) {
    return text_language_group_table[TEXT_GROUP_TECHNIQUE_NAMES][id];
}

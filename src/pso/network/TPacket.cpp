#include "types.h"
#include "pso/network/TPacket.h"
#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/network/TSocket.h"
#include "pso/network/TProtocol.h"
#include "pso/network/TLobby.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include <string.h>
#include "pso/ui/frontend/TAdDialingSelectGC.h"
#include "pso/ui/window/TWindowShortListCtrl.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/network/client_id.h"
#include "pso/network/TDialCut.h"

// Text reveal step per frame for each message speed value (0 = show the text at once).
const f32 text_reveal_step_table[4] = { 34.0f, 51.0f, 68.0f, 0.0f };

// Idle time allowed for each auto-disconnect option value.
const s32 auto_disconnect_time_table[6] = { 900, 1800, 2700, 3600, 0, 0 };

OBJECT_NAME(TPacket)

TPacket::TPacket(TObject *parent) : TUdpSocket(parent) {
    m_name = TPacket_name;
    clear_send_buffer();
}

TPacket::~TPacket() {
    close();
}

void TPacket::clear_send_buffer() {
    m_send_size = 0;
}

extern "C" {
u8 *deferred_packet_buffer;
s32 deferred_packet_buffer_used;
s32 lbl_805D5D00;
s32 deferred_packet_buffer_state;
}

void TPacket::append_command_to_batch_buffer(const void *cmd) {
    const u8 *src = (const u8 *)cmd;
    s32 n;
    s32 i;
    if (m_send_size + src[1] * 4 > 1460) {
        return;
    }
    n = src[1] * 4;
    for (i = 0; i < n; i++) {
        m_send_buffer[m_send_size++] = *src++;
    }
}

// Sends what the packet's send buffer holds, padded to a multiple of 4 bytes
// (TGameProtocol::run_task clears the buffer afterwards).
void TPacket::flush_packet_send_buffer() {
    s32 length;

    length = m_send_size;
    if (length > 0) {
        if (length & 3) {
            m_send_size = (length + 3);
            m_send_size &= ~0x3;
        }
        send(m_send_buffer, m_send_size);
    }
}

void alloc_work_buffer(void) {
    deferred_packet_buffer_used = 0;
    lbl_805D5D00 = 0;
    deferred_packet_buffer_state = 0;
    deferred_packet_buffer = new u8[DEFERRED_PACKET_BUFFER_SIZE];
    memset(deferred_packet_buffer, 0, DEFERRED_PACKET_BUFFER_SIZE);
}

void free_deferred_packet_buffer(void) {
    delete[] deferred_packet_buffer;
    deferred_packet_buffer = NULL;
}

void buffer_reset(void) {
    deferred_packet_buffer_used = 0;
    lbl_805D5D00 = 0;
    memset(deferred_packet_buffer, 0, DEFERRED_PACKET_BUFFER_SIZE);
    deferred_packet_buffer_state = 1;
}

void copy_packet(packet *pkt) {
    s32 len;

    len = to_be_uint16_t(pkt->pkt.header.size);
    if (deferred_packet_buffer_used + len <= DEFERRED_PACKET_BUFFER_SIZE) {
        memcpy(deferred_packet_buffer + deferred_packet_buffer_used, pkt, len);
        deferred_packet_buffer_used += len;
    }
}

void drain_deferred_packets() {
    deferred_packet_buffer_used = 0;
    deferred_packet_buffer_state = 2;
    s32 i;
    while ((i = deferred_packet_buffer_used) < DEFERRED_PACKET_BUFFER_SIZE) {
        packet *p = (packet *)(deferred_packet_buffer + i);
        u16 n = (u16)to_be_uint16_t(p->pkt.header.size);
        if (p->pkt.header.command == 0) {
            break;
        }
        TLobby::protocol_instance->handle_command(p);
        deferred_packet_buffer_used += n;
    }
}

void set_default_saved_options(CharacterSaveRecord *record) {
    if (record != NULL) {
        record->saved_options = SAVED_OPTION_CHOICE_SEARCH_DISABLED | SAVED_OPTION_KEYBOARD_ROMAJI |
                                SAVED_OPTION_KEYBOARD_JAPANESE_INPUT | SAVED_OPTION_RUMBLE;
    }
}

void set_saved_option_bits(s32 client_id, s32 bits, s32 keep_mask) {
    CharacterSaveRecord *character_save_record;

    character_save_record = get_character_save_record((u32)client_id);
    if (character_save_record != NULL) {
        character_save_record->saved_options &= keep_mask;
        character_save_record->saved_options |= bits;
    }
}

s32 test_saved_option(s32 client, s32 mask) {
    CharacterSaveRecord *character_save_record;

    character_save_record = get_character_save_record((u32)client);
    if (character_save_record == NULL) {
        return 0;
    }
    return (character_save_record->saved_options & mask) ? 1 : 0;
}

// Bits 8-9 of the client's character save record word at +0x10 (1 when the slot has no record).
s32 TWindowSubStatusDisp::get_message_speed_option(s32 client_id) {
    if (client_id >= 4) {
        client_id = local_client_id;
    }
    CharacterSaveRecord *record = get_character_save_record(client_id);
    if (record == NULL) {
        return 1;
    }
    return ((u32)record->saved_options >> 8) & 3;
}

f32 TWindowSubStatusDisp::get_text_reveal_step(s32 client_id) {
    return text_reveal_step_table[get_message_speed_option(client_id)];
}

// Bits 10-12 of the client's character save record word at +0x10 (the auto-disconnect option).
s32 get_auto_disconnect_option(u32 client) {
    CharacterSaveRecord *record = get_character_save_record(client);
    if (record == NULL) {
        return 0;
    }
    return ((u32)record->saved_options >> 10) & 7;
}

s32 get_idle_timeout_limit(u32 client_id) {
    return auto_disconnect_time_table[get_auto_disconnect_option(client_id)];
}

// Bits 13-15 of the client's character save record word at +0x10.
s32 get_player_status_text_mode(s32 client_id) {
    CharacterSaveRecord *record = get_character_save_record(client_id);
    if (record == NULL) {
        return 0;
    }
    return ((u32)record->saved_options >> 13) & 7;
}

// Bits 16-17 of the client's character save record word at +0x10 (the short list's saved page).
s32 TWindowShortListCtrl::get_saved_page(s32 client_id) {
    CharacterSaveRecord *record = get_character_save_record(client_id);
    if (record == NULL) {
        return 0;
    }
    return ((u32)record->saved_options >> 16) & 3;
}

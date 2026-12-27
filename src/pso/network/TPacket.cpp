#include "types.h"
#include "pso/network/TPacket.h"
#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/network/TSocket.h"
#include "pso/network/TProtocol.h"
#include "pso/network/TLobby.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include <string.h>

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

    len = (u16)to_be_uint16_t(pkt->pkt.header.size);
    if (deferred_packet_buffer_used + len <= DEFERRED_PACKET_BUFFER_SIZE) {
        memcpy(deferred_packet_buffer + deferred_packet_buffer_used, pkt, len);
        deferred_packet_buffer_used += len;
    }
}

void TLobby::drain_deferred_packets() {
    deferred_packet_buffer_used = 0;
    deferred_packet_buffer_state = 2;
    s32 i;
    while ((i = deferred_packet_buffer_used) < DEFERRED_PACKET_BUFFER_SIZE) {
        packet *p = (packet *)(deferred_packet_buffer + i);
        u16 n = (u16)to_be_uint16_t(p->pkt.header.size);
        if (p->pkt.header.command == 0) {
            break;
        }
        protocol_instance->handle_command(p);
        deferred_packet_buffer_used += n;
    }
}

void set_default_card_window_flags(CharacterSaveRecord *record) {
    if (record != NULL) {
        record->card_window_flags = 0x40058;
    }
}

void set_card_window_flags(s32 client_id, s32 bits, s32 keep_mask) {
    CharacterSaveRecord *character_save_record;

    character_save_record = get_character_save_record((u32)client_id);
    if (character_save_record != NULL) {
        character_save_record->card_window_flags &= keep_mask;
        character_save_record->card_window_flags |= bits;
    }
}

s32 test_card_flag(s32 client, s32 mask) {
    CharacterSaveRecord *character_save_record;

    character_save_record = get_character_save_record((u32)client);
    if (character_save_record == NULL) {
        return 0;
    }
    return (character_save_record->card_window_flags & mask) ? 1 : 0;
}

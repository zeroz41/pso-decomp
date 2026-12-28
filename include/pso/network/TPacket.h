#ifndef PSO_NETWORK_TPACKET_H
#define PSO_NETWORK_TPACKET_H

#include "types.h"
#include "pso/network/TUdpSocket.h"

// A UDP socket with a 1460-byte send buffer; dispatch_pso_data_commands walks the subcommands of a
// received packet.
class TPacket : public TUdpSocket {
public:
    s32 m_send_size;
    u8 m_send_buffer[1460];

public:
    TPacket(TObject *parent);
    virtual ~TPacket();

    void clear_send_buffer();
    void append_command_to_batch_buffer(const void *cmd);
    void flush_packet_send_buffer();
};

LAYOUT_ASSERT(TPacket_size, sizeof(TPacket) == 0xE70);

struct CharacterSaveRecord;
union packet;

// Test or rewrite a client's card window flags in its character save record.
s32 test_card_flag(s32 client, s32 mask);

inline s32 get_map_direction_option(s32 client_id) {
    return test_card_flag(client_id, 1);
}

void set_card_window_flags(s32 client_id, s32 bits, s32 keep_mask);

inline void set_player_status_text_mode(s32 client_id, s32 mode) {
    set_card_window_flags(client_id, mode << 13, (s32)0xFFFF1FFF);
}

// The card window flags a new character starts with.
void set_default_card_window_flags(CharacterSaveRecord *record);

// Bytes of packets held back for a later drain.
enum deferred_packet_buffer_size { DEFERRED_PACKET_BUFFER_SIZE = 65536 };

void alloc_work_buffer(void);

void free_deferred_packet_buffer();

void buffer_reset(void);

void copy_packet(packet *pkt);

void drain_deferred_packets();

#endif

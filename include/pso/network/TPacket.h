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

// Bits and fields of CharacterSaveRecord::saved_options, each named after its accessors.
enum saved_option_id {
    SAVED_OPTION_MAP_DIRECTION = 0x1,
    SAVED_OPTION_BUTTON_CONFIG = 0x2,
    SAVED_OPTION_CURSOR_POSITION = 0x4,
    SAVED_OPTION_RUMBLE = 0x8,
    // The keyboard's input mode (TWindowKeyBoardBase::composition_flag_id).
    SAVED_OPTION_KEYBOARD_JAPANESE_INPUT = 0x10,
    SAVED_OPTION_KEYBOARD_FULL_WIDTH_ALNUM = 0x20,
    SAVED_OPTION_KEYBOARD_ROMAJI = 0x40,
    SAVED_OPTION_KEYBOARD_KATAKANA = 0x80,
    SAVED_OPTION_MESSAGE_SPEED_MASK = 0x300,            // bits 8-9
    SAVED_OPTION_AUTO_DISCONNECT_MASK = 0x1C00,         // bits 10-12
    SAVED_OPTION_PLAYER_STATUS_TEXT_MODE_MASK = 0xE000, // bits 13-15
    SAVED_OPTION_SHORT_LIST_PAGE_MASK = 0x30000,        // bits 16-17
    SAVED_OPTION_CHOICE_SEARCH_DISABLED = 0x40000,
};

// Test or rewrite a client's saved options (the option screen's choices, the keyboard input mode, the short list
// page) in its character save record.
s32 test_saved_option(s32 client, s32 mask);

inline s32 get_map_direction_option(s32 client_id) {
    return test_saved_option(client_id, SAVED_OPTION_MAP_DIRECTION);
}

void set_saved_option_bits(s32 client_id, s32 bits, s32 keep_mask);

inline void set_player_status_text_mode(s32 client_id, s32 mode) {
    set_saved_option_bits(client_id, mode << 13, ~SAVED_OPTION_PLAYER_STATUS_TEXT_MODE_MASK);
}

// The saved options a new character starts with.
void set_default_saved_options(CharacterSaveRecord *record);

// Bytes of packets held back for a later drain.
enum deferred_packet_buffer_size { DEFERRED_PACKET_BUFFER_SIZE = 65536 };

void alloc_work_buffer(void);

void free_deferred_packet_buffer();

void buffer_reset(void);

void copy_packet(packet *pkt);

void drain_deferred_packets();

#endif

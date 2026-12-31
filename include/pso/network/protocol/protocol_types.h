/* The headers and records the game subcommands (subcmd_6x.h) share.
 *
 * The layouts started from newserv (MIT licence, Copyright (c) 2024 Martin Michelsen; see
 * third_party/LICENSES/newserv-MIT.txt). Where our code uses a type, its names and size follow our
 * code; each struct says whether it is used. Our integer types replace newserv's little-endian
 * wrappers; the senders and handlers swap the bytes.
 */

#ifndef PSO_PROTOCOL_TYPES_H
#define PSO_PROTOCOL_TYPES_H

#include "types.h"
#include <dolphin/mtx.h>
#include "pso/item/TItemData.h"
#include "pso/network/protocol/subcmd_ids.h"
#include "pso/system/byteswap.h"

// An x/z position on the floor, as the movement and drop subcommands carry it.
struct VectorXZF {
    f32 x;
    f32 z;
    void bswap();
};

// The velocity the hit packets carry: copied as two words and byte-swapped by
// its own helper, not by VectorXZF::bswap.
// Used by our code; size not checked against a sender yet.
struct PacketVelocityXZ {
    f32 xz[2];
    void bswap();
};

// An item lying on the floor: its floor, position, room, drop number and the item. Used by our code
// (TItem, FloorItemSync).
struct FloorItem {
    s8 floor;
    u8 source_type;
    s16 entity_index;
    f32 x;
    f32 z;
    s16 room_id;
    u16 drop_number;
    TItemData item;
    FloorItem();
    void clear();
};

// What every game subcommand (6x) is: the subcommand, its size in 4-byte words and the client, enemy
// or object it is about (or a parameter). pso_command_dispatch_table's handlers take one and read
// it as their own packet. The compiler-made operator= of every packet copies it first.
struct game_subcommand {
    u8 subcommand;
    u8 size;
    u16 entity_id;
    // Sends the subcommand to one client; this console's own id runs it here instead.
    void send_to_client(u32 client_id);
    // Sends the subcommand to the other clients without running it here.
    void send();
    // Byte-swaps entity_id; a packet's own bswap calls it before it swaps its fields.
    void bswap_header();
};

// The header of a subcommand whose size is 0: total_size is the whole subcommand in bytes.
// recv_pso_data_buf steps over such a subcommand by it.
struct extended_game_command_header : game_subcommand {
    u32 total_size;

    void bswap() {
        bswap_16(&entity_id);
        bswap_32(&total_size);
    };

    // Sends the subcommand (header already byte-swapped) to one client; this console's own id runs it here instead.
    void send_to_client(u32 client_id);
};

// Sends a 6x subcommand to every client and runs it here too (TGameProtocol.cpp).
void send_subcommand(game_subcommand *cmd);

// The header of most game subcommands: entity_id is the client the subcommand is about. Used by
// our code.
struct G_ClientIDHeader : game_subcommand {
    // Whether the command came from another client.
    s32 is_remote();
    s32 is_local(u16 client);
    // The swap of a packet that has no fields of its own.
    void bswap();
};

// 6x05: a floor switch was set or cleared (TOKey's TU sends and handles it).
struct G_SwitchStateChanged_6x05 : G_ClientIDHeader {
    // entity_id: the object that changed it
    u16 client_id; // the sender's client id, or 0; never read, and bswap leaves it big-endian
    u16 unused2;
    u16 switch_id;
    s8 floor;
    u8 flags; // 1: set, 2: play the switch sound on that floor
    G_SwitchStateChanged_6x05 *init();
    void send();
    void bswap();
    void init_6x04_packet();
};

// The header of subcommands about an enemy or object instead of a client. Used by our code (the
// Vol Opt packets).
struct G_EntityIDHeader : game_subcommand {};

// A subcommand header whose third field is a parameter. Used by our code: dispatch_6x_subcommand
// reads the number and size of every subcommand it runs through it.
struct G_ParameterHeader : game_subcommand {};

// A subcommand header whose third field is not used. Used by our code.
struct G_UnusedHeader : game_subcommand {};

// A player's records: our code carries them as TPlyChallenge (packet_classes.h).

// A player's telepipe: its owner, floor, room, position and angle. Used by our code (TTecLuker).
struct TelepipeState {
    u16 owner_client_id;
    s16 floor;
    u32 room_id;
    Vec pos;
    u32 angle_y;
};

inline void G_SwitchStateChanged_6x05::send() {
    bswap();
    send_subcommand(this);
}

inline G_SwitchStateChanged_6x05 *G_SwitchStateChanged_6x05::init() {
    init_6x04_packet();
    subcommand = SUBCMD_6x05_SWITCH_STATE_CHANGED;
    size = 3;
    return this;
}

inline void G_SwitchStateChanged_6x05::init_6x04_packet() {
    unused2 = 0;
    subcommand = SUBCMD_6x04_LEGACY_ACTIVATE_SWITCH_BY_TOKEN;
    size = 2;
}

#endif

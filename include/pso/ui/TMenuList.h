#ifndef PSO_UI_TMENULIST_H
#define PSO_UI_TMENULIST_H

#include "pso/forward.h"
#include "pso/network/protocol/protocol.h"
#include "pso/macros.h"
#include "pso/player/TPlyGuildCardTag.h"
#include "types.h"

#define TMenuListEntry(name, members)                                                                                  \
    class name {                                                                                                       \
    public:                                                                                                            \
        void bswap();                                                                                                  \
                                                                                                                       \
    public:                                                                                                            \
        TPlyGuildCardTag tag;                                                                                          \
        members                                                                                                        \
    } __packed__

// A menu list packet: the header, num_pad_entries leading entries and num_entries entries. The game uses three
// (TMenuList<QuestListEntry, 30, 0>, TMenuList<LobbyListEntry, 16, 0>, TMenuList<GameListEntry, 64, 1>);
// TProtocol.cpp defines the bswap of each (TProtocolHelpers.h).
template <typename T, int num_entries, int num_pad_entries> class TMenuList {
public:
    void bswap();

public:
    packet_header header;
    T pad_entries[num_pad_entries];
    T entries[num_entries];
} __packed__;

template <typename T, int num_entries> class TMenuList<T, num_entries, 0> {
public:
    void bswap();

public:
    packet_header header;
    T entries[num_entries];
} __packed__;

template <typename T, int num_pad_entries> class TMenuList<T, 0, num_pad_entries> {
public:
    void bswap();

public:
    packet_header header;
    T pad_entries[num_pad_entries];
} __packed__;

#endif

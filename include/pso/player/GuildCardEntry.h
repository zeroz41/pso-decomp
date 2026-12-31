#ifndef PSO_PLAYER_GUILDCARDENTRY_H
#define PSO_PLAYER_GUILDCARDENTRY_H

#include <stddef.h>
#ifndef __MWERKS__
#include <new>
#endif
#include "types.h"
#include "pso/player/TPlyGuildCardTag.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/ui/window/TWindowSubComCard.h"

// One guild card: the owner's tag and card number, name, description and flags.
struct GuildCardEntry {
    s32 get_card_id() const {
        return tag.m_guildcard_number;
    }

    char *get_name();

    int is_active() const {
        return flags & 1;
    }

    s8 get_char_class() {
        return char_class;
    }

    s8 get_language();
    s8 get_section_id();
    // The card description the com card keyboard edits.
    char *get_text();

    // 1 unless flag 2 is set; cards filled from a short mail or another player get flags 3, the
    // player's own card (fill_from_char) only flag 1.
    s32 is_own_card() const {
        if (flags & 2) {
            return 0;
        }
        return 1;
    }

    // Fills the card with the name, class and section id of the character in save slot index, the
    // current language and this console's guild card tag.
    void fill_from_char(s32 index);
    void clear();
    void clear_and_fill_from_char(s32 index);
    // Copies src into the card description, cut to fit.
    void set_text(const char *src);
    // Updates the matching card of the guild card file (update_matching_card); 1 if the file has it.
    s32 update_in_card_file();

    void bswap() {
        tag.bswap();
    }

    TPlyGuildCardTag tag;
    char name[24];
    char text[108];
    s8 flags;
    s8 language; // index of the Jpn./Eng./Ger./Fr./Span. label
    s8 section_id;
    s8 char_class;
};

LAYOUT_ASSERT(GuildCardEntry_size, sizeof(GuildCardEntry) == 0x90);
LAYOUT_ASSERT(GuildCardEntry_name_offset, offsetof(GuildCardEntry, name) == 8);
LAYOUT_ASSERT(GuildCardEntry_flags_offset, offsetof(GuildCardEntry, flags) == 0x8C);

struct GuildCardNote {
    char text[108];
};

// Inferred name: the base GuildCardSlot derives from. It adds nothing to GuildCardEntry, but it
// has its own generated assignment and constructor between the slot's and the entry's.
struct GuildCardSlotBase : public GuildCardEntry {};

#ifdef __MWERKS__
extern "C" void *__ct__14GuildCardEntryFv(void *card);
#endif

// Inferred name: the storage of the GuildCardEntry a character's save record keeps. The constructor makes the
// card in it; a record is copied with the card's bytes as they are.
struct SavedGuildCard {
    SavedGuildCard() {
#ifdef __MWERKS__
        // Placement new would test the address for NULL first.
        __ct__14GuildCardEntryFv(this);
#else
        new (bytes) GuildCardEntry;
#endif
    }

    u8 bytes[sizeof(GuildCardEntry)];
};

LAYOUT_ASSERT(SavedGuildCard_size, sizeof(SavedGuildCard) == 0x90);

// Number of cards in the guild card file list.
enum guild_card_slot_count { GUILD_CARD_SLOT_COUNT = 210 };

// One card of the guild card file list: the card and the note written on it.
struct GuildCardSlot : public GuildCardSlotBase {
    u8 pad_90;
    u8 pad_91;
    u8 pad_92;
    u8 pad_93;
    GuildCardNote note;
};

LAYOUT_ASSERT(GuildCardSlotSize, sizeof(GuildCardSlot) == 0x100);
LAYOUT_ASSERT(GuildCardSlotNoteOffset, offsetof(GuildCardSlot, note) == 0x94);

// 6x06: one player's guild card, sent to another client (handle_6x06_send_guild_card stores it).
struct G_SendGuildCard_6x06 : G_ClientIDHeader {
    GuildCardEntry card;

    // Fills in the subcommand and size, in words.
    G_SendGuildCard_6x06() {
        subcommand = SUBCMD_6x06_SEND_GUILD_CARD;
        size = sizeof(G_SendGuildCard_6x06) / 4;
    }

    void bswap() {
        bswap_header();
        card.bswap();
    }

    void send_to(u32 client) {
        bswap();
        send_to_client(client);
    }
};

LAYOUT_ASSERT(SendGuildCardPacketSize, sizeof(G_SendGuildCard_6x06) == 0x94);

// The local player's own card (set by TObjPlayer::set_com_card_window).
extern GuildCardEntry *own_guild_card;

inline GuildCardEntry *TWindowSubComCard::get_own_guild_card() {
    return own_guild_card;
}

// Fills a GuildCardEntry with the name, section id, class and language of the player of
// client; 0 when there is none or it has no guild card number.
s32 fill_guild_card_from_player(GuildCardEntry *card, u32 client);

#endif

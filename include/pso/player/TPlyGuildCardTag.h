#ifndef PSO_PLAYER_TPLYGUILDCARDTAG_H
#define PSO_PLAYER_TPLYGUILDCARDTAG_H

#include "pso/forward.h"
#include "pso/network/protocol/protocol.h"
#include "types.h"

/* TPlyGuildCardTag - Guild card identification tag.
 * Derived from pso-gc-reference decomp (mrb0nk500).
 *
 * Used throughout the protocol to identify players.
 * Contains a tag triplet + guild card number.
 */

class TObjPlayer;

struct gc_tag {
    gc_tag();
    ~gc_tag();
    void init();

    void bswap() {
        bswap_16((u16 *)&tag2);
    };

    // Out-of-line copy for the action palette tags (ActionPalette rows).
    void bswap_disp_config_field();
    // As an action palette tag: whether player can use the action of kind tag0, index tag1.
    s32 can_use_palette_action_for_entry(TObjPlayer *player);

    // As an action palette tag (TMainCursor.cpp): tag0 is the action mode, tag1 the slot, and bit 0 of tag2
    // is clear while the action channel is active.
    u8 get_action_palette_tag_slot() const;
    u8 get_action_palette_tag_mode() const;
    void set_action_palette_tag_slot(u8 slot);
    void set_action_palette_tag_mode(u8 mode);
    int matches_action_palette_tag(u8 mode, u8 tag_slot) const;
    // The same check: only calls matches_action_palette_tag.
    int action_palette_tag_matches(u8 mode, u8 tag_slot) const;
    s32 is_channel_active() const;
    void set_action_channel_inactive();
    void set_action_channel_active();
    u8 get_target_palette_slot();
    u8 get_target_palette_mode();
    void set_cursor_palette_slot(u8 slot);
    void set_cursor_palette_mode(u8 mode);

    // At least one field was mutable. The game's compiler-generated copies of this class (and of the classes
    // holding it) load and store one field at a time. CodeWarrior GC/2.5 and later move all the loads ahead
    // of the stores when the source is const, unless the class has a mutable member. The compiler means to
    // skip this for classes with their own constructor, but that check tests the pointer type, not the
    // class, so it never applies; no later GC or Wii version fixes this. Which field was mutable changes no
    // code; tag0 is a guess.
    mutable s8 tag0;
    u8 tag1;
    s16 tag2;
};

class TPlyGuildCardTag {
public:
    TPlyGuildCardTag() {}

    TPlyGuildCardTag(u16 tag2, u32 guildcard_number);

    int operator==(TPlyGuildCardTag &other);

    void bswap() {
        bswap_32(&m_guildcard_number);
        bswap_16(&m_tag2);
    }

public:
    // At least one field was mutable, as in gc_tag: the copy constructors of the packets holding this tag
    // copy it field by field (in TProtocol.cpp: TPlyMeetUserExtension, GameListEntry, TPlyJoinLobbyData).
    // Which field changes no code; m_tag0 is a guess.
    mutable u8 m_tag0;
    u8 m_tag1;
    u16 m_tag2;
    u32 m_guildcard_number;
};

extern "C" {
void __ct__16TPlyGuildCardTagFRC16TPlyGuildCardTag(void *to, void *from);
}

inline TPlyGuildCardTag::TPlyGuildCardTag(u16 tag2, u32 guildcard_number) {
    m_tag0 = 0;
    m_tag1 = 0;
    m_tag2 = tag2;
    m_guildcard_number = guildcard_number;
}

#endif

#ifndef PSO_UI_HUD_TMAINCURSORTAGHELPERS_H
#define PSO_UI_HUD_TMAINCURSORTAGHELPERS_H

#ifndef TMAINCURSOR_CPP
#error "TMainCursorTagHelpers.h holds definitions of TMainCursor.cpp; include it only there"
#endif

// PlayerRef's methods, the action palette tag getters and setters, the action channel flag and
// TMainCursor::find_action_slot_for_target; TMainCursor.cpp includes this before TLOC_ListClear::run_task.

u16 PlayerRef::get_client_id() {
    return client_id;
}

PlayerRef::PlayerRef() {
    client_id = reserved = NO_ENTITY_ID;
    player = 0;
}

void PlayerRef::set_client_id(u16 id) {
    client_id = id;
}

PlayerRef::~PlayerRef() {}

TObjPlayer *PlayerRef::get_player() {
    return player;
}

void gc_tag::set_action_channel_active() {
    tag2 &= ~1;
}

int gc_tag::matches_action_palette_tag(u8 mode, u8 tag_slot) const {
    s32 matched = 0;
    if ((mode == get_action_palette_tag_mode()) && (tag_slot == get_action_palette_tag_slot())) {
        matched = 1;
    }
    return (u8)matched;
}

void gc_tag::set_action_palette_tag_mode(u8 mode) {
    tag0 = mode;
}

void gc_tag::set_action_palette_tag_slot(u8 slot) {
    tag1 = slot;
}

u8 gc_tag::get_action_palette_tag_mode() const {
    return tag0;
}

u8 gc_tag::get_action_palette_tag_slot() const {
    return tag1;
}

s32 TMainCursor::find_action_slot_for_target(TPlyDispConfigSmth *palette, TObjPlayer *player, s16 mode, s32 tag_slot) {
    return palette->find_action_slot_for_target(player, mode, tag_slot);
}

s32 gc_tag::is_channel_active() const {
    return (u8)((tag2 & 1) ^ 1);
}

void gc_tag::set_action_channel_inactive() {
    tag2 |= 1;
}

#endif

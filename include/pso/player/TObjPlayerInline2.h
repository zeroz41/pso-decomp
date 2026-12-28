#ifndef PSO_PLAYER_TOBJPLAYERINLINE2_H
#define PSO_PLAYER_TOBJPLAYERINLINE2_H

// A second header of TObjPlayer's inline functions: the files that include it emit its functions as a group of their
// own, apart from those in TObjPlayer.h itself. No theme separates the two headers (both hold accessors of TObjPlayer
// and PlayerSyncRecord). The guild card file (TWindowSubComCard_CardSlots.cpp) holds the game's copies of
// get_section_id and get_name; TObjPlayer.cpp holds the rest. TObjPlayer's vtable makes TObjPlayer.cpp emit get_name
// ahead of its own code, which is what starts this group there.

#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerSyncRecord.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/player/PlayerSlots.h"

inline s32 TObjPlayer::get_section_id() {
    return appearance.section_id;
}

inline const char *TObjPlayer::get_name() {
    return appearance.name;
}

inline void TObjPlayer::show_items() {
    clear_state_flags(STATE_FLAG_ITEMS_HIDDEN);
}

inline void TObjPlayer::hide_items() {
    set_state_flags(STATE_FLAG_ITEMS_HIDDEN);
}

inline void TObjPlayer::clear_room_control_flag() {
    clear_state_flags(STATE_FLAG_ROOM_CONTROL);
}

inline int TObjPlayer::check_room_control_flag() {
    return check_flag(STATE_FLAG_ROOM_CONTROL);
}

inline void TObjPlayer::set_position_history_entry(s32 index, f32 x, f32 z) {
    movement_history.entries[index].x = x;
    movement_history.entries[index].z = z;
}

inline void TObjPlayer::set_item_drop_pending() {
    this->state_flags |= STATE_FLAG_ITEM_DROP_PENDING;
}

inline void set_position_known_flag(TObjPlayer *player) {
    player->set_state_flags(TObjPlayer::STATE_FLAG_POSITION_KNOWN);
}

inline int TObjPlayer::has_action_state_changed() {
    return check_flag(48);
}

inline int TObjPlayer::has_action_request() {
    return this->actorFlags & ACTOR_FLAG_ACTION_REQUEST;
}

inline int TObjPlayer::has_hit_flag() {
    return this->actorFlags & ACTOR_FLAG_HIT;
}

inline void try_end_service_hold_callback(TObjPlayer *player) {
    player->try_end_service_hold();
}

inline void try_begin_service_hold_callback(TObjPlayer *player) {
    player->try_begin_service_hold();
}

inline void TObjPlayer::set_floor(s32 v) {
    this->current_floor = v;
}

inline void TObjPlayer::set_floor_index(s32 v) {
    current_area = v;
}

inline s32 TObjPlayer::get_state_flags() {
    return this->state_flags;
}

inline int TObjPlayer::unregister_sub() {
    return unregister_object_by_id();
}

inline void TObjPlayer::set_control_role(s32 v) {
    this->control_role = v;
}

inline u8 PlayerSyncRecord::get_battle_mode() {
    return inventory.items[15].m_present[3];
}

inline u8 PlayerSyncRecord::get_class_flag_1() {
    return inventory.items[14].m_present[3];
}

inline u8 PlayerSyncRecord::get_mag_level() {
    return inventory.items[13].m_present[3];
}

inline void TObjPlayer::set_language(s32 v) {
    this->language = v;
}

inline void TObjPlayer::reset_entrance_id() {
    entrance_id = -1;
}

inline void TObjPlayer::set_luck_materials_used(u8 v) {
    materials.set_luck_used(v);
}

inline u8 PlayerSyncRecord::get_luck_materials_used() {
    return inventory.items[12].m_present[3];
}

inline void TObjPlayer::set_def_materials_used(u8 v) {
    materials.set_def_used(v);
}

inline u8 PlayerSyncRecord::get_def_materials_used() {
    return inventory.items[11].m_present[3];
}

inline void TObjPlayer::set_evade_materials_used(u8 v) {
    materials.set_evade_used(v);
}

inline u8 PlayerSyncRecord::get_evade_materials_used() {
    return inventory.items[10].m_present[3];
}

inline void TObjPlayer::set_mind_materials_used(u8 v) {
    materials.set_mind_used(v);
}

inline u8 PlayerSyncRecord::get_mind_materials_used() {
    return inventory.items[9].m_present[3];
}

inline void TObjPlayer::set_power_materials_used(u8 v) {
    materials.set_power_used(v);
}

inline u8 PlayerSyncRecord::get_power_materials_used() {
    return inventory.items[8].m_present[3];
}

inline int TObjPlayer::is_mounted() {
    return (state_flags & STATE_FLAG_CHAIR_SEATED) != 0;
}

inline PhotonBlastAim::PhotonBlastAim() {
    target_id = NO_ENTITY_ID;
    pad_2 = 0;
    position.x = position.y = position.z = 0.0f;
}

inline PlayerNpcControl::PlayerNpcControl() {
    controller_client_id = NO_ENTITY_ID;
    npc_type = 0;
}

inline s32 TObjPlayer::get_entrance_id() {
    return entrance_id;
}

inline void TObjPlayer::set_shared_flag(int flag) {
    shared_flag = flag;
}

inline void TObjPlayer::set_shared_count(int count) {
    shared_count = count;
}

#endif

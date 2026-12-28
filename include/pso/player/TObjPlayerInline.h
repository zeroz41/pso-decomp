#ifndef PSO_PLAYER_TOBJPLAYERINLINE_H
#define PSO_PLAYER_TOBJPLAYERINLINE_H

// TObjPlayer's inline functions: TObjPlayer.cpp includes this file and holds the one copy of each that the game links;
// every other file calls them out of line.

#include "pso/player/TObjPlayer.h"
#include "pso/network/client_id.h"
#include "pso/network/TPlyJoinLobbyEntry.h"
#include "pso/player/PlayerSyncRecord.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/player/PlayerSlots.h"
#include "ArrayCount.h"

inline void TObjPlayer::get_pos(Vec *out) {
    this->get_anim_node_position(58, out);
}

inline void TObjPlayer::spend_photon_blast_charge(f32 charge) {
    photon_blast_gauge.subtract_photon_blast_charge(charge);
}

inline void TObjPlayer::gain_photon_blast_chain_charge(f32 amount) {
    add_photon_blast_chain_charge(&photon_blast_gauge, amount);
}

inline s32 TObjPlayer::vfunc_79() {
    return 0;
}

SHARED_INLINE s32 TObjPlayer::is_in_quest() {
    return (u8)(is_quest_active() == 1);
}

inline void TObjPlayer::set_regen_timer(s32 v) {
    this->regen_timer = v;
}

inline s32 TObjPlayer::get_regen_timer() {
    return this->regen_timer;
}

SHARED_INLINE int TObjPlayer::is_newman() {
    return (this->appearance.classFlags & CLASS_FLAG_NEWMAN) != 0;
}

SHARED_INLINE int TObjPlayer::is_android() {
    return (this->appearance.classFlags & CLASS_FLAG_ANDROID) != 0;
}

inline void TObjPlayer::mark_meseta_clamped() {
    pending_actions.set(0x20);
}

inline void TObjPlayer::mark_exp_clamped() {
    pending_actions.set(4);
}

inline void TObjPlayer::mark_level_clamped() {
    pending_actions.set(2);
}

inline void TObjPlayer::mark_stat_clamped() {
    pending_actions.set(8);
}

inline s8 TObjPlayer::get_rules_active() {
    return lobby_rule_settings.get_rules_active();
}

inline void TObjPlayer::clear_flag_400000() {
    clear_state_flags(0x400000);
}

SHARED_INLINE short TObjPlayer::get_model_field_m25() {
    return action_provider->get_death_action();
}

SHARED_INLINE short TObjPlayer::get_action_animation() {
    return action_provider->get_knockdown_action();
}

SHARED_INLINE short TObjPlayer::call_model_m24() {
    return action_provider->get_hurt_action();
}

SHARED_INLINE short TObjPlayer::get_weapon_stat_c() {
    return action_provider->get_interact_action();
}

SHARED_INLINE short TObjPlayer::call_obj_vt26() {
    return action_provider->get_interact_action();
}

SHARED_INLINE short TObjPlayer::query_child_state() {
    return action_provider->get_use_item_action();
}

SHARED_INLINE short TObjPlayer::query_equip() {
    return action_provider->get_photon_blast_action();
}

SHARED_INLINE short TObjPlayer::get_status() {
    return action_provider->get_technique_action();
}

SHARED_INLINE short TObjPlayer::get_model_state() {
    return action_provider->get_attack3_action();
}

SHARED_INLINE short TObjPlayer::get_state() {
    return action_provider->get_attack2_action();
}

SHARED_INLINE short TObjPlayer::get_attack1_action() {
    return action_provider->get_attack1_action();
}

SHARED_INLINE short TObjPlayer::get_run_action() {
    return action_provider->get_run_action();
}

SHARED_INLINE TObjPlayer *get_local_player() {
    return get_player_by_client_id(local_client_id);
}

inline void TObjPlayer::clear_flag_200000() {
    clear_state_flags(0x200000);
}

SHARED_INLINE int TObjPlayer::check_flag_4() {
    return check_flag(4);
}

inline void clear_flag_4000_callback(TObjPlayer *player) {
    player->clear_flag_4000();
}

SHARED_INLINE void TObjPlayer::clear_flag_4000() {
    clear_state_flags(0x4000);
}

SHARED_INLINE void TObjPlayer::set_flag_4000() {
    this->set_state_flags(0x4000);
}

inline void TObjPlayer::set_return_destination(player_return_destination destination) {
    this->return_destination = destination;
}

inline player_return_destination TObjPlayer::get_return_destination() {
    return this->return_destination;
}

SHARED_INLINE int TObjPlayer::is_hold_flag_set() {
    return (this->state_flags & 0x40000000) != 0;
}

inline void TObjPlayer::clear_action_active_flag() {
    this->state_flags &= ~0x2;
}

SHARED_INLINE u32 TObjPlayer::is_action_active() {
    return (this->state_flags & 0x2) != 0;
}

inline void PlayerSyncRecord::set_class_flag_2(u8 v) {
    inventory.items[15].m_present[3] = v;
}

SHARED_INLINE u8 TObjPlayer::get_battle_mode() {
    return battle_mode;
}

inline void PlayerSyncRecord::set_class_flag_1(u8 v) {
    inventory.items[14].m_present[3] = v;
}

SHARED_INLINE u8 TObjPlayer::get_class_flag_1() {
    return this->class_flag_1;
}

inline void PlayerSyncRecord::set_class_flag_0(u8 v) {
    inventory.items[13].m_present[3] = v;
}

SHARED_INLINE u8 TObjPlayer::get_mag_level() {
    return mag_level;
}

inline void PlayerSyncRecord::set_luck_materials_used(u8 v) {
    inventory.items[12].m_present[3] = v;
}

SHARED_INLINE u8 TObjPlayer::get_luck_materials_used() {
    return materials.get_luck_used();
}

inline void PlayerSyncRecord::set_def_materials_used(u8 v) {
    inventory.items[11].m_present[3] = v;
}

SHARED_INLINE u8 TObjPlayer::get_def_materials_used() {
    return materials.get_def_used();
}

inline void PlayerSyncRecord::set_evade_materials_used(u8 v) {
    inventory.items[10].m_present[3] = v;
}

SHARED_INLINE u8 TObjPlayer::get_evade_materials_used() {
    return materials.get_evade_used();
}

inline void PlayerSyncRecord::set_mind_materials_used(u8 v) {
    inventory.items[9].m_present[3] = v;
}

SHARED_INLINE u8 TObjPlayer::get_mind_materials_used() {
    return materials.get_mind_used();
}

inline void PlayerSyncRecord::set_power_materials_used(u8 v) {
    inventory.items[8].m_present[3] = v;
}

SHARED_INLINE u8 TObjPlayer::get_power_materials_used() {
    return materials.get_power_used();
}

inline InventoryItemList::InventoryItemList() {
    s32 i;
    count = 0;
    for (i = 0; i < ARRAY_COUNT(items); i++) {
        items[i].init();
    }
}

inline void TObjPlayer::set_move_mode(s32 v) {
    this->move_mode = v;
}

inline void TObjPlayer::set_input_mode(s32 v) {
    this->input_mode = v;
}

inline s32 TObjPlayer::has_collision_body_flags(s32 body, u32 mask) {
    return (u8)((bodies[body].flags & mask) != 0);
}

inline void TObjPlayer::get_position_history_entry(int index, f32 *x, f32 *z) {
    *x = movement_history.entries[index].x;
    *z = movement_history.entries[index].z;
}

SHARED_INLINE s32 TObjPlayer::clamp_index_to_max(s32 level) {
    s32 max_level;

    max_level = level;
    if (max_level < 0) {
        max_level = 0;
    } else if (max_level > get_max_level()) {
        max_level = get_max_level();
    }
    return max_level;
}

SHARED_INLINE s32 TObjPlayer::clamp_nested_index() {
    return clamp_index_to_max(this->stat_block->level);
}

#endif

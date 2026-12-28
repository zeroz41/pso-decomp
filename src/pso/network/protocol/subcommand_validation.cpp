#include "pso/network/protocol/subcommand_validation.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/render/render_util.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/map/Episode.h"
#include "pso/object/TObjRoomId.h"
#include "pso/network/protocol/subcommand_validation_player.h"
#include "types.h"
#include "pso/player/LocalClientId.h"
#include "pso/network/TLobby.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/TPlyMotionCtrl.h"
#include "pso/player/CapturedTargetList.h"
#include "pso/network/protocol/cast_packets.h"
#include "pso/player/PlayerTechniqueState.h"
#include "pso/network/protocol/subcommand_validation_photon_blast.h"
#include "pso/item/PhotonBlast.h"

s32 validate_attack_target_count(s32 *count) {
    u8 valid = 0;
    if (*count >= 0) {
        if (*count <= 10) {
            valid = 1;
        }
    }
    return valid;
}

s32 validate_subcommand_client(G_ClientIDHeader *packet) {
    if (find_entity_by_id(packet->entity_id) == NULL) {
        return 0;
    }
    return packet->is_local(packet->entity_id) ? 0 : 1;
}

s32 validate_6x9B_level_up_all_techniques(G_LevelUpAllTechniques_6x9B *packet) {
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    return packet->num_levels <= 29 ? 1 : 0;
}

s32 validate_6x1B_enable_pk_mode_for_player(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x1C_disable_pk_mode_for_player(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x8F_add_battle_damage_scores(G_AddBattleDamageScores_6x8F *packet) {
    if (find_entity_by_id(packet->target_entity_id) == NULL) {
        return 0;
    }
    return packet->amount < 0 ? 0 : 1;
}

s32 validate_6x90_set_player_battle_team(G_SetPlayerBattleTeam_6x90 *packet) {
    s32 team;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    team = packet->team_number;
    if ((team < 0) || (team >= 13)) {
        return 0;
    }
    return 1;
}

s32 validate_6x7A_enable_stealth_suit_effect(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x7B_disable_stealth_suit_effect(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x81_disable_drop_weapon_on_death(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x82_enable_drop_weapon_on_death(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x1F_set_player_floor(G_SetPlayerFloor_6x1F *packet) {
    s32 floor;
    if (packet->is_local(packet->entity_id)) {
        return 0;
    }
    floor = packet->floor;
    // Lets floor == FLOOR_COUNT (one past the last floor) through.
    if ((floor < 0) || (floor > FLOOR_COUNT)) {
        return 0;
    }
    return 1;
}

s32 validate_6x20_set_position(G_SetPosition_6x20 *packet) {
    s32 floor;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    floor = packet->floor;
    // Lets floor == FLOOR_COUNT (one past the last floor) through.
    if ((floor < 0) || (floor > FLOOR_COUNT)) {
        return 0;
    }
    return vec_has_nonfinite(&packet->pos) ? 0 : 1;
}

s32 validate_6x21_inter_level_warp(G_InterLevelWarp_6x21 *packet) {
    s32 floor;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    floor = packet->floor;
    // Lets floor == FLOOR_COUNT (one past the last floor) through.
    if ((floor < 0) || (floor > FLOOR_COUNT)) {
        return 0;
    }
    return 1;
}

s32 validate_6xAE_set_animation_state(G_SetAnimationState_6xAE *packet) {
    TObjPlayer *player = get_player_by_client_id(packet->entity_id);
    if (player == 0) {
        return 0;
    }
    if (packet->is_local(packet->entity_id)) {
        return 0;
    }
    if ((!is_action_id_none(packet->animation_number) && (packet->animation_number < 0)) ||
        (packet->animation_number >= get_player_action_motion_count())) {
        return 0;
    }
    if ((packet->animation_timer < 0.0f) ||
        (packet->animation_timer >= player->get_action_frame_count(packet->animation_number))) {
        return 0;
    }
    return 1;
}

s32 validate_6x22_set_player_invisible(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x23_set_player_visible(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x24_teleport_player(G_TeleportPlayer_6x24 *packet) {
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    return vec_has_nonfinite(&packet->pos) ? 0 : 1;
}

s32 validate_6x25_equip_item(G_EquipItem_6x25 *packet) {
    s32 equip_slot;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    equip_slot = packet->equip_slot;
    if ((equip_slot < 0) || (equip_slot >= 13)) {
        return 0;
    }
    return 1;
}

s32 validate_6x26_unequip_item(G_UnequipItem_6x26 *packet) {
    s32 equip_slot;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    equip_slot = packet->equip_slot;
    if ((equip_slot < 0) || (equip_slot >= 13)) {
        return 0;
    }
    return 1;
}

s32 validate_6x27_use_item(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x28_feed_mag(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x29_delete_inventory_item(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6xAC(G_DeleteMultipleInventoryItems_6xAC *packet) {
    s32 num_items;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    num_items = packet->num_items;
    if ((num_items < 0) || (num_items > 30)) {
        return 0;
    }
    return 1;
}

s32 validate_6x2A_drop_item(G_DropItem_6x2A *packet) {
    s16 floor;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    if (packet->amount < 0) {
        return 0;
    }
    floor = packet->floor;
    // Lets floor == FLOOR_COUNT (one past the last floor) through.
    if ((floor < 0) || (floor > FLOOR_COUNT)) {
        return 0;
    }
    return vec_has_nonfinite(&packet->pos) ? 0 : 1;
}

s32 validate_6x2B_create_inventory_item(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x2C_impose_hold(G_ImposeHold_6x2C *packet) {
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    if (has_nonfinite_position(&packet->pos.x)) {
        return 0;
    }
    if (packet->trigger_radius2 < 0.0f) {
        return 0;
    }
    return 1;
}

s32 validate_6x2D_release_hold(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x2E_set_or_clear_player_flags(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x2F_change_player_hp(G_ChangePlayerHP_6x2F *packet) {
    s32 type;
    type = packet->type;
    if ((type < 0) || (type >= 3)) {
        return 0;
    }
    if (packet->amount < 0) {
        return 0;
    }
    if (find_entity_by_id(packet->client_id) == NULL) {
        return 0;
    }
    return get_entity_id_kind(packet->client_id) ? 0 : 1;
}

s32 validate_6x30_change_player_level(G_ChangePlayerLevel_6x30 *packet) {
    s16 is_level_down;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    if (packet->atp < 0) {
        return 0;
    }
    if (packet->mst < 0) {
        return 0;
    }
    if (packet->evp < 0) {
        return 0;
    }
    if (packet->hp < 0) {
        return 0;
    }
    if (packet->dfp < 0) {
        return 0;
    }
    if (packet->ata < 0) {
        return 0;
    }
    if (packet->level < 0) {
        return 0;
    }
    is_level_down = packet->is_level_down;
    if ((is_level_down < 0) || (is_level_down >= 2)) {
        return 0;
    }
    return 1;
}

s32 validate_6x31_use_medical_center(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6xA1_revive_player_v3(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x33_revive_player(G_RevivePlayer_6x33 *packet) {
    if (validate_subcommand_client(packet) == 0) {
        return 0;
    }
    return get_entity_id_kind(packet->client_id2) ? 0 : 1;
}

s32 validate_6x37_photon_blast(G_PhotonBlast_6x37 *packet) {
    if (validate_subcommand_client(packet) == 0) {
        return 0;
    }
    return ((u32)packet->amount >> 31U) ^ 1;
}

s32 validate_6x38_donate_to_photon_blast(G_DonateToPhotonBlast_6x38 *packet) {
    if (validate_subcommand_client(packet) == 0) {
        return 0;
    }
    return get_entity_id_kind(packet->target_client_id) ? 0 : 1;
}

s32 validate_6x39_set_photon_blast_ready_flag(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x3A_clear_photon_blast_ready_flag(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x3B_clear_temporary_photon_blast_state_flags(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x83_place_trap(G_PlaceTrap_6x83 *packet) {
    s16 trap_type;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    trap_type = packet->trap_type;
    if ((trap_type < 0) || (trap_type >= TRAP_KIND_COUNT)) {
        return 0;
    }
    return ((u32)packet->trap_index >> 31U) ^ 1;
}

s32 validate_6x87_shrink_player(PlayerShrinkPacket *packet) {
    f32 scalar;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    scalar = packet->scalar;
    if ((scalar < 0.0f) || (scalar > 10.0f)) {
        return 0;
    }
    return 1;
}

s32 validate_6x88_restore_shrunken_player(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x3E_stop_at_position(G_StopAtPosition_6x3E *packet) {
    s16 is_near_enemy;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    is_near_enemy = packet->is_near_enemy;
    if ((is_near_enemy < 0) || (is_near_enemy >= 2)) {
        return 0;
    }
    // No lower bound, and floor == FLOOR_COUNT (one past the last floor) passes too.
    if (packet->floor > FLOOR_COUNT) {
        return 0;
    }
    return vec_has_nonfinite(&packet->pos) ? 0 : 1;
}

s32 validate_6x3F_set_position(G_SetPosition_6x3F *packet) {
    s16 is_near_enemy;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    is_near_enemy = packet->is_near_enemy;
    if ((is_near_enemy < 0) || (is_near_enemy >= 2)) {
        return 0;
    }
    // No lower bound, and floor == FLOOR_COUNT (one past the last floor) passes too.
    if (packet->floor > FLOOR_COUNT) {
        return 0;
    }
    return vec_has_nonfinite(&packet->pos) ? 0 : 1;
}

s32 validate_6x40_walk_to_position(G_WalkToPosition_6x40 *packet) {
    if (validate_subcommand_client(packet) == 0) {
        return 0;
    }
    return has_nonfinite_position(&packet->pos.x) ? 0 : 1;
}

s32 validate_6x42_move_to_position(G_MoveToPosition_6x41_6x42 *packet) {
    if (validate_subcommand_client(packet) == 0) {
        return 0;
    }
    return has_nonfinite_position(&packet->pos.x) ? 0 : 1;
}

s32 validate_6x43_attack(G_Attack_6x43 *packet) {
    s16 action_type;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    action_type = packet->action_type;
    if ((action_type < 0) || (action_type >= 3)) {
        return 0;
    }
    return 1;
}

s32 validate_6x44_attack(G_Attack_6x44 *packet) {
    s16 action_type;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    action_type = packet->action_type;
    if ((action_type < 0) || (action_type >= 3)) {
        return 0;
    }
    return 1;
}

s32 validate_6x45_attack(G_Attack_6x45 *packet) {
    s16 action_type;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    action_type = packet->action_type;
    if ((action_type < 0) || (action_type >= 3)) {
        return 0;
    }
    return 1;
}

s32 validate_attack_target_entry(CapturedTarget *target) {
    return ((u32)target->collider_index >> 31U) ^ 1;
}

s32 validate_attack_target_list(CapturedTargetList *list) {
    s32 i;
    if (!validate_attack_target_count(&list->count)) {
        return 0;
    }
    for (i = 0; i < list->count; i++) {
        if (!validate_attack_target_entry(&list->entries[i])) {
            return 0;
        }
    }
    return 1;
}

s32 validate_6x46_attack_finished(G_AttackFinished_6x46 *packet) {
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    return validate_attack_target_list(&packet->targets) ? 1 : 0;
}

s32 validate_cast_target_entry(PhotonBlastTarget *target) {
    return target->index < 0 ? 0 : 1;
}

s32 validate_technique_parameters(G_CastTechniqueParams_6x47 *params) {
    s8 target_count;
    if (!PlayerTechniqueState::is_valid_technique_id(params->technique_number)) {
        return 0;
    }
    if (params->unused < 0) {
        return 0;
    }
    target_count = params->target_count;
    if ((target_count < 0) || (target_count > 10)) {
        return 0;
    }
    return 1;
}

s32 validate_6x47_cast_technique(G_CastTechnique_6x47 *packet) {
    s32 i;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    if (!validate_technique_parameters(&packet->params)) {
        return 0;
    }
    for (i = 0; i < packet->params.target_count; i++) {
        if (!validate_cast_target_entry(&packet->targets[i])) {
            return 0;
        }
    }
    return 1;
}

s32 validate_6x8D_set_technique_level_override(G_SetTechniqueLevelOverride_6x8D *packet) {
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    return is_valid_technique_slot(packet->level_upgrade) ? 1 : 0;
}

s32 validate_6x48_cast_technique_complete(G_CastTechniqueComplete_6x48 *packet) {
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    return PlayerTechniqueState::is_valid_technique_id(packet->technique_number) ? 1 : 0;
}

s32 validate_photon_blast_parameters(G_ExecutePhotonBlastParams_6x49 *params) {
    s8 photon_blast;
    s16 target_count;
    photon_blast = params->photon_blast;
    if (((photon_blast != -1) && (photon_blast < 0)) || (photon_blast >= PHOTON_BLAST_COUNT)) {
        return 0;
    }
    if (params->unused1 < 0) {
        return 0;
    }
    target_count = params->target_count;
    if ((target_count < 0) || (target_count > 10)) {
        return 0;
    }
    if (params->pb_meter_value < 0) {
        return 0;
    }
    return params->unused2 < 0 ? 0 : 1;
}

s32 validate_6x49_execute_photon_blast(G_ExecutePhotonBlast_6x49 *packet) {
    s32 i;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    if (!validate_photon_blast_parameters(&packet->params)) {
        return 0;
    }
    for (i = 0; i < packet->params.target_count; i++) {
        if (!validate_cast_target_entry(&packet->targets[i])) {
            return 0;
        }
    }
    return 1;
}

s32 validate_6x4A_shield_attack(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x4B_hit_by_enemy(G_HitByEnemy_6x4B *packet) {
    s16 hp;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    hp = packet->current_hp;
    if (hp < 0) {
        return 0;
    }
    return is_xz_nonfinite(packet->velocity.xz) ? 0 : 1;
}

s32 validate_6x4C_hit_by_enemy(G_HitByEnemy_6x4C *packet) {
    s16 hp;
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    hp = packet->current_hp;
    if (hp < 0) {
        return 0;
    }
    return is_xz_nonfinite(packet->velocity.xz) ? 0 : 1;
}

s32 validate_6x4D_player_died(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x89_set_killer_entity_id(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x4E_player_revivable(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x4F_player_revived(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x50_switch_interaction(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x52_set_animation_state(G_SetAnimationState_6x52 *packet) {
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    if ((!is_action_id_none(packet->animation) && (packet->animation < 0)) ||
        (packet->animation >= get_player_action_motion_count())) {
        return 0;
    }
    return 1;
}

s32 validate_6x53(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x55_intra_map_warp(G_IntraMapWarp_6x55 *packet) {
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    if (vec_has_nonfinite(&packet->from_pos)) {
        return 0;
    }
    return vec_has_nonfinite(&packet->pos) ? 0 : 1;
}

s32 validate_6x56_set_player_position_and_angle(G_SetPlayerPositionAndAngle_6x56 *packet) {
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    return vec_has_nonfinite(&packet->pos) ? 0 : 1;
}

s32 validate_6x57(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x58_lobby_animation(G_LobbyAnimation_6x58 *packet) {
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    if ((!is_action_id_none(packet->animation_number) && (packet->animation_number < 0)) ||
        (packet->animation_number >= get_player_action_motion_count())) {
        return 0;
    }
    return 1;
}

s32 validate_6xAB(G_CreateLobbyChair_6xAB *packet) {
    if (!validate_subcommand_client(packet)) {
        return 0;
    }
    if ((!is_action_id_none(packet->animation_number) && (packet->animation_number < 0)) ||
        (packet->animation_number >= get_player_action_motion_count())) {
        return 0;
    }
    return 1;
}

s32 validate_6xAF_turn_lobby_chair(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6xB0_move_lobby_chair(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x0C_add_status_effect(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x0D_remove_status_effect(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

s32 validate_6x0E_clear_negative_status_effects(G_ClientIDHeader *packet) {
    return validate_subcommand_client(packet) ? 1 : 0;
}

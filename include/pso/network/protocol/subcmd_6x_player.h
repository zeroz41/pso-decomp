#ifndef PSO_NETWORK_PROTOCOL_SUBCMD_6X_PLAYER_H
#define PSO_NETWORK_PROTOCOL_SUBCMD_6X_PLAYER_H

// The packet members that the files including this header define inline; other files call the kept copies.

#include "pso/network/protocol/subcmd_6x.h"
#include "pso/system/byteswap.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/network/TGameProtocol.h"
#include "pso/player/PlayerAttackKind.h"

inline void G_UpdateEntityStat_6x9A::bswap() {
    bswap_header();
    bswap_16(&entity_index);
}

SHARED_INLINE void game_subcommand::bswap_header() {
    bswap_16(&entity_id);
}

inline void G_UpdateEntityStat_6x9A::send() {
    bswap();
    send_subcommand(this);
}

inline void G_UpdateEntityStat_6x9A::init() {
    entity_index = NO_ENTITY_ID;
    what = 0;
    amount = 0;
    subcommand = SUBCMD_6x9A_UPDATE_ENTITY_STAT;
    size = sizeof(G_UpdateEntityStat_6x9A) / 4;
}

inline void G_ClientIDHeader::bswap() {
    bswap_header();
}

inline G_ClientIDHeader &G_ClientIDHeader::operator=(const G_ClientIDHeader &src) {
    game_subcommand::operator=(src);
    return *this;
}

inline game_subcommand &game_subcommand::operator=(const game_subcommand &src) {
    subcommand = src.subcommand;
    size = src.size;
    entity_id = src.entity_id;
    return *this;
}

inline void G_LevelUpAllTechniques_6x9B::init() {
    num_levels = 0;
    unused[0] = 0;
    unused[1] = 0;
    unused[2] = 0;
    subcommand = SUBCMD_6x9B_LEVEL_UP_ALL_TECHNIQUES;
    size = 2;
}

inline void G_LevelUpAllTechniques_6x9B::send() {
    bswap();
    send_subcommand(this);
}

inline void G_AddBattleDamageScores_6x8F::bswap() {
    bswap_header();
    bswap_16(&target_entity_id);
    bswap_16((u16 *)&amount);
}

inline void G_AddBattleDamageScores_6x8F::init() {
    target_entity_id = NO_ENTITY_ID;
    amount = 0;
    subcommand = SUBCMD_6x8F_ADD_BATTLE_DAMAGE_SCORES;
    size = 2;
}

inline void G_AddBattleDamageScores_6x8F::send() {
    bswap();
    game_subcommand::send();
}

inline void G_SetPlayerBattleTeam_6x90::bswap() {
    bswap_header();
    bswap_32(&team_number);
}

inline void G_SetPlayerBattleTeam_6x90::init() {
    team_number = 0;
    subcommand = SUBCMD_6x90_SET_PLAYER_BATTLE_TEAM;
    size = 2;
}

inline void G_EnableDropWeaponOnDeath_6x82::init() {
    subcommand = SUBCMD_6x82_ENABLE_DROP_WEAPON_ON_DEATH;
    size = 1;
}

inline void G_EnableDropWeaponOnDeath_6x82::send() {
    bswap();
    send_subcommand(this);
}

inline void G_DisableDropWeaponOnDeath_6x81::init() {
    subcommand = SUBCMD_6x81_DISABLE_DROP_WEAPON_ON_DEATH;
    size = 1;
}

inline void G_DisableDropWeaponOnDeath_6x81::send() {
    bswap();
    send_subcommand(this);
}

inline void G_DisableStealthSuitEffect_6x7B::init() {
    subcommand = SUBCMD_6x7B_DISABLE_STEALTH_SUIT_EFFECT;
    size = 1;
}

inline void G_DisableStealthSuitEffect_6x7B::send() {
    bswap();
    send_subcommand(this);
}

inline void G_EnableStealthSuitEffect_6x7A::init() {
    subcommand = SUBCMD_6x7A_ENABLE_STEALTH_SUIT_EFFECT;
    size = 1;
}

inline void G_EnableStealthSuitEffect_6x7A::send() {
    bswap();
    send_subcommand(this);
}

inline void G_DisablePKModeForPlayer_6x1C::init() {
    subcommand = SUBCMD_6x1C_DISABLE_PK_MODE_FOR_PLAYER;
    size = 1;
}

inline void G_DisablePKModeForPlayer_6x1C::send() {
    bswap();
    send_subcommand(this);
}

inline void G_EnablePKModeForPlayer_6x1B::init() {
    subcommand = SUBCMD_6x1B_ENABLE_PK_MODE_FOR_PLAYER;
    size = 1;
}

inline void G_EnablePKModeForPlayer_6x1B::send() {
    bswap();
    send_subcommand(this);
}

inline void G_SetPlayerVisible_6x23::init() {
    subcommand = SUBCMD_6x23_SET_PLAYER_VISIBLE;
    size = 1;
}

inline void G_SetPlayerVisible_6x23::send() {
    bswap();
    send_subcommand(this);
}

inline void G_SetPlayerInvisible_6x22::init() {
    subcommand = SUBCMD_6x22_SET_PLAYER_INVISIBLE;
    size = 1;
}

inline void G_SetPlayerInvisible_6x22::send() {
    bswap();
    send_subcommand(this);
}

inline void G_ChangePlayerHP_6x2F::bswap() {
    bswap_header();
    bswap_32((u32 *)&type);
    bswap_16((u16 *)&amount);
    bswap_16(&client_id);
}

inline void G_ChangePlayerHP_6x2F::init() {
    type = 0;
    amount = 0;
    client_id = NO_ENTITY_ID;
    subcommand = SUBCMD_6x2F_CHANGE_PLAYER_HP;
    size = 3;
}

inline void G_ChangePlayerHP_6x2F::send() {
    bswap();
    send_subcommand(this);
}

inline void G_TeleportPlayer_6x24::bswap() {
    bswap_header();
    bswap_32(&angle_y);
    bswap_32((u32 *)&pos.x);
    bswap_32((u32 *)&pos.y);
    bswap_32((u32 *)&pos.z);
}

inline void G_TeleportPlayer_6x24::init() {
    angle_y = 0;
    pos.z = 0.0f;
    pos.y = 0.0f;
    pos.x = 0.0f;
    subcommand = SUBCMD_6x24_TELEPORT_PLAYER;
    size = 5;
}

inline void G_TeleportPlayer_6x24::send() {
    bswap();
    send_subcommand(this);
}

inline void G_RemoveStatusEffect_6x0D::bswap() {
    bswap_header();
    effect.bswap();
}

inline void G_RemoveStatusEffect_6x0D::init() {
    subcommand = SUBCMD_6x0D_REMOVE_STATUS_EFFECT;
    size = 3;
}

inline void G_RemoveStatusEffect_6x0D::send() {
    bswap();
    send_subcommand(this);
}

inline void G_ClearNegativeStatusEffects_6x0E::init() {
    subcommand = SUBCMD_6x0E_CLEAR_NEGATIVE_STATUS_EFFECTS;
    size = 1;
}

inline void G_AddStatusEffect_6x0C::bswap() {
    bswap_header();
    effect.bswap();
}

inline void G_AddStatusEffect_6x0C::init() {
    subcommand = SUBCMD_6x0C_ADD_STATUS_EFFECT;
    size = 3;
}

inline void G_AddStatusEffect_6x0C::send() {
    bswap();
    send_subcommand(this);
}

inline void G_RevivePlayer_V3_BB_6xA1::init() {
    subcommand = SUBCMD_6xA1_REVIVE_PLAYER;
    size = 1;
}

inline void G_RevivePlayer_V3_BB_6xA1::send() {
    bswap();
    send_subcommand(this);
}

inline void G_MedicalCenterReviveAllPlayers_6x32::send() {
    bswap();
    send_subcommand(this);
}

inline void G_MedicalCenterReviveAllPlayers_6x32::init() {
    subcommand = SUBCMD_6x32_MEDICAL_CENTER_REVIVE_ALL_PLAYERS;
    size = 1;
}

inline void G_UseMedicalCenter_6x31::init() {
    subcommand = SUBCMD_6x31_USE_MEDICAL_CENTER;
    size = 1;
}

inline void G_UseMedicalCenter_6x31::send() {
    bswap();
    send_subcommand(this);
}

inline void G_ReleaseHold_6x2D::init() {
    subcommand = SUBCMD_6x2D_RELEASE_HOLD;
    size = 1;
}

inline void G_ReleaseHold_6x2D::send() {
    bswap();
    send_subcommand(this);
}

inline void G_ImposeHold_6x2C::bswap() {
    bswap_header();
    bswap_16((u16 *)&frames);
    bswap_16((u16 *)&effect_type);
    bswap_32((u32 *)&trigger_radius2);
    pos.bswap();
}

inline void G_ImposeHold_6x2C::init() {
    frames = 0;
    effect_type = 0;
    pos.z = 0.0f;
    pos.x = 0.0f;
    subcommand = SUBCMD_6x2C_IMPOSE_HOLD;
    size = 5;
}

inline void G_ImposeHold_6x2C::send() {
    bswap();
    send_subcommand(this);
}

inline void G_SetOrClearPlayerFlags_6x2E::bswap() {
    bswap_header();
    bswap_32(&and_mask);
    bswap_32(&or_mask);
}

inline void G_SetOrClearPlayerFlags_6x2E::init() {
    and_mask = 0;
    or_mask = 0;
    subcommand = SUBCMD_6x2E_SET_OR_CLEAR_PLAYER_FLAGS;
    size = 3;
}

inline void G_ChangePlayerLevel_6x30::send() {
    bswap();
    send_subcommand(this);
}

inline void G_ChangePlayerLevel_6x30::bswap() {
    bswap_header();
    bswap_16((u16 *)&atp);
    bswap_16((u16 *)&mst);
    bswap_16((u16 *)&evp);
    bswap_16((u16 *)&hp);
    bswap_16((u16 *)&dfp);
    bswap_16((u16 *)&ata);
    bswap_16((u16 *)&level);
    bswap_16((u16 *)&is_level_down);
}

inline void G_ChangePlayerLevel_6x30::init() {
    atp = 0;
    mst = 0;
    evp = 0;
    hp = 0;
    dfp = 0;
    ata = 0;
    level = 0;
    is_level_down = 0;
    subcommand = SUBCMD_6x30_CHANGE_PLAYER_LEVEL;
    size = 5;
}

inline void G_FeedMag_6x28::bswap() {
    bswap_header();
    bswap_32(&mag_item_id);
    bswap_32(&fed_item_id);
}

inline void G_FeedMag_6x28::init() {
    mag_item_id = -1;
    fed_item_id = -1;
    subcommand = SUBCMD_6x28_FEED_MAG;
    size = 3;
}

inline void G_FeedMag_6x28::send() {
    bswap();
    send_subcommand(this);
}

inline void G_UseItem_6x27::bswap() {
    bswap_header();
    bswap_32(&item_id);
}

inline void G_UseItem_6x27::init() {
    item_id = -1;
    subcommand = SUBCMD_6x27_USE_ITEM;
    size = 2;
}

inline void G_UseItem_6x27::send() {
    bswap();
    send_subcommand(this);
}

inline void G_CreateInventoryItem_PC_V3_BB_6x2B::bswap() {
    bswap_header();
    item_data.bswap();
}

inline G_CreateInventoryItem_PC_V3_BB_6x2B *G_CreateInventoryItem_PC_V3_BB_6x2B::init() {
    G_CreateInventoryItem_DC_6x2B::init();
    subcommand = SUBCMD_6x2B_CREATE_INVENTORY_ITEM;
    unused1 = 2;
    equip_item = 0;
    unused2[0] = 0;
    unused2[1] = 0;
    size = 7;
    return this;
}

inline void G_CreateInventoryItem_DC_6x2B::init() {
    subcommand = SUBCMD_6x2B_CREATE_INVENTORY_ITEM;
    size = 6;
}

inline void G_CreateInventoryItem_PC_V3_BB_6x2B::send() {
    bswap();
    send_subcommand(this);
}

inline void G_DropItem_6x2A::bswap() {
    bswap_header();
    bswap_16((u16 *)&floor);
    bswap_16((u16 *)&amount);
    bswap_32(&item_id);
    bswap_32((u32 *)&pos.x);
    bswap_32((u32 *)&pos.y);
    bswap_32((u32 *)&pos.z);
}

inline void G_DropItem_6x2A::init() {
    amount = 0;
    floor = 0;
    item_id = -1;
    pos.z = 0.0f;
    pos.y = 0.0f;
    pos.x = 0.0f;
    subcommand = SUBCMD_6x2A_DROP_ITEM;
    size = 6;
}

inline void G_DropItem_6x2A::send() {
    bswap();
    send_subcommand(this);
}

inline void G_PlaceTrap_6x83::bswap() {
    bswap_header();
    bswap_16((u16 *)&trap_type);
    bswap_16((u16 *)&trap_index);
}

inline void G_PlaceTrap_6x83::init() {
    trap_type = 0;
    trap_index = 0;
    subcommand = SUBCMD_6x83_PLACE_TRAP;
    size = 2;
}

inline void G_PlaceTrap_6x83::send() {
    bswap();
    send_subcommand(this);
}

inline void G_DeleteMultipleInventoryItems_6xAC::bswap() {
    bswap_header();
    bswap_32((u32 *)&num_items);
    {
        int i;
        for (i = 0; i < ARRAY_COUNT(item_ids.id); i++) {
            bswap_32(&item_ids.id[i]);
        }
    }
}

inline void G_DeleteMultipleInventoryItems_6xAC::init() {
    s32 i;
    num_items = 0;
    for (i = 0; i < ARRAY_COUNT(item_ids.id); i++) {
        item_ids.id[i] = -1;
    }
    subcommand = SUBCMD_6xAC_DELETE_MULTIPLE_INVENTORY_ITEMS;
    size = 32;
}

inline void G_DeleteInventoryItem_6x29::bswap() {
    bswap_header();
    bswap_32(&item_id);
    bswap_32(&amount);
}

inline void G_DeleteInventoryItem_6x29::init() {
    item_id = -1;
    amount = 0;
    subcommand = SUBCMD_6x29_DELETE_INVENTORY_ITEM;
    size = 3;
}

inline void G_DeleteInventoryItem_6x29::send() {
    bswap();
    send_subcommand(this);
}

inline void G_UnequipItem_6x26::send() {
    bswap();
    send_subcommand(this);
}

inline void G_UnequipItem_6x26::bswap() {
    bswap_header();
    bswap_32(&item_id);
    bswap_32((u32 *)&equip_slot);
}

inline void G_UnequipItem_6x26::init() {
    item_id = -1;
    equip_slot = 0;
    subcommand = SUBCMD_6x26_UNEQUIP_ITEM;
    size = 3;
}

inline void G_EquipItem_6x25::bswap() {
    bswap_header();
    bswap_32(&item_id);
    bswap_32((u32 *)&equip_slot);
}

inline void G_EquipItem_6x25::init() {
    item_id = -1;
    equip_slot = 0;
    subcommand = SUBCMD_6x25_EQUIP_ITEM;
    size = 3;
}

inline void G_EquipItem_6x25::send() {
    bswap();
    send_subcommand(this);
}

inline void G_SetAnimationState_6xAE::bswap() {
    bswap_header();
    bswap_16((u16 *)&animation_number);
    bswap_16(&unused);
    bswap_32(&player_flags);
    bswap_32((u32 *)&animation_timer);
}

inline void G_SetAnimationState_6xAE::init() {
    animation_number = 0;
    unused = 0;
    player_flags = 0;
    animation_timer = 0.0f;
    subcommand = SUBCMD_6xAE_SET_ANIMATION_STATE;
    size = 4;
}

inline void G_SetPosition_6x20::bswap() {
    bswap_header();
    bswap_32((u32 *)&floor);
    bswap_32((u32 *)&pos.x);
    bswap_32((u32 *)&pos.y);
    bswap_32((u32 *)&pos.z);
    bswap_32(&angle_y);
}

inline void G_SetPosition_6x20::init() {
    floor = 0;
    pos.z = 0.0f;
    pos.y = 0.0f;
    pos.x = 0.0f;
    angle_y = 0;
    subcommand = SUBCMD_6x20_SET_POSITION;
    size = 6;
}

inline void G_SetAnimationState_6xAE::send_to(u32 client) {
    bswap();
    send_to_client(client);
}

inline void G_SetPosition_6x20::send() {
    bswap();
    game_subcommand::send();
}

inline void G_SetPlayerFloor_6x1F::bswap() {
    bswap_header();
    bswap_32((u32 *)&floor);
}

inline void G_SetPlayerFloor_6x1F::init() {
    floor = 0;
    subcommand = SUBCMD_6x1F_SET_PLAYER_FLOOR;
    size = 2;
}

inline void G_SetPlayerFloor_6x1F::send() {
    bswap();
    game_subcommand::send();
}

inline void G_InterLevelWarp_6x21::bswap() {
    bswap_header();
    bswap_32((u32 *)&floor);
}

inline void G_InterLevelWarp_6x21::init() {
    floor = 0;
    subcommand = SUBCMD_6x21_INTER_LEVEL_WARP;
    size = 2;
}

inline void G_InterLevelWarp_6x21::send() {
    bswap();
    send_subcommand(this);
}

inline void G_SetPosition_6x3F::send() {
    bswap();
    send_subcommand(this);
}

inline void G_SetPosition_6x3F::bswap() {
    bswap_header();
    bswap_16((u16 *)&is_near_enemy);
    bswap_16((u16 *)&angle);
    bswap_16((u16 *)&floor);
    bswap_16((u16 *)&room);
    bswap_32((u32 *)&pos.x);
    bswap_32((u32 *)&pos.y);
    bswap_32((u32 *)&pos.z);
}

inline void G_SetPosition_6x3F::init() {
    is_near_enemy = 0;
    angle = 0;
    floor = -1;
    room = -1;
    subcommand = SUBCMD_6x3F_SET_POSITION;
    size = 6;
}

inline void G_MoveLobbyChair_6xB0::bswap() {
    bswap_header();
    bswap_32(&angle);
}

inline void G_MoveLobbyChair_6xB0::init() {
    angle = 0;
    subcommand = SUBCMD_6xB0_MOVE_LOBBY_CHAIR;
    size = 2;
}

inline void G_TurnLobbyChair_6xAF::bswap() {
    bswap_header();
    bswap_32(&angle);
}

inline void G_TurnLobbyChair_6xAF::init() {
    angle = 0;
    subcommand = SUBCMD_6xAF_TURN_LOBBY_CHAIR;
    size = 2;
}

inline s32 G_CreateLobbyChair_6xAB::uses_opposite_gender_motions() {
    return flags & 1;
}

inline s32 G_CreateLobbyChair_6xAB::uses_alt_chair() {
    return (flags & 0x2) != 0;
}

inline void G_CreateLobbyChair_6xAB::bswap() {
    bswap_header();
    bswap_16((u16 *)&animation_number);
    bswap_16(&flags);
}

inline void G_CreateLobbyChair_6xAB::init() {
    animation_number = 0;
    flags = 0;
    subcommand = SUBCMD_6xAB_CREATE_LOBBY_CHAIR;
    size = 2;
}

inline void G_CreateLobbyChair_6xAB::send() {
    bswap();
    send_subcommand(this);
}

inline void G_CreateLobbyChair_6xAB::set_opposite_gender_motions() {
    flags |= 1;
}

inline void G_CreateLobbyChair_6xAB::set_alt_chair() {
    flags |= 2;
}

inline void G_TurnLobbyChair_6xAF::send() {
    bswap();
    send_subcommand(this);
}

inline void G_MoveLobbyChair_6xB0::send() {
    bswap();
    send_subcommand(this);
}

inline s32 G_LobbyAnimation_6x58::uses_opposite_gender_motions() {
    return flags & 1;
}

inline void G_LobbyAnimation_6x58::bswap() {
    bswap_header();
    bswap_16((u16 *)&animation_number);
    bswap_16(&flags);
}

inline void G_LobbyAnimation_6x58::init() {
    animation_number = 0;
    flags = 0;
    subcommand = SUBCMD_6x58_LOBBY_ANIMATION;
    size = 2;
}

inline void G_LobbyAnimation_6x58::send() {
    bswap();
    broadcast_subcommand(this);
}

inline void G_LobbyAnimation_6x58::set_opposite_gender_motions() {
    flags |= 1;
}

inline void G_EnterOffFloorState_6x57::init() {
    subcommand = SUBCMD_6x57_ENTER_OFF_FLOOR_STATE;
    size = 1;
}

inline void G_EnterOffFloorState_6x57::send() {
    bswap();
    send_subcommand(this);
}

inline void G_SetPlayerPositionAndAngle_6x56::bswap() {
    bswap_header();
    bswap_32(&angle_y);
    bswap_32((u32 *)&pos.x);
    bswap_32((u32 *)&pos.y);
    bswap_32((u32 *)&pos.z);
}

inline void G_SetPlayerPositionAndAngle_6x56::init() {
    pos.z = 0.0f;
    pos.y = 0.0f;
    pos.x = 0.0f;
    subcommand = SUBCMD_6x56_SET_PLAYER_POSITION_AND_ANGLE;
    size = 5;
}

inline void G_SetPlayerPositionAndAngle_6x56::send() {
    bswap();
    send_subcommand(this);
}

inline void G_IntraMapWarp_6x55::send() {
    bswap();
    send_subcommand(this);
}

inline void G_IntraMapWarp_6x55::bswap() {
    bswap_header();
    bswap_32((u32 *)&angle_y);
    bswap_32((u32 *)&from_pos.x);
    bswap_32((u32 *)&from_pos.y);
    bswap_32((u32 *)&from_pos.z);
    bswap_32((u32 *)&pos.x);
    bswap_32((u32 *)&pos.y);
    bswap_32((u32 *)&pos.z);
}

inline void G_IntraMapWarp_6x55::init() {
    angle_y = 0;
    from_pos.z = 0.0f;
    from_pos.y = 0.0f;
    from_pos.x = 0.0f;
    pos.z = 0.0f;
    pos.y = 0.0f;
    pos.x = 0.0f;
    subcommand = SUBCMD_6x55_INTRA_MAP_WARP;
    size = 8;
}

inline void G_EnterFreezeState_6x53::init() {
    subcommand = SUBCMD_6x53_ENTER_FREEZE_STATE;
    size = 1;
}

inline void G_EnterFreezeState_6x53::send() {
    bswap();
    send_subcommand(this);
}

inline void G_SetAnimationState_6x52::bswap() {
    bswap_header();
    bswap_16((u16 *)&animation);
    bswap_16((u16 *)&state);
    bswap_32((u32 *)&angle);
}

inline void G_SetAnimationState_6x52::init() {
    animation = 0;
    state = 0;
    angle = 0;
    subcommand = SUBCMD_6x52_SET_ANIMATION_STATE;
    size = 3;
}

inline void G_SetAnimationState_6x52::send() {
    bswap();
    send_subcommand(this);
}

inline void G_PlayerRevived_6x4F::init() {
    subcommand = SUBCMD_6x4F_PLAYER_REVIVED;
    size = 1;
}

inline void G_PlayerRevived_6x4F::send() {
    bswap();
    send_subcommand(this);
}

inline void G_SetKillerEntityID_6x89::bswap() {
    bswap_header();
    bswap_16(&killer_entity_id);
    bswap_16((u16 *)&unused);
}

inline void G_SetKillerEntityID_6x89::init() {
    killer_entity_id = NO_ENTITY_ID;
    unused = 0;
    subcommand = SUBCMD_6x89_SET_KILLER_ENTITY_ID;
    size = 2;
}

inline void G_PlayerRevivable_6x4E::init() {
    subcommand = SUBCMD_6x4E_PLAYER_REVIVABLE;
    size = 1;
}

inline void G_PlayerRevivable_6x4E::send() {
    bswap();
    send_subcommand(this);
}

inline void G_PlayerDied_6x4D::bswap() {
    bswap_header();
    death_flags.bswap();
}

inline G_PlayerDied_6x4D::G_PlayerDied_6x4D() {
    death_flags.reset();
    subcommand = SUBCMD_6x4D_PLAYER_DIED;
    size = 2;
}

inline void G_PlayerDied_6x4D::send() {
    bswap();
    send_subcommand(this);
}

inline void G_SetKillerEntityID_6x89::send() {
    bswap();
    send_subcommand(this);
}

inline void G_HitByEnemy_6x4C::bswap() {
    bswap_header();
    bswap_16((u16 *)&angle);
    bswap_16((u16 *)&current_hp);
    velocity.bswap();
}

inline void G_HitByEnemy_6x4C::init() {
    current_hp = 0;
    angle = 0;
    velocity.xz[1] = 0.0f;
    velocity.xz[0] = 0.0f;
    subcommand = SUBCMD_6x4C_HIT_BY_ENEMY;
    size = 4;
}

inline void G_HitByEnemy_6x4C::send() {
    bswap();
    send_subcommand(this);
}

inline void G_HitByEnemy_6x4B::bswap() {
    bswap_header();
    bswap_16((u16 *)&angle);
    bswap_16((u16 *)&current_hp);
    velocity.bswap();
}

inline void G_HitByEnemy_6x4B::init() {
    current_hp = 0;
    angle = 0;
    velocity.xz[1] = 0.0f;
    velocity.xz[0] = 0.0f;
    subcommand = SUBCMD_6x4B_HIT_BY_ENEMY;
    size = 4;
}

inline void G_HitByEnemy_6x4B::send() {
    bswap();
    send_subcommand(this);
}

inline void G_SetPlayerAngle_6x51::bswap() {
    bswap_header();
    bswap_32(&angle_y);
}

inline void G_SetPlayerAngle_6x51::init() {
    angle_y = 0;
    subcommand = SUBCMD_6x51_SET_PLAYER_ANGLE;
    size = 2;
}

inline void G_SetPlayerAngle_6x51::send() {
    bswap();
    broadcast_subcommand(this);
}

inline void G_SwitchInteraction_6x50::bswap() {
    bswap_header();
    bswap_32(&angle_y);
}

inline void G_SwitchInteraction_6x50::init() {
    angle_y = 0;
    subcommand = SUBCMD_6x50_SWITCH_INTERACTION;
    size = 2;
}

inline void G_SwitchInteraction_6x50::send() {
    bswap();
    broadcast_subcommand(this);
}

inline void G_ShieldAttack_6x4A::init() {
    subcommand = SUBCMD_6x4A_SHIELD_ATTACK;
    size = 1;
}

inline void G_ShieldAttack_6x4A::send() {
    bswap();
    send_subcommand(this);
}

inline void G_PhotonBlast_6x37::bswap() {
    bswap_header();
    bswap_16((u16 *)&amount);
    bswap_16((u16 *)&unused);
}

inline void G_PhotonBlast_6x37::init() {
    amount = 0;
    unused = 0;
    subcommand = SUBCMD_6x37_PHOTON_BLAST;
    size = 2;
}

inline void G_PhotonBlast_6x37::send() {
    bswap();
    send_subcommand(this);
}

inline void G_ExecutePhotonBlast_6x49::bswap_received() {
    s32 i;
    bswap_header();
    params.bswap();
    for (i = 0; i < params.target_count; i++) {
        targets[i].bswap();
    }
}

inline void G_ExecutePhotonBlastParams_6x49::bswap() {
    bswap_16((u16 *)&target_count);
    bswap_16((u16 *)&pb_meter_value);
    bswap_16((u16 *)&unused2);
}

inline G_ExecutePhotonBlast_6x49::G_ExecutePhotonBlast_6x49() {
    subcommand = SUBCMD_6x49_EXECUTE_PHOTON_BLAST;
    size = sizeof(G_ExecutePhotonBlast_6x49) / 4;
}

inline G_ExecutePhotonBlastParams_6x49::G_ExecutePhotonBlastParams_6x49() {
    unused2 = 0;
    pb_meter_value = 0;
    target_count = 0;
    unused1 = 0;
    photon_blast = 0;
}

inline void G_ExecutePhotonBlast_6x49::send() {
    size = (get_size() >> 2) & 0x3F;
    bswap_for_send();
    send_subcommand(this);
}

inline void G_ExecutePhotonBlast_6x49::bswap_for_send() {
    s32 i;
    bswap_header();
    for (i = 0; i < params.target_count; i++) {
        targets[i].bswap();
    }
    params.bswap();
}

inline u8 G_ExecutePhotonBlast_6x49::get_size() {
    return sizeof(G_ExecutePhotonBlast_6x49) - (10 - params.target_count) * sizeof(PhotonBlastTarget);
}

inline void G_RevivePlayer_6x33::bswap() {
    bswap_header();
    bswap_16(&client_id2);
    bswap_16((u16 *)&unused);
}

inline void G_RevivePlayer_6x33::init() {
    client_id2 = NO_ENTITY_ID;
    unused = 0;
    subcommand = SUBCMD_6x33_REVIVE_PLAYER;
    size = 2;
}

inline void G_RevivePlayer_6x33::send() {
    bswap();
    send_subcommand(this);
}

inline void G_CastTechniqueComplete_6x48::bswap() {
    bswap_header();
    bswap_16((u16 *)&technique_number);
    bswap_16((u16 *)&level);
}

inline void G_CastTechniqueComplete_6x48::init() {
    level = 0;
    technique_number = 0;
    subcommand = SUBCMD_6x48_CAST_TECHNIQUE_COMPLETE;
    size = 2;
}

inline void G_CastTechniqueComplete_6x48::send() {
    bswap();
    send_subcommand(this);
}

inline void G_SetTechniqueLevelOverride_6x8D::bswap() {
    bswap_header();
    bswap_16((u16 *)&unused2);
}

inline void G_SetTechniqueLevelOverride_6x8D::init() {
    unused2 = 0;
    unused1 = 0;
    level_upgrade = 0;
    subcommand = SUBCMD_6x8D_SET_TECHNIQUE_LEVEL_OVERRIDE;
    size = 2;
}

inline void G_SetTechniqueLevelOverride_6x8D::send() {
    bswap();
    send_subcommand(this);
}

inline void G_AttackFinished_6x46::bswap_received() {
    bswap_header();
    targets.bswap_received();
}

inline G_AttackFinished_6x46::G_AttackFinished_6x46() {
    subcommand = SUBCMD_6x46_ATTACK_FINISHED;
    size = sizeof(G_AttackFinished_6x46) / 4;
}

inline void G_AttackFinished_6x46::send() {
    size = (get_size() >> 2) & 0x3F;
    bswap_for_send();
    send_subcommand(this);
}

inline void G_AttackFinished_6x46::bswap_for_send() {
    bswap_header();
    targets.bswap_for_send();
}

inline u8 G_AttackFinished_6x46::get_size() {
    return sizeof(G_AttackFinished_6x46) - (10 - targets.get_captured_target_count()) * sizeof(CapturedTarget);
}

SHARED_INLINE void G_WalkToPosition_6x40::init() {
    pos.z = 0.0f;
    pos.x = 0.0f;
    flags = 0;
    subcommand = SUBCMD_6x40_WALK_TO_POSITION;
    size = 4;
}

inline void G_WalkToPosition_6x40::bswap() {
    bswap_header();
    pos.bswap();
    bswap_32(&flags);
}

SHARED_INLINE void G_WalkToPosition_6x40::send() {
    bswap();
    broadcast_subcommand(this);
}

SHARED_INLINE void G_MoveToPosition_6x41_6x42::init() {
    pos.z = 0.0f;
    pos.x = 0.0f;
    subcommand = SUBCMD_6x42_RUN_TO_POSITION;
    size = 3;
}

inline void G_MoveToPosition_6x41_6x42::bswap() {
    bswap_header();
    pos.bswap();
}

SHARED_INLINE void G_MoveToPosition_6x41_6x42::send() {
    bswap();
    broadcast_subcommand(this);
}

inline G_CastTechniqueParams_6x47::G_CastTechniqueParams_6x47() {
    target_count = 0;
    level = 0;
    unused = 0;
    technique_number = 0;
}

inline G_CastTechnique_6x47::G_CastTechnique_6x47() {
    subcommand = SUBCMD_6x47_CAST_TECHNIQUE;
    size = sizeof(G_CastTechnique_6x47) / 4;
}

inline u8 G_CastTechnique_6x47::get_size() {
    return sizeof(G_CastTechnique_6x47) - (10 - params.target_count) * sizeof(PhotonBlastTarget);
}

inline void G_CastTechnique_6x47::bswap() {
    s32 i;
    bswap_header();
    for (i = 0; i < params.target_count; i++) {
        targets[i].bswap();
    }
}

inline void G_CastTechnique_6x47::send() {
    size = (get_size() >> 2) & 0x3F;
    bswap();
    send_subcommand(this);
}

inline void G_Attack_6x43::init() {
    angle_y = 0;
    action_type = PLAYER_ATTACK_KIND_NORMAL;
    subcommand = SUBCMD_6x43_ATTACK;
    size = 2;
}

inline void G_Attack_6x43::bswap() {
    bswap_header();
    bswap_16((u16 *)&angle_y);
    bswap_16((u16 *)&action_type);
}

inline void G_Attack_6x43::send() {
    bswap();
    broadcast_subcommand(this);
}

inline void G_Attack_6x44::init() {
    angle_y = 0;
    action_type = PLAYER_ATTACK_KIND_NORMAL;
    subcommand = SUBCMD_6x44_ATTACK;
    size = 2;
}

inline void G_Attack_6x44::bswap() {
    bswap_header();
    bswap_16((u16 *)&angle_y);
    bswap_16((u16 *)&action_type);
}

inline void G_Attack_6x44::send() {
    bswap();
    broadcast_subcommand(this);
}

inline void G_Attack_6x45::init() {
    angle_y = 0;
    action_type = PLAYER_ATTACK_KIND_NORMAL;
    subcommand = SUBCMD_6x45_ATTACK;
    size = 2;
}

inline void G_Attack_6x45::bswap() {
    bswap_header();
    bswap_16((u16 *)&angle_y);
    bswap_16((u16 *)&action_type);
}

inline void G_Attack_6x45::send() {
    bswap();
    broadcast_subcommand(this);
}

SHARED_INLINE void G_StopAtPosition_6x3E::init() {
    is_near_enemy = 0;
    angle = 0;
    floor = -1;
    room = -1;
    pos.z = 0.0f;
    pos.y = 0.0f;
    pos.x = 0.0f;
    subcommand = SUBCMD_6x3E_STOP_AT_POSITION;
    size = sizeof(G_StopAtPosition_6x3E) / 4;
}

inline void G_StopAtPosition_6x3E::bswap() {
    bswap_header();
    bswap_16((u16 *)&is_near_enemy);
    bswap_16((u16 *)&angle);
    bswap_16((u16 *)&floor);
    bswap_16((u16 *)&room);
    bswap_32((u32 *)&pos.x);
    bswap_32((u32 *)&pos.y);
    bswap_32((u32 *)&pos.z);
}

SHARED_INLINE void G_StopAtPosition_6x3E::send() {
    bswap();
    send_subcommand(this);
}

#endif

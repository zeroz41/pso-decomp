#include "pso/network/protocol/subcmd_6x.h"
#include "pso/object/trap/TOMine.h"
#include "pso/player/TObjPlayerActions.h"
#include "pso/network/FloorEventCommand.h"
#include "pso/boss/olgaflow/OlgaFlowActions.h"
#include "pso/boss/galgryphon/Boss5GryphonBehavior.h"
#include "pso/network/TGameProtocol.h"
#include "pso/network/LegacyEnemyKill.h"
#include "pso/ui/window/DeferredPackets.h"
#include "pso/player/TPlayerBattleCtrl.h"
#include "pso/player/PlayerTaskEffects.h"
#include "pso/audio/SoundPlayback.h"
#include "pso/quest/TQuestThread.h"
#include "pso/network/TPacket.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/boss/volopt/TBoss3VoloptP02.h"
#include "pso/item/TItem.h"
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/network/protocol/packet_classes.h"
#include "pso/network/protocol/GameplaySoundPacket.h"
#include "pso/network/protocol/SendGuildCardPacket.h"
#include "pso/network/TLobby.h"
#include "pso/network/TPlyJoinLobbyEntry.h"
#include "pso/render/ScreenSpriteDraw.h"
#include "pso/system/debug_print.h"
#include "pso/map/FloorArea.h"
#include "pso/object/door/TObjDoorKey.h"
#include "pso/object/fence/WallHitPacket.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include <stdio.h>
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/network/client_id.h"
#include "pso/system/byteswap.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/network/TProtocol.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/boss/derolle/TBoss2DeRolLe.h"
#include "pso/quest/GlobalNewDelete.h"
#include "pso/object/lobby/LobbyGoGoBall.h"
#include "pso/boss/dragon/TBoss1Dragon.h"
#include "pso/network/TradeSession.h"
#include "pso/object/TObjHashi.h"
#include "pso/object/warp/TObjWarpBossMulti.h"
#include "pso/ui/window/TWindowSubComCard_CardSlots.h"
#include "pso/item/FloorItemSync.h"
#include "pso/quest/challenge/ChallengeCommands.h"
#include "pso/item/TItemIdCounters.h"
#include "pso/quest/QuestFlagCommand.h"
#include "pso/npc/NpcPartnerControl.h"
#include "pso/player/PlayerSubcommandHandlers.h"
#include "pso/network/protocol/SubcommandHandlers.h"
#include "pso/object/key/TOKey.h"
#include "pso/object/base/TObjCollidable.h"
#include "pso/player/PhotonBlastGauge.h"
#include "pso/item/TItemObject.h"
#include "pso/ui/city/THunterGuildSeqOnlineTask.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/object/ending/TObjOnlineEndingHexLine.h"
#include "pso/object/TObjTombstone.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/boss/barbaray/TBoss7DeRolLeC.h"
#include "pso/player/PlayerAttackController.h"
#include "pso/player/PlayerCommands.h"
#include "pso/technique/TTecLuker.h"
#include "pso/ui/chat/SymbolChatCommand.h"

struct TBoss3Volopt;
struct TLobby;
struct TObjPlayer;

TObject *game_protocol_instance;
TGameProtocol *TGameProtocol::instance;
// The class name opens the unit's .rodata, before the receive log formats of the
// dispatchers below.
const char *TGameProtocol::class_name = "TGameProtocol";
s32 dispatching_own_subcommand;

struct game_command_header;
u32 lbl_804C5238[10] = { 0 };

u8 subcommand_area_masks[AREA_COUNT] = {
    2, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 1, 4, 4, 2, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4,
};
PsoCommandHandler pso_command_dispatch_table[] = {
    { SUBCMD_6x3E_STOP_AT_POSITION, 0x0007, (PsoCommandFn)handle_6x3E_stop_at_position },
    { SUBCMD_6x40_WALK_TO_POSITION, 0x0007, (PsoCommandFn)handle_6x40_walk_to_position },
    { SUBCMD_6x42_RUN_TO_POSITION, 0x0007, (PsoCommandFn)handle_6x42_move_to_position },
    { SUBCMD_6x43_ATTACK, 0x0004, (PsoCommandFn)handle_6x43_attack },
    { SUBCMD_6x44_ATTACK, 0x0004, (PsoCommandFn)handle_6x44_attack },
    { SUBCMD_6x45_ATTACK, 0x0004, (PsoCommandFn)handle_6x45_attack },
    { SUBCMD_6x46_ATTACK_FINISHED, 0x0004, (PsoCommandFn)handle_6x46_attack_finished },
    { SUBCMD_6x47_CAST_TECHNIQUE, 0x0006, (PsoCommandFn)handle_6x47_cast_technique },
    { SUBCMD_6x8D_SET_TECHNIQUE_LEVEL_OVERRIDE, 0x0006, (PsoCommandFn)handle_6x8D_set_technique_level_override },
    { SUBCMD_6x48_CAST_TECHNIQUE_COMPLETE, 0x0006, (PsoCommandFn)handle_6x48_cast_technique_complete },
    { SUBCMD_6x4A_SHIELD_ATTACK, 0x0006, (PsoCommandFn)handle_6x4A_shield_attack },
    { SUBCMD_6x4B_HIT_BY_ENEMY, 0x0006, (PsoCommandFn)handle_6x4B_hit_by_enemy },
    { SUBCMD_6x4C_HIT_BY_ENEMY, 0x0006, (PsoCommandFn)handle_6x4C_hit_by_enemy },
    { SUBCMD_6x4D_PLAYER_DIED, 0x0006, (PsoCommandFn)handle_6x4D_player_died },
    { SUBCMD_6x89_SET_KILLER_ENTITY_ID, 0x0006, (PsoCommandFn)handle_6x89_set_killer_entity_id },
    { SUBCMD_6x04_LEGACY_ACTIVATE_SWITCH_BY_TOKEN, 0x0007, (PsoCommandFn)handle_6x04_legacy_activate_switch_by_token },
    { SUBCMD_6x05_SWITCH_STATE_CHANGED, 0x0007, (PsoCommandFn)handle_6x05_write_switch_flag },
    { SUBCMD_6x07_SYMBOL_CHAT, 0x0007, (PsoCommandFn)handle_6x07_symbol_chat },
    { SUBCMD_6x09_LEGACY_KILL_ENEMY, 0x0007, (PsoCommandFn)handle_6x09_legacy_kill_enemy },
    { SUBCMD_6x0A_UPDATE_ENEMY_STATE, 0x0006, (PsoCommandFn)handle_6x0A_update_enemy_state },
    { SUBCMD_6x0B_UPDATE_OBJECT_STATE, 0x0007, (PsoCommandFn)handle_6x0B_update_object_state },
    { SUBCMD_6x76_SET_ENTITY_SET_FLAGS, 0x0007, (PsoCommandFn)handle_6x76_set_entity_set_flags },
    { SUBCMD_6x49_EXECUTE_PHOTON_BLAST, 0x0006, (PsoCommandFn)handle_6x49_execute_photon_blast },
    { SUBCMD_6x4F_PLAYER_REVIVED, 0x0006, (PsoCommandFn)handle_6x4F_player_revived },
    { SUBCMD_6x50_SWITCH_INTERACTION, 0x0006, (PsoCommandFn)handle_6x50_switch_interaction },
    { SUBCMD_6x52_SET_ANIMATION_STATE, 0x0007, (PsoCommandFn)handle_6x52_set_animation_state },
    { SUBCMD_6x53_ENTER_FREEZE_STATE, 0x0006, (PsoCommandFn)handle_6x53 },
    { 0x54, 0x0007, (PsoCommandFn)handle_6x54 },
    { SUBCMD_6x55_INTRA_MAP_WARP, 0x0006, handle_6x55_intra_map_warp },
    { SUBCMD_6x56_SET_PLAYER_POSITION_AND_ANGLE, 0x0006, (PsoCommandFn)handle_6x56_set_player_position_and_angle },
    { SUBCMD_6x57_ENTER_OFF_FLOOR_STATE, 0x0007, (PsoCommandFn)handle_6x57 },
    { SUBCMD_6x58_LOBBY_ANIMATION, 0x0007, (PsoCommandFn)handle_6x58_lobby_animation },
    { SUBCMD_6xAB_CREATE_LOBBY_CHAIR, 0x0007, (PsoCommandFn)handle_6xAB },
    { SUBCMD_6xAF_TURN_LOBBY_CHAIR, 0x0007, (PsoCommandFn)handle_6xAF_turn_or_move_lobby_chair },
    { SUBCMD_6xB0_MOVE_LOBBY_CHAIR, 0x0007, (PsoCommandFn)handle_6xB0_turn_or_move_lobby_chair },
    { 0xB1, 0x0007, (PsoCommandFn)handle_6xB1 },
    { SUBCMD_6xAE_SET_ANIMATION_STATE, 0x0007, (PsoCommandFn)handle_6xAE_set_animation_state },
    { SUBCMD_6x4E_PLAYER_REVIVABLE, 0x0006, (PsoCommandFn)handle_6x4E_player_revivable },
    { SUBCMD_6x3F_SET_POSITION, 0x0007, (PsoCommandFn)handle_6x3F_set_position },
    { SUBCMD_6x59_PICK_UP_ITEM, 0x0006, (PsoCommandFn)handle_6x59_pick_up_item },
    { SUBCMD_6x5A_PICK_UP_ITEM_REQUEST, 0x0006, (PsoCommandFn)handle_6x5A_pick_up_item_request },
    { SUBCMD_6x5C_DESTROY_FLOOR_ITEM, 0x0006, (PsoCommandFn)handle_6x5C_destroy_floor_item },
    { SUBCMD_6x5D_DROP_STACKED_ITEM, 0x0006, (PsoCommandFn)handle_6x5D_drop_stacked_item },
    { SUBCMD_6x5E_BUY_SHOP_ITEM, 0x0006, (PsoCommandFn)handle_6x5E_buy_shop_item },
    { SUBCMD_6x5F_DROP_ITEM, 0x0006, (PsoCommandFn)handle_6x5F_drop_item },
    { SUBCMD_6x60_STANDARD_DROP_ITEM_REQUEST, 0x0006, (PsoCommandFn)handle_6x60_standard_drop_item_request },
    { SUBCMD_6xA2_SPECIALIZABLE_ITEM_DROP_REQUEST, 0x0006, (PsoCommandFn)handle_6xA2_specializable_item_drop_request },
    { SUBCMD_6x61_ACTIVATE_MAG_EFFECT, 0x0006, (PsoCommandFn)handle_6x61_activate_item_effect },
    { 0x62, 0x0006, (PsoCommandFn)handle_6x62 },
    { SUBCMD_6x63_DESTROY_FLOOR_ITEM, 0x0006, (PsoCommandFn)handle_6x63_destroy_floor_item },
    { SUBCMD_6x66_USE_STAR_ATOMIZER, 0x0006, (PsoCommandFn)handle_6x66_use_star_atomizer },
    { 0x98, 0x0007, (PsoCommandFn)handle_6x98 },
    { 0x99, 0x0007, (PsoCommandFn)handle_6x99 },
    { SUBCMD_6x1B_ENABLE_PK_MODE_FOR_PLAYER, 0x0007, (PsoCommandFn)handle_6x1B_enable_pk_mode_for_player },
    { SUBCMD_6x1C_DISABLE_PK_MODE_FOR_PLAYER, 0x0007, (PsoCommandFn)handle_6x1C_disable_pk_mode_for_player },
    { 0x8E, 0x0007, (PsoCommandFn)handle_6x8E },
    { SUBCMD_6x8F_ADD_BATTLE_DAMAGE_SCORES, 0x0007, (PsoCommandFn)handle_6x8F_add_battle_damage_scores },
    { SUBCMD_6x90_SET_PLAYER_BATTLE_TEAM, 0x0007, (PsoCommandFn)handle_6x90_set_player_battle_team },
    { SUBCMD_6x1F_SET_PLAYER_FLOOR, 0x0007, (PsoCommandFn)handle_6x1F_set_player_floor },
    { SUBCMD_6x20_SET_POSITION, 0x0007, (PsoCommandFn)handle_6x20_set_position },
    { SUBCMD_6x21_INTER_LEVEL_WARP, 0x0007, (PsoCommandFn)handle_6x21_inter_level_warp },
    { SUBCMD_6x24_TELEPORT_PLAYER, 0x0007, (PsoCommandFn)handle_6x24_teleport_player },
    { SUBCMD_6x22_SET_PLAYER_INVISIBLE, 0x0007, (PsoCommandFn)handle_6x22_set_player_invisible },
    { SUBCMD_6x23_SET_PLAYER_VISIBLE, 0x0007, (PsoCommandFn)handle_6x23_set_player_visible },
    { SUBCMD_6x25_EQUIP_ITEM, 0x0006, (PsoCommandFn)handle_6x25_equip_item },
    { SUBCMD_6x26_UNEQUIP_ITEM, 0x0006, (PsoCommandFn)handle_6x26_unequip_item },
    { SUBCMD_6x27_USE_ITEM, 0x0006, (PsoCommandFn)handle_6x27_use_item },
    { SUBCMD_6x28_FEED_MAG, 0x0006, (PsoCommandFn)handle_6x28_feed_mag },
    { SUBCMD_6x29_DELETE_INVENTORY_ITEM, 0x0006, (PsoCommandFn)handle_6x29_delete_inventory_item },
    { SUBCMD_6xAC_DELETE_MULTIPLE_INVENTORY_ITEMS, 0x0006, (PsoCommandFn)handle_6xAC },
    { SUBCMD_6x2A_DROP_ITEM, 0x0006, (PsoCommandFn)handle_6x2A_drop_item },
    { SUBCMD_6x2B_CREATE_INVENTORY_ITEM, 0x0007, (PsoCommandFn)handle_6x2B_create_inventory_item },
    { SUBCMD_6x2C_IMPOSE_HOLD, 0x0007, (PsoCommandFn)handle_6x2C_impose_hold },
    { SUBCMD_6x2D_RELEASE_HOLD, 0x0007, (PsoCommandFn)handle_6x2D_release_hold },
    { SUBCMD_6x2E_SET_OR_CLEAR_PLAYER_FLAGS, 0x0007, (PsoCommandFn)handle_6x2E_set_or_clear_player_flags },
    { SUBCMD_6x2F_CHANGE_PLAYER_HP, 0x0007, (PsoCommandFn)handle_6x2F_change_player_hp },
    { SUBCMD_6x30_CHANGE_PLAYER_LEVEL, 0x0006, (PsoCommandFn)handle_6x30_change_player_level },
    { SUBCMD_6x31_USE_MEDICAL_CENTER, 0x0007, (PsoCommandFn)handle_6x31_use_medical_center },
    { SUBCMD_6xA1_REVIVE_PLAYER, 0x0007, (PsoCommandFn)handle_6xA1_revive_player_v3 },
    { SUBCMD_6x32_MEDICAL_CENTER_REVIVE_ALL_PLAYERS, 0x0007,
      (PsoCommandFn)handle_6x32_medical_center_revive_all_players },
    { SUBCMD_6x33_REVIVE_PLAYER, 0x0007, (PsoCommandFn)handle_6x33_revive_player },
    { 0x34, 0x0006, (PsoCommandFn)handle_6x34 },
    { 0x36, 0x0006, (PsoCommandFn)handle_6x36 },
    { SUBCMD_6x37_PHOTON_BLAST, 0x0006, (PsoCommandFn)handle_6x37_photon_blast },
    { SUBCMD_6x38_DONATE_TO_PHOTON_BLAST, 0x0006, (PsoCommandFn)handle_6x38_donate_to_photon_blast },
    { SUBCMD_6x39_SET_PHOTON_BLAST_READY_FLAG, 0x0006, (PsoCommandFn)handle_6x39_set_photon_blast_ready_flag },
    { SUBCMD_6x3A_CLEAR_PHOTON_BLAST_READY_FLAG, 0x0006, (PsoCommandFn)handle_6x3A_clear_photon_blast_ready_flag },
    { SUBCMD_6x3B_CLEAR_TEMPORARY_PHOTON_BLAST_STATE_FLAGS, 0x0007,
      (PsoCommandFn)handle_6x3B_clear_temporary_photon_blast_state_flags },
    { SUBCMD_6x0C_ADD_STATUS_EFFECT, 0x0006, (PsoCommandFn)handle_6x0C_add_or_remove_status_effect },
    { SUBCMD_6x0D_REMOVE_STATUS_EFFECT, 0x0007, (PsoCommandFn)handle_6x0D_remove_status_effect },
    { SUBCMD_6x0E_CLEAR_NEGATIVE_STATUS_EFFECTS, 0x0006, (PsoCommandFn)handle_6x0E_clear_negative_status_effects },
    { SUBCMD_6x7A_ENABLE_STEALTH_SUIT_EFFECT, 0x0006, (PsoCommandFn)handle_6x7A_enable_stealth_suit_effect },
    { SUBCMD_6x7B_DISABLE_STEALTH_SUIT_EFFECT, 0x0007, (PsoCommandFn)handle_6x7B_disable_stealth_suit_effect },
    { SUBCMD_6x81_DISABLE_DROP_WEAPON_ON_DEATH, 0x0007, (PsoCommandFn)handle_6x81_disable_drop_weapon_on_death },
    { SUBCMD_6x82_ENABLE_DROP_WEAPON_ON_DEATH, 0x0007, (PsoCommandFn)handle_6x82_enable_drop_weapon_on_death },
    { SUBCMD_6x83_PLACE_TRAP, 0x0006, (PsoCommandFn)handle_6x83_place_trap },
    { SUBCMD_6x87_SHRINK_PLAYER, 0x0007, (PsoCommandFn)handle_6x87_shrink_player },
    { SUBCMD_6x88_RESTORE_SHRUNKEN_PLAYER, 0x0007, (PsoCommandFn)handle_6x88_restore_shrunken_player },
    { SUBCMD_6x9B_LEVEL_UP_ALL_TECHNIQUES, 0x0006, (PsoCommandFn)handle_6x9B_level_up_all_techniques },
    { SUBCMD_6x10_DRAGON_BOSS_ACTIONS, 0x0004, (PsoCommandFn)handle_6x10_dragon_boss_actions },
    { SUBCMD_6x11_DRAGON_BOSS_ACTIONS, 0x0004, (PsoCommandFn)handle_6x11_dragon_boss_actions },
    { SUBCMD_6x12_DRAGON_BOSS_ACTIONS, 0x0004, (PsoCommandFn)handle_6x12_dragon_boss_actions },
    { SUBCMD_6x13_DE_ROL_LE_BOSS_ACTIONS, 0x0004, (PsoCommandFn)handle_6x13_de_rol_le_boss_actions },
    { SUBCMD_6x14_DE_ROL_LE_BOSS_ACTIONS_WITH_TARGET, 0x0004,
      (PsoCommandFn)handle_6x14_de_rol_le_boss_actions_with_target },
    { SUBCMD_6x15_VOL_OPT_BOSS_ACTIONS, 0x0007, (PsoCommandFn)handle_6x15_vol_opt_boss_actions },
    { SUBCMD_6x16_VOL_OPT_BOSS_ACTIONS, 0x0007, (PsoCommandFn)handle_6x16_vol_opt_boss_actions },
    { SUBCMD_6x17_SET_ENTITY_POSITION_AND_ANGLE, 0x0007, (PsoCommandFn)handle_6x17_set_entity_position_and_angle },
    { SUBCMD_6x18_VOL_OPT2_BOSS_ACTIONS, 0x0007, (PsoCommandFn)handle_6x18_vol_opt2_boss_actions },
    { SUBCMD_6x84_VOL_OPT_BOSS_ACTIONS, 0x0007, (PsoCommandFn)handle_6x84_vol_opt_boss_actions },
    { SUBCMD_6x85_VOL_OPT_PHASE2_BOSS_ACTIONS, 0x0007, (PsoCommandFn)handle_6x85_vol_opt_phase2_boss_actions },
    { SUBCMD_6x19_DARK_FALZ_ACTIONS, 0x0004, (PsoCommandFn)handle_6x19_dark_falz_actions },
    { SUBCMD_6x9F_GAL_GRYPHON_BOSS_ACTIONS, 0x0004, (PsoCommandFn)handle_6x9F_gal_gryphon_boss_actions },
    { SUBCMD_6xA0_GAL_GRYPHON_BOSS_ACTIONS, 0x0004, (PsoCommandFn)handle_6xA0_gal_gryphon_boss_actions },
    { SUBCMD_6xA3_OLGA_FLOW_BOSS_ACTIONS, 0x0004, handle_6xA3_olga_flow_boss_actions },
    { SUBCMD_6xA4_OLGA_FLOW_BOSS_ACTIONS, 0x0004, handle_6xA4_olga_flow_boss_actions },
    { SUBCMD_6xA5_OLGA_FLOW_BOSS_ACTIONS, 0x0004, handle_6xA5_olga_flow_boss_actions },
    { SUBCMD_6xAD_OLGA_FLOW_SUBORDINATE_BOSS_ACTIONS, 0x0004,
      (PsoCommandFn)handle_6xAD_olga_flow_subordinate_boss_actions },
    { SUBCMD_6x67_FLOOR_EVENT, 0x0007, handle_6x67_trigger_set_event },
    { SUBCMD_6x68_SET_TELEPIPE_STATE, 0x0006, (PsoCommandFn)handle_6x68_set_telepipe_state },
    { SUBCMD_6x69_NPC_CONTROL, 0x0007, (PsoCommandFn)handle_6x69_npc_control },
    { SUBCMD_6x6A_SET_BOSS_WARP_STATE, 0x0007, (PsoCommandFn)handle_6x6A_set_boss_warp_state },
    { SUBCMD_6x6B_SYNC_ENEMY_STATE, 0x0007, (PsoCommandFn)handle_6x6B_sync_game_state },
    { SUBCMD_6x6C_SYNC_OBJECT_STATE, 0x0007, (PsoCommandFn)handle_6x6C_sync_game_state },
    { SUBCMD_6x6D_SYNC_ITEM_STATE, 0x0007, (PsoCommandFn)handle_6x6D_sync_game_state },
    { SUBCMD_6x6E_SYNC_SET_FLAG_STATE, 0x0007, (PsoCommandFn)handle_6x6E_sync_game_state },
    { SUBCMD_6x6F_SET_QUEST_FLAGS, 0x0007, (PsoCommandFn)handle_6x6F_set_quest_flags_v2 },
    { SUBCMD_6x70_SYNC_PLAYER_DISP_AND_INVENTORY, 0x0007, (PsoCommandFn)handle_6x70_sync_player_disp_and_inventory },
    { SUBCMD_6x71_UNBLOCK_GAME_JOIN, 0x0007, (PsoCommandFn)handle_6x71_unblock_game_join },
    { SUBCMD_6x72_RESUME_GAME, 0x0007, (PsoCommandFn)handle_6x72_resume_game },
    { SUBCMD_6x06_SEND_GUILD_CARD, 0x0007, (PsoCommandFn)handle_6x06_send_guild_card },
    { SUBCMD_6x74_WORD_SELECT, 0x0007, (PsoCommandFn)handle_6x74_word_select },
    { SUBCMD_6x41_MOVE_TO_POSITION, 0x0007, (PsoCommandFn)handle_6x41_move_to_position },
    { 0x02, 0x0007, (PsoCommandFn)handle_6x02 },
    { 0x03, 0x0007, (PsoCommandFn)handle_6x03 },
    { SUBCMD_6x75_UPDATE_QUEST_FLAG, 0x0007, (PsoCommandFn)handle_6x75_update_quest_flag_dc },
    { SUBCMD_6x73_EXIT_QUEST, 0x0007, (PsoCommandFn)handle_6x73_exit_quest },
    { SUBCMD_6x77_SYNC_QUEST_REGISTER, 0x0007, (PsoCommandFn)handle_6x77_sync_quest_register },
    { 0x78, 0x0007, (PsoCommandFn)handle_6x78 },
    { SUBCMD_6x79_GO_GO_BALL, 0x0007, (PsoCommandFn)handle_6x79_gogo_ball },
    { SUBCMD_6x7C_SET_CHALLENGE_RECORDS, 0x0007, (PsoCommandFn)handle_6x7C_set_challenge_records },
    { SUBCMD_6x7D_SET_BATTLE_MODE_DATA, 0x0007, (PsoCommandFn)handle_6x7D_set_battle_mode_data },
    { 0x7E, 0x0007, (PsoCommandFn)handle_6x7E },
    { SUBCMD_6x7F_BATTLE_SCORES, 0x0007, (PsoCommandFn)handle_6x7F_battle_scores },
    { SUBCMD_6x80_TRIGGER_TRAP, 0x0004, handle_6x80_trigger_trap },
    { SUBCMD_6x86_HIT_DESTRUCTIBLE_OBJECT, 0x0006, handle_6x86_hit_destructible_object },
    { SUBCMD_6x8A_SHOW_CHALLENGE_TIME_RECORDS_WINDOW, 0x0002,
      (PsoCommandFn)handle_6x8A_show_challenge_time_records_window },
    { SUBCMD_6x91_UPDATE_ATTACKABLE_COL_STATE, 0x0006, (PsoCommandFn)handle_6x91_update_attackable_col_state },
    { SUBCMD_6x92_SET_ENDING_HEX_LINE_PARAM, 0x0004, (PsoCommandFn)handle_6x92 },
    { SUBCMD_6x93_SET_SWITCH_FLAG_FROM_TIMER, 0x0006, (PsoCommandFn)handle_6x93_set_switch_flag_from_timer },
    { 0x64, 0x0006, (PsoCommandFn)handle_6x64 },
    { 0x8B, 0x0006, (PsoCommandFn)handle_6x8B },
    { 0x65, 0x0006, (PsoCommandFn)handle_6x65 },
    { 0x8C, 0x0006, (PsoCommandFn)handle_6x8C },
    { SUBCMD_6x94_INTER_LEVEL_WARP, 0x0007, handle_6x94_inter_level_warp },
    { SUBCMD_6x95_SET_CHALLENGE_TIME, 0x0006, (PsoCommandFn)handle_6x95_set_challenge_time },
    { 0x96, 0x0004, (PsoCommandFn)handle_6x96 },
    { SUBCMD_6x97_SELECT_CHALLENGE_MODE_FAILURE_OPTION, 0x0006,
      (PsoCommandFn)handle_6x97_select_challenge_mode_failure_option },
    { SUBCMD_6x9A_UPDATE_ENTITY_STAT, 0x0006, (PsoCommandFn)handle_6x9A_update_entity_stat },
    { SUBCMD_6x9C_SET_ENEMY_LOW_GAME_FLAGS_ULTIMATE, 0x0006,
      (PsoCommandFn)handle_6x9C_set_enemy_low_game_flags_ultimate },
    { SUBCMD_6x9D_SET_CHALLENGE_DEAD_FLAG, 0x0006, (PsoCommandFn)handle_6x9D_set_challenge_dead_flag },
    { SUBCMD_6x9E_PLAYER_CAMERA_SHUTTER_SOUND, 0x0007, (PsoCommandFn)handle_6x9E_player_camera_shutter_sound },
    { SUBCMD_6xA6_MODIFY_TRADE_PROPOSAL, 0x0006, (PsoCommandFn)handle_6xA6_modify_trade_proposal },
    { 0xA7, 0x0006, (PsoCommandFn)handle_6xA7 },
    { SUBCMD_6xA8_GOL_DRAGON_BOSS_ACTIONS, 0x0004, (PsoCommandFn)handle_6xA8_gol_dragon_boss_actions },
    { SUBCMD_6xA9_BARBA_RAY_BOSS_ACTIONS, 0x0004, (PsoCommandFn)handle_6xA9_barba_ray_boss_actions },
    { SUBCMD_6xAA_BARBA_RAY_BOSS_ACTIONS, 0x0004, (PsoCommandFn)handle_6xAA_barba_ray_boss_actions },
    { SUBCMD_6xB2_PLAY_SOUND, 0x0007, handle_6xB2_play_sound_from_player },
    { 0x00, 0x0000, NULL },
};

void G_LegacyActivateSwitchByToken_6x04::bswap() {
    ((G_ClientIDHeader *)&header)->bswap();
    bswap_16(&switch_token);
    bswap_16(&unused);
}

void broadcast_subcommand(void *cmd) {
    TObject *client;

    if ((s32)TLobby::join_state_flag == 1) {
        send_subcommand(cmd);
        return;
    }
    if (game_protocol_instance != NULL) {
        client = game_protocol_instance->m_down;
        while (client != NULL) {
            append_command_to_batch_buffer((TPacket *)client, (u8 *)cmd);
            client = client->m_next;
        }
    }
    dispatching_own_subcommand = 1;
    dispatch_6x_subcommand((G_ParameterHeader *)cmd);
    dispatching_own_subcommand = 0;
}

void send_subcommand(void *cmd) {
    game_command *packet = (game_command *)cmd;
    s32 size = packet->header.size * 4;
    if (TLobby::protocol_instance != NULL) {
        TLobby::protocol_instance->send_pso_data(*packet, size);
    }
    dispatching_own_subcommand = 1;
    dispatch_6x_subcommand((G_ParameterHeader *)packet);
    dispatching_own_subcommand = 0;
}

void game_command::send() {
    int size = header.size * 4;
    if (TLobby::protocol_instance != NULL) {
        TLobby::protocol_instance->send_pso_data(*this, size);
    }
}

void game_command::send_to_client(u32 client_id) {
    s32 size;
    size = header.size * 4;
    if ((u32)local_client_id == client_id) {
        dispatching_own_subcommand = 1;
        dispatch_6x_subcommand((G_ParameterHeader *)this);
        dispatching_own_subcommand = 0;
        return;
    }
    if (TLobby::protocol_instance != NULL) {
        TLobby::protocol_instance->send_pso_data2(client_id, *this, size);
    }
}

void send_subcommand_to_leader(void *cmd) {
    s32 size;
    game_command *packet = (game_command *)cmd;

    size = packet->header.size * 4;
    if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME) {
        dispatching_own_subcommand = 1;
        dispatch_6x_subcommand((G_ParameterHeader *)packet);
        dispatching_own_subcommand = 0;
        return;
    }
    if (TLobby::protocol_instance != NULL) {
        TLobby::protocol_instance->send_pso_data2(designated_client_id, *packet, size);
    }
}

void long_game_command_union::send_to_client(u32 client_id) {
    u32 size;

    size = ext_game_cmd.header.size;
    bswap_32(&size);
    if ((u32)local_client_id == client_id) {
        dispatching_own_subcommand = 1;
        dispatch_6x_subcommand((G_ParameterHeader *)this);
        dispatching_own_subcommand = 0;
        return;
    }
    if (TLobby::protocol_instance != NULL) {
        TLobby::protocol_instance->send_pso_data_long2(client_id, game_cmd, size);
    }
}

TGameProtocol::TGameProtocol(TObject *parent) : TObject(parent) {
    m_name = class_name;
    instance = this;
    frame_slot = 0;
    game_protocol_instance = new TObject(this);
}

TGameProtocol::~TGameProtocol() {
    game_protocol_instance = 0;
}

void dispatch_pso_data_commands(TPacket *packet);

void TGameProtocol::run_task() {
    TPacket *n;
    for (n = (TPacket *)game_protocol_instance->m_down; n != 0; n = (TPacket *)n->m_next) {
        debug_printf("Packet %s %x", n->m_name, n);
        if (n->m_buffer_cleared == 0) {
            dispatch_pso_data_commands(n);
            n->recv();
        }
        if (n->m_id == frame_slot) {
            flush_packet_send_buffer(n);
            n->clear_send_buffer();
        }
    }
    frame_slot = (frame_slot + 1) & 3;
}

// The commands a packet received: m_buffer_offset walks m_packet_buffer up to m_size.
void dispatch_pso_data_commands(TPacket *packet) {
    char msg[128];
    extended_game_command_header *command;
    s32 i;
    while (packet->m_buffer_offset < packet->m_size) {
        command = (extended_game_command_header *)&packet->m_packet_buffer[packet->m_buffer_offset];
        for (i = 0; pso_command_dispatch_table[i].command != 0; i++) {
            if ((u8)command->header.command == pso_command_dispatch_table[i].command) {
                sprintf(msg, "RcvPsoData %d %d", (u8)command->header.command, command->header.size);
                debug_print(msg);
                if (pso_command_dispatch_table[i].area_mask & subcommand_area_masks[get_current_floor_area()]) {
                    pso_command_dispatch_table[i].handle(&command->header);
                }
                break;
            }
        }
        if (command->header.size != 0) {
            packet->m_buffer_offset += command->header.size * 4;
        } else {
            packet->m_buffer_offset += command->size;
        }
    }
}

void TPsoDataBuf::recv_pso_data_buf(size_t size) {
    char message[128];
    s32 remaining;
    game_command_header *command;
    u8 *cursor;
    cursor = (u8 *)this;
    remaining = size;

    while (remaining > 0) {
        command = (game_command_header *)cursor;
        bswap_client_id_header((G_ClientIDHeader *)command);
        if ((u8)command->size != 0) {
            u32 command_size = (u8)command->size * 4;
            cursor += command_size;
            remaining -= command_size;
            bswap_client_id_header((G_ClientIDHeader *)command);
        } else {
            bswap_client_id_header((G_ClientIDHeader *)command);
            extended_game_command_header *extended = (extended_game_command_header *)cursor;
            bswap_extended_subcommand_header(extended);
            cursor += extended->size;
            remaining -= extended->size;
            bswap_extended_subcommand_header(extended);
        }

        for (s32 i = 0; pso_command_dispatch_table[i].command != 0; i++) {
            if ((u8)command->command == pso_command_dispatch_table[i].command) {
                sprintf(message, "RcvPsoDataBuf %d %d", (u8)command->command, (u8)command->size);
                debug_print(message);
                if (pso_command_dispatch_table[i].area_mask & subcommand_area_masks[get_current_floor_area()]) {
                    pso_command_dispatch_table[i].handle(command);
                }
                break;
            }
        }
    }
}

void dispatch_6x_subcommand(G_ParameterHeader *command) {
    s32 i;
    char buf[128];
    s32 key = command->subcommand;
    for (i = 0; pso_command_dispatch_table[i].command != 0; i++) {
        if (key == pso_command_dispatch_table[i].command &&
            (pso_command_dispatch_table[i].area_mask & subcommand_area_masks[get_current_floor_area()])) {
            sprintf(buf, "RcvPsoData2 %d %d", command->subcommand, command->size);
            debug_print(buf);
            pso_command_dispatch_table[i].handle((game_command_header *)command);
            return;
        }
    }
}

void handle_6x02(void) {}

void handle_6x03(void) {}

void handle_6x04_legacy_activate_switch_by_token(G_LegacyActivateSwitchByToken_6x04 *packet) {
    packet->bswap();
    activate_door_key(packet->header.param, packet->switch_token);
}

void handle_6x9E_player_camera_shutter_sound(void) {}

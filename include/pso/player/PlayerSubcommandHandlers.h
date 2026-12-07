#ifndef PSO_PLAYER_PLAYERSUBCOMMANDHANDLERS_H
#define PSO_PLAYER_PLAYERSUBCOMMANDHANDLERS_H

// Player handlers of the 6x game subcommands, called through TGameProtocol's subcommand table.

struct game_subcommand;

void handle_6x0C_add_or_remove_status_effect(game_subcommand *subcommand);
void handle_6x0D_remove_status_effect(game_subcommand *subcommand);
void handle_6x0E_clear_negative_status_effects(game_subcommand *subcommand);
void handle_6x1B_enable_pk_mode_for_player(game_subcommand *subcommand);
void handle_6x1C_disable_pk_mode_for_player(game_subcommand *subcommand);
void handle_6x1F_set_player_floor(game_subcommand *subcommand);
void handle_6x20_set_position(game_subcommand *subcommand);
void handle_6x21_inter_level_warp(game_subcommand *subcommand);
void handle_6x22_set_player_invisible(game_subcommand *subcommand);
void handle_6x23_set_player_visible(game_subcommand *subcommand);
void handle_6x24_teleport_player(game_subcommand *subcommand);
void handle_6x25_equip_item(game_subcommand *subcommand);
void handle_6x26_unequip_item(game_subcommand *subcommand);
void handle_6x27_use_item(game_subcommand *subcommand);
void handle_6x28_feed_mag(game_subcommand *subcommand);
void handle_6x29_delete_inventory_item(game_subcommand *subcommand);
void handle_6x2A_drop_item(game_subcommand *subcommand);
void handle_6x2B_create_inventory_item(game_subcommand *subcommand);
void handle_6x2C_impose_hold(game_subcommand *subcommand);
void handle_6x2D_release_hold(game_subcommand *subcommand);
void handle_6x2E_set_or_clear_player_flags(game_subcommand *subcommand);
void handle_6x2F_change_player_hp(game_subcommand *subcommand);
void handle_6x30_change_player_level(game_subcommand *subcommand);
void handle_6x31_use_medical_center(game_subcommand *subcommand);
void handle_6x33_revive_player(game_subcommand *subcommand);
void handle_6x37_photon_blast(game_subcommand *subcommand);
void handle_6x3E_stop_at_position(game_subcommand *subcommand);
void handle_6x3F_set_position(game_subcommand *subcommand);
void handle_6x40_walk_to_position(game_subcommand *subcommand);
void handle_6x42_move_to_position(game_subcommand *subcommand);
void handle_6x43_attack(game_subcommand *subcommand);
void handle_6x44_attack(game_subcommand *subcommand);
void handle_6x45_attack(game_subcommand *subcommand);
void handle_6x46_attack_finished(game_subcommand *subcommand);
void handle_6x47_cast_technique(game_subcommand *subcommand);
void handle_6x48_cast_technique_complete(game_subcommand *subcommand);
void handle_6x49_execute_photon_blast(game_subcommand *subcommand);
void handle_6x4A_shield_attack(game_subcommand *subcommand);
void handle_6x4B_hit_by_enemy(game_subcommand *subcommand);
void handle_6x4C_hit_by_enemy(game_subcommand *subcommand);
void handle_6x4D_player_died(game_subcommand *subcommand);
void handle_6x4E_player_revivable(game_subcommand *subcommand);
void handle_6x4F_player_revived(game_subcommand *subcommand);
void handle_6x50_switch_interaction(game_subcommand *subcommand);
void handle_6x52_set_animation_state(game_subcommand *subcommand);
void handle_6x53(game_subcommand *subcommand);
void handle_6x56_set_player_position_and_angle(game_subcommand *subcommand);
void handle_6x58_lobby_animation(game_subcommand *subcommand);
void handle_6x7A_enable_stealth_suit_effect(game_subcommand *subcommand);
void handle_6x7B_disable_stealth_suit_effect(game_subcommand *subcommand);
void handle_6x81_disable_drop_weapon_on_death(game_subcommand *subcommand);
void handle_6x82_enable_drop_weapon_on_death(game_subcommand *subcommand);
void handle_6x83_place_trap(game_subcommand *subcommand);
void handle_6x89_set_killer_entity_id(game_subcommand *subcommand);
void handle_6x8D_set_technique_level_override(game_subcommand *subcommand);
void handle_6x8F_add_battle_damage_scores(game_subcommand *subcommand);
void handle_6x90_set_player_battle_team(game_subcommand *subcommand);
void handle_6x9A_update_entity_stat(game_subcommand *subcommand);
void handle_6x9B_level_up_all_techniques(game_subcommand *subcommand);
void handle_6xA1_revive_player_v3(game_subcommand *subcommand);
void handle_6xAB(game_subcommand *subcommand);
void handle_6xAC(game_subcommand *subcommand);
void handle_6xAE_set_animation_state(game_subcommand *subcommand);
void handle_6xAF_turn_or_move_lobby_chair(game_subcommand *subcommand);
void handle_6xB0_turn_or_move_lobby_chair(game_subcommand *subcommand);

#endif

#ifndef PSO_NETWORK_PROTOCOL_SUBCOMMANDHANDLERS_H
#define PSO_NETWORK_PROTOCOL_SUBCOMMANDHANDLERS_H

// Handlers of the 6x game subcommands outside the player units, called through TGameProtocol's subcommand table.

struct game_subcommand;

void handle_6x0A_update_enemy_state(game_subcommand *subcommand);
void handle_6x5A_pick_up_item_request(game_subcommand *subcommand);
void handle_6x76_set_entity_set_flags(game_subcommand *subcommand);
void handle_6x7C_set_challenge_records(game_subcommand *subcommand);
void handle_6x8A_show_challenge_time_records_window(game_subcommand *subcommand);
void handle_6x91_update_attackable_col_state(game_subcommand *subcommand);
void handle_6x93_set_switch_flag_from_timer(game_subcommand *subcommand);
void handle_6x95_set_challenge_time(game_subcommand *subcommand);
void handle_6x9C_set_enemy_low_game_flags_ultimate(game_subcommand *subcommand);
void handle_6x9D_set_challenge_dead_flag(game_subcommand *subcommand);
void handle_6xAD_olga_flow_subordinate_boss_actions(game_subcommand *subcommand);

#endif

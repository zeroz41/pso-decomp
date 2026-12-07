#ifndef PSO_PLAYER_TOBJPLAYERACTIONS_H
#define PSO_PLAYER_TOBJPLAYERACTIONS_H

#include "types.h"

struct TObjPlayer;

// --- functions defined in TObjPlayerActions.cpp ---
void release_photon_blast_player_holds(u16 *p);
int get_no_action();
void send_6x33_revive_player(u16 client_id, u16 target_id);
void freeze_players_for_photon_blast(s16 room, u16 *frozen_ids);
// The TPlayerReadyCallback that queue_player_injured_pose queues: enters the death state.
void init_subobject(TObjPlayer *player);
void queue_player_injured_pose(TObjPlayer *player);

struct game_subcommand;

void handle_6x36(game_subcommand *subcommand);
void handle_6x41_move_to_position(game_subcommand *subcommand);
void handle_6x57(game_subcommand *subcommand);
void handle_6xB1(game_subcommand *subcommand);
void release_all_players_control_lock(void);

#endif

#ifndef PSO_PLAYER_PLAYERSLOTS_H
#define PSO_PLAYER_PLAYERSLOTS_H

#include "types.h"

struct TObjPlayer;
class TPlyCharData;

// 1 in a battle mode game, else 0 (the name is wrong): TLobby::set_player_count (from the game join data's
// battle_mode), the offline multi-mode menu and apply_battle_rules_to_players set it; TObjPlayer::get_player_count
// reads it.
extern s32 lobby_player_count;

// The control role create_player_object and the TObjPlayer constructors hand to TObjPlayer::setup_control_role,
// which turns it into the player's chara_control_state.
enum player_control_role {
    PLAYER_CONTROL_ROLE_LOCAL = 0,      // 0-3: this machine's players (player_control_role_base + split-screen slot)
    PLAYER_CONTROL_ROLE_REMOTE = 4,     // another machine's player or NPC partner
    PLAYER_CONTROL_ROLE_LOCAL_NPC = 5,  // an NPC partner this machine controls
    PLAYER_CONTROL_ROLE_SCRIPT = 6,     // a script-driven NPC
    PLAYER_CONTROL_ROLE_FIXED_POSE = 7, // the ending's posed player
};

TObjPlayer *get_player_by_client_id(s32 client);
// The player of this machine's client, or NULL.
TObjPlayer *get_local_player();
// Allocates and constructs the player for client slot from a character record.
TObjPlayer *create_player_object(s32 slot, s32 role, TPlyCharData *record);
// foreach_player callback: ends the player's camera pan.
void end_player_camera_pan(TObjPlayer *player);

#endif

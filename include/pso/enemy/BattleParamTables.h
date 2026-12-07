#ifndef PSO_ENEMY_BATTLEPARAMTABLES_H
#define PSO_ENEMY_BATTLEPARAMTABLES_H

#include "types.h"

struct player_stats;
struct AttackParams;
struct ActorParamBlock;
union BattleMovementParams;

void set_enemy_movement_data(BattleMovementParams *params);
void set_enemy_resist_data(ActorParamBlock *params);
void set_enemy_attack_data(AttackParams *params);
void set_enemy_physical_data(player_stats *stats);
void set_override_enemy_bp_index(s32 index);
void set_battle_param_movement(s32 index, BattleMovementParams *src);
void set_battle_param_resistance(s32 index, ActorParamBlock *src);
void set_battle_param_attack(s32 index, AttackParams *src);
void set_battle_param_stats(s32 index, player_stats *src);
s32 is_valid_battle_param_index(s32 index);
BattleMovementParams *get_battle_param_movement(s32 difficulty, s32 index);
ActorParamBlock *get_battle_param_resistance(s32 difficulty, s32 index);
AttackParams *get_battle_param_attack(s32 difficulty, s32 index);
player_stats *get_battle_param_stats(s32 difficulty, s32 index);
void set_battle_param_episode(s32 episode);
void set_battle_param_difficulty(s32 difficulty);
// reloads the tables when the difficulty or episode changed (name inferred)
void update_battle_params();
void free_battle_param_tables();
s32 parse_two_digit_number(const char *text);
void set_clock_offset_from_server_time(char *time);
s32 calc_time_from_hms(char *time);
// Draws the "ship:block-lobby" location text built by TLobby::build_location_text.
void draw_lobby_location_text(f32 x, f32 y, f32 size, f32 alpha);
void draw_play_time_clock(f32 x, f32 y, f32 size, f32 alpha);
void clock_bar_on_floor_free_stub(void);
void reset_clock_bar_pulse(void);
void alloc_battle_param_tables(void);
s32 default_clock_offset_frames(void);
char *get_shared_text_buffer(void);
void load_battle_param_entry(void);

struct CopyDataBlk {
    s32 w[6];
};

struct CopyDataObject {
    CopyDataBlk a;
    CopyDataBlk b;
};

// The one-argument getters read the current difficulty's tables (get_battle_param_* with battle_parameter_difficulty).
BattleMovementParams *get_battle_movement_params(s32 index);
ActorParamBlock *get_battle_resistance_params(s32 index);
AttackParams *get_battle_attack_params(s32 index);
player_stats *get_battle_stats_params(s32 index);
s32 calc_alpha_shifted(f32 alpha);
f32 calc_location_text_x_offset();
f32 calc_clock_x_offset();
s32 get_internet_beat();
s32 get_clock_frames();

#endif

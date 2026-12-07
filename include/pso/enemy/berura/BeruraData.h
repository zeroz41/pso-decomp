#ifndef PSO_ENEMY_BERURA_BERURADATA_H
#define PSO_ENEMY_BERURA_BERURADATA_H

#include "types.h"

// The attack-stat ids (get_battle_attack_params) and, per stat set (0 normal, 1 reload_stats_from_tables), the row
// of each params table reset_hp/reload_stats_keep_hp_tp take.
extern const s32 berura_attack_param_ids[];
extern const s32 re7_berura_stats_param_rows[];
extern const s32 re7_berura_attack_param_rows[];
extern const s32 re7_berura_resistance_param_rows[];

#endif

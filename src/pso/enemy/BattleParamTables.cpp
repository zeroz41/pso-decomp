#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/map/Episode.h"
#include "pso/system/ResourceFile.h"
#include "types.h"
#include "pso/network/TProtocol.h"
#include "pso/system/GameModeQueries.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/enemy/BattleParameters.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/system/date.h"
#include "pso/system/byteswap.h"
#include "pso/system/memory.h"
#include "pso/network/TLobby.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/SmallFontText.h"
#include "pso/render/ScreenSpriteDraw.h"
#include "pso/network/TPlyJoinLobbyEntry.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include <ginja/MemoryMove.h>
#include "pso/ui/TLevelSelect.h"
#include "pso/map/FloorMapSelection.h"
#include "ArrayCount.h"

BattleParameterBank *battle_parameter_buffer;
player_stats *battle_param_stats;
AttackParams *battle_param_attacks;
ActorParamBlock *battle_param_resistances;
BattleMovementParams *battle_param_movement;
s32 battle_parameter_difficulty;
s32 battle_param_episode;
s32 override_enemy_bp_index;

s32 get_episode() {
    return selected_episode;
}

void player_stats::bswap() {
    bswap_16(reinterpret_cast<u16 *>(&atp));
    bswap_16(reinterpret_cast<u16 *>(&mst));
    bswap_16(reinterpret_cast<u16 *>(&evp));
    bswap_16(reinterpret_cast<u16 *>(&hp));
    bswap_16(reinterpret_cast<u16 *>(&dfp));
    bswap_16(reinterpret_cast<u16 *>(&ata));
    bswap_16(reinterpret_cast<u16 *>(&lck));
    bswap_16(reinterpret_cast<u16 *>(&esp));
    bswap_32(reinterpret_cast<u32 *>(&proportions));
    bswap_32(reinterpret_cast<u32 *>(&knockback_resist));
    bswap_32(reinterpret_cast<u32 *>(&level));
    bswap_32(reinterpret_cast<u32 *>(&exp));
    bswap_32(reinterpret_cast<u32 *>(&meseta));
}

void AttackParams::byteswap_packet() {
    bswap_16(reinterpret_cast<u16 *>(&atp_min));
    bswap_16(reinterpret_cast<u16 *>(&atp_max));
    bswap_16(reinterpret_cast<u16 *>(&ata));
    bswap_16(reinterpret_cast<u16 *>(&pad_6));
    bswap_32(reinterpret_cast<u32 *>(&attack_range));
    bswap_32(reinterpret_cast<u32 *>(&attack_angle));
    bswap_32(reinterpret_cast<u32 *>(&damage_radius));
    bswap_16(reinterpret_cast<u16 *>(&pad_14));
    bswap_16(reinterpret_cast<u16 *>(&pad_16));
    bswap_16(reinterpret_cast<u16 *>(&pad_18));
    bswap_16(reinterpret_cast<u16 *>(&pad_1a));
    bswap_32(reinterpret_cast<u32 *>(&pad_1c));
    bswap_32(reinterpret_cast<u32 *>(&pad_20));
    bswap_32(reinterpret_cast<u32 *>(&pad_24));
    bswap_32(reinterpret_cast<u32 *>(&pad_28));
    bswap_32(reinterpret_cast<u32 *>(&pad_2c));
}

void ActorParamBlock::swap_endian() {
    bswap_16(reinterpret_cast<u16 *>(&evp));
    bswap_16(reinterpret_cast<u16 *>(&efr));
    bswap_16(reinterpret_cast<u16 *>(&eic));
    bswap_16(reinterpret_cast<u16 *>(&eth));
    bswap_16(reinterpret_cast<u16 *>(&elt));
    bswap_16(reinterpret_cast<u16 *>(&edk));
    bswap_32(reinterpret_cast<u32 *>(&pad_c));
    bswap_32(reinterpret_cast<u32 *>(&pad_10));
    bswap_32(reinterpret_cast<u32 *>(&pad_14));
    bswap_32(reinterpret_cast<u32 *>(&pad_18));
    bswap_32(reinterpret_cast<u32 *>(&value_1c));
}

void alloc_battle_param_tables(void) {
    u8 *buf = new u8[sizeof(BattleParameterBank)];
    s32 i;
    for (i = 0; i < sizeof(BattleParameterBank); i++) {
        buf[i] = 0;
    }
    BattleParameterBank *bank = (BattleParameterBank *)buf;
    battle_parameter_buffer = bank;
    battle_param_stats = bank->stats;
    battle_param_attacks = bank->attacks;
    battle_param_resistances = bank->resistances;
    battle_param_movement = bank->movement;
    set_battle_param_difficulty(game_difficulty_selection);
    set_battle_param_episode(get_episode());
    load_battle_param_entry();
    override_enemy_bp_index = 0;
}

void free_battle_param_tables() {
    if (battle_parameter_buffer != NULL) {
        ::operator delete[](battle_parameter_buffer);
        battle_parameter_buffer = NULL;
    }
    battle_param_stats = NULL;
    battle_param_attacks = NULL;
    battle_param_resistances = NULL;
    battle_param_movement = NULL;
}

void update_battle_params() {
    s32 old_difficulty;
    s32 old_episode;

    old_difficulty = battle_parameter_difficulty;
    old_episode = battle_param_episode;
    set_battle_param_difficulty(game_difficulty_selection);
    set_battle_param_episode(get_episode());
    if ((battle_parameter_difficulty != old_difficulty) || (battle_param_episode != old_episode)) {
        load_battle_param_entry();
    }
}

void set_battle_param_difficulty(s32 difficulty) {
    s32 clamped;

    clamped = difficulty;
    if (clamped < 0) {
        clamped = 0;
    } else if (enable_v2_features != 0) {
        if (clamped >= 4) {
            clamped = 3;
        }
    } else if (clamped >= 3) {
        clamped = 2;
    }
    battle_parameter_difficulty = clamped;
}

void set_battle_param_episode(s32 episode) {
    battle_param_episode = episode;
}

player_stats *get_battle_param_stats(s32 difficulty, s32 index) {
    return &battle_param_stats[index];
}

player_stats *get_battle_stats_params(s32 index) {
    return get_battle_param_stats(battle_parameter_difficulty, index);
}

AttackParams *get_battle_param_attack(s32 difficulty, s32 index) {
    return &battle_param_attacks[index];
}

AttackParams *get_battle_attack_params(s32 index) {
    return get_battle_param_attack(battle_parameter_difficulty, index);
}

ActorParamBlock *get_battle_param_resistance(s32 difficulty, s32 index) {
    return &battle_param_resistances[index];
}

ActorParamBlock *get_battle_resistance_params(s32 index) {
    return get_battle_param_resistance(battle_parameter_difficulty, index);
}

BattleMovementParams *get_battle_param_movement(s32 difficulty, s32 index) {
    return &battle_param_movement[index];
}

BattleMovementParams *get_battle_movement_params(s32 index) {
    return get_battle_param_movement(battle_parameter_difficulty, index);
}

s32 is_valid_battle_param_index(s32 index) {
    return (index >= 0) && (index < 96);
}

void set_battle_param_stats(s32 index, player_stats *src) {
    s32 i;

    if (is_valid_battle_param_index(index)) {
        i = 0;
        do {
            *get_battle_param_stats(i, index) = *src;
            i += 1;
        } while (i < 4);
    }
}

void set_battle_param_attack(s32 index, AttackParams *src) {
    s32 i;

    if (is_valid_battle_param_index(index)) {
        i = 0;
        do {
            *get_battle_param_attack(i, index) = *src;
            i += 1;
        } while (i < 4);
    }
}

void set_battle_param_resistance(s32 index, ActorParamBlock *src) {
    s32 i;

    if (is_valid_battle_param_index(index)) {
        i = 0;
        do {
            *get_battle_param_resistance(i, index) = *src;
            i += 1;
        } while (i < 4);
    }
}

void set_battle_param_movement(s32 index, BattleMovementParams *src) {
    s32 i;

    if (is_valid_battle_param_index(index)) {
        i = 0;
        do {
            get_battle_param_movement(i, index)->values = src->values;
            i += 1;
        } while (i < 4);
    }
}

void set_override_enemy_bp_index(s32 index) {
    override_enemy_bp_index = index;
}

void set_enemy_physical_data(player_stats *stats) {
    set_battle_param_stats(override_enemy_bp_index, stats);
}

void set_enemy_attack_data(AttackParams *params) {
    set_battle_param_attack(override_enemy_bp_index, params);
}

void set_enemy_resist_data(ActorParamBlock *params) {
    set_battle_param_resistance(override_enemy_bp_index, params);
}

void set_enemy_movement_data(BattleMovementParams *params) {
    set_battle_param_movement(override_enemy_bp_index, params);
}

void load_battle_param_entry(void) {
    s32 idx;
    const char *name = "BattleParamEntry.dat";
    BattleParameterFile *file;
    BattleParameterBank *dst;
    BattleParameterBank *bank;
    if (is_online()) {
        name = "BattleParamEntry_on.dat";
    }
    if (is_split_screen_active() == 1) {
        name = "BattleParamEntry_on.dat";
    }
    if (battle_param_episode == EPISODE_2) {
        name = "BattleParamEntry_lab.dat";
        if (is_online()) {
            name = "BattleParamEntry_lab_on.dat";
        }
        if (is_split_screen_active() == 1) {
            name = "BattleParamEntry_lab_on.dat";
        }
    }
    file = (BattleParameterFile *)::operator new[](sizeof(BattleParameterFile));
    if (file != 0) {
        read_disc_file(name, file);
        idx = battle_parameter_difficulty;
        bank = (dst = battle_parameter_buffer);
        move_data(dst->stats, file->stats[idx], sizeof(dst->stats));
        {
            player_stats *p = dst->stats;
            s32 i;
            for (i = 0; i < ARRAY_COUNT(dst->stats); i++) {
                p->bswap();
                p++;
            }
        }
        move_data(bank->attacks, (u8 *)file->attacks + idx * sizeof(dst->attacks), sizeof(dst->attacks));
        {
            AttackParams *p = bank->attacks;
            s32 i;
            for (i = 0; i < ARRAY_COUNT(bank->attacks); i++) {
                p->byteswap_packet();
                p++;
            }
        }
        move_data(bank->resistances, (u8 *)file->resistances + idx * sizeof(dst->resistances),
                  sizeof(dst->resistances));
        {
            s32 i;
            ActorParamBlock *p = bank->resistances;
            for (i = 0; i < ARRAY_COUNT(bank->resistances); i++) {
                p->swap_endian();
                p++;
            }
        }
        move_data(bank->movement, (u8 *)file->movement + idx * sizeof(dst->movement), sizeof(dst->movement));
        {
            s32 i;
            BattleMovementParams *p = bank->movement;
            for (i = 0; i < ARRAY_COUNT(bank->movement); i++) {
                s32 j;
                for (j = 0; j < ARRAY_COUNT(p->words.integers); j++) {
                    bswap_32(&p->words.floats[j]);
                    bswap_32(&p->words.integers[j]);
                }

                p++;
            }
        }
        ::operator delete[](file);
        ;
    }
}

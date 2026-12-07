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
#include "pso/ui/hud/SplitScreenQuery.h"
#include "ArrayCount.h"

BattleParameterBank *battle_parameter_buffer;
player_stats *battle_param_stats;
AttackParams *battle_param_attacks;
ActorParamBlock *battle_param_resistances;
BattleMovementParams *battle_param_movement;
s32 battle_parameter_difficulty;
s32 battle_param_episode;
s32 override_enemy_bp_index;

static f32 clock_bar_pulse;

void reset_clock_bar_pulse(void) {
    clock_bar_pulse = 0.0f;
}

void clock_bar_on_floor_free_stub(void) {}

void draw_play_time_clock(f32 x, f32 y, f32 size, f32 alpha) {
    s32 frames;
    u32 text_color;
    u32 color;
    s32 beat;
    f32 scale;
    u32 elapsed;
    DateStamp date;
    NJS_POINT2COL lines;
    NJS_COLOR colors[3];
    NJS_POINT2 verts[3];
    s32 pulse;
    f32 progress;
    f32 bar_end;
    f32 bar_y;

    if (!(alpha <= 0.0f)) {
        if (alpha > 1.0f) {
            alpha = 1.0f;
        }
        frames = get_clock_frames();
        beat = frames / 2592;
        beat %= 1000;
        scale = -1.0f / size;
        color = calc_alpha_shifted(alpha);
        if (get_main_phase() == MAIN_PHASE_ONLINE) {
            getDateStamp(&date);
            DateToSeconds(&date, (int *)&elapsed);
            elapsed -= TLobby::date_seconds;
            text_builder_reset();
            if (elapsed / 3600 > 99) {
                text_builder_append("99:59");
            } else {
                append_padded_number(elapsed / 3600, 2);
                text_builder_append(":");
                append_padded_number((elapsed / 60) % 60, 2);
                text_builder_append("/");
            }
            draw_small_font_text(color | 0xFF0000 | 0xFFFF, get_shared_text_buffer(), x, -1.0f + y, scale);
            x += 57.0f;
        }
        text_color = color | 0xFF0000 | 0xFFFF;
        draw_beat_time_label(text_color, x, y, scale);
        draw_number_digits(text_color, beat, 3, 163.0f + x, -1.0f + y, scale);
        clock_bar_pulse += 0.01f;
        if (clock_bar_pulse >= 1.0f) {
            clock_bar_pulse -= 1.0f;
        }
        progress = 163.0f * (frames % 2592);
        progress /= 2592.0f;
        lines.p = verts;
        lines.col = colors;
        lines.tex = 0;
        lines.num = 3;
        lines.col[0].color = color | 0xFF00;
        lines.col[1].color = color | 0xFF00;
        lines.col[2].color = color | 0xFF00;
        if (clock_bar_pulse > 0.5f) {
            pulse = 2.0f * (255.0f * (1.0f - clock_bar_pulse));
        } else {
            pulse = 255.0f * (2.0f * clock_bar_pulse);
        }
        lines.col[1].color |= (pulse & 0xFF) | ((pulse << 16) & 0xFF0000);
        bar_end = x + progress;
        bar_y = 18.0f + y;
        verts[0].x = bar_end;
        verts[2].x = x;
        verts[1].x = __fmadds(clock_bar_pulse, verts[0].x - verts[2].x, verts[2].x);
        verts[0].y = bar_y;
        verts[1].y = bar_y;
        verts[2].y = bar_y;
        draw_color_lines(&lines, 3, 0x14, size);
    }
}

void draw_lobby_location_text(f32 x, f32 y, f32 size, f32 alpha) {
    f32 scale;
    f32 clamped;
    u32 color;
    clamped = alpha;
    if (!(clamped <= 0.0f)) {
        if (clamped > 1.0f) {
            clamped = 1.0f;
        }
        scale = -1.0f / size;
        color = calc_alpha_shifted(clamped);
        if (get_main_phase() == MAIN_PHASE_ONLINE) {
            TLobby::close_result_windows();
            draw_small_font_text(color | 0xFF0000 | 0xFFFF, get_shared_text_buffer(), x, (f32)(-1.0f + y), scale);
        }
    }
}

s32 get_clock_frames() {
    u8 *hour;
    SystemSaveData *g;
    s32 base;
    DateStamp d;
    hour = &d.hour;
    g = TAdSinglePlyChrSelectGC::get_global_state();
    if (g == 0) {
        base = default_clock_offset_frames();
    } else {
        base = g->clock_offset_frames;
    }
    getDateStamp(&d);
    s32 secs = (*hour) * 60;
    s32 mins = d.minute;
    if (g && g) {
    }
    secs = (mins + secs) * 60;
    secs = d.second + secs;
    s32 t = (s32)(30.0f * ((f32)(secs)));
    t += base;
    return t;
}

s32 get_internet_beat() {
    return (get_clock_frames() / 2592) % 1000;
}

s32 default_clock_offset_frames(void) {
    return 0x1A5E00;
}

f32 calc_phase_offset() {
    f32 offset;

    offset = -163.0f;
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        offset -= 57.0f;
    }
    return offset;
}

f32 calc_result_offset() {
    f32 offset;

    offset = 0.0f;
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        TLobby::close_result_windows();
        offset -= (f32)(u32)get_name_text_width(get_shared_text_buffer());
    }
    return offset;
}

void TLobby::close_result_windows() {
    text_builder_reset();
    text_builder_append(lobby_ship_name);
    text_builder_append(":");
    append_padded_number(block_number, 2);
    text_builder_append("-");
    append_padded_number(lobby_number + 1, 2);
}

s32 calc_alpha_shifted(f32 alpha) {
    return (u32)(255.0f * alpha) << 24;
}

s32 parse_two_digit_number(const char *text) {
    s32 v = (text[0] - '0') * 10;
    v += text[1] - '0';
    return v;
}

s32 calc_time_from_hms(char *time) {
    s32 hours;
    s32 minutes;
    s32 seconds;
    hours = parse_two_digit_number(time + 12);
    minutes = hours * 60 + parse_two_digit_number(time + 15);
    seconds = minutes * 60 + parse_two_digit_number(time + 18);
    return (s32)(30.0f * (f32)seconds);
}

void set_clock_offset_from_server_time(char *time) {
    SystemSaveData *save;
    DateStamp date;
    s32 minutes;
    s32 local_time;
    s32 offset;

    save = TAdSinglePlyChrSelectGC::get_global_state();
    if (save != 0) {
        getDateStamp(&date);
        minutes = date.hour * 60;
        local_time = (date.minute + minutes) * 60;
        local_time = date.second + local_time;
        local_time = (s32)(30.0f * (f32)local_time);
        offset = calc_time_from_hms(time) - local_time;
        offset += 108000.0f;
        while (offset < 0) {
            offset += 2592000.0f;
        }
        save->clock_offset_frames = offset;
    }
}

s32 get_episode() {
    return selected_episode;
}

void player_stats::bswap() {
    bswap_16(reinterpret_cast<u16 *>(&stats.atp));
    bswap_16(reinterpret_cast<u16 *>(&stats.mst));
    bswap_16(reinterpret_cast<u16 *>(&stats.evp));
    bswap_16(reinterpret_cast<u16 *>(&stats.hp));
    bswap_16(reinterpret_cast<u16 *>(&stats.dfp));
    bswap_16(reinterpret_cast<u16 *>(&stats.ata));
    bswap_16(reinterpret_cast<u16 *>(&stats.lck));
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
    bswap_16(reinterpret_cast<u16 *>(&pad_14[0]));
    bswap_16(reinterpret_cast<u16 *>(&pad_14[1]));
    bswap_16(reinterpret_cast<u16 *>(&pad_14[2]));
    bswap_16(reinterpret_cast<u16 *>(&pad_14[3]));
    bswap_32(reinterpret_cast<u32 *>(&pad_1c[0]));
    bswap_32(reinterpret_cast<u32 *>(&pad_1c[1]));
    bswap_32(reinterpret_cast<u32 *>(&pad_1c[2]));
    bswap_32(reinterpret_cast<u32 *>(&pad_1c[3]));
    bswap_32(reinterpret_cast<u32 *>(&pad_1c[4]));
}

void ActorParamBlock::swap_endian() {
    bswap_16(reinterpret_cast<u16 *>(&values[0]));
    bswap_16(reinterpret_cast<u16 *>(&values[1]));
    bswap_16(reinterpret_cast<u16 *>(&values[2]));
    bswap_16(reinterpret_cast<u16 *>(&values[3]));
    bswap_16(reinterpret_cast<u16 *>(&values[4]));
    bswap_16(reinterpret_cast<u16 *>(&values[5]));
    bswap_32(reinterpret_cast<u32 *>(&pad_c[0]));
    bswap_32(reinterpret_cast<u32 *>(&pad_c[1]));
    bswap_32(reinterpret_cast<u32 *>(&pad_c[2]));
    bswap_32(reinterpret_cast<u32 *>(&pad_c[3]));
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
    } else if ((s32)enable_v2_features != 0) {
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

player_stats *register_boss(s32 index) {
    return get_battle_param_stats(battle_parameter_difficulty, index);
}

AttackParams *get_battle_param_attack(s32 difficulty, s32 index) {
    return &battle_param_attacks[index];
}

AttackParams *dispatch_shared_handler_b(s32 index) {
    return get_battle_param_attack(battle_parameter_difficulty, index);
}

ActorParamBlock *get_battle_param_resistance(s32 difficulty, s32 index) {
    return &battle_param_resistances[index];
}

ActorParamBlock *register_object(s32 index) {
    return get_battle_param_resistance(battle_parameter_difficulty, index);
}

BattleMovementParams *get_battle_param_movement(s32 difficulty, s32 index) {
    return &battle_param_movement[index];
}

BattleMovementParams *dispatch_shared_handler_a(s32 index) {
    return get_battle_param_movement(battle_parameter_difficulty, index);
}

s32 is_valid_battle_param_index(s32 index) {
    u8 valid;

    valid = 0;
    if ((index >= 0) && (index < 96)) {
        valid = 1;
    }
    return valid;
}

player_stats &player_stats::operator=(player_stats &src) {
    stats.atp = src.stats.atp;
    stats.mst = src.stats.mst;
    stats.evp = src.stats.evp;
    stats.hp = src.stats.hp;
    stats.dfp = src.stats.dfp;
    stats.ata = src.stats.ata;
    stats.lck = src.stats.lck;
    esp = src.esp;
    proportions = src.proportions;
    knockback_resist = src.knockback_resist;
    level = src.level;
    exp = src.exp;
    meseta = src.meseta;
    return *this;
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

AttackParams &AttackParams::operator=(AttackParams &src) {
    atp_min = src.atp_min;
    atp_max = src.atp_max;
    ata = src.ata;
    pad_6 = src.pad_6;
    attack_range = src.attack_range;
    attack_angle = src.attack_angle;
    damage_radius = src.damage_radius;
    pad_14[0] = src.pad_14[0];
    pad_14[1] = src.pad_14[1];
    pad_14[2] = src.pad_14[2];
    pad_14[3] = src.pad_14[3];
    pad_1c[0] = src.pad_1c[0];
    pad_1c[1] = src.pad_1c[1];
    pad_1c[2] = src.pad_1c[2];
    pad_1c[3] = src.pad_1c[3];
    pad_1c[4] = src.pad_1c[4];
    return *this;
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

ActorParamBlock &ActorParamBlock::operator=(ActorParamBlock &src) {
    values[0] = src.values[0];
    values[1] = src.values[1];
    values[2] = src.values[2];
    values[3] = src.values[3];
    values[4] = src.values[4];
    values[5] = src.values[5];
    pad_c[0] = src.pad_c[0];
    pad_c[1] = src.pad_c[1];
    pad_c[2] = src.pad_c[2];
    pad_c[3] = src.pad_c[3];
    value_1c = src.value_1c;
    return *this;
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
    const char *name;
    BattleParameterFile *file;
    BattleParameterBank *dst;
    BattleParameterBank *bank;
    name = "BattleParamEntry.dat";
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
        move_data(((dst->stats)), (file->stats[idx]), sizeof(dst->stats));
        {
            player_stats *p = dst->stats;
            s32 i;
            for (i = 0; i < ARRAY_COUNT(dst->stats); i++) {
                p->bswap();
                p++;
            }
        }
        move_data(((bank->attacks)), ((u8 *)file->attacks + idx * sizeof(dst->attacks)), sizeof(dst->attacks));
        {
            AttackParams *p = bank->attacks;
            s32 i;
            for (i = 0; i < ARRAY_COUNT(bank->attacks); i++) {
                p->byteswap_packet();
                p++;
            }
        }
        move_data(((bank->resistances)), ((u8 *)file->resistances + idx * sizeof(dst->resistances)),
                  sizeof(dst->resistances));
        {
            s32 i;
            ActorParamBlock *p = bank->resistances;
            for (i = 0; i < ARRAY_COUNT(bank->resistances); i++) {
                p->swap_endian();
                p++;
            }
        }
        move_data(((bank->movement)), ((u8 *)file->movement + idx * sizeof(dst->movement)), sizeof(dst->movement));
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

char *get_shared_text_buffer(void) {
    return text_builder_buffer;
}

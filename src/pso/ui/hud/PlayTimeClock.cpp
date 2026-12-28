#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/map/Episode.h"
#include "pso/system/ResourceFile.h"
#include "types.h"
#include "pso/network/TProtocol.h"
#include "pso/system/GameModeQueries.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/hud/PlayTimeClock.h"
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
    f32 clamped = alpha;
    u32 color;
    if (!(clamped <= 0.0f)) {
        if (clamped > 1.0f) {
            clamped = 1.0f;
        }
        scale = -1.0f / size;
        color = calc_alpha_shifted(clamped);
        if (get_main_phase() == MAIN_PHASE_ONLINE) {
            TLobby::build_location_text();
            draw_small_font_text(color | 0xFF0000 | 0xFFFF, get_shared_text_buffer(), x, -1.0f + y, scale);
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
    s32 t = (s32)(30.0f * ((f32)secs));
    t += base;
    return t;
}

s32 get_internet_beat() {
    return (get_clock_frames() / 2592) % 1000;
}

s32 default_clock_offset_frames(void) {
    return 0x1A5E00;
}

f32 calc_clock_x_offset() {
    f32 offset;

    offset = -163.0f;
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        offset -= 57.0f;
    }
    return offset;
}

f32 calc_location_text_x_offset() {
    f32 offset;

    offset = 0.0f;
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        TLobby::build_location_text();
        offset -= (f32)get_name_text_width(get_shared_text_buffer());
    }
    return offset;
}

void TLobby::build_location_text() {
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
    s32 hours = parse_two_digit_number(time + 12);
    s32 minutes = hours * 60 + parse_two_digit_number(time + 15);
    s32 seconds = minutes * 60 + parse_two_digit_number(time + 18);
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

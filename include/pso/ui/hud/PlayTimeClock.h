#ifndef PSO_UI_HUD_PLAYTIMECLOCK_H
#define PSO_UI_HUD_PLAYTIMECLOCK_H

#include "types.h"

// The play time clock and the lobby location text of the status displays.
s32 parse_two_digit_number(const char *text);
void set_clock_offset_from_server_time(char *time);
s32 calc_time_from_hms(char *time);
// Draws the "ship:block-lobby" location text built by TLobby::build_location_text.
void draw_lobby_location_text(f32 x, f32 y, f32 size, f32 alpha);
void draw_play_time_clock(f32 x, f32 y, f32 size, f32 alpha);
void clock_bar_on_floor_free_stub(void);
void reset_clock_bar_pulse(void);
s32 default_clock_offset_frames(void);
s32 calc_alpha_shifted(f32 alpha);
f32 calc_location_text_x_offset();
f32 calc_clock_x_offset();
s32 get_internet_beat();
s32 get_clock_frames();

#endif

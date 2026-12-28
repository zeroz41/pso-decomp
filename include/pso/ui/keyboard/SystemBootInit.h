#ifndef PSO_UI_KEYBOARD_SYSTEMBOOTINIT_H
#define PSO_UI_KEYBOARD_SYSTEMBOOTINIT_H

#include "types.h"
#include "pso/system/MainPhase.h"
#include "pso/system/MainPhaseState.h"

void run_end_of_render_tasks(void);

// The console's video standard (the SDK's VI_NTSC / VI_PAL); this build always says NTSC.
// Callers pick frame-rate dependent timings and the music program's ntsc or pal cue by it.
enum video_standard {
    VIDEO_STANDARD_NTSC = 0, // 30 frames a second
    VIDEO_STANDARD_PAL = 1,  // 25 frames a second
};

video_standard get_video_standard();

main_phase_id get_previous_main_phase(void);
void set_fallback_main_phase(main_phase_id phase);
void set_queued_main_phase(main_phase_id phase);
main_phase_id switch_to_fallback_main_phase(void);
void request_area_reload(void);
void clear_area_reload_pending(void);
s32 is_area_reload_pending();
void request_main_phase(main_phase_id phase);
void reset_main_phase_state(void);
// Calls TFogCtrl::clear_split_screen_fog().
void forward_clear_split_screen_fog(void);
void poll_input_devices_frame(void);
void request_floor_reload(void);
void clear_area_change_pending(void);
s32 is_area_change_pending();
void clear_floor_reload_pending(void);
main_phase_id get_main_phase(void);
void init_game_systems(void);
void init_gx_lighting_defaults(void);
BOOL is_floor_reload_pending(void);
void request_area_change(void);
main_phase_id request_queued_main_phase(void);
void shutdown_and_reset_system(void);

// Set while a memory card access runs.
extern s32 memcard_access_active;

void run_tasks();

s32 is_game_scene_phase(MainPhaseState *state);

#endif

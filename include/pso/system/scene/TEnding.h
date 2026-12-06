#ifndef PSO_SYSTEM_SCENE_TENDING_H
#define PSO_SYSTEM_SCENE_TENDING_H

#include "pso/system/task/TObject.h"

class TAdRicoRingCtrl;

// Frames since the ending started.
extern u32 ending_frame_counter;
// Set by start_secret_ending_scene for the episode 1 secret ending; cleared when TEnding is destroyed.
extern s32 secret_ending_active;

// TEnding::phase: run_task creates the TEndingPicStage after 140 seconds, then starts the screen fade out 10 seconds
// after the end text font has loaded.
enum TEnding_phase {
    TENDING_PHASE_WAIT_PIC_STAGE = 0,
    TENDING_PHASE_WAIT_END_TEXT = 1,
    TENDING_PHASE_FADE_OUT = 2,
};

class TEnding : public TObject {
public:
    static const char *class_name;
    static const char class_name_string[];
    TEnding();
    virtual ~TEnding();
    virtual void run_task();
    virtual void render();

    TEnding_phase phase;
    u8 unresolved_20[4];
    s32 timing_rate;
    s32 elapsed_ticks;
    u8 unresolved_2c[0x6E0];
    TAdRicoRingCtrl *ring_controller;

public:
    static void start_secret_ending_scene();
    static void start_ending_scene();
};

#include <stddef.h>
LAYOUT_ASSERT(TEndingSize, sizeof(TEnding) == 0x710);
LAYOUT_ASSERT(TEndingPhase, offsetof(TEnding, phase) == 0x1C);
LAYOUT_ASSERT(TEndingRate, offsetof(TEnding, timing_rate) == 0x24);
LAYOUT_ASSERT(TEndingTicks, offsetof(TEnding, elapsed_ticks) == 0x28);
LAYOUT_ASSERT(TEndingRing, offsetof(TEnding, ring_controller) == 0x70C);

void reset_ending_stub(void);

// The ending scene's main phase: per-frame update and release (main_phase_table).
void run_game_frame(void);
void release_ending_scene(void);
// The empty load/unload pair in ending_scene_callbacks.
void ending_scene_nop_release(void);
void ending_scene_nop_load(void);

#endif

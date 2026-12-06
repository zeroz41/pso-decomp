#ifndef PSO_UI_FRONTEND_TADFADEGC_H
#define PSO_UI_FRONTEND_TADFADEGC_H
#include "pso/system/task/TObject.h"
#include "types.h"
#include <stddef.h>

// The fade_mode values (start_fade, run_task, draw_fade).
enum TAdFadeGC_mode {
    TAD_FADE_MODE_WIPE = 0,       // white lines that widen by wipe_width each frame
    TAD_FADE_MODE_TO_WHITE = 1,   // white, opacity rising to 1
    TAD_FADE_MODE_FROM_BLACK = 2, // black, opacity falling to 0
};

class TAdFadeGC : public TObject {
public:
    static const char *name;
    TAdFadeGC(TObject *parent, s32 mode);
    virtual ~TAdFadeGC();
    virtual void run_task();
    virtual void render();

public:
    void draw_fade();
    void start_fade(s32 mode);

    s32 elapsed_frames;
    f32 wipe_width;
    u8 pad_24[4];
    s32 fade_mode;
    f32 opacity;
    u32 fade_color;
    f32 opacity_step;
};

LAYOUT_ASSERT(TAdFadeGCSize, sizeof(TAdFadeGC) == 0x38);
LAYOUT_ASSERT(TAdFadeGCModeOffset, offsetof(TAdFadeGC, fade_mode) == 0x28);
LAYOUT_ASSERT(TAdFadeGCColorOffset, offsetof(TAdFadeGC, fade_color) == 0x30);

#endif

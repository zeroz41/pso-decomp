#ifndef PSO_SYSTEM_TFADERED_H
#define PSO_SYSTEM_TFADERED_H
#include "types.h"
#include "pso/system/TFade.h"

// Window tint fade that player death starts: alpha climbs to 128, the tint
// goes to the window of viewport_index, then the callback runs.
class TFadeRed : public TFade {
public:
    TFadeRed(TObject *parent, void (*callback)(TFadeRed *fade), s32 viewport_index);
    virtual ~TFadeRed();
    virtual void run_task();
    virtual void render();
    s32 get_viewport_index();
    s32 viewport_index;               // passed to TWindowCtrlMain::set_fill_color
    void (*callback)(TFadeRed *fade); // called once alpha reaches 128
};

LAYOUT_ASSERT(TFadeRed_size, sizeof(TFadeRed) == 0x2C);

inline s32 TFadeRed::get_viewport_index() {
    return viewport_index;
}

#endif

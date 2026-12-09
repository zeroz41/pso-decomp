#ifndef PSO_SYSTEM_TSCREENFADEOUT_H
#define PSO_SYSTEM_TSCREENFADEOUT_H
#include "types.h"
#include "pso/system/TScreenFade.h"

// Fades the screen out: the overlay's alpha rises from 0 to 255.
class TFadeOut : public TFade {
public:
    // parent is not used: the fade always lives under tl_fade.
    TFadeOut(TObject *parent, void (*callback)(TObject *fade));
    virtual ~TFadeOut();
    virtual void run_task();
    void (*callback)(TObject *fade); // called with the fade once it ends
};

LAYOUT_ASSERT(TFadeOut_size, sizeof(TFadeOut) == 0x28);

#endif

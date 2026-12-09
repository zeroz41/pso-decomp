#ifndef PSO_SYSTEM_TFADEIN_H
#define PSO_SYSTEM_TFADEIN_H
#include "types.h"
#include "pso/system/TFade.h"

// Fades the screen in: the overlay's alpha falls from 255 to 0.
class TFadeIn : public TFade {
public:
    // parent is not used: the fade always lives under tl_fade.
    TFadeIn(TObject *parent, void (*callback)(TObject *fade));
    virtual ~TFadeIn();
    virtual void run_task();
    void (*callback)(TObject *fade); // called with the fade once it ends
};

LAYOUT_ASSERT(TFadeIn_size, sizeof(TFadeIn) == 0x28);

#endif

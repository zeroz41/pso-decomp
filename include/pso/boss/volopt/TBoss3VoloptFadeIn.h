#ifndef PSO_BOSS_VOLOPT_TBOSS3VOLOPTFADEIN_H
#define PSO_BOSS_VOLOPT_TBOSS3VOLOPTFADEIN_H
#include "types.h"
#include "pso/system/TScreenFade.h"

typedef void (*VoloptFadeCallback)();

// Fades the screen in from white for Vol Opt: alpha falls from 255 to 0, then
// on_done runs (or the task ends) and volopt_fade_in_done is set.
class TFadeWhiteIn : public TFade {
public:
    VoloptFadeCallback on_done;

    TFadeWhiteIn(TObject *parent, VoloptFadeCallback on_done);
    virtual ~TFadeWhiteIn();
    virtual void run_task();
};

LAYOUT_ASSERT(TFadeWhiteIn_size, sizeof(TFadeWhiteIn) == 0x28);

// Fades the screen out to white for Vol Opt: alpha rises from 0 to 255, then
// on_done runs (or the task ends) and volopt_fade_out_done is set.
class TFadeWhiteOut : public TFade {
public:
    VoloptFadeCallback on_done;

    TFadeWhiteOut(TObject *parent, VoloptFadeCallback on_done);
    virtual ~TFadeWhiteOut();
    virtual void run_task();
};

LAYOUT_ASSERT(TFadeWhiteOut_size, sizeof(TFadeWhiteOut) == 0x28);

extern s32 volopt_fade_out_done;
extern s32 volopt_fade_in_done;

#endif

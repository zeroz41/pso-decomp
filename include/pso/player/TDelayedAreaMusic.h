#ifndef PSO_PLAYER_TDELAYEDAREAMUSIC_H
#define PSO_PLAYER_TDELAYEDAREAMUSIC_H
#include "types.h"
#include "pso/system/task/TObject.h"

// A task that counts down delay_frames, then plays an area music track and destroys itself.
// TPlayerBattleCtrl::start_duel_battle and TPlayerBattleCtrl4P::start_duel create it with the duel music and 0x2D.
class TPlayBgmDelay : public TObject {
public:
    TPlayBgmDelay(TObject *parent, const char *name, s32 delay);
    virtual ~TPlayBgmDelay();
    virtual void run_task();

    s32 delay_frames;    // name inferred
    char music_name[32]; // passed to play_area_music
};

LAYOUT_ASSERT(TPlayBgmDelay_size, sizeof(TPlayBgmDelay) == 0x40);

#endif

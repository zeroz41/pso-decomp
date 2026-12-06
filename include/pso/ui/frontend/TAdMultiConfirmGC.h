#ifndef PSO_UI_FRONTEND_TADMULTICONFIRMGC_H
#define PSO_UI_FRONTEND_TADMULTICONFIRMGC_H

#include "types.h"
#include "pso/system/task/TObject.h"

class TAdMultiOkGC;
class TAdChrSelPlayerGC;
class TAdGuideTxtGC;

enum TAdMultiConfirmGC_state {
    MULTI_CONFIRM_STATE_START = 0,
    MULTI_CONFIRM_STATE_REQUEST_PLAYER_MODELS = 1,
    MULTI_CONFIRM_STATE_WAIT_PLAYER_MODELS = 2, // until every player's model is shown; then spins them
    MULTI_CONFIRM_STATE_WAIT_CONFIRM = 3,       // cancel reopens the character select, all OK opens the game set-up
};

struct TAdMultiConfirmGC : public TObject {
    TAdMultiConfirmGC(TObject *parent);
    virtual ~TAdMultiConfirmGC();
    TAdMultiConfirmGC_state state;
    u32 count;  // players taking part
    s32 ids[4]; // multiplayer slot of each of them
    TAdChrSelPlayerGC *players[4];
    TAdGuideTxtGC *guide;
    TAdMultiOkGC *ok;
    virtual void render();
    virtual void run_task();
    void restore_default_camera();
    void set_preview_camera();
};

LAYOUT_ASSERT(TAdMultiConfirmGC_size, sizeof(TAdMultiConfirmGC) == 0x4C);
#endif

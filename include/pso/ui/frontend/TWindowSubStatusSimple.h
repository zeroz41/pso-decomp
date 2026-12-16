#ifndef PSO_UI_FRONTEND_TWINDOWSUBSTATUSSIMPLE_H
#define PSO_UI_FRONTEND_TWINDOWSUBSTATUSSIMPLE_H
#include "types.h"
#include "pso/system/task/TObject.h"

class TWindowBase;

/* The main menu's simple status submenu: slides two status panels between position and target;
 * sub_status_simple_instance holds the live instance for the TWindowSubSymbolChat display callback. */
class TWindowSubStatusSimple : public TObject {
public:
    TWindowSubStatusSimple(TObject *parent, s32 client);
    virtual ~TWindowSubStatusSimple();
    virtual void render();
    virtual void run_task();
    void update_transition_anim();

    f32 position0X;
    f32 position0Y;
    f32 target0X;
    f32 target0Y;
    f32 position1X;
    f32 position1Y;
    f32 target1X;
    f32 target1Y;
    s32 client;
    s32 timer;
    TObject *parent;
    TWindowBase *statusWindow;
    TWindowBase *callback;
};

LAYOUT_ASSERT(TWindowSubStatusSimple_size, sizeof(TWindowSubStatusSimple) == 0x50);

#endif

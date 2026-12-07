#ifndef PSO_UI_FRONTEND_TADSELECTGAMEMODEGC_H
#define PSO_UI_FRONTEND_TADSELECTGAMEMODEGC_H
#include "pso/system/task/TObject.h"
#include "types.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/frontend/TAdSelectTxtGC.h"

class TAdSelectCurGC;
class TAdGuideTxtGC;
struct TObjPlayer;

class TAdSelectGameModeGC : public TObject {
public:
    static void setup_views();
    static const char *name;
    static s32 cached_mode_value;
    TAdSelectGameModeGC(TObject *parent);
    virtual ~TAdSelectGameModeGC();
    virtual void run_task();

public:
    static int get_mode_data();
    static void enable_camera();
    virtual void render();
    static void call_enable_camera();

    TAdSelectCurGC *cursor; // 0x1C: the game mode list's cursor
    TAdGuideTxtGC *guide;   // 0x20: the guide text; line 1 follows the cursor
};

LAYOUT_ASSERT(TAdSelectGameModeGC_size, sizeof(TAdSelectGameModeGC) == 0x24);

int on_local_player_created(TObjPlayer *player);

struct SelectGameModeButtonRects {
    NJS_POINT2 x[2];
};

struct SelectGameModeTextLayouts {
    TAdSelectTxtLayout t[2];
};

#endif

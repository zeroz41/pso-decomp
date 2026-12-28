#ifndef PSO_UI_CHARCREATE_TCHCREFFTAGSTR_H
#define PSO_UI_CHARCREATE_TCHCREFFTAGSTR_H

#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"
#include "types.h"

class TChCrEffTagStr : public TObject {
public:
    static const char *name;
    TChCrEffTagStr(TObject *parent, s32 sprite_id, NJS_POINT2 *pos);
    virtual ~TChCrEffTagStr();
    virtual void run_task();
    virtual void render();
    void start_fade_out();
    static TChCrEffTagStr *create(TObject *parent, s32 sprite_id, NJS_POINT2 *pos);

    enum state_id {
        STATE_FADE_IN = 0,  // fade grows to 1 and stays
        STATE_FADE_OUT = 1, // start_fade_out: fade falls to 0, then the object goes
    };

    s32 state;
    s32 sprite_id;
    f32 fade;
    NJS_POINT2 pos;
};

LAYOUT_ASSERT(TChCrEffTagStr_size, sizeof(TChCrEffTagStr) == 0x30);

#endif

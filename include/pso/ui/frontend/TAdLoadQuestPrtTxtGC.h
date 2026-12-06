#ifndef PSO_UI_FRONTEND_TADLOADQUESTPRTTXTGC_H
#define PSO_UI_FRONTEND_TADLOADQUESTPRTTXTGC_H

#include "types.h"
#include <stddef.h>
#include "pso/system/task/TObject.h"
#include <dolphin/mtx/GeoTypes.h>

class TParticleCtrl;

// TAdLoadQuestPrtTxtGC::slot: the particle layout.
enum TAdLoadQuestPrtTxtGC_slot {
    QUEST_LOAD_TEXT_LEFT_COLUMN = 0,         // 22 down the left edge; they sweep to the right in turn
    QUEST_LOAD_TEXT_TOP_AND_BOTTOM_ROWS = 1, // a row at the top left and one at the bottom right
    QUEST_LOAD_TEXT_RIGHT_GRID = 2,          // 4 x 8 at the right
    QUEST_LOAD_TEXT_COUNT = 3,
};

struct TAdLoadQuestPrtTxtGC : public TObject {
    static const char *name;
    TAdLoadQuestPrtTxtGC(TObject *parent, s32 slot);
    virtual ~TAdLoadQuestPrtTxtGC();
    s32 particle_count;
    TParticleCtrl *particles[32];
    Vec particle_pos[32];
    // Index into quest_load_prt_txt_by_slot; also selects the particle layout.
    s32 slot;
    s32 timer;
    virtual void render();
    virtual void run_task();
};

LAYOUT_ASSERT(TAdLoadQuestPrtTxtGC_size, sizeof(TAdLoadQuestPrtTxtGC) == 0x228);
LAYOUT_ASSERT(TAdLoadQuestPrtTxtGCSlotOffset, offsetof(TAdLoadQuestPrtTxtGC, slot) == 0x220);
LAYOUT_ASSERT(TAdLoadQuestPrtTxtGCTimerOffset, offsetof(TAdLoadQuestPrtTxtGC, timer) == 0x224);

extern "C" TAdLoadQuestPrtTxtGC *quest_load_prt_txt_by_slot[QUEST_LOAD_TEXT_COUNT];

#endif

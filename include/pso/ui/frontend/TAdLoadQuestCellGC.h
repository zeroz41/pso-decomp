#ifndef PSO_UI_FRONTEND_TADLOADQUESTCELLGC_H
#define PSO_UI_FRONTEND_TADLOADQUESTCELLGC_H

#include "pso/system/task/TObject.h"
#include <stddef.h>

// TAdLoadQuestCellGC::m_state: the slot in ad_load_quest_cell_table, which is also what the cell draws.
enum TAdLoadQuestCellGC_slot {
    QUEST_LOAD_CELL_SCANLINES = 0,      // draw_quest_load_scanlines
    QUEST_LOAD_CELL_LETTERBOX_BARS = 1, // draw_quest_load_letterbox_bars
    QUEST_LOAD_CELL_PANEL_OVERLAYS = 2, // draw_quest_load_panel_overlays
    QUEST_LOAD_CELL_COUNT = 3,
};

class TAdLoadQuestCellGC : public TObject {
public:
    TAdLoadQuestCellGC(TObject *parent, s32 state);
    virtual ~TAdLoadQuestCellGC();
    virtual void run_task();
    virtual void render();
    s32 m_state;
    s32 m_frameCount;

public:
    void render_state();
};

LAYOUT_ASSERT(TAdLoadQuestCellGCFrameOffset, offsetof(TAdLoadQuestCellGC, m_frameCount) == 0x20);
LAYOUT_ASSERT(TAdLoadQuestCellGCSize, sizeof(TAdLoadQuestCellGC) == 0x24);
LAYOUT_ASSERT(TAdLoadQuestCellGCStateOffset, offsetof(TAdLoadQuestCellGC, m_state) == 0x1C);

extern "C" TAdLoadQuestCellGC *ad_load_quest_cell_table[QUEST_LOAD_CELL_COUNT];

#endif

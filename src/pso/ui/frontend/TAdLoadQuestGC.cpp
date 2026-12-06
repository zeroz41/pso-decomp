#include "pso/system/TextGroup.h"
#include "pso/ui/window/TWindowCost.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/frontend/TAdLoadQuestGC.h"
#include "pso/camera/TCameraCtrl.h"

#include "types.h"
#include "pso/ui/frontend/TAdLoadQuestCellGC.h"
#include "pso/ui/frontend/TAdLoadQuestLineGC.h"
#include "pso/ui/frontend/TAdLoadQuestPrtTxtGC.h"
#include "pso/ui/frontend/TAdLdQuestPrtGC.h"
#include "pso/system/task/TObject.h"
#include "ArrayCount.h"

const char *TAdLoadQuestGC::class_name = "TAdLoadQuestGC";

TAdLoadQuestPrtTxtGC *TAdLoadQuestGC::get_text(int slot) {
    return quest_load_prt_txt_by_slot[slot];
}

TAdLoadQuestLineGC *TAdLoadQuestGC::get_line(int slot) {
    return ad_load_quest_line_instances[slot];
}

TAdLoadQuestCellGC *TAdLoadQuestGC::get_cell(int slot) {
    return ad_load_quest_cell_table[slot];
}

void TAdLoadQuestGC::setup() {}

void TAdLoadQuestGC::cleanup() {}

TAdLoadQuestGC::TAdLoadQuestGC(TObject *parent) : TObject(parent) {
    m_name = TAdLoadQuestGC::class_name;
    get_or_create_cell(TAdLoadQuestCellGC::SLOT_SCANLINES);
    get_or_create_prt_txt(TAdLoadQuestPrtTxtGC::TEXT_LEFT_COLUMN);
    get_or_create_cell(TAdLoadQuestCellGC::SLOT_LETTERBOX_BARS);
    get_or_create_cell(TAdLoadQuestCellGC::SLOT_PANEL_OVERLAYS);
    get_or_create_line(0);
    get_or_create_line(1);
    get_or_create_prt_txt(TAdLoadQuestPrtTxtGC::TEXT_TOP_AND_BOTTOM_ROWS);
    get_or_create_prt_txt(TAdLoadQuestPrtTxtGC::TEXT_RIGHT_GRID);
    quest_display = new TAdLdQuestPrtGC(this);
}

TAdLoadQuestGC::~TAdLoadQuestGC() {
    TObject *arrows[3];
    TObject *cells[3];
    TObject *lines[2];
    if (quest_display != NULL) {
        quest_display->queue_destruction();
        quest_display = NULL;
    }
    for (u32 i = 0; i < ARRAY_COUNT(arrows); ++i) {
        arrows[i] = TAdLoadQuestGC::get_text(2 - i);
        if (arrows[i] != NULL)
            arrows[i]->queue_destruction();
    }
    for (u32 i = 0; i < 2; ++i) {
        lines[i] = TAdLoadQuestGC::get_line(1 - i);
        if (lines[i] != NULL)
            lines[i]->queue_destruction();
    }
    for (u32 i = 0; i < ARRAY_COUNT(cells); ++i) {
        cells[i] = TAdLoadQuestGC::get_cell(2 - i);
        if (cells[i] != NULL)
            cells[i]->queue_destruction();
    }
}

void TAdLoadQuestGC::run_task() {}

void TAdLoadQuestGC::render() {}

TWindowCost *create_cost_window(s32 client) {
    if (TCameraCtrl::get_camera_id() <= 2) {
        return NULL;
    }
    return new TWindowCost(get_window_layout_position(89), client,
                           TWindowSubStatusDisp::get_message_10(TEXT_MENU_COST));
}

#include "types.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/quest/TQuestThread.h"
#include "pso/ui/frontend/TAdMcCheckGC.h"
#include "pso/effect/TIndirectEffectDrawTask.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdChrSelASlotGC.h"
#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/system/TextGroup.h"
#define PSO_SDK_COMPACT_MATH
#include <dolphin/gx.h>
#undef PSO_SDK_COMPACT_MATH

// Check-window position for slots A and B.
static const NJS_POINT2 mc_check_window_positions[2] = {
    { 85.0f, 183.0f },
    { 371.0f, 183.0f },
};

const char *TAdMcCheckGC::name = "TAdMcCheckGC";

TAdMcCheckGC *TAdMcCheckGC::get_instance(TObject *parent, s32 slot) {
    if (memcard_cursor_instance_table[slot] == NULL) {
        memcard_cursor_instance_table[slot] = new TAdMcCheckGC(parent, slot);
    }
    return memcard_cursor_instance_table[slot];
}

TAdMcCheckGC::TAdMcCheckGC(TObject *object, s32 slot) : TObject(object) {
    this->m_name = TAdMcCheckGC::name;
    card_slot = slot;
    this->check_step = MC_CHECK_STEP_NO_CARD;
    previous_step = check_step;
    this->step_frames = 0;
    this->warning_windows[0] = 0;
    this->warning_windows[1] = 0;
    this->warning_windows[2] = 0;
    this->warning_windows[3] = 0;
}

TAdMcCheckGC::~TAdMcCheckGC() {
    if (memcard_cursor_instance_table[card_slot] != NULL) {
        memcard_cursor_instance_table[card_slot] = NULL;
    }
    if (this->warning_windows[0] != NULL) {
        this->warning_windows[0]->queue_destruction();
        this->warning_windows[0] = NULL;
    }
    if (this->warning_windows[1] != NULL) {
        this->warning_windows[1]->queue_destruction();
        this->warning_windows[1] = NULL;
    }
    if (this->warning_windows[2] != NULL) {
        this->warning_windows[2]->queue_destruction();
        this->warning_windows[2] = NULL;
    }
    if (this->warning_windows[3] != NULL) {
        this->warning_windows[3]->queue_destruction();
        this->warning_windows[3] = NULL;
    }
}

void TAdMcCheckGC::run_task() {
    if (TAdPlayerLoadGC::probe_card_slot(this->card_slot) == 0) {
        this->check_step = MC_CHECK_STEP_NO_CARD;
        if (this->warning_windows[0] != NULL) {
            this->warning_windows[0]->queue_destruction();
            this->warning_windows[0] = NULL;
        }
        if (this->warning_windows[2] != NULL) {
            this->warning_windows[2]->queue_destruction();
            this->warning_windows[2] = NULL;
        }
        if (this->warning_windows[1] != NULL) {
            this->warning_windows[1]->queue_destruction();
            this->warning_windows[1] = NULL;
        }
        if (this->warning_windows[3] != NULL) {
            this->warning_windows[3]->queue_destruction();
            this->warning_windows[3] = NULL;
        }
    }
    switch (this->check_step) {
    case MC_CHECK_STEP_NO_CARD:
        if (TAdPlayerLoadGC::probe_card_slot(this->card_slot) != 0) {
            this->check_step = MC_CHECK_STEP_UNSUPPORTED_DEVICE;
        }
        break;
    case MC_CHECK_STEP_UNSUPPORTED_DEVICE:
        if ((TAdPlayerLoadGC::probe_and_check_card(this->card_slot) == 0) &&
            ((u32)(TAdPlayerLoadGC::get_load_result(this->card_slot) + 0x10000) ==
             (u32)(MEMCARD_RESULT_UNSUPPORTED_DEVICE + 0x10000))) {
            if (((s32)this->step_frames > 10) && (this->warning_windows[0] == NULL)) {
                this->warning_windows[0] = create(this->card_slot + 2);
            }
        } else {
            this->check_step = MC_CHECK_STEP_INCOMPATIBLE;
            if (this->warning_windows[0] != NULL) {
                this->warning_windows[0]->queue_destruction();
                this->warning_windows[0] = NULL;
            }
        }
        break;
    case MC_CHECK_STEP_INCOMPATIBLE:
        if ((TAdPlayerLoadGC::probe_and_check_card(this->card_slot) == 0) &&
            ((u32)(TAdPlayerLoadGC::get_load_result(this->card_slot) + 0x10000) ==
             (u32)(MEMCARD_RESULT_INCOMPATIBLE + 0x10000))) {
            if (((s32)this->step_frames > 10) && (this->warning_windows[1] == NULL)) {
                this->warning_windows[1] = create(this->card_slot + 4);
            }
        } else {
            this->check_step = MC_CHECK_STEP_DAMAGED;
            if (this->warning_windows[1] != NULL) {
                this->warning_windows[1]->queue_destruction();
                this->warning_windows[1] = NULL;
            }
        }
        break;
    case MC_CHECK_STEP_DAMAGED:
        if (TAdPlayerLoadGC::probe_and_check_card(this->card_slot) != 0) {
            if ((s32)this->card_slot == 1) {
                this->check_step = MC_CHECK_STEP_DONE;
            } else {
                this->check_step = MC_CHECK_STEP_CORRUPT;
            }
            if (this->warning_windows[2] != NULL) {
                this->warning_windows[2]->queue_destruction();
                this->warning_windows[2] = NULL;
            }
        } else if (((s32)this->step_frames > 10) && (this->warning_windows[2] == NULL)) {
            this->warning_windows[2] = create(this->card_slot + 6);
        }
        break;
    case MC_CHECK_STEP_CORRUPT:
        if (TAdPlayerLoadGC::check_memcard_status(this->card_slot) == MEMCARD_RESULT_OK) {
            this->check_step = MC_CHECK_STEP_DONE;
            if (this->warning_windows[3] != NULL) {
                this->warning_windows[3]->queue_destruction();
                this->warning_windows[3] = NULL;
            }
        } else if (((s32)this->step_frames > 10) && (this->warning_windows[3] == NULL)) {
            this->warning_windows[3] = create(this->card_slot + 8);
        }
        break;
    case MC_CHECK_STEP_DONE:
        break;
    }
    if ((s32)this->previous_step != (s32)this->check_step) {
        this->step_frames = 0;
    } else {
        this->step_frames = (this->step_frames + 1);
    }
    this->previous_step = (s32)this->check_step;
}

TObject *TAdMcCheckGC::create(s32 message) {
    TWindowMenu *menu;

    menu = create_window_menu_default(&mc_check_window_positions[this->card_slot], 1);
    menu->add_text_entry(get_localized_text_entry(TEXT_GROUP_CHARACTER_CARD_ERRORS, message), 0x20, 0);
    menu->disable_input();
    menu->set_status_flag_80();
    menu->calc_layout_height(190.0f);
    return menu;
}

void TAdMcCheckGC::render() {}

void clear_draw_record(IndirectDrawRecord *record) {
    record->texlist = NULL;
    record->model = NULL;
}

TAdMcCheckGC *memcard_cursor_instance_table[2] = { NULL, NULL };

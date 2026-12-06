#include "types.h"
#include "pso/ui/frontend/TAdPlyPltAnimCtrlGC.h"
#include "pso/ui/frontend/TAdPlyPltAnimGC.h"
#include "pso/ui/frontend/TAdRicoRing.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"

// Frame thresholds at which run_task starts each of the five palette animations.
const u32 ply_plt_anim_time_threshold_table[5] = { 0, 2, 4, 6, 12 };

const char *TAdPlyPltAnimCtrlGC::class_name = "TAdPlyPltAnimCtrlGC";

TAdPlyPltAnimCtrlGC *plyplt_anim_ctrl_instance;

TAdPlyPltAnimGC *TAdPlyPltAnimCtrlGC::get_table_value(int index) {
    return TAdPlyPltAnimGC::instances[index];
}

TAdPlyPltAnimCtrlGC *TAdPlyPltAnimCtrlGC::get_instance(TObject *parent) {
    if (plyplt_anim_ctrl_instance == NULL) {
        plyplt_anim_ctrl_instance = new TAdPlyPltAnimCtrlGC(parent);
    }
    return plyplt_anim_ctrl_instance;
}

TAdPlyPltAnimCtrlGC::TAdPlyPltAnimCtrlGC(TObject *parent) : TObject(parent) {
    s32 index;
    index = 0;
    m_name = TAdPlyPltAnimCtrlGC::class_name;
    state = PLY_PLT_ANIM_CTRL_STATE_IDLE;
    frame = -1;
    do {
        TAdPlyPltAnimGC::get_or_create(this, index);
        index += 1;
    } while (index < 5);
}

TAdPlyPltAnimCtrlGC::~TAdPlyPltAnimCtrlGC() {
    if (plyplt_anim_ctrl_instance != NULL) {
        plyplt_anim_ctrl_instance = NULL;
    }
}

void TAdPlyPltAnimCtrlGC::run_task() {
    TAdPlyPltAnimGC *p;
    if ((s32)this->state == PLY_PLT_ANIM_CTRL_STATE_IDLE) {
        return;
    }
    (this->frame)++;
    switch (this->state) {
    case PLY_PLT_ANIM_CTRL_STATE_IDLE:
        break;
    case PLY_PLT_ANIM_CTRL_STATE_START_PLATE_0:
        if (this->frame >= ply_plt_anim_time_threshold_table[0]) {
            if ((p = TAdPlyPltAnimCtrlGC::get_table_value(0)) != NULL) {
                p->start_anim_rect(&this->plate_position);
            }
            this->state = PLY_PLT_ANIM_CTRL_STATE_START_PLATE_1;
        }
        break;
    case PLY_PLT_ANIM_CTRL_STATE_START_PLATE_1:
        if (this->frame >= ply_plt_anim_time_threshold_table[1]) {
            if ((p = TAdPlyPltAnimCtrlGC::get_table_value(1)) != NULL) {
                p->start_anim_rect(&this->plate_position);
            }
            this->state = PLY_PLT_ANIM_CTRL_STATE_START_PLATE_2;
        }
        break;
    case PLY_PLT_ANIM_CTRL_STATE_START_PLATE_2:
        if (this->frame >= ply_plt_anim_time_threshold_table[2]) {
            if ((p = TAdPlyPltAnimCtrlGC::get_table_value(2)) != NULL) {
                p->start_anim_rect(&this->plate_position);
            }
            this->state = PLY_PLT_ANIM_CTRL_STATE_START_PLATE_3;
        }
        break;
    case PLY_PLT_ANIM_CTRL_STATE_START_PLATE_3:
        if (this->frame >= ply_plt_anim_time_threshold_table[3]) {
            if ((p = TAdPlyPltAnimCtrlGC::get_table_value(3)) != NULL) {
                p->start_anim_rect(&this->plate_position);
            }
            this->state = PLY_PLT_ANIM_CTRL_STATE_START_PLATE_4;
        }
        break;
    case PLY_PLT_ANIM_CTRL_STATE_START_PLATE_4:
        if (this->frame >= ply_plt_anim_time_threshold_table[4]) {
            if ((p = TAdPlyPltAnimCtrlGC::get_table_value(4)) != NULL) {
                p->start_anim_rect(&this->plate_position);
            }
            this->state = PLY_PLT_ANIM_CTRL_STATE_WAIT_END;
        }
        break;
    case PLY_PLT_ANIM_CTRL_STATE_WAIT_END:
        if (this->frame > 26) {
            this->state = PLY_PLT_ANIM_CTRL_STATE_DONE;
        }
        break;
    case PLY_PLT_ANIM_CTRL_STATE_DONE:
        break;
    }
}

void TAdPlyPltAnimCtrlGC::init(void *a1) {
    reset_plate_animations(this);
    copy_vec2(&plate_position, a1);
    this->state = PLY_PLT_ANIM_CTRL_STATE_START_PLATE_0;
}

void reset_plate_animations(TAdPlyPltAnimCtrlGC *ctrl) {
    s32 i;
    i = 0;
    ctrl->state = PLY_PLT_ANIM_CTRL_STATE_IDLE;
    ctrl->frame = -1;
    do {
        TAdPlyPltAnimGC *anim = TAdPlyPltAnimCtrlGC::get_table_value(i);
        if (anim != NULL) {
            anim->reset_to_idle();
        }
        i += 1;
    } while (i < 5);
}

s32 TAdPlyPltAnimCtrlGC::is_plate_animation_running() {
    s32 r = 1;
    if ((s32)state == PLY_PLT_ANIM_CTRL_STATE_DONE || (s32)state == PLY_PLT_ANIM_CTRL_STATE_IDLE) {
        r = 0;
    }
    return r;
}

void TAdPlyPltAnimCtrlGC::render() {
    if (TMainTask::get_render_pass() == 1) {
        return;
    }
}

s32 test_flags_all(s32 *flags, s32 mask) {
    return (u8)(mask == (mask & *flags));
}

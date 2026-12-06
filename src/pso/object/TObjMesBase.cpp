#include "pso/quest/TQuestManager.h"
#include "types.h"
#include "pso/object/TObjMesBase.h"
#include "pso/object/TMotorcycle.h"

#include "pso/object/base/TObjMotion.h"
#include "pso/quest/TQuestThread.h"

#include "pso/system/task/TObject.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"

#include <ginja/DebugFont.h>
#include "pso/system/task/TMainTask.h"

const char *mes_base_class_name = "TObjMesBase";

TObjMesBase::TObjMesBase(TObject *parent, ObjectSetData *placement) : TObjCollidable(parent) {
    m_name = mes_base_class_name;
    apply_object_set_data(placement);
    messageLabel = set_params[0];
    messageBank = set_params[2];
    if (messageBank < QUEST_MANAGER_MISSION) {
        messageBank = QUEST_MANAGER_MISSION;
    }
    if (messageBank > QUEST_MANAGER_AREA) {
        messageBank = QUEST_MANAGER_AREA;
    }
    messageChild = NULL;
    messagePhase = MES_BASE_PHASE_IDLE;
}

TObjMesBase::~TObjMesBase() {}

void TObjMesBase::run_task() {
    switch (this->messagePhase) {
    case MES_BASE_PHASE_IDLE:
        this->update_idle();
        return;
    case MES_BASE_PHASE_THREAD_RUNNING:
        this->clear_ref_if_destroyed();
        return;
    }
}

void TObjMesBase::update_idle() {}

void TObjMesBase::clear_ref_if_destroyed() {
    TQuestThread *p = this->messageChild;
    if ((p != 0) && !p->all_parents_unqueued_for_destruction()) {
        this->messageChild = NULL;
        this->messagePhase = MES_BASE_PHASE_IDLE;
    }
}

void TObjMesBase::interact(u16) {
    s32 label = messageLabel;
    if (label != 0) {
        TQuestManager *root = NULL;
        switch (messageBank) {
        case QUEST_MANAGER_MISSION:
            root = quest_mission_manager;
            break;
        case QUEST_MANAGER_AREA:
            root = quest_area_manager;
            break;
        }
        switch (messagePhase) {
        case MES_BASE_PHASE_IDLE:
            if (!messageChild && label != 0 && root) {
                messageChild = new TQuestThread(root, messageLabel);
                if (messageChild)
                    messageChild->set_parent(tl_00);
                messagePhase = MES_BASE_PHASE_THREAD_RUNNING;
            }
            break;
        case MES_BASE_PHASE_THREAD_RUNNING:
            break;
        }
    }
}

void TObjMesBase::debug_draw_label() {
    messageLabel = set_params[0];
    messageBank = set_params[2];
    if (messageBank < QUEST_MANAGER_MISSION) {
        messageBank = QUEST_MANAGER_MISSION;
    }
    if (messageBank > QUEST_MANAGER_AREA) {
        messageBank = QUEST_MANAGER_AREA;
    }
    const char *names[2] = { "QUEST", "RICO" };
    set_debug_text_color(0xFF00FF);
    debug_printf_at(0x130020, "<- LABEL : %d", messageLabel);
    debug_printf_at(0x130022, "<- %s", names[messageBank]);
    set_debug_text_color(0xF0F0F0FF);
}

#undef mes_base

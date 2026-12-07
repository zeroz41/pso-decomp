#ifndef PSO_QUEST_TQUESTMANAGER_H
#define PSO_QUEST_TQUESTMANAGER_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/quest/QuestVm.h"

struct QuestBinHeader;

// Which of the two quest managers a script runs under. TObjMesBase::manager_kind and the quest collision triggers'
// manager_kind (set_params entries clamped to this range) pick one the same way. TObjMesBase::debug_draw_label
// prints them as "QUEST" and "RICO".
enum quest_manager_kind {
    QUEST_MANAGER_MISSION = 0, // quest_mission_manager: the quest script
    QUEST_MANAGER_AREA = 1,    // quest_area_manager: the area's dialogue script (area_dialogue_script_files)
};

class TQuestManager : public TObject {
public:
    u8 pad_1C[0x24 - 0x1C];
    QuestVmContext ctx;
    QuestBinHeader *script;
    u8 pad_19C[4];
    quest_manager_kind kind;

    TQuestManager(TObject *parent, void *script, s32 size);
    TQuestManager(TObject *parent, const char *filename, quest_manager_kind kind);
    TQuestManager(TObject *parent, const char *filename);
    virtual ~TQuestManager();
    virtual void run_task();
};

LAYOUT_ASSERT(TQuestManager_size, sizeof(TQuestManager) == 0x1A4);

extern TQuestManager *quest_mission_manager;
extern TQuestManager *quest_area_manager;

#endif

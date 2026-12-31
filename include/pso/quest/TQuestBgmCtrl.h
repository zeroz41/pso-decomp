#ifndef PSO_QUEST_TQUESTBGMCTRL_H
#define PSO_QUEST_TQUESTBGMCTRL_H

#include "pso/system/task/TObject.h"
#include "types.h"

// Music a quest script picks with force_bgm/defer_bgm, 1-based into quest_bgm_area_filename_table (0 plays nothing):
// the ids are 1..QUEST_BGM_COUNT.
enum quest_bgm_id {
    QUEST_BGM_NONE = 0,
    QUEST_BGM_EPI1 = 1,
    QUEST_BGM_EPI2 = 2,
    QUEST_BGM_ED_PIANO = 3,
    QUEST_BGM_MATTER = 4,
    QUEST_BGM_OPEN = 5,
    QUEST_BGM_DREAMS = 6,
    QUEST_BGM_MAMBO = 7,
    QUEST_BGM_CARNAVAL = 8,
    QUEST_BGM_HEARTS = 9,
    QUEST_BGM_SMILE = 10,
    QUEST_BGM_NOMAL = 11,
    QUEST_BGM_CHU_F = 12,
    QUEST_BGM_ENDING_LOOP = 13,
    QUEST_BGM_DREAMS_KIDS = 14,
    QUEST_BGM_ESCAPE = 15,
    QUEST_BGM_LIVE = 16,
    QUEST_BGM_MILES = 17,
    QUEST_BGM_COUNT = 17,
};

class TQuestBgmCtrl : public TObject {
public:
    static void force_bgm(int index);
    static void defer_bgm(int index);
    TQuestBgmCtrl(TObject *parent);
    virtual ~TQuestBgmCtrl();
    virtual void run_task();
};

// Set while a quest has issued its own BGM; the music zones leave the music alone then.
extern s32 quest_bgm_ctrl_bgm_issued_flag;

LAYOUT_ASSERT(TQuestBgmCtrlSize, sizeof(TQuestBgmCtrl) == 0x1C);

extern const char *quest_bgm_area_filename_table[];

#endif

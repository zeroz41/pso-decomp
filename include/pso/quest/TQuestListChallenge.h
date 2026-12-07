#ifndef PSO_QUEST_TQUESTLISTCHALLENGE_H
#define PSO_QUEST_TQUESTLISTCHALLENGE_H

#include <stddef.h>
#include "types.h"
#include "pso/ui/city/TShopWindowBase.h"

class TWindowMenuIconLine;
struct TWindowMenu;
struct TWindowMessage;

struct QuestListStageEntry {
    s32 title_text;
    s32 description_text;
    s32 confirm_text;
    const char *filename;
};

// update_state's steps (TShopWindowBase::state), named after their handlers. OPEN_LIST builds the stage list, SELECT
// follows its cursor until a stage is picked (CONFIRM) or the list is cancelled (CANCEL, on_cancel), and ACCEPT hands
// the confirmed stage to on_accept.
enum TQuestListChallenge_state {
    CHALLENGE_LIST_STATE_OPEN_LIST = 0,
    CHALLENGE_LIST_STATE_SELECT = 1,
    CHALLENGE_LIST_STATE_CONFIRM = 2,
    CHALLENGE_LIST_STATE_ACCEPT = 3,
    CHALLENGE_LIST_STATE_CANCEL = 4,
};

struct TQuestListChallenge : public TShopWindowBase {
    TQuestListChallenge(TObject *parent, TShopWindowBase *sequence, TObjPlayer *player);
    virtual ~TQuestListChallenge();
    virtual void update_state();
    void close_windows();
    void create_quest_list_window();
    void update_selection();
    void handle_confirm_select();
    void invoke_callback_and_destroy();
    void destroy();
    void state_stub();
    static void reset_globals();

    void (*on_cancel)(TShopWindowBase *);
    void (*on_accept)(TShopWindowBase *);
    TShopWindowBase *sequence;
    TWindowMenu *confirmation;
    TWindowMenuIconLine *list_window;
    TWindowMessage *description_window;
    TWindowMessage *info_window;
    u32 pad_44;
    u32 pad_48;
    s32 shown_index;
    s32 text_group;
    s32 count;
    const QuestListStageEntry *entries;
};

LAYOUT_ASSERT(QuestListStageEntry_size, sizeof(QuestListStageEntry) == 0x10);
LAYOUT_ASSERT(TQuestListChallenge_size, sizeof(TQuestListChallenge) == 0x5C);
LAYOUT_ASSERT(TQuestListChallenge_state_offset, offsetof(TQuestListChallenge, state) == 0x20);
LAYOUT_ASSERT(TQuestListChallenge_callbacks, offsetof(TQuestListChallenge, on_cancel) == 0x28);
LAYOUT_ASSERT(TQuestListChallenge_windows, offsetof(TQuestListChallenge, confirmation) == 0x34);
LAYOUT_ASSERT(TQuestListChallenge_entries, offsetof(TQuestListChallenge, entries) == 0x58);

const char *get_selected_quest_text(void);
void reset_globals2(void);

struct ChallengeWindowExtent {
    f32 dimensions[2];
};

struct ChallengeWindowExtentResource {
    ChallengeWindowExtent extent;
    u32 reserved;
};

#endif

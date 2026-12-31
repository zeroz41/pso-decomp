#ifndef PSO_QUEST_CHALLENGE_TCHALLENGE4PITEMSELECT_H
#define PSO_QUEST_CHALLENGE_TCHALLENGE4PITEMSELECT_H

#include "pso/system/task/TObject.h"
#include "types.h"

class TChallenge4PResult;
struct TObjPlayer;
struct TWindowMenu;

class TChallenge4PItemSelect : public TObject {
public:
    // state, named after run_task's handlers.
    enum state_id {
        STATE_OPEN_MENU = 0,
        STATE_SUBMIT_SELECTED_ITEM = 1,
        STATE_CLOSE_WITH_CALLBACK = 2,
    };

    void close_with_callback();
    void submit_selected_item();
    void open_menu();
    void (*onClosed)(TChallenge4PResult *);
    state_id state;
    s32 waitFrames;
    TChallenge4PResult *result;
    TChallenge4PItemSelect(TObject *parent, TChallenge4PResult *resultOwner);
    TWindowMenu *menu_window;

public:
    virtual ~TChallenge4PItemSelect();
    virtual void run_task();
};

#include <stddef.h>
LAYOUT_ASSERT(ChallengeItemSelectSize, sizeof(TChallenge4PItemSelect) == 0x30);
LAYOUT_ASSERT(ChallengeItemSelectCallback, offsetof(TChallenge4PItemSelect, onClosed) == 0x1C);
LAYOUT_ASSERT(ChallengeItemSelectState, offsetof(TChallenge4PItemSelect, state) == 0x20);
LAYOUT_ASSERT(ChallengeItemSelectTimer, offsetof(TChallenge4PItemSelect, waitFrames) == 0x24);
LAYOUT_ASSERT(ChallengeItemSelectResult, offsetof(TChallenge4PItemSelect, result) == 0x28);
LAYOUT_ASSERT(ChallengeItemSelectWindow, offsetof(TChallenge4PItemSelect, menu_window) == 0x2C);

s32 update_challenge_result_player_locks();
void disable_player_targeting(TObjPlayer *player);
void enable_player_targeting(TObjPlayer *player);

// One selectable item: the first three item-code bytes, stored as words.
struct Challenge4PItemCode {
    s32 type;
    s32 group;
    s32 subtype;
};

#endif

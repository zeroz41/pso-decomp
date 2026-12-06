#ifndef PSO_QUEST_CHALLENGE_TCHALLENGE4PRESULT_H
#define PSO_QUEST_CHALLENGE_TCHALLENGE4PRESULT_H

#include "pso/system/task/TObject.h"
#include "types.h"
#include "pso/item/TItemData.h"

struct TWindowMessagePage;

// TChallenge4PResult::state_1c, named after run_task's handlers. ITEM_SELECT has no handler: the state waits
// while a TChallenge4PItemSelect is open, whose callback (resume_challenge_result_processing) sets
// HANDLE_RESULT_CODE again.
enum TChallenge4PResult_state {
    CHALLENGE4P_RESULT_UPDATE_INPUT = 0,
    CHALLENGE4P_RESULT_HANDLE_RESULT_CODE = 1,
    CHALLENGE4P_RESULT_UPDATE_WAIT_INPUT = 2,
    CHALLENGE4P_RESULT_QUEUE_DESTRUCTION = 3,
    CHALLENGE4P_RESULT_ITEM_SELECT = 4,
    CHALLENGE4P_RESULT_WAIT_FOR_REWARD_MESSAGE = 5,
};

class TChallenge4PResult : public TObject {
public:
    TChallenge4PResult(TObject *parent, u16 slot, s32 resultCode);
    virtual ~TChallenge4PResult();
    void wait_for_reward_message();
    void handle_second_reward();
    void handle_first_reward();
    void finish_result();
    virtual void run_task();
    void show_message(const char *text);
    void handle_third_reward();
    s32 get_slot_index();
    TChallenge4PResult_state state_1c;
    s32 wait_frames;
    u16 slot_index;
    u8 pad_26[2];
    s32 result_code;
    TWindowMessagePage *message_window;
    s32 pad_30;
    TItemData reward_items[3];
    s32 reward_available[3];

public:
    static void create(u16 client, s32 result_code);
    static void clear_slot_entries();
    void set_entry_item(TItemData *item, s32 slot);
    void close_window();
    void init_timer();
    void init_result_state();
    void init();
    void queue_destruction();
    void update_wait_input();
    void handle_result_code();
    void update_input();

public:
    static void update_entries(TItemData *item, s32 slot);
};

#include <stddef.h>
LAYOUT_ASSERT(TChallenge4PResult_size, sizeof(TChallenge4PResult) == 0x7c);
LAYOUT_ASSERT(TChallenge4PResult_state_1c_offset, offsetof(TChallenge4PResult, state_1c) == 0x1c);
LAYOUT_ASSERT(TChallenge4PResult_slot_index_offset, offsetof(TChallenge4PResult, slot_index) == 0x24);
LAYOUT_ASSERT(TChallenge4PResult_message_window_offset, offsetof(TChallenge4PResult, message_window) == 0x2c);

LAYOUT_ASSERT(ChallengeRewardsOffset, offsetof(TChallenge4PResult, reward_items) == 0x34);
LAYOUT_ASSERT(ChallengeRewardFlagsOffset, offsetof(TChallenge4PResult, reward_available) == 0x70);
#endif

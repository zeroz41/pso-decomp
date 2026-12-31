#ifndef PSO_QUEST_CHALLENGE_TCHALLENGE_H
#define PSO_QUEST_CHALLENGE_TCHALLENGE_H

#include "types.h"
#include "pso/system/task/TObject.h"

struct ChallengeRecord;

struct TChallenge : public TObject {
    // state, named after the step functions run_task calls.
    enum state_id {
        STATE_INITIALIZE_WINDOWS = 0,
        STATE_WAIT_FOR_QUEST = 1,
        STATE_UPDATE_ACTIVE = 2,
        STATE_COUNT = 3,
    };

    TChallenge(TObject *parent);
    virtual ~TChallenge();
    virtual void render();
    state_id state;
    s32 frame_count;
    s32 missing_records_timer;
    s32 records_save_pending;
    s32 quest_send_timer; // frames until the selected quest is resent

    virtual void run_task();
    void update_active();
    void wait_for_quest();
    void initialize_windows();
    static TChallenge *create();
    static const char *class_name;
    void set_record_window_mode(s32 mode);
    void show_challenge_record_window(s32 mode);
    void clear_challenge_record_window();
    // slot: a ChallengeRecordSet
    void open_challenge_progress_window(s32 slot);
    // The stages of record set `slot` cleared in `record`, in order.
    s32 count_cleared_stages(ChallengeRecord *record, s32 slot);
    void refresh_challenge_windows();
    void request_missing_challenge_records();
    void send_6x7c_request_all_records();
    void send_6x8A_show_challenge_time_records_window(s32 window_mode);
    void clear_four_slots();
    void restore_challenge_from_save();
    s32 destroy_on_phase_change();
    void update_quest_challenge_state();
    void update_battle_cleanup_flag();
    void create_time_window();
    void update_card_save_info();
    void send_challenge_records();
};

LAYOUT_ASSERT(TChallenge_size, sizeof(TChallenge) == 0x30);

// The "challenge" name with the S/C/Q and N, C, 0-8, E label strings; nothing in the game reads it.
struct ChallengeModeLabels {
    char name[12];
    char letters[3][2];
    const char *labels[17];
};

extern TChallenge *challenge_task;

// 1 while the challenge task is in its running state (2).
inline s32 is_challenge_task_running(void) {
    return challenge_task != NULL && challenge_task->state == 2;
}

extern ChallengeModeLabels challenge_mode_label_table;
#endif

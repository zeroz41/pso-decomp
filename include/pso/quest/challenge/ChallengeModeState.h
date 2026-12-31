#ifndef PSO_QUEST_CHALLENGE_CHALLENGEMODESTATE_H
#define PSO_QUEST_CHALLENGE_CHALLENGEMODESTATE_H

#include "types.h"
#include "pso/quest/challenge/ChallengeRecord.h"

struct TWindowMessage;

// A challenge rank's threshold, set by the quest: a clear time at or under `time` earns
// `award_flags` (checked against the record set's ChallengeStageRank::award_flags).
struct ChallengeRankThreshold {
    s32 time;
    u32 award_flags;
    u32 pad_8[5];
};

// A client's challenge records as received from the server.
struct ChallengeClientRecords {
    s32 present;
    ChallengeRecord records;
};

// A title the quest gives a character whose decoded rank title is `match` (set_cmode_rank_override).
struct ChallengeRankOverride {
    char match[12]; // obfuscated
    char title[12]; // obfuscated
    s32 color;      // ARGB
};

// What the challenge record window shows (ChallengeModeState::record_window_mode): the leader's
// place in the online quest list, sent to the other players. The modes after EP2_PROGRESS show
// the times of one stage: the nine of Episode 1, then the five of Episode 2.
enum challenge_record_window_mode {
    CHALLENGE_RECORD_WINDOW_CLOSED = 0,
    CHALLENGE_RECORD_WINDOW_EP1_PROGRESS = 1,
    CHALLENGE_RECORD_WINDOW_EP2_PROGRESS = 2,
    CHALLENGE_RECORD_WINDOW_MODE_COUNT = 17,
};

// What check_challenge_rank_time / challenge_check_rank_time return and ChallengeModeState::result_rank keeps: the
// index of the rank threshold the clear time reached, or why no prize is given. Named after the prize messages of
// TChallenge4PResult::handle_result_code: "Rank S", "Rank A", "Rank B", "You have already received a prize", "Your
// inventory is full" and "Error !!".
enum challenge_rank_check {
    CHALLENGE_RANK_CHECK_ERROR = -4,
    CHALLENGE_RANK_CHECK_INVENTORY_FULL = -3,
    CHALLENGE_RANK_CHECK_PRIZE_ALREADY_RECEIVED = -2,
    CHALLENGE_RANK_CHECK_NO_PRIZE = -1,
    CHALLENGE_RANK_CHECK_RANK_B = 0,
    CHALLENGE_RANK_CHECK_RANK_A = 1,
    CHALLENGE_RANK_CHECK_RANK_S = 2,
};

// The running challenge-mode session. Both structs are copied with their implicit operator=
// (challenge_settings_defaults resets the session); the copy code fixes the member split.
struct ChallengeModeState {
    s32 stage;                  // indexes the record set's stage times
    f32 exp_multiplier;         // set by the exp_multiplication quest opcode
    s32 current_floor;          // the floor the challenge time window was last made for
    s32 base_time;              // set by the set_cmode_base_time quest opcode
    s32 min_clear_time;         // encoded; challenge_min_clear_time decodes it
    s32 result_rank;            // challenge_rank_check: the rank check_challenge_rank_time gave
    s32 rank_result_color;      // ARGB colour of rank_result_title
    s32 rank_override_count;    // entries of rank_overrides in use
    s32 failed;                 // set once any (or every) player died
    s32 retry_choice;           // the retry menu's answer after a failure
    s32 retry_confirmed;        // set when the retry countdown ran out
    s32 boss_warp_disabled;     // set by the disable_bosswarp_option quest opcode
    s32 solo_play_notice_shown; // the solo play notice closed; it is not shown again
    s32 retry_menu_disabled;    // set by the quest opcode that disables the retry menu
    s32 client_died[4];         // per client: listed in the dead-list window
    s32 record_window_mode;     // challenge_record_window_mode
    TWindowMessage *record_window;
    char rank_result_title[12]; // obfuscated; the title for a character no override matches
    ChallengeRankOverride rank_overrides[16];
    ChallengeRankThreshold rank_thresholds[3];
    ChallengeClientRecords client_records[4];
    s32 client_time_records[4]; // per client, encoded: the time each one reported
};

#include <stddef.h>
LAYOUT_ASSERT(ChallengeClientRecords_size, sizeof(ChallengeClientRecords) == 0x104);
LAYOUT_ASSERT(ChallengeRankOverride_size, sizeof(ChallengeRankOverride) == 0x1C);
LAYOUT_ASSERT(ChallengeModeState_rank_thresholds, offsetof(ChallengeModeState, rank_thresholds) == 0x21C);
LAYOUT_ASSERT(ChallengeModeState_size, sizeof(ChallengeModeState) == 0x690);

extern ChallengeModeState challenge_mode_state;

inline f32 get_challenge_exp_multiplier(void) {
    return challenge_mode_state.exp_multiplier;
}

extern ChallengeModeState challenge_settings_defaults;
// The split-screen challenge (TChallenge4P) keeps its own session and defaults.
extern ChallengeModeState challenge4p_mode_state;

inline f32 get_challenge4p_exp_multiplier(void) {
    return challenge4p_mode_state.exp_multiplier;
}

extern ChallengeModeState challenge_default_settings;

// Split-screen challenge flags, defined in TChallenge4P.cpp.
extern s32 split_screen_challenge_created;
extern s32 split_screen_flag;
extern s32 challenge_mode_active_flag;

s32 record_challenge_stage_clear(s32 seed, u16 card);

// Four-player challenge clear times (ChallengeModeState.cpp).
s32 get_clamped_time_limit();
s32 is_challenge_4p_time_out_of_range(s32 seed);

#endif

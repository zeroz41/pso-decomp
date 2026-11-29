#ifndef PSO_SYSTEM_MAIN_PHASE_H
#define PSO_SYSTEM_MAIN_PHASE_H

// The main phases: indexes of main_phase_table, named after the scene each slot runs.
// Slots 17 and 20 are empty. Phase 0 has no scene either: main() leaves its loop on it and resets the console.
// The ending slots 8, 12 and 16 are not named yet.
// MAIN_PHASE_ONLINE covers the whole online session (lobby and games).
enum main_phase_id {
    MAIN_PHASE_LOGO = 1,
    MAIN_PHASE_TITLE = 2,
    MAIN_PHASE_OPENING_MOVIE = 3,
    MAIN_PHASE_DIALING_SELECT = 4,
    MAIN_PHASE_MAIN_MENU = 5,
    MAIN_PHASE_STORY_SELECT = 6,
    MAIN_PHASE_MULTI_SAVE = 7,
    MAIN_PHASE_TIME_SET = 9,
    MAIN_PHASE_TRIAL_AGREEMENT = 10,
    MAIN_PHASE_ENTER_PASSWORD = 11,
    MAIN_PHASE_LEVEL_SELECT = 13,
    MAIN_PHASE_OFFLINE_GAME = 14,
    MAIN_PHASE_ONLINE = 15,
    MAIN_PHASE_CHAR_SELECT = 18,
    MAIN_PHASE_MODEM_CHECK = 19,
    MAIN_PHASE_ITEM_REVERSE_TECH = 21,
};

#endif

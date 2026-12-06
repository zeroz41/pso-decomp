#ifndef PSO_UI_FRONTEND_GAMEMODESCENE_H
#define PSO_UI_FRONTEND_GAMEMODESCENE_H

// The front-end scenes of the game mode select scene machine (current_game_mode_scene): each is named after the
// scene object TAdMultiChgGameModeGC::create_mode_scene builds for it.
enum game_mode_scene_id {
    GAME_MODE_SCENE_TITLE = 0,
    GAME_MODE_SCENE_LEVEL_SELECT = 1,
    GAME_MODE_SCENE_DIALING_SELECT = 3,
    GAME_MODE_SCENE_STORY_SELECT = 4,
    GAME_MODE_SCENE_SELECT_GAME_MODE = 5,
    GAME_MODE_SCENE_SINGLE_PLY_CHR_SELECT = 6,
    GAME_MODE_SCENE_MULTI_PLY_CHR_SELECT = 7, // TAdMultiPlyChrSelectGC mode 0
    GAME_MODE_SCENE_TIME_SET = 8,
    GAME_MODE_SCENE_MULTI_SAVE = 9,
    GAME_MODE_SCENE_MULTI_CONFIRM = 10,
    GAME_MODE_SCENE_MULTI_CHG_GAME_MODE = 11,
    GAME_MODE_SCENE_MULTI_SEL_GAME_MODE = 12, // TAdMultiSelGameModeGC mode 0
    // The game set-up screen again, from the change menu ("Returning to Game Set Up Selection screen"):
    // TAdMultiSelGameModeGC mode 1 (TAdMultiChgGameModeGC::open_multi_sel_game_mode_change_scene).
    GAME_MODE_SCENE_MULTI_SEL_GAME_MODE_CHANGE = 13,
    // The multi-player character select with the "Save Character Data" title, from the change menu's "Ending game."
    // once check_players_ready: TAdMultiPlyChrSelectGC mode 1.
    GAME_MODE_SCENE_MULTI_PLY_CHR_SAVE = 14,
    GAME_MODE_SCENE_ENTER_SERIAL_ACCESS = 15,
    GAME_MODE_SCENE_ENTER_PASSWORD = 16,
    GAME_MODE_SCENE_LIC_AGREEMENT = 17,
    GAME_MODE_SCENE_VI_CONFIG = 18,
    GAME_MODE_SCENE_LOGO = 19,
    GAME_MODE_SCENE_SN_AK_PASS_CONFIRM = 20,
    GAME_MODE_SCENE_EX_NET_CONFIRM = 21,
    GAME_MODE_SCENE_TRIAL_MODEM_CHK = 22,
    GAME_MODE_SCENE_TRIAL_AGREEMENT = 23,
    // The multi-player character select again, from the change menu ("Returning to Character Selection screen"),
    // after reset_slot_selections: TAdMultiPlyChrSelectGC mode 2.
    GAME_MODE_SCENE_MULTI_PLY_CHR_CHANGE = 24,
    GAME_MODE_SCENE_ENTER_PPP_PASS = 25,
    GAME_MODE_SCENE_PSO_PASS_SAVE = 26,
    GAME_MODE_SCENE_SYSTEM_FILE_CHECK = 27,
    GAME_MODE_SCENE_EP3_EXIST = 28,
    GAME_MODE_SCENE_NONE = 29, // the start value: no scene
};

// Scene change request (game_mode_scene_change_state): the open_*_scene functions set the next scene and
// DESTROY_CURRENT; the frame loop then destroys the current scene object and, a frame later, creates the next one.
enum game_mode_scene_change_state_id {
    GAME_MODE_SCENE_CHANGE_NONE = 0,
    GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT = 1,
    GAME_MODE_SCENE_CHANGE_CREATE_NEXT = 2,
};

#endif

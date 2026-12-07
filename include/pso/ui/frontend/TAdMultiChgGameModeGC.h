#ifndef PSO_UI_FRONTEND_TADMULTICHGGAMEMODEGC_H
#define PSO_UI_FRONTEND_TADMULTICHGGAMEMODEGC_H

#include "pso/system/task/TObject.h"
#include "types.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/frontend/TAdSelectTxtGC.h"

class TAdGuideTxtGC;
class TAdSelectCurGC;

class TAdMultiChgGameModeGC : public TObject {
public:
    static const char *class_name;
    TAdMultiChgGameModeGC(TObject *parent);
    virtual ~TAdMultiChgGameModeGC();
    virtual void run_task();
    virtual void render();

public:
    static s32 check_players_ready(void *_w0);
    static s32 is_input_phase_active();
    static void set_default_camera();
    static void open_dialing_select_scene();
    static void open_level_select_scene();
    static void apply_bgm_col_ctrl(const char *name);
    static void open_pso_pass_save_scene();
    static void open_enter_ppp_pass_scene();
    static void set_mode_18();
    static void open_trial_agreement_scene();
    static void open_ex_net_confirm_scene();
    static void open_sn_ak_pass_confirm_scene();
    static void open_lic_agreement_scene();
    static void open_enter_serial_access_scene();
    static void set_mode_state_0e();
    static void set_mode_state_0d();
    static void open_multi_sel_game_mode_scene();
    static void open_multi_chg_game_mode_scene();
    static void open_multi_confirm_scene();
    static void open_multi_save_scene();
    static void open_time_set_scene();
    static void open_multi_ply_chr_select_scene();
    static void open_single_ply_chr_select_scene();
    static void open_select_game_mode_scene();
    static void open_story_select_scene();
    static void open_title_scene();
    static void create_mode_scene();
    static void open_ep3_exist_scene();
    static void open_enter_password_scene();
    // Init hooks of main_phase_table: build the front-end scene and open one screen.
    static void init_dialing_select_phase();
    static void init_level_select_phase();
    static void init_trial_agreement_phase();
    static void init_enter_password_phase();
    static void init_multi_save_phase();
    static void init_time_set_phase();
    static void init_story_select_phase();
    static void init_title_phase();
    // Load and free entry of game_mode_select_scene_callbacks.
    static void load_scene_resources();
    static void free_scene_resources();
    static void sync_mode_state();

public:
    s32 pad_1C;
    s32 selection;
    s32 prev_selection;
    TAdGuideTxtGC *guide_text;
    TAdSelectCurGC *select_cursor;
};

LAYOUT_ASSERT(TAdMultiChgGameModeGC_size, sizeof(TAdMultiChgGameModeGC) == 0x30);

// Defined in TAdMultiChgGameModeGC_Scenes.cpp. The unload/load pair runs the lobby
// scene hook table (unload halves in reverse, then the load halves): the options and
// time-set screens call it after a language change.
void unload_lobby_scene_resources(void);
void load_lobby_scene_resources(void);
void init_game_mode_select_scene(void);

// The front-end phases' frame loop (main_phase_table), defined in
// TAdMultiChgGameModeGC_Scenes.cpp.
void run_game_mode_select_frame(void);

struct MultiChgGameModeTextLayouts {
    TAdSelectTxtLayout v[3];
};

struct MultiChgGameModePositions {
    NJS_POINT2 v[3];
};

// The scene TAdMultiChgGameModeGC::create_mode_scene makes for multi_chg_game_mode_state, named after the scene
// class the open_*_scene functions ask for.
enum GameModeScene {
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
    GAME_MODE_SCENE_MULTI_SEL_GAME_MODE_CHANGE =
        13, // TAdMultiSelGameModeGC mode 1: the change menu's first entry (set_mode_state_0d)
    GAME_MODE_SCENE_MULTI_PLY_CHR_SELECT_READY =
        14, // TAdMultiPlyChrSelectGC mode 1: the change menu's third entry once check_players_ready
    GAME_MODE_SCENE_ENTER_SERIAL_ACCESS = 15,
    GAME_MODE_SCENE_ENTER_PASSWORD = 16,
    GAME_MODE_SCENE_LIC_AGREEMENT = 17,
    GAME_MODE_SCENE_VI_CONFIG = 18,
    GAME_MODE_SCENE_LOGO = 19,
    GAME_MODE_SCENE_SN_AK_PASS_CONFIRM = 20,
    GAME_MODE_SCENE_EX_NET_CONFIRM = 21,
    GAME_MODE_SCENE_TRIAL_MODEM_CHK = 22,
    GAME_MODE_SCENE_TRIAL_AGREEMENT = 23,
    GAME_MODE_SCENE_MULTI_PLY_CHR_RESELECT =
        24, // TAdMultiPlyChrSelectGC mode 2: the change menu's second entry, after reset_slot_selections
    GAME_MODE_SCENE_ENTER_PPP_PASS = 25,
    GAME_MODE_SCENE_PSO_PASS_SAVE = 26,
    GAME_MODE_SCENE_SYSTEM_FILE_CHECK = 27,
    GAME_MODE_SCENE_EP3_EXIST = 28,
    GAME_MODE_SCENE_NONE = 29, // the start value: no scene
};

extern s32 multi_chr_select_state;
// The game mode state TAdMultiChgGameModeGC::sync_mode_state copies from multi_chg_game_mode_state.
extern GameModeScene chg_game_mode_state_synced;

#endif

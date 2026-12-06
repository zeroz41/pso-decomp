#ifndef PSO_UI_WINDOW_TWINDOWOPTIONCTRL_H
#define PSO_UI_WINDOW_TWINDOWOPTIONCTRL_H

#include "types.h"
#include "pso/system/task/TObject.h"
class TWindowMessageYesNo;

class TAdPlayerLoadGC;
class TWindowBase;
class TWindowMenuIconLine;
struct TWindowMenu;
struct TWindowSoundBalance;
struct TWindowSnapShot;
struct TWindowMessageYesNo;
struct TWindowMessage;
class TSnapshotFileSetup;
struct TWindowSoundBalance;
struct TWindowSnapShot;
struct NJS_POINT2;
class TWindowCheckBox;

// The states of run_task. The entries of the main menu and of the network option menu carry the state they start
// as their value.
enum TWindowOptionCtrl_state {
    OPTION_STATE_INIT = 0,
    OPTION_STATE_OPEN_MAIN_MENU = 1,
    OPTION_STATE_MAIN_MENU = 2,
    OPTION_STATE_OPEN_LANGUAGE = 3,
    OPTION_STATE_LANGUAGE = 4,
    OPTION_STATE_OPEN_BGM_TEST = 5,
    OPTION_STATE_BGM_TEST = 6,
    OPTION_STATE_OPEN_SOUND = 7,
    OPTION_STATE_SOUND = 8,
    OPTION_STATE_OPEN_SOUND_BALANCE = 9,
    OPTION_STATE_SOUND_BALANCE = 10,
    OPTION_STATE_CHECK_SNAPSHOT_FILE = 11,
    OPTION_STATE_READ_SNAPSHOT = 12,
    OPTION_STATE_SNAPSHOT_WINDOW = 13,
    OPTION_STATE_OPEN_CARD_SETUP = 14,
    OPTION_STATE_CARD_SETUP = 15,
    OPTION_STATE_OPEN_NETWORK_OPTION = 16,
    OPTION_STATE_NETWORK_OPTION = 17,
    OPTION_STATE_OPEN_UDP_OPTION = 18,
    OPTION_STATE_UDP_OPTION = 19,
    OPTION_STATE_PROVIDER_OPTION = 20,
    OPTION_STATE_BUY_LICENSE = 21,
    OPTION_STATE_CONFIRM_MENU_UNUSED = 22,
    OPTION_STATE_OPEN_YES_NO = 23,
    OPTION_STATE_YES_NO = 24,
    OPTION_STATE_OPEN_SERIAL_INFO = 25,
    OPTION_STATE_SERIAL_INFO = 26,
    OPTION_STATE_END = 27,
};

struct TWindowOptionCtrl : public TObject {
    TWindowOptionCtrl(TObject *parent);
    virtual ~TWindowOptionCtrl();
    s8 state;
    u8 flags;
    s16 saved_sound_mode; // the sound_mode_option when the window opened
    s16 sound_mode;       // sound_mode_option
    u8 pad_22[0x2];
    s32 dial_selection; // read by TAdDialingSelectGC: 1 network setup, 3 license purchase (web mode), 4 none
    TWindowMenu *main_menu;
    TWindowMenu *sub_menu;
    TWindowMenu *confirm_menu;
    TWindowCheckBox *option_menu;
    TWindowSoundBalance *sound_balance_window;
    TWindowSnapShot *snap_shot_window;
    TWindowMessageYesNo *yes_no_window;
    TWindowBase *serial_info_window;
    TSnapshotFileSetup *card_format_dialog;
    TAdPlayerLoadGC *player_load; // memory-card watcher made by the ctor

    static const char *class_name;
    void set_sound_balance(s16 music_gain, s16 sound_effect_gain);
    void apply_selection_change();
    void init_selection_indices();
    void apply_and_close(s32 bgm_index);
    s32 handle_input(s32 language);
    s32 get_dial_selection();
    int is_finished();
    void set_udp_option(s32 option);
    static s32 get_udp_option(); // 0 auto, 1 UDP on, 2 UDP off
    static const char *text_or_default(const char *text);
    static TWindowMessage *create_serial_info_window(const NJS_POINT2 *pos, s32 kind);
    TWindowMessageYesNo *open_yes_no_window(s32 message_id, s32 index);
    TWindowCheckBox *create_udp_option_menu();
    TWindowMenu *create_sub_menu_window();
    TWindowSnapShot *create_snap_shot_window();
    TWindowSoundBalance *create_sound_balance_window();
    TWindowCheckBox *create_sound_mode_menu();
    TWindowMenu *create_list_window();
    TWindowCheckBox *create_select_menu_window();
    TWindowMenu *create_menu();
    virtual void render();
    virtual void run_task();
    // The password saved in the character file (shown under the saved serial and access key).
    static const char *get_saved_password();
    static const NJS_POINT2 *get_option_entry(int a0);
};

LAYOUT_ASSERT(TWindowOptionCtrl_size, sizeof(TWindowOptionCtrl) == 0x50);
#endif

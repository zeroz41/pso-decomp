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

struct TWindowOptionCtrl : public TObject {
    TWindowOptionCtrl(TObject *parent);
    virtual ~TWindowOptionCtrl();
    s8 state;
    u8 flags;
    s16 saved_sound_mode; // the sound output mode when the window opened
    s16 sound_mode;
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

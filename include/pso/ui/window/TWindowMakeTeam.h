#ifndef PSO_UI_WINDOW_TWINDOWMAKETEAM_H
#define PSO_UI_WINDOW_TWINDOWMAKETEAM_H

#include "types.h"
#include <stddef.h>
#include "pso/system/task/TObject.h"

struct TKeyBoardControl;
class TWindowMenuInfomation;
class TWindowMenu;

// The entry ids of the menu create_menu builds (its labels name them).
enum make_team_entry_id {
    MAKE_TEAM_ENTRY_TEAM_NAME = 0,
    MAKE_TEAM_ENTRY_PASSWORD = 1,
    MAKE_TEAM_ENTRY_PLAY_MODE = 2,
    MAKE_TEAM_ENTRY_DIFFICULTY = 3,
    MAKE_TEAM_ENTRY_REGISTRATION = 4,
};

struct TWindowMakeTeam : public TObject {
    // state, named after what run_task does in each.
    enum state_id {
        STATE_INIT = 0,
        STATE_RETURN_TO_MENU = 1, // close the keyboard or submenu
        STATE_MENU = 2,
        STATE_OPEN_TEAM_NAME_KEYBOARD = 3,
        STATE_TEAM_NAME_KEYBOARD = 4,
        STATE_OPEN_PASSWORD_KEYBOARD = 5,
        STATE_PASSWORD_KEYBOARD = 6,
        STATE_OPEN_PLAY_MODE_MENU = 7,
        STATE_PLAY_MODE_MENU = 8,
        STATE_OPEN_DIFFICULTY_MENU = 9,
        STATE_DIFFICULTY_MENU = 10,
        STATE_DONE = 11,
    };

    TWindowMakeTeam(TObject *parent, s32 kind);
    virtual ~TWindowMakeTeam();
    static const char *class_name;
    u8 state;
    u8 flags;
    s8 mode;       // game_play_mode_id picked for the new game
    s8 difficulty; // difficulty_id picked for the new game
    s32 kind;
    char *name;
    char *password;
    TWindowMenuInfomation *m_menu; // 0x2C: the window create_menu() returns; its entries are marked, disabled and named
    TWindowMenu *sub_menu;
    TKeyBoardControl *keyboard;
    static const char *get_difficulty_label(s8 index);
    static const char *get_mode_label(s8 index);
    s32 get_difficulty();
    u8 get_mode();
    const char *get_name();
    const char *get_password();
    u8 read_mode();
    s32 get_kind();
    int is_closed();
    int is_registered();
    void open_entry(s32 entry);
    void update_difficulty_entry();
    void update_ok_button();
    TWindowMenu *create_difficulty_menu_window();
    TWindowMenu *create_play_mode_menu_window();
    TWindowMenuInfomation *create_menu();
    virtual void render();
    virtual void run_task();
};

LAYOUT_ASSERT(TWindowMakeTeam_flags_offset, offsetof(TWindowMakeTeam, flags) == 0x1D);
LAYOUT_ASSERT(TWindowMakeTeam_mode_offset, offsetof(TWindowMakeTeam, mode) == 0x1E);
LAYOUT_ASSERT(TWindowMakeTeam_field_20_offset, offsetof(TWindowMakeTeam, kind) == 0x20);
LAYOUT_ASSERT(TWindowMakeTeam_size, sizeof(TWindowMakeTeam) == 0x38);
#endif

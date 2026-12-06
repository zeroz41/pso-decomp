#ifndef PSO_UI_WINDOW_TWINDOWSUBOPTION_H
#define PSO_UI_WINDOW_TWINDOWSUBOPTION_H
#include "types.h"
#include "pso/system/task/TObject.h"

struct TWindowMainMenu;
struct TWindowMenu;
class TWindowCheckBox;

// The options of the list, named after their menu texts; the list entry values.
enum game_option_id {
    GAME_OPTION_MAP_DIRECTION = 0,
    GAME_OPTION_BUTTON_CONFIG = 1,
    GAME_OPTION_CURSOR_POSITION = 2,
    GAME_OPTION_MESSAGE_SPEED = 3,
    GAME_OPTION_RUMBLE = 4,
    GAME_OPTION_AUTO_DISCONNECT = 5,
};

// The states of run_task.
enum TWindowSubOption_state {
    SUB_OPTION_STATE_INIT = 0,
    SUB_OPTION_STATE_OPEN_MENU = 1,
    SUB_OPTION_STATE_MENU = 2,
    SUB_OPTION_STATE_OPEN_VALUE_WINDOW = 3,
    SUB_OPTION_STATE_VALUE_WINDOW = 4,
    SUB_OPTION_STATE_CLOSED = 5,
};

// The main menu's "Options" sub-window: a list of the six options and the value window of the
// selected one.
class TWindowSubOption : public TObject {
public:
    TWindowSubOption(TWindowMainMenu *parent, s32 client);
    virtual ~TWindowSubOption();
    void update_photon_selection();
    TWindowMenu *create_option_menu_window();
    TWindowCheckBox *create_option_value_window(s32);
    void update_quest_board_card_flags();
    virtual void render();
    virtual void run_task();
    s8 state;
    u8 vibration; // the rumble option (GAME_OPTION_RUMBLE) as last shown
    u8 pad_1e[0x2];
    s32 client_id;
    TWindowMainMenu *parent;
    TWindowMenu *menu;             // the option list create_option_menu_window makes
    TWindowCheckBox *value_window; // the value window create_option_value_window opens for the selected option
};

LAYOUT_ASSERT(TWindowSubOption_size, sizeof(TWindowSubOption) == 0x30);

#endif

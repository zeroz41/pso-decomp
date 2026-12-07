#ifndef PSO_UI_WINDOW_TCUSTOMIZEMENUCTRL_H
#define PSO_UI_WINDOW_TCUSTOMIZEMENUCTRL_H
#include "types.h"
#include "pso/system/task/TObject.h"

struct TWindowSubCustomEquip;

struct TWindowMainMenu;
struct TWindowSubCustomEquip;
struct TWindowSubCustomSelect;
struct TWindowMessage;
struct PaletteAction;

// The main menu's customize submenu (MAIN_MENU_ITEM_ACTION_PALETTE and its _DISABLED twin): the custom
// equip list, the custom select window it opens and a help window.
class TCustomizeMenuCtrl : public TObject {
public:
    // state, named after what run_task does in each.
    enum state_id {
        STATE_INIT = 0,
        STATE_CLOSE_SELECT = 1, // close the custom select window, back to the equip list
        STATE_EQUIP_LIST = 2,
        STATE_OPEN_SELECT = 3,
        STATE_SELECT = 4,
        STATE_CLOSED = 5,
    };

    TCustomizeMenuCtrl(TWindowMainMenu *parent, s32 client);
    virtual ~TCustomizeMenuCtrl();
    void update_customize_help_text(const PaletteAction *ev);
    virtual void render();
    virtual void run_task();
    u8 state;
    u8 pad_1D[0x3];
    s32 client_id;
    TWindowMainMenu *main_menu;
    TWindowSubCustomEquip *custom_equip;
    TWindowSubCustomSelect *custom_select;
    TWindowMessage *help_window;
    u16 help_kind; // action_palette_mode of the action the help window describes
    u16 help_id;   // its slot
};

LAYOUT_ASSERT(TCustomizeMenuCtrl_size, sizeof(TCustomizeMenuCtrl) == 0x38);

#endif

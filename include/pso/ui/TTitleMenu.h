#ifndef PSO_UI_TTITLEMENU_H
#define PSO_UI_TTITLEMENU_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"

// TTitleMenu::state.
enum title_menu_state_id {
    TITLE_MENU_PROMPT = 0,    // update_title_prompt: pulses the prompt until START
    TITLE_MENU_CURSOR = 1,    // handle_cursor_input
    TITLE_MENU_CONFIRMED = 2, // the player confirmed a menu entry
};

class TTitleMenu : public TObject {
public:
    TTitleMenu(TObject *parent);
    virtual ~TTitleMenu();
    virtual void render();
    virtual void run_task();
    s32 get_cursor();
    // Whether the player confirmed a menu entry (TITLE_MENU_CONFIRMED).
    s32 is_title_choice_confirmed();
    void draw_record_with_camera(s32 record, s32 camera);
    void update_title_prompt();
    void handle_cursor_input();
    // Field names are inferred from use: run_task switches on state,
    // handle_cursor_input wraps cursor in 0..3, render passes color to set_constant_material,
    // update_title_prompt pulses color.a with frame.
    TObject *owner;
    s32 cursor;
    title_menu_state_id state;
    NJS_ARGB color;
    s32 frame;
};

LAYOUT_ASSERT(TTitleMenu_size, sizeof(TTitleMenu) == 0x3C);

// The title menu's release and load hooks in lobby_load_callback_table; both do nothing.
void free_title_menu_resources();
void load_title_menu_resources();

#endif

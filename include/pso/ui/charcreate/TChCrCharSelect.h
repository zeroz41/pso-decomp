#ifndef PSO_UI_CHARCREATE_TCHCRCHARSELECT_H
#define PSO_UI_CHARCREATE_TCHCRCHARSELECT_H

#include "pso/system/task/TObject.h"
#include "types.h"

// TChCrCharSelect::input_mode: the index of run_task's handler table.
enum char_select_input_mode_id {
    CHAR_SELECT_INPUT_CURSOR = 0,          // handle_cursor_input: moves selected_char_index
    CHAR_SELECT_INPUT_MENU = 1,            // handle_menu_input: moves selected_slot_index
    CHAR_SELECT_INPUT_APPLY_SELECTION = 2, // tick_and_apply_selection
};

class TChCrCharSelect : public TObject {
public:
    static const char *name;
    static char_select_input_mode_id input_mode;
    static s32 selected_slot_index;
    static s32 selected_char_index;
    TChCrCharSelect(TObject *parent);
    virtual ~TChCrCharSelect();
    virtual void run_task();

public:
    void wrap_slot_index_to_range();
    void clamp_slot_index_to_range();
    void handle_cursor_input();
    void handle_menu_input();
    void init_widgets();
    static TChCrCharSelect *create(TObject *parent);
    static void init_and_create(TObject *parent);
    static void reset_proportions();
    static char_select_input_mode_id get_input_mode();
    static int get_selected_char();
    static int get_instance();

public:
    void tick_and_apply_selection();

    s32 apply_delay;
};

LAYOUT_ASSERT(TChCrCharSelect_size, sizeof(TChCrCharSelect) == 0x20);

// The class id of a character select slot (char_select_class_id_table).
int get_char_select_class_id(int index);

struct ClassGroupRange {
    s32 min;
    s32 max;
};

inline char_select_input_mode_id TChCrCharSelect::get_input_mode() {
    return input_mode;
}

inline int TChCrCharSelect::get_selected_char() {
    return selected_char_index;
}

inline int TChCrCharSelect::get_instance() {
    return selected_slot_index;
}

#endif

#ifndef PSO_UI_CHARCREATE_TCHCRCHARSELECT_H
#define PSO_UI_CHARCREATE_TCHCRCHARSELECT_H

#include "pso/system/task/TObject.h"
#include "types.h"

class TChCrCharSelect : public TObject {
public:
    static const char *name;
    static s32 input_mode;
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
    static int get_selected_index();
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

#endif

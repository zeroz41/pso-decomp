#ifndef PSO_ITEM_TOBJITEMNAMESELECT_H
#define PSO_ITEM_TOBJITEMNAMESELECT_H

#include "pso/system/task/TObject.h"
#include "types.h"

struct TWindowMenu;
struct TWindowMessage;

class TObjItemNameSelect : public TObject {
public:
    TWindowMenu *selection_menu;
    TWindowMessage *message_window;

    TObjItemNameSelect(TObject *parent);
    virtual ~TObjItemNameSelect();

    static TObjItemNameSelect *create(TObject *parent);
    static void set_selection_index(int index);
    static s32 get_selected_value();
    static const char *get_selected_name();
    s32 get_result();
};

#endif

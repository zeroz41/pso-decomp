#ifndef PSO_UI_HUD_TOBJRADERICON_H
#define PSO_UI_HUD_TOBJRADERICON_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

struct TObjRaderIcon : public TObjBase {
    TObjRaderIcon(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjRaderIcon();

    // Values of icon_type (the set data editor's "SELECT A TYPE" names).
    enum icon_type_id {
        ICON_TYPE_KEY = 0,  // green when all its switches are set, else red
        ICON_TYPE_FREE = 1, // the fixed color
    };

    s32 icon_type;    // set_params[0], an icon_type_id (s32: the clamp reads raw values)
    s32 switch_count; // set_params[1] high half: how many switches (0-12)
    s32 first_switch; // set_params[1] low half: the first switch id
    f32 size;         // scale.x: the gate's size on the radar
    u32 color;        // set_params[2]: ARGB of the fixed color
    virtual void render();
    virtual void run_task();
    void initialize_from_placement();
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjRaderIcon_size, sizeof(TObjRaderIcon) == 0xA4);

#endif

#ifndef PSO_OBJECT_KEY_TOKEYCOL_H
#define PSO_OBJECT_KEY_TOKEYCOL_H

#include "types.h"
#include "pso/object/key/TOKey.h"

// An invisible floor switch: held on while a player stands within
// activate_range (10 plus set param 1).
class TOKeyCol : public TOKey {
public:
    TOKeyCol(TObject *parent, ObjectSetData *set_data);
    virtual ~TOKeyCol();
    virtual void run_task();
    virtual void render();
    virtual s32 is_confirm_pressed();
    virtual void update_switch_on();
    virtual void update_switch_off();
    virtual void trigger_activate_sound();
    virtual void trigger_deactivate_sound();
    virtual void debug_draw_key_extra();
    void send_switch_changed(s32 flags);
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TOKeyCol_size, sizeof(TOKeyCol) == 0xE8);
#endif

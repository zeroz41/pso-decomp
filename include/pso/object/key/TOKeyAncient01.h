#ifndef PSO_OBJECT_KEY_TOKEYANCIENT01_H
#define PSO_OBJECT_KEY_TOKEYANCIENT01_H

#include "types.h"
#include "pso/object/key/TOKey.h"

// The ruins floor switch (fd_obj_n_switch): plays its press motion while
// off and draws the pressed pose once on. Set param 5 picks one of its
// texture variants.
class TOKeyAncient01 : public TOKey {
public:
    TOKeyAncient01(TObject *parent, ObjectSetData *set_data);
    virtual ~TOKeyAncient01();
    virtual void render();
    virtual void update_switch_on();
    virtual void update_switch_off();
    virtual void debug_draw_key_extra();
    static TObjBase *create(ObjectSetData *set_data);
    static void free_shared_resources();
    static void load_resources();
};

LAYOUT_ASSERT(TOKeyAncient01_size, sizeof(TOKeyAncient01) == 0xE8);
#endif

#ifndef PSO_OBJECT_LAB_TOBJLABODESIGNBASE_H
#define PSO_OBJECT_LAB_TOBJLABODESIGNBASE_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/BmlResourceDescriptor.h"

struct BmlResource;
struct TObjMapCsn;
struct ObjectSetData;

struct TObjLaboDesignBase : public TObjCollidable {
    static const char *class_name;
    TObjLaboDesignBase(TObject *parent, ObjectSetData *set_data, s32 state);
    virtual ~TObjLaboDesignBase();
    virtual void run_task();
    virtual void render();
    virtual s32 update_object_view_visibility(f32, f32);
    void render_model();
    void draw_node_tree(NJS_OBJECT *node);
    BmlResource *model_resource;
    s32 state;
    f32 view_depth; // update_object_view_visibility's arguments (400, 50)
    f32 view_radius;
    TObjMapCsn *map_csn;
    // create with state 0, create_stateN with state N: the design the model
    // and collision come from.
    static TObjBase *create(ObjectSetData *set_data);
    static TObjBase *create_state1(ObjectSetData *set_data);
    static TObjBase *create_state2(ObjectSetData *set_data);
    static TObjBase *create_state3(ObjectSetData *set_data);
    static TObjBase *create_state4(ObjectSetData *set_data);
    static TObjBase *create_state5(ObjectSetData *set_data);
};

// The archives load_labo_design_object_table loads, by design (state).
extern BmlResource *labo_design_object_table[6];
CollisionBody *get_labo_design_entry(int design);
BmlResource *get_labo_design_object(int design);

LAYOUT_ASSERT(TObjLaboDesignBase_size, sizeof(TObjLaboDesignBase) == 0xC0);

void load_labo_design_object_table(void);
void free_object_table();

// Archive descriptors of the six laboratory design objects, by object id.
struct LaboDesignObjectEntry {
    s32 id;
    BmlResourceDescriptor *descriptor;
};

#endif

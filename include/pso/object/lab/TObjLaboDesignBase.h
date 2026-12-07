#ifndef PSO_OBJECT_LAB_TOBJLABODESIGNBASE_H
#define PSO_OBJECT_LAB_TOBJLABODESIGNBASE_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/BmlResourceDescriptor.h"

struct BmlResource;
struct TObjMapCsn;
struct ObjectSetData;

// The laboratory furniture a TObjLaboDesignBase shows, named after its model archive.
enum labo_design_id {
    LABO_DESIGN_COMPUTER_ARMY = 0,  // bm_obj_comp_army.bml
    LABO_DESIGN_COMPUTER_NORM = 1,  // bm_obj_comp_norm.bml
    LABO_DESIGN_DESK = 2,           // bm_obj_desk.bml
    LABO_DESIGN_PARTITION_ARMY = 3, // bm_obj_partition_army.bml
    LABO_DESIGN_PARTITION_NORM = 4, // bm_obj_partition_norm.bml
    LABO_DESIGN_TABLE = 5,          // bm_obj_table_labo.bml
    LABO_DESIGN_COUNT = 6,
};

struct TObjLaboDesignBase : public TObjCollidable {
    static const char *class_name;
    TObjLaboDesignBase(TObject *parent, ObjectSetData *set_data, labo_design_id design_id);
    virtual ~TObjLaboDesignBase();
    virtual void run_task();
    virtual void render();
    virtual s32 update_object_view_visibility(f32, f32);
    void render_model();
    void draw_node_tree(NJS_OBJECT *node);
    BmlResource *model_resource;
    labo_design_id design;
    f32 view_depth; // update_object_view_visibility's arguments (400, 50)
    f32 view_radius;
    TObjMapCsn *map_csn;
    // Each factory builds one design (create: LABO_DESIGN_COMPUTER_ARMY), the model and collision come from it.
    static TObjBase *create(ObjectSetData *set_data);
    static TObjBase *create_computer_norm(ObjectSetData *set_data);
    static TObjBase *create_desk(ObjectSetData *set_data);
    static TObjBase *create_partition_army(ObjectSetData *set_data);
    static TObjBase *create_partition_norm(ObjectSetData *set_data);
    static TObjBase *create_table(ObjectSetData *set_data);
};

// The archives load_labo_design_object_table loads, by design.
extern BmlResource *labo_design_object_table[LABO_DESIGN_COUNT];
CollisionBody *get_labo_design_entry(labo_design_id design);
BmlResource *get_labo_design_object(labo_design_id design);

LAYOUT_ASSERT(TObjLaboDesignBase_size, sizeof(TObjLaboDesignBase) == 0xC0);

void load_labo_design_object_table(void);
void free_object_table();

// Archive descriptors of the six laboratory design objects, by object id.
struct LaboDesignObjectEntry {
    s32 id;
    BmlResourceDescriptor *descriptor;
};

#endif

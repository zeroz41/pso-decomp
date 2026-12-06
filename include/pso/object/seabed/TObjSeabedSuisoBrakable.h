#ifndef PSO_OBJECT_SEABED_TOBJSEABEDSUISOBRAKABLE_H
#define PSO_OBJECT_SEABED_TOBJSEABEDSUISOBRAKABLE_H

#include "types.h"
#include "pso/object/cave/TORockCaveBrakable.h"
#include "pso/render/NinjaUtil.h"
#include "pso/system/BmlResourceDescriptor.h"

struct BmlResource;
struct NJS_TEXLIST;
struct NJS_MOTION;

// TObjSeabedSuisoBrakable::kind, named after the whole model of each break set.
enum TObjSeabedSuisoBrakable_kind {
    SEABED_SUISO_BRAKABLE_TANK_L2 = 0, // suisou_l2_obj1.gj
    SEABED_SUISO_BRAKABLE_TANK_C2 = 1, // suisou_c2koware_obj1.gj
    SEABED_SUISO_BRAKABLE_MONITOR = 2, // kowaremoni_obj.gj
};

// The seabed's breakable tank (object 0x224): one of three models, broken
// into TObjSuisoChip debris. Its statics hold the seabed tank resources
// that TObjSeabedSuiso_CH draws from too.
struct TObjSeabedSuisoBrakable : public TORockCaveBrakable {
    TObjSeabedSuisoBrakable(ObjectSetData *set_data);
    virtual ~TObjSeabedSuisoBrakable();
    virtual void render();
    virtual void pre_draw();
    virtual void throw_debris();
    virtual void spawn_break_effect();
    virtual void run_demo_task();
    void init_model();
    s32 kind; // TObjSeabedSuisoBrakable_kind: abs(set_params[1]) clamped, the model and chip set

    static void *create_instance(ObjectSetData *set_data);
    static void free_static_resources();
    static void load_resources();
    static s32 get_texture_entry(int index);
    static NJS_OBJECT *get_model12_node(int index);
    static NJS_OBJECT *get_model13_node(int index);
    static void notify_break(NJS_OBJECT *node);
    static NJS_MOTION *get_bml_motion_by_index(s32 index);
    static NJS_TEXLIST *get_texlist(int index); // the one texture list, whatever the index
    static NJS_OBJECT *get_model(int index);

    static const char *class_name;
    static BmlResource *bml_resource;
    static NJS_TEXLIST *texture_list;
    static s32 texture_entries[5]; // the scrolled textures, by name
    static NJS_OBJECT *model12_nodes[3];
    static NJS_OBJECT *model13_nodes[3];
    static s32 last_uv_scroll_tick;
};

LAYOUT_ASSERT(TObjSeabedSuisoBrakable_size, sizeof(TObjSeabedSuisoBrakable) == 0xC0);

// The textures whose UVs the tanks scroll, by name, in the lower and the
// upper seabed's texture archive.
struct SeabedSuisoTextureNames {
    const char *name[5];
};

// The tank archives and texture files of the upper and the lower seabed.
extern BmlResourceDescriptor bm_obj_seabed_suiso_resource_descriptor;
extern BmlResourceDescriptor bm_obj_seabed_suiso_2_resource_descriptor;
extern const SeabedSuisoTextureNames seabed_suiso_texture_names;
extern const SeabedSuisoTextureNames seabed_suiso_2_texture_names;

#endif

#ifndef PSO_OBJECT_FENCE_TOFENCEANCIENT01_H
#define PSO_OBJECT_FENCE_TOFENCEANCIENT01_H

#include "types.h"
#include "pso/object/fence/TOFenceBase.h"

struct NJS_TEXLIST;

struct BmlResource;

// The Ruins' 4x2 fence (fd_obj_n_saku_4x2).
struct TOFenceAncient01 : public TOFenceBase {
    TOFenceAncient01(TObject *parent, ObjectSetData *set_data);
    virtual ~TOFenceAncient01();
    virtual void open();
    virtual void close();
    virtual void update_demo();

    static TObjBase *create(ObjectSetData *set_data);
    static void unload_resources();
    static void load_resources();

    static const char *class_name;
    static BmlResource *model_resource;
    static NJS_TEXLIST **texlists; // read_texture_variant's four texture lists
    static const char texture_file_b[];
    static const char texture_file_g[];
    static const char texture_file_p[];
};

LAYOUT_ASSERT(TOFenceAncient01_size, sizeof(TOFenceAncient01) == 0xD8);
#endif

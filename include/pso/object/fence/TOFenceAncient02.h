#ifndef PSO_OBJECT_FENCE_TOFENCEANCIENT02_H
#define PSO_OBJECT_FENCE_TOFENCEANCIENT02_H

#include "types.h"
#include "pso/object/fence/TOFenceBase.h"

struct NJS_TEXLIST;

struct BmlResource;

// The Ruins' 6x2 fence (fd_obj_n_saku_6x2).
struct TOFenceAncient02 : public TOFenceBase {
    TOFenceAncient02(TObject *parent, ObjectSetData *set_data);
    virtual ~TOFenceAncient02();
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

LAYOUT_ASSERT(TOFenceAncient02_size, sizeof(TOFenceAncient02) == 0xD8);
#endif

#ifndef PSO_OBJECT_WRECK_TOWRECKANCIENT_H
#define PSO_OBJECT_WRECK_TOWRECKANCIENT_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/TObjChip.h"

struct BmlResource;
struct BmlResourceDescriptor;

struct AncientWreckDebrisOffsets {
    Vec offsets[9];
};

LAYOUT_ASSERT(AncientWreckDebrisOffsets_size, sizeof(AncientWreckDebrisOffsets) == 0x6C);

extern "C" {
extern BmlResourceDescriptor bm_o_wreck_ancient_resource_descriptor;
extern BmlResourceDescriptor wreck_ancient_resource_descriptor;
extern BmlResource *wreck_ancient_bml_resource;
extern BmlResource *wreck_ancient_brakable_bml_resource;
extern const AncientWreckDebrisOffsets wreck_ancient_brakable_debris_table;
extern const TObjChipParams wreck_ancient_brakable_debris_param_table;
}

struct TOWreckAncient : public TObjColli {
    static const CollisionBody collision_body_templates[7];
    TOWreckAncient(s32 model_index);
    virtual ~TOWreckAncient();
    virtual void render();
    static void free_statics();
    static void load_resources();
    // inferred: render passes both to update_object_view_visibility(far_depth, radius).
    f32 view_far_depth;
    f32 view_radius;
};

LAYOUT_ASSERT(TOWreckAncient_size, sizeof(TOWreckAncient) == 0xB4);

#endif

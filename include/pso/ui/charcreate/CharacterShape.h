#ifndef PSO_UI_CHARCREATE_CHARACTERSHAPE_H
#define PSO_UI_CHARCREATE_CHARACTERSHAPE_H
#include "types.h"
#include "pso/object/base/TObjMotion.h"

// The model node tables make_node_flag_table fills for the shown model and for each shape sample.
struct CreationHeadModelStates {
    NodeFlagEntry nodes[5];
};

struct CreationBodyModelStates {
    NodeFlagEntry nodes[65];
};

LAYOUT_ASSERT(CreationHeadModelStates_size, sizeof(CreationHeadModelStates) == 0x28);
LAYOUT_ASSERT(CreationBodyModelStates_size, sizeof(CreationBodyModelStates) == 0x208);

struct CreationShapePoint {
    f32 width, height;
};

struct CreationShapeTriangle {
    s32 sample[3];
};

struct CreationShapeBlend {
    s32 region;
    f32 weights[3];
    NodeFlagEntry *destination, *sources[3];
};

void reset_creation_body_shapes();
void reset_creation_head_shapes();
#endif

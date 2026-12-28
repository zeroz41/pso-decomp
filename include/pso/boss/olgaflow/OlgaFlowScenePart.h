#ifndef PSO_BOSS_OLGAFLOW_OLGAFLOWSCENEPART_H
#define PSO_BOSS_OLGAFLOW_OLGAFLOWSCENEPART_H

#include "types.h"

struct NJS_MOTION;
struct NJS_TEXLIST;
struct NJS_OBJECT;

struct OlgaFlowScenePart {
    NJS_OBJECT *model;
    NJS_TEXLIST *texture;
    NJS_MOTION *motion;
};

LAYOUT_ASSERT(OlgaFlowScenePart_size, sizeof(OlgaFlowScenePart) == 0xC);

#endif

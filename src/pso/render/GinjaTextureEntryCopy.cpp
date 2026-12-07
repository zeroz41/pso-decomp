#include <ginja/GinjaMaterialState.h>
#include "pso/render/GinjaTextureEntryCopy.h"

LAYOUT_ASSERT(NJS_TEXNAMESize, sizeof(NJS_TEXNAME) == 0xC);

void copy_ginja_texture_entry(NJS_TEXNAME *destination, NJS_TEXNAME *source) {
    *destination = *source;
}

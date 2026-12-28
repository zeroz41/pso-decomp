#include "types.h"
#include "pso/technique/TechniqueRingwaveList.h"

// The technique ringwave texture names and their list.

// clang-format off
NJS_TEXNAME technique_ringwave_texnames[9] = {
    {"f032_lightning01", 0, 0}, {"f064_ring01", 0, 0}, {"f064_ring02", 0, 0},
    {"f064_ring03", 0, 0}, {"f064_ring04", 0, 0}, {"f064_ring05", 0, 0},
    {"f064_ring06", 0, 0}, {"f064_ring07", 0, 0}, {"f064_ring08", 0, 0},
};
// clang-format on

NJS_TEXLIST technique_ringwave_texture_list = { technique_ringwave_texnames, 9 };

#include "types.h"
#include "pso/technique/TechniqueRingwaveList.h"

// The technique ringwave texture names and their list.

__declspec(section ".rodata") char technique_ringwave_texname_lightning01[17] ATTRIBUTE_ALIGN(4) = "f032_lightning01";
__declspec(section ".rodata") char technique_ringwave_texname_ring01[12] ATTRIBUTE_ALIGN(4) = "f064_ring01";
__declspec(section ".rodata") char technique_ringwave_texname_ring02[12] ATTRIBUTE_ALIGN(4) = "f064_ring02";
__declspec(section ".rodata") char technique_ringwave_texname_ring03[12] ATTRIBUTE_ALIGN(4) = "f064_ring03";
__declspec(section ".rodata") char technique_ringwave_texname_ring04[12] ATTRIBUTE_ALIGN(4) = "f064_ring04";
__declspec(section ".rodata") char technique_ringwave_texname_ring05[12] ATTRIBUTE_ALIGN(4) = "f064_ring05";
__declspec(section ".rodata") char technique_ringwave_texname_ring06[12] ATTRIBUTE_ALIGN(4) = "f064_ring06";
__declspec(section ".rodata") char technique_ringwave_texname_ring07[12] ATTRIBUTE_ALIGN(4) = "f064_ring07";
__declspec(section ".rodata") char technique_ringwave_texname_ring08[12] ATTRIBUTE_ALIGN(4) = "f064_ring08";

// clang-format off
NJS_TEXNAME technique_ringwave_texnames[9] = {
    {technique_ringwave_texname_lightning01, 0, 0}, {technique_ringwave_texname_ring01, 0, 0}, {technique_ringwave_texname_ring02, 0, 0},
    {technique_ringwave_texname_ring03, 0, 0}, {technique_ringwave_texname_ring04, 0, 0}, {technique_ringwave_texname_ring05, 0, 0},
    {technique_ringwave_texname_ring06, 0, 0}, {technique_ringwave_texname_ring07, 0, 0}, {technique_ringwave_texname_ring08, 0, 0},
};
// clang-format on

NJS_TEXLIST technique_ringwave_texture_list = { technique_ringwave_texnames, 9 };

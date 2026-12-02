#ifndef GINJA_MATERIALALPHACOMPARE_H
#define GINJA_MATERIALALPHACOMPARE_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

// The alpha compare reference Ginja materials draw with (0xBF at boot).
extern s32 material_alpha_compare_reference;

void set_material_alpha_compare_reference(s32 reference);

#ifdef __cplusplus
}
#endif

#endif

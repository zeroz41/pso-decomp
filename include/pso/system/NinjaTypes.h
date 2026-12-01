#ifndef PSO_SYSTEM_NINJATYPES_H
#define PSO_SYSTEM_NINJATYPES_H

#include <ginja/NinjaTypes.h>

// Copies the four channels of `src` into `dst`.
void copy_argb(NJS_ARGB *dst, NJS_ARGB *src);

#ifdef __cplusplus
void copy_model_node(NJS_OBJECT *dst, const NJS_OBJECT *src);
#endif

#endif

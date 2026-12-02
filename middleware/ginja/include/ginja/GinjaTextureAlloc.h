#ifndef GINJA_GINJATEXTUREALLOC_H
#define GINJA_GINJATEXTUREALLOC_H

#include "types.h"
#include <ginja/GinjaTypedefs.h>

#ifdef __cplusplus
extern "C" {
#endif


// init_ginja_texture_header, then allocates the texel buffer when that succeeds (returns 0).
s32 init_texture_header_and_alloc(GinjaTextureHeader *header, u32 width, u32 height, u32 format);

#ifdef __cplusplus
}
#endif

#endif

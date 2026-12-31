#ifndef GINJA_GVMTEXTUREARCHIVE_H
#define GINJA_GVMTEXTUREARCHIVE_H

#include "types.h"
#include <ginja/GinjaTypedefs.h>

#ifdef __cplusplus
extern "C" {
#endif


s32 load_gvm_texture_archive(void *archive, NJS_TEXLIST *list);
void bind_texture_name_table(NJS_TEXLIST *list, NJS_TEXNAME *entries, const char *names, s32 count);

#ifdef __cplusplus
}
#endif

#endif

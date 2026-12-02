#ifndef GINJA_GINJAMODEL_H
#define GINJA_GINJAMODEL_H
#ifndef TYPES_H
#include "types.h"
#endif
#include <ginja/GinjaTypedefs.h>

#ifdef __cplusplus
extern "C" {
#endif

// One vertex array of a model; the list ends with attribute 0xFF.
struct GinjaVertexArray {
  u8 attribute; /* index into ginja_vertex_attributes */
  u8 stride;
  u16 count;
  u8 pad_04[4];
  void *data;
  u32 size; /* stride * count bytes */
};
typedef struct GinjaDrawRecord {
  GinjaParameter *parameters;
  u32 parameter_count;
  void *display_list;
  u32 display_list_size;
} GinjaDrawRecord;
struct GinjaModel {
  GinjaVertexArray *vertices;
  u32 reserved04;
  GinjaDrawRecord *primary;
  GinjaDrawRecord *secondary;
  u16 primary_count;
  u16 secondary_count;
};
LAYOUT_ASSERT(GinjaDrawRecordSize, sizeof(GinjaDrawRecord) == 0x10);
LAYOUT_ASSERT(GinjaModelPrefixSize, sizeof(GinjaModel) == 0x14);
#ifdef __cplusplus
}
#endif

#endif

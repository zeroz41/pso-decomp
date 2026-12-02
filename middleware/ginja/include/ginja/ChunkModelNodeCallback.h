#ifndef GINJA_CHUNKMODELNODECALLBACK_H
#define GINJA_CHUNKMODELNODECALLBACK_H

#include "types.h"
#include <ginja/GinjaTypedefs.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*ChunkModelNodeCallback)(NJS_OBJECT *);

// Called for every node the chunk model draw visits (0 = none).
void set_chunk_model_node_callback(ChunkModelNodeCallback callback);
extern ChunkModelNodeCallback chunk_model_node_callback;

#ifdef __cplusplus
}
#endif

#endif

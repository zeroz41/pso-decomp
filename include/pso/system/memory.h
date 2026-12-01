#ifndef PSO_SYSTEM_MEMORY_H
#define PSO_SYSTEM_MEMORY_H

#include "types.h"
#include <ginja/memory.h>
#include <ginja/MemoryMove.h>

// The game's global array new and delete: new[] takes its block (array header included) from xmalloc,
// delete[] hands a non-null block back to xfree.
void *operator new[](size_t size);
void operator delete[](void *allocation) throw();

void safe_free(void *allocation);

#endif

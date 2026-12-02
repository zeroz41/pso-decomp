#ifndef GINJA_ALLOCATORCALLBACKS_H
#define GINJA_ALLOCATORCALLBACKS_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

// An allocator's entry points; xmalloc, xfree and xcalloc call slots 0-2 of global_allocator, and
// sys_allocator_func_table fills all four with the system heap's functions.
typedef struct AllocatorCallbacks {
    void *(*allocate)(u32 size);
    void (*release)(void *ptr);
    void *(*allocate_zeroed)(s32 count, s32 size);
    void *(*reallocate)(void *ptr, u32 size);
} AllocatorCallbacks;

extern const AllocatorCallbacks *global_allocator;

#ifdef __cplusplus
}
#endif

#endif

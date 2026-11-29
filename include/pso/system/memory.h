#ifndef PSO_SYSTEM_MEMORY_H
#define PSO_SYSTEM_MEMORY_H

#include "types.h"

// The game's global array new and delete: new[] takes its block (array header included) from xmalloc,
// delete[] hands a non-null block back to xfree.
void *operator new[](size_t size);
void operator delete[](void *allocation) throw();

void move_words(void *destination, const void *source, s32 count);

void safe_free(void *allocation);
void xfree(void *p);
void * xmalloc(u32 bytes);
void *xcalloc(s32 count, s32 size);

void fill_memory(void *p, u8 c, u32 n);
void init_system_heap_and_global_allocator(u8 *start, s32 size);

// The system heap's entry points (sys_allocator_func_table).
void *sys_alloc(u32 size);
void free_to_sys_heap(void *ptr);
void *sys_calloc(s32 count, s32 size);
void *sys_heap_realloc(void *ptr, u32 size);

#endif

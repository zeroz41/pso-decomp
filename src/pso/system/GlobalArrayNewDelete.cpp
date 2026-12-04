#include "types.h"
#include "pso/system/memory.h"

void *operator new[](size_t size) {
    return xmalloc(size);
}

void operator delete[](void *allocation) throw() {
    if (allocation != NULL) {
        xfree(allocation);
    }
}

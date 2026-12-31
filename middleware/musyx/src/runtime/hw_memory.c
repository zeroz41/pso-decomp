#include <musyx/runtime/musyx_internal.h>

#ifdef __cplusplus
extern "C" {
#endif

f32* salMalloc(s32 bytes) {
    return (f32 *)salHooks.malloc(bytes);
}

void salFree(void *addr) {
    salHooks.free(addr);
}

#ifdef __cplusplus
}
#endif

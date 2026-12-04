#include "types.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/BmlResource.h"

s32 BmlResource::get_arena_offset() {
    return arena_offset;
}

SystemSaveData *TAdSinglePlyChrSelectGC::get_global_state() {
    return system_save_payload;
}

#include "types.h"
#include "pso/system/debug_print.h"
#include "pso/system/memory.h"
#include "pso/network/TProtocol.h"
#include "pso/quest/GlobalNewDelete.h"
#include "pso/quest/TQuestListVM.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/object/base/TObjAction.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/player/TPlyDispData.h"

// One TU: its .sdata holds enable_v2_features, its .data the TGlobalNewDeleteObject vtable.
int enable_v2_features = 1;

void *alloc(u32 size) {
    return xmalloc(size);
}

u8 *alloc_zeroed_array(s32 count, s32 size) {
    return (u8 *)xcalloc(count, size);
}

void safe_free(void *allocation) {
    if (allocation != NULL) {
        xfree(allocation);
    }
}

void *operator new(size_t size) {
    return xmalloc(size);
}

void operator delete(void *p) throw() {
    xfree(p);
}

void init_quest_vm_stub(void) {}

void debug_printf(const char *format, ...) {}

void debug_print(const char *text) {}

TQuestVmDownLoadServer *get_quest_vm_download_server(void) {
    return quest_vm_download_server_instance;
}

void TQuestListVM::reset() {
    decrypted_quest_buffer = NULL;
}

u8 *TQuestListVM::get_quest_bin() {
    return decrypted_quest_buffer;
}

player_stats *TObjAction::get_stats() {
    return stat_block;
}

// The unit's global TGlobalNewDeleteObject: __sinit constructs it and registers its destructor.
TGlobalNewDeleteObject global_new_delete_object;
#pragma push
#pragma force_active on
u8 lbl_805005C0[16];
CameraParams *demo_camera_params_table[16];
#pragma pop

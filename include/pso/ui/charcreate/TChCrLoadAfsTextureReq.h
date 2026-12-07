#ifndef PSO_UI_CHARCREATE_TCHCRLOADAFSTEXTUREREQ_H
#define PSO_UI_CHARCREATE_TCHCRLOADAFSTEXTUREREQ_H

struct AdxfHandle;

#include "types.h"
#include "pso/system/task/TObject.h"
#include <ginja/GinjaMaterialState.h>
#include <ginja/GinjaTextureInput.h>

struct TChCrLoadAfsTextureReqArgs {
    NJS_TEXLIST *textures;
    s32 completion_mask;
    s32 *completion_flags;
    s32 display_index;
};

LAYOUT_ASSERT(TChCrLoadAfsTextureReqArgs_size, sizeof(TChCrLoadAfsTextureReqArgs) == 0x10);

// The steps of a texture list load (TChCrLoadAfsTextureReq::state); run_task calls the handler of each.
enum TChCrLoadAfsTextureReq_state {
    CHCR_TEXTURE_REQ_STATE_WAIT_SLOT = 0, // try_begin_load: waits for one of the three load slots
    CHCR_TEXTURE_REQ_STATE_READ = 1,      // start_read: opens and reads the next texture
    CHCR_TEXTURE_REQ_STATE_LOADING = 2,   // update_loading: back to READ for a retry or the next texture
};

struct TChCrLoadAfsTextureReq : public TObject {
    static const char *name;
    static s32 active_load_count;
    TChCrLoadAfsTextureReq(TObject *parent, NJS_TEXLIST *textures, s32 *completion_flags, s32 display_index);
    TChCrLoadAfsTextureReq(TObject *parent, TChCrLoadAfsTextureReqArgs *args);
    virtual ~TChCrLoadAfsTextureReq();
    virtual void run_task();
    void update_loading();
    void start_read();
    void try_begin_load();
    void finish_request();
    s32 try_acquire_load_slot();
    void init_texture_table();
    static TChCrLoadAfsTextureReq *create(TObject *parent, TChCrLoadAfsTextureReqArgs *args);

    s32 textures_loaded;
    s32 stop_count;
    s32 read_frames;
    s32 suspended;
    TChCrLoadAfsTextureReq_state state;
    NJS_TEXLIST *textures;
    s32 *completion_flags;
    void *buffers[8];
    s32 count;
    s32 index;
    AdxfHandle *load_handle;
    s32 timeout_frames;
    s32 holds_load_slot;
    s32 completion_mask;
    s32 display_index;
    GinjaTextureInput texture_inputs[8];
};

LAYOUT_ASSERT(TChCrLoadAfsTextureReq_size, sizeof(TChCrLoadAfsTextureReq) == 0x194);
TChCrLoadAfsTextureReq *create_ch_cr_load_afs_texture_req(TObject *parent, NJS_TEXLIST *textures, s32 *completion_flags,
                                                          s32 display_index);

#endif

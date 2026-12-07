#ifndef PSO_SYSTEM_BML_RESOURCE_H
#define PSO_SYSTEM_BML_RESOURCE_H

#include "pso/system/BmlAccessors.h"
#include <stddef.h>
#include "types.h"

struct BmlModelEntry {
    u32 flags; // 1 once its texture list is loaded, 2 when that load failed
    s32 pad_04;
    NJS_OBJECT *model;
    // The model's texture list, set as the global texture list before it is drawn.
    NJS_TEXLIST *texlist;
};

LAYOUT_ASSERT(BmlModelEntry_size, sizeof(BmlModelEntry) == 0x10);
LAYOUT_ASSERT(BmlModelEntry_model_offset, offsetof(BmlModelEntry, model) == 0x8);
LAYOUT_ASSERT(BmlModelEntry_texlist_offset, offsetof(BmlModelEntry, texlist) == 0xC);

struct NJS_MOTION;

struct BmlMotionEntry {
    BmlMotionEntry &operator=(BmlMotionEntry &other);
    u32 unknown;
    // The players' and the NPCs' motions keep their angle keys packed as
    // NJS_MKEY_SA, which set_motion_packed_rotation samples.
    NJS_MOTION *motion;
};

LAYOUT_ASSERT(BmlMotionEntry_size, sizeof(BmlMotionEntry) == 8);
LAYOUT_ASSERT(BmlMotionEntry_motion_offset, offsetof(BmlMotionEntry, motion) == 4);

struct BmlResourceDescriptor;

typedef void (*BmlLoadCallback)(void *);

struct BmlResource {
    // load_state: LoadBmlExec's steps through a requested archive.
    enum load_state_id {
        LOAD_STATE_OPEN = 0,         // opens the archive and reads its header
        LOAD_STATE_READ_HEADER = 1,  // waits for the header
        LOAD_STATE_READ_MODEL = 2,   // reads the next model, or moves on to the motions
        LOAD_STATE_LOAD_MODEL = 3,   // waits for it and loads it
        LOAD_STATE_READ_MOTION = 4,  // reads the next motion, or moves on to the textures
        LOAD_STATE_LOAD_MOTION = 5,  // waits for it and loads it
        LOAD_STATE_READ_TEXTURE = 6, // reads the next model's texture archive, or finishes
        LOAD_STATE_LOAD_TEXTURE = 7, // waits for it and loads it
        LOAD_STATE_CANCELLED = 9,
        LOAD_STATE_DONE = 10,
        LOAD_STATE_OPEN_FAILED = 11,
    };

    BmlResource(s32 kind, BmlResourceDescriptor *descriptor, BmlLoadCallback callback, void *context, void *arena);
    ~BmlResource();
    void free_if_not_in_arena(void *ptr);
    // Takes the next chunk out of `file` at `*offset`: decoded into the arena when the
    // archive has one (rounded up to 32 bytes), else loaded on its own.
    void *allocate_bml_chunk(u8 *file, u32 *offset, u32 *tag);
    // Records a file handle the archive holds while it loads.
    void add_resource_handle(void *item);
    void reset();
    void LoadTextureSub(const char *filename, s32 index);
    void set_flag_and_notify();
    s32 LoadBinMotion(const char *name, s32 index);
    s32 LoadBinModel(const char *name, s32 index);
    s32 get_arena_offset();

    u32 flags;
    s32 loaded_models;
    s32 loaded_motions;
    s32 loaded_textures;
    load_state_id load_state;
    s32 pad_14; // zeroed by the constructor, never read
    void *handles[256];
    s32 handle_count;
    BmlLoadCallback callback;
    void *callback_context;
    void *arena;
    s32 arena_offset;
    BmlModelEntry *models;
    BmlMotionEntry *motions;
    s32 model_count;
    s32 motion_count;
    s32 expected_textures;
};

LAYOUT_ASSERT(BmlResource_size, sizeof(BmlResource) == 0x440);
LAYOUT_ASSERT(BmlResource_handles_offset, offsetof(BmlResource, handles) == 0x18);
LAYOUT_ASSERT(BmlResource_handle_count_offset, offsetof(BmlResource, handle_count) == 0x418);
LAYOUT_ASSERT(BmlResource_callback_offset, offsetof(BmlResource, callback) == 0x41C);
LAYOUT_ASSERT(BmlResource_arena_offset, offsetof(BmlResource, arena) == 0x424);
LAYOUT_ASSERT(BmlResource_models_offset, offsetof(BmlResource, models) == 0x42C);
LAYOUT_ASSERT(BmlResource_motions_offset, offsetof(BmlResource, motions) == 0x430);
LAYOUT_ASSERT(BmlResource_model_count_offset, offsetof(BmlResource, model_count) == 0x434);

BmlResource *init_bin_model_request(BmlResource *resource, s32 kind, const char **models, const char **motions,
                                    BmlLoadCallback on_loaded, void *context, void *arena);

void check_bin_model_loaded(BmlResource *resource);
void increment_ref_and_set_flag(void *context);
// File-load callbacks: the context is the BmlModelLoadRequest / BmlMotionLoadRequest the loader was given.
void LoadBinModelCallBack(void *context);
void LoadBinMotionCallBack(void *context);

// The shared temporary buffer tmp_buf_use_req hands out (lobby_download_buffer); a file larger than it
// is reported as an overflow.
enum TmpBufSize { TMP_BUF_SIZE = 0x40000 };

s32 tmp_buf_is_free();
s32 tmp_buf_release(const char *name);
void tmp_buf_release_if_owner(const char *name);
u8 *tmp_buf_use_req(const char *name);

void free_chr_select_data();
void init_download_buffers();

struct BmlModelLoadRequest {
    const char *name;
    NJS_OBJECT **model;
    NJS_TEXLIST **texture;
    BmlResource *resource;
    BmlModelEntry *entry;
    u32 size;
};

struct BmlMotionLoadRequest {
    NJS_MOTION **motion;
    BmlResource *resource;
};

struct BmlTextureLoadRequest {
    BmlResource *resource;
    BmlModelEntry *entry;
};

struct BmlArchiveEntry {
    char name[32];
    s32 size;
    u8 pad24[4];
    s32 rawSize;
    s32 texSize;
    u8 pad30[0x10];
};

struct BmlArchiveHeader {
    u8 pad0[8];
    u8 compressed;
    s8 small;
    u8 padA[0x36];
    BmlArchiveEntry recs[1];
};

#endif

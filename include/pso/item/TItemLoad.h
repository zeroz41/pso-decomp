#ifndef PSO_ITEM_TITEMLOAD_H
#define PSO_ITEM_TITEMLOAD_H

#include "pso/system/task/TObject.h"
#include "pso/system/data/FlagWord.h"
#include "pso/system/NinjaTypes.h"
#include "types.h"

struct AdxfHandle;
struct BmlResource;
struct NJS_OBJECT;
struct NJS_MOTION;
struct NJS_TEXLIST;

// One loaded ItemModel.afs file as TItemLoad::find_node_by_id hands it out:
// the file's NJCM models, its NJTL texture list and its NMDM motion.
struct ItemModelResource {
    ItemModelResource();

    NJS_OBJECT *models[4];
    NJS_TEXLIST *texlist;
    NJS_MOTION *motion;
};

// An AFS archive opened through ADXF: the partition info block (sized for
// nfiles files, as ADXF_CALC_PTINFO_SIZE does) and the file open in it.
// Name inferred from what it calls.
class TItemLoadAfs {
public:
    void *partition_info;
    AdxfHandle *handle;
    s32 partition_id;
    s32 size_sectors;
    s32 ready;

    TItemLoadAfs(const char *path, s32 partition_id, s32 nfiles);
    virtual ~TItemLoadAfs();
    void close();
    AdxfHandle *open(s32 index);
    void read(void *destination);
    s32 get_stat();
    s32 get_size_sectors();
};

LAYOUT_ASSERT(TItemLoadAfsSize, sizeof(TItemLoadAfs) == 0x18);

// TItemLoadPrsAfs::state, named after what update_state runs for each.
enum afs_file_load_state {
    AFS_FILE_LOAD_IDLE = 0,
    AFS_FILE_LOAD_OPEN = 1,      // advance_load_state
    AFS_FILE_LOAD_READ = 2,      // update_ring
    AFS_FILE_LOAD_READ_DONE = 4, // on_loaded
};

// Reads one file of an AFS partition into the shared compressed work buffer
// and hands it to on_loaded (update_state drives it). Name inferred.
class TItemLoadPrsAfs : public TItemLoadAfs {
public:
    afs_file_load_state state;
    FlagWord flags;
    s32 file_index;

    TItemLoadPrsAfs(const char *path, s32 partition_id, s32 nfiles);
    virtual ~TItemLoadPrsAfs();
    virtual void on_loaded();
    void reset_ring_state();
    void update_state();
    s32 begin_load(s32 index);
    void reset_state();
    void update_ring();
    void update_load_state();
    void advance_load_state();
    s32 is_loaded();
};

LAYOUT_ASSERT(TItemLoadPrsAfsSize, sizeof(TItemLoadPrsAfs) == 0x24);

// Loads a GVM texture archive of ItemTexture.afs into a texture list (the
// item_load_texture_prs_afs). Name from the archive it loads.
class TItemLoadTexturePrsAfs : public TItemLoadPrsAfs {
public:
    NJS_TEXLIST *texlist;

    TItemLoadTexturePrsAfs(const char *path, s32 partition_id, s32 nfiles);
    virtual ~TItemLoadTexturePrsAfs();
    virtual void on_loaded();
    void begin_load_if_pending(NJS_TEXLIST *dst, s32 index);
};

// Loads one ItemModel.afs file and splits it into its NJCM, NJTL and NMDM
// chunks (the item_load_model_prs_afs). Name from the archive it loads.
class TItemLoadModelPrsAfs : public TItemLoadPrsAfs {
public:
    u8 *buffer;
    NJS_TEXLIST *texlist;
    NJS_OBJECT *models[4];
    NJS_MOTION *motion;

    TItemLoadModelPrsAfs(const char *path, s32 partition_id, s32 nfiles);
    virtual ~TItemLoadModelPrsAfs();
    virtual void on_loaded();
    void start_load_with_id(u8 *dst, s32 index);
    NJS_MOTION *get_motion();
    NJS_TEXLIST *get_texlist();
    NJS_OBJECT *get_model(s32 i);
};

// The model load buffer's slots, one ItemModel.afs file each while it loads.
enum item_model_slot_count { ITEM_MODEL_SLOT_COUNT = 12 };

enum item_model_slot_size { ITEM_MODEL_SLOT_SIZE = 0x2C00 };

// TItemModelLoadTask::state.
enum item_model_load_state {
    ITEM_MODEL_LOAD_DONE = 0, // is_done
    ITEM_MODEL_LOAD_START = 1,
    ITEM_MODEL_LOAD_MODEL = 2,
    ITEM_MODEL_LOAD_TEXTURES = 3,
};

// The task request_item_model_load starts for one model slot: loads the
// model file, then its textures, under TItemLoad's model load task root.
// Name inferred from that root.
class TItemModelLoadTask : public TObject {
public:
    s32 slot;
    item_model_load_state state;
    s32 model_index;
    s32 texture_index;
    ItemModelResource resource;

    TItemModelLoadTask(TObject *parent, s32 slot_index, s32 model, s32 texture);
    virtual ~TItemModelLoadTask();
    virtual void run_task();
    s32 get_slot();
    ItemModelResource *get_resource();
    BOOL is_done();
};

LAYOUT_ASSERT(TItemModelLoadTask_size, sizeof(TItemModelLoadTask) == 0x44);

class TItemLoad : public TObject {
public:
    TItemLoad(TObject *parent);
    virtual ~TItemLoad();
    virtual void run_task();
    static void update_all();
    static void free_all_models();
    static void alloc_all_models();
    static s32 decompress_buffer(void *dst);
    static void free_work_buffer();
    static void alloc_work_buffer();
    static s32 has_resource_id(s32 id);
    static void get_item_texture_list(s32 index, NJS_TEXLIST **texlist);
    static void get_item_model(s32 index, NJS_OBJECT **model);
    static void get_armor_effect_model(NJS_OBJECT **model, NJS_TEXLIST **texlist, NJS_MOTION **motion);
    static void get_drop_model(u8 index, NJS_OBJECT **model, NJS_TEXLIST **texlist);
    static ItemModelResource *find_node_by_id(s32 id);
    static void release_resource_by_id(s32 id);
    static void update();
    static void free_all();
    static void init_resources();
    static void create();

    static const char *name;
    static BmlResource *bml_resource;
    static TObject *model_load_task_root;
    static TObject *completed_model_load_task_root;
    static s32 *model_slot_in_use;
};

// Starts loading the model of `item` into a free slot; returns the slot or -1.
s32 request_item_model_load(u8 *item);

// A data file TItemLoad::load_buffer read, decompressed and relocated: the
// buffer and its relocated root (apply_rel_relocations).
struct RelocatedFile {
    // Reads path into a size-byte buffer, decompresses and relocates it;
    // root stays NULL when that fails.
    RelocatedFile(const char *path, s32 size);
    ~RelocatedFile();

    void *get_root() {
        return root;
    }

    void *buffer;
    void *root;
};

#endif

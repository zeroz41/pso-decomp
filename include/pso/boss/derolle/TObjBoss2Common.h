#ifndef PSO_BOSS_DEROLLE_TOBJBOSS2COMMON_H
#define PSO_BOSS_DEROLLE_TOBJBOSS2COMMON_H

#include "types.h"

struct BmlResource;
struct NJS_TEXLIST;

// The De Rol Le stage's shared models and textures (bm_obj_boss2_common.bml: rocks, tunnel segments, water). An empty
// base of the stage objects that use them: the ceiling junk, the dust and its controller, the tunnel and its door.
class TObjBoss2Common {
public:
    static BmlResource *model_archive;
    static NJS_TEXLIST *texture_list;
    // Twin of TObjBoss7Common::free_resources: clears boss2_dermt_slot_table and frees what load_resources loaded;
    // called by free_boss2_tunnel.
    static void free_resources();
    static void load_resources();
};

// Shared by the Boss2 dust, raft splash and tunnel objects: TObjBoss2Tunnel clamps its
// scroll speed (f20) to it and the dust/splash objects drift by it each frame.
extern const f32 boss2_tunnel_max_scroll_speed;

#endif

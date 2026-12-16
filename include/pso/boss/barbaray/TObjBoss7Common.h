#ifndef PSO_BOSS_BARBARAY_TOBJBOSS7COMMON_H
#define PSO_BOSS_BARBARAY_TOBJBOSS7COMMON_H

#include "types.h"

struct BmlResource;
struct NJS_TEXLIST;

// The Barba Ray stage's shared models and textures (bm_obj_boss7_common.bml and .gvm). An empty base of the stage
// objects that use them: the dust, its controller and the tunnel.
class TObjBoss7Common {
public:
    static BmlResource *model_archive;
    static NJS_TEXLIST *texture_list;
    static void free_resources();
    static void load_resources();
};

// Shared by the Boss7 dust, raft splash and tunnel objects: the Boss7 tunnel clamps
// scroll_speed to it and the dust/splash objects drift by it each frame.
extern const f32 boss7_tunnel_max_scroll_speed;

#endif

#ifndef PSO_BOSS_TOBJBOSS7TUNNELNODE_H
#define PSO_BOSS_TOBJBOSS7TUNNELNODE_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"

struct NJS_OBJECT;

class TObjBoss7TunnelNode : public TObject {
public:
    TObjBoss7TunnelNode(TObject *parent, s32 kind);
    virtual ~TObjBoss7TunnelNode();
    virtual void run_task();
    // Called for each of them by TObjBoss7Tunnel::render (TObjBoss7Tunnel_ParticleParent.cpp).
    void draw_particle_effect();
    NJS_OBJECT *model;  // get_bml_model(TObjBoss7Common::model_archive, kind + 0x11)
    NJS_MOTION *motion; // get_bml_motion(TObjBoss7Common::model_archive, kind)
    f32 last_frame;     // motion->nbFrame - 1
    f32 frame;          // run_task advances it by 1 and wraps it at last_frame
};

LAYOUT_ASSERT(TObjBoss7TunnelNode_size, sizeof(TObjBoss7TunnelNode) == 0x2C);

#endif

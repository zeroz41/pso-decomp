#ifndef PSO_RENDER_FLOORREFLECTION_H
#define PSO_RENDER_FLOORREFLECTION_H
#include "types.h"
#include <dolphin/mtx.h>
#include "pso/system/task/TObject.h"
#include <ginja/MatrixReflect.h>

struct GinjaRenderTarget;
class TEffIndirectFrameSet;

// Renders the scene mirrored in the reflective floor under the player into a
// texture each frame (the Sora reflection pass). Defined in
// pso/render/reflection.cpp, which emits its vtable.
class TEffMirror : public TObject {
public:
    TEffMirror(TObject *parent = NULL);
    virtual ~TEffMirror();
    virtual void run_task();
    virtual void render();
    virtual void render_shadows();
    TEffIndirectFrameSet *get_indirect_effect();
    // scene_sora_recon_object when the task was made (name inferred).
    GinjaRenderTarget *recon_object;
    // The TEffIndirectFrameSet(0x28, 1, tl_05) indirect effect task (name inferred).
    TEffIndirectFrameSet *indirect_effect;
    // The floor plane under the player that find_reflective_floor last found.
    ReflectionPlane reflect_plane;
};

LAYOUT_ASSERT(TEffMirror_size, sizeof(TEffMirror) == 0x3C);

#endif

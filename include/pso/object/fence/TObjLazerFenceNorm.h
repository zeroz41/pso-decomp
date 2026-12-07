#ifndef PSO_OBJECT_FENCE_TOBJLAZERFENCENORM_H
#define PSO_OBJECT_FENCE_TOBJLAZERFENCENORM_H

#include "types.h"
#include "pso/object/fence/LazerFenceState.h"
#include "pso/object/base/TObjMotion.h"

struct BmlResource;
struct NJS_MOTION;
struct NJS_OBJECT;
struct GinjaModel;
struct NJS_TEXLIST;

struct TObjLazerFenceNorm : public TObjCollidable {
    TObjLazerFenceNorm(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjLazerFenceNorm();
    void update_closed();
    void draw_animated_beam();
    u32 scale_level; // scale.x clamped to 0..3
    s16 switch_id;   // the floor switch that opens the fence (set_params[0])
    u8 _padB2[0x2];
    u32 state; // lazer_fence_state
    virtual void run_task();
    static void free_resources();
    void draw_model();
    virtual void render();
    void reset_by_door();
    f32 frame;              // the beam motion's frame
    NJS_OBJECT *base_model; // the fence size's "_moto" model, drawn without motion
    NJS_OBJECT *beam_model; // the model beam_motion animates
    NJS_MOTION *beam_motion;
    GinjaModel *beam_part_models[4]; // models of the beam's child nodes, retextured for scale_level
    void select_models();
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjLazerFenceNorm_size, sizeof(TObjLazerFenceNorm) == 0xD8);

extern "C" {
extern BmlResource *lazer_fence_norm_bml_resource;
extern NJS_TEXLIST *lazer_fence_norm_texture_list;
}

// Loads the fence models (episode 2 areas get fe_obj_lazer2_2); undone by TObjLazerFenceNorm::free_resources.
void load_lazer_fence_norm_resources(void);

#endif

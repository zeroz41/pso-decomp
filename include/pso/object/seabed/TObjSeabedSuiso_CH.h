#ifndef PSO_OBJECT_SEABED_TOBJSEABEDSUISO_CH_H
#define PSO_OBJECT_SEABED_TOBJSEABEDSUISO_CH_H
#include "types.h"
#include "pso/object/base/TObjMapObject.h"

class TParticleCtrl;
struct NJS_OBJECT;

// TObjSeabedSuiso_CH::kind, named after the model each kind draws.
enum TObjSeabedSuiso_CH_kind {
    SEABED_SUISO_CH_TANK_H = 0,    // suisou_h_obj1.gj
    SEABED_SUISO_CH_CONTAINER = 1, // contena01_obj2.gj
    SEABED_SUISO_CH_MONITOR = 2,   // moni02.gj: one of its meshes scrolls its UVs
    SEABED_SUISO_CH_ORGA = 3,      // obj_o_orga.gj: shows its lamps while a range of floor switches is set
};

// The seabed tank set object (object 0x223): four kinds, each with its own
// model, motion and particle effect.
class TObjSeabedSuiso_CH : public TObjMapObject {
public:
    TObjSeabedSuiso_CH(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjSeabedSuiso_CH();
    virtual void run_task();
    virtual void render();
    void init_kind_params();
    void update_state();
    void scroll_kind2_uvs();
    void update_switch_lock();
    static void *create(ObjectSetData *set_data);

    static const char *class_name;
    static s32 last_uv_scroll_tick;

    s32 kind;               // TObjSeabedSuiso_CH_kind: abs(set_params[0]) clamped, indexes the kind table
    u32 switch_count;       // ORGA: how many switches, from set_params[1] >> 16
    s32 first_switch;       // ORGA: the first switch, from set_params[1] & 0xFFFF
    NJS_OBJECT *kind_model; // the kind's model
    TParticleCtrl *emitter; // the kind's particle emitter, 0 for none
};

LAYOUT_ASSERT(TObjSeabedSuiso_CH_size, sizeof(TObjSeabedSuiso_CH) == 0xDC);

#endif

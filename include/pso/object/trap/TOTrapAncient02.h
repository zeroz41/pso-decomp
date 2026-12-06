#ifndef PSO_OBJECT_TRAP_TOTRAPANCIENT02_H
#define PSO_OBJECT_TRAP_TOTRAPANCIENT02_H

#include "types.h"
#include "pso/object/trap/TOTrap.h"
#include "pso/system/BmlResourceDescriptor.h"

// TObjChara::phase values of update_springing and update_holding: h344 is the vertical offset of the model's root
// node, h348 that of its child (drawn on top of the root). RAISED looks for a player to hold (update_springing) or
// holds one (update_holding).
enum TOTrapAncient02_phase {
    TRAP_ANCIENT02_PHASE_RAISE_ROOT = 0,  // h344 up to 7
    TRAP_ANCIENT02_PHASE_RAISE_CHILD = 1, // h348 up to 10.15
    TRAP_ANCIENT02_PHASE_RAISED = 2,
    TRAP_ANCIENT02_PHASE_LOWER_CHILD = 3, // h348 down to 0
    TRAP_ANCIENT02_PHASE_LOWER_ROOT = 4,  // h344 down to 0, then back to TRAP_MODE_FIND_TARGET
};

struct TOTrapAncient02 : public TOTrap {
    TOTrapAncient02(TObject *parent, ObjectSetData *set_data);
    virtual ~TOTrapAncient02();
    virtual void update_springing();
    virtual void update_holding();
    virtual void update_effects();
    virtual void run_demo();
    virtual void draw_debug_home_marker();
    virtual void render();
    f32 h344;
    f32 h348;
    s32 spin_angle; // name inferred: += 12 degrees per update_effects frame, the y turn of the fourth model part
    s32 reset;
    s32 timer;
    s32 particle_tev; // name inferred: rotation_z > 0 in the ctor; render draws with setup_particle_tev when set

    void render_particle_chain();
    void draw_effect_chain();
    static void *create(ObjectSetData *set_data);
    static void destroy_instance();
    static void load_resources();
};

LAYOUT_ASSERT(TOTrapAncient02_size_check, sizeof(TOTrapAncient02) == 0x35C);

struct TrapAncient02ResourceRecord {
    const char *model_filenames[2];
    BmlResourceDescriptor descriptor;
};

#endif

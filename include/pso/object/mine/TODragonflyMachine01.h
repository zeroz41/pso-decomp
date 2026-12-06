#ifndef PSO_OBJECT_MINE_TODRAGONFLYMACHINE01_H
#define PSO_OBJECT_MINE_TODRAGONFLYMACHINE01_H

#include "types.h"

struct NJS_OBJECT;
#include "pso/object/TODragonfly.h"

struct BmlResource;

// TODragonflyMachine01::yaw_animation_state: update_yaw_animation's head moves.
enum TODragonflyMachine01_yaw_state {
    DRAGONFLY_MACHINE_HEAD_CHOOSE = 0,         // picks one of the moves at random
    DRAGONFLY_MACHINE_HEAD_SWING_POSITIVE = 1, // head yaw up to +50 degrees, then the other way (4 swings)
    DRAGONFLY_MACHINE_HEAD_SWING_NEGATIVE = 2, // head yaw down to -50 degrees
    DRAGONFLY_MACHINE_HEAD_SPIN_POSITIVE = 3,  // a full turn; render turns the body against it
    DRAGONFLY_MACHINE_HEAD_SPIN_NEGATIVE = 4,
    DRAGONFLY_MACHINE_HEAD_RESET = 5, // back to yaw 0, then choose again
};

// The mechanical dragonfly: a TODragonfly whose head swings from side to
// side while it idles or rests.
struct NJS_OBJECT;

struct TODragonflyMachine01 : public TODragonfly {
    TODragonflyMachine01(ObjectSetData *set_data);
    virtual ~TODragonflyMachine01();
    virtual void render();
    virtual void run_task();
    void update_yaw_animation();
    // The model-node callback render installs: turns node 6 (the head).
    static void rotate_animated_node(NJS_OBJECT *);
    static void *create(ObjectSetData *set_data);
    static void unload_static_data();
    static void load_resources();

    static const char *class_name;
    static BmlResource *model_resource;
    static s32 node_index; // the node rotate_animated_node is called for
    static s32 node_yaw;   // the head yaw render draws with

    s16 yaw_animation_state;
    s16 yaw_animation_cycles;
    int animation_yaw;
};

LAYOUT_ASSERT(TODragonflyMachine01_size, sizeof(TODragonflyMachine01) == 0x108);

#endif

#ifndef PSO_OBJECT_AMBIENT_TOKURAGE_H
#define PSO_OBJECT_AMBIENT_TOKURAGE_H

#include "types.h"
#include "pso/object/base/TObjMapObject.h"
#include "pso/system/NinjaTypes.h"

struct NJS_MOTION;

struct TOKurage : public TObjMapObject {
    // The jellyfish's states: it hovers, drifts ahead and turns at random, swims back home once it strays more than scale.y
    // from it, and fades out moving away from home while a player is within scale.x.
    enum state_id {
        STATE_HOVER = 0,
        STATE_DRIFT = 1,
        STATE_TURN = 2,
        STATE_RETURN_HOME = 3,
        STATE_VANISH = 4,
    };

    TOKurage(TObject *parent, ObjectSetData *set_data);
    virtual ~TOKurage();
    void update_tilt();
    NJS_MOTION *motion2; // its second motion, drawn blended with motion
    Vec bob_base;        // the set position it bobs around (y is the bob's base)
    Vec velocity;        // velocity
    Vec home;            // home, check_player_distance measures from it
    f32 bob_pos;         // bob position
    f32 bob_speed;       // bob speed
    f32 lift;            // lift
    s16 timer;           // state timer
    s16 bob_phase;       // bob phase angle
    u8 state;            // state_id
    u8 rising;           // rising
    u8 turn_dir;         // turn direction
    u8 _pad103[0x1];
    NJS_ARGB color; // the constant material colour it draws with
    void check_player_distance();
    void update_state();
    void debug_print_ranges();
    void init();
    virtual void run_task();
    virtual void render();
    static TObjBase *create(ObjectSetData *set_data);
    static void destroy_static_instance();
    static void load_static_resource();
};

LAYOUT_ASSERT(TOKurage_size, sizeof(TOKurage) == 0x114);

#endif

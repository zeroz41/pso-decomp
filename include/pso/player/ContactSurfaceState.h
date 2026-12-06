#ifndef PSO_PLAYER_CONTACTSURFACESTATE_H
#define PSO_PLAYER_CONTACTSURFACESTATE_H

#include "types.h"
#include "pso/system/data/FlagWord.h"

// The surface bits of the ground under the player, cleared when built.
struct ContactSurfaceFlags {
    FlagWord word;

    ContactSurfaceFlags();
    ~ContactSurfaceFlags();
    void reset();
};

// The flags of a ContactSurfaceState (set_grass, set_water, set_sand, set_foot_stamp).
enum contact_surface_flag {
    CONTACT_SURFACE_GRASS = 0x2,
    CONTACT_SURFACE_WATER = 0x4,
    CONTACT_SURFACE_SAND = 0x8,
    CONTACT_SURFACE_FOOT_STAMP = 0x10,
};

// What get_contact_surface_type returns: the first flag set, in this order.
enum contact_surface_type {
    CONTACT_SURFACE_TYPE_NONE = 0,
    CONTACT_SURFACE_TYPE_GRASS = 1,
    CONTACT_SURFACE_TYPE_WATER = 2,
    CONTACT_SURFACE_TYPE_SAND = 3,
    CONTACT_SURFACE_TYPE_FOOT_STAMP = 4,
};

// TObjPlayer + 0x360: get_contact_surface_type reads it for the footstep effects. update_actor_ground_y_at sets one
// flag per surface bit of the ground polygon under the player.
// check_surface_exit starts the timer (150 frames) when the player leaves water or sand, and emit_footstep_effect
// keeps leaving foot stamps while it runs.
struct ContactSurfaceState : ContactSurfaceFlags {
    s32 timer;      // -1 when stopped
    s32 prev_flags; // the flags of the previous frame, stored by save_prev_flags

    ContactSurfaceState();
    ~ContactSurfaceState();
    void init_timer();
    int has_water_ground_flag();
    s32 is_timer_running();
    s32 check_surface_exit();
    void set_timer(s32 v);
    s32 has_water_or_sand(s32 v);
    s32 get_changed_flags();
    int get_flags();
    s32 update_timer();
    void stop_timer();
    void save_prev_flags();
    void set_foot_stamp();
    void set_sand();
    void set_water();
    void set_grass();
    void clear_surface();
    void reset_flags();
    s32 get_contact_surface_type(); // contact_surface_type
    int has_foot_stamp_flag();
    int has_sand_ground_flag();
    int has_grass_ground_flag();
};

#endif

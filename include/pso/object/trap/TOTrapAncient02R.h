#ifndef PSO_OBJECT_TRAP_TOTRAPANCIENT02R_H
#define PSO_OBJECT_TRAP_TOTRAPANCIENT02R_H

#include "types.h"
#include "pso/object/trap/TOTrapAncient02.h"

struct TOTrapAncient02R : public TOTrapAncient02 {
    // technique values: the technique update_springing casts for each.
    enum trap_technique_id {
        TRAP_TECHNIQUE_FOIE = 0,
        TRAP_TECHNIQUE_ZONDE = 1,
        TRAP_TECHNIQUE_GIBARTA = 2,
        TRAP_TECHNIQUE_MEGID = 3,
        TRAP_TECHNIQUE_GIFOIE = 4,
        TRAP_TECHNIQUE_COUNT = 5,
    };

    TOTrapAncient02R(TObject *parent, ObjectSetData *set_data);
    virtual ~TOTrapAncient02R();
    void init_trap_object_id();
    void clamp_trap_level_param();
    void init_trap_param_clamped();
    virtual s32 is_any_player_matching_stat();
    virtual void submit_cursor_and_notify();
    virtual void find_target_player();
    virtual void update_springing();
    virtual void update_holding();
    virtual void run_demo();
    virtual void draw_debug_home_marker();
    virtual s32 roll_physical_accuracy(TObjAction *, s32, f32);
    virtual s32 try_start_action(TObjAction *, s32, f32);
    virtual f32 receive_weapon_special_attack(TObjAction *, CollisionBody *);
    virtual f32 receive_direct_attack(TObjBase *, DirectAttackPayload, CollisionBody *, s32, s32);
    virtual f32 receive_physical_attack(TObjAction *, f32);
    virtual int calc_distance_accuracy_penalty(TObjAction *, CollisionBody *, const Vec *, float);
    virtual s32 select_melee_contact_body(TObjAction *, f32);
    s32 technique;  // a trap_technique_id: set param 6, clamped
    s32 tech_level; // name inferred: scale.z + 2 * difficulty + 1, the level update_springing casts it at
    s32 switch_id;  // name inferred: set param 5, the floor switch find_target_player waits for (-1: none)
    s32 hits;       // name inferred: scale.y clamped to 1-256, counted down by receive_physical_attack
    void calc_trap_count();
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TOTrapAncient02R_size, sizeof(TOTrapAncient02R) == 0x36C);
#endif

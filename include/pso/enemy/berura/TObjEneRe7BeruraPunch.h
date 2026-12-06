#ifndef PSO_ENEMY_BERURA_TOBJENERE7BERURAPUNCH_H
#define PSO_ENEMY_BERURA_TOBJENERE7BERURAPUNCH_H

#include "types.h"
#include "pso/object/base/TAttackCollider.h"
#include "pso/render/MaterialShadeFade.h"

class TParticleCtrl;
class AreaAttackHistory;

// TObjEneRe7BeruraPunch::state.
enum TObjEneRe7BeruraPunch_state {
    BERURA_PUNCH_STATE_IDLE = 0,
    BERURA_PUNCH_STATE_FLYING = 1,   // update_flight
    BERURA_PUNCH_STATE_FADE_OUT = 2, // update_velocity_and_snap
};

struct TObjEneRe7BeruraPunch : public TAttackCollider {
    TObjEneRe7BeruraPunch(TObject *parent, TObjBase *owner);
    virtual ~TObjEneRe7BeruraPunch();
    virtual void apply_hit_if_active(TObjChara *target, const f32 *recoil);
    s32 update_attack_collision();
    void update_flight();
    void snap_to_ground();
    void reset();
    virtual void run_task();
    void init();
    void deactivate();
    virtual void render();
    void update_velocity_and_snap();
    void launch(s32 arm, const Vec *position, const Vec *destination);

    u16 owner_id; // get_entity_id(owner) in the ctor; find_entity_by_id gives the Berura back
    u8 pad_b2[0x2];
    TObjEneRe7BeruraPunch_state state;
    s32 arm;                      // the Berura arm drawn as the fist (TObjEneRe7Berura::draw_arm)
    Vec direction;                // sin/cos of rotation_y at launch
    f32 range;                    // distance at which the flight ends (300)
    f32 height;                   // travel_position.y above the ground, at least 10
    TParticleCtrl *trail_emitter; // particle 0xDD, 40 units behind
    TParticleCtrl *front_emitter; // particle 0x150, 20 units ahead
    AreaAttackHistory *attack_history;
    Vec travel_position; // the fist; position is the ground point under it
    Vec ground_normal;   // CsnContact::normal of the ground under travel_position
    f32 scale;           // grows by 0.15 a frame to 2 while flying
    MaterialShadeFade fade;
    f32 distance; // travelled, 10 a frame
    s32 pad_118;
};

LAYOUT_ASSERT(TObjEneRe7BeruraPunch_size, sizeof(TObjEneRe7BeruraPunch) == 0x11C);

#endif

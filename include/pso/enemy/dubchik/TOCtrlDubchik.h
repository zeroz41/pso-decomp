#ifndef PSO_ENEMY_DUBCHIK_TOCTRLDUBCHIK_H
#define PSO_ENEMY_DUBCHIK_TOCTRLDUBCHIK_H

#include "types.h"
#include "pso/enemy/TObjEnemy.h"

class TFontSmallTask;

struct TFontSmallTask;

struct TOCtrlDubchik : public TObjEnemy {
    // mode, by what the handler run_task picks does.
    enum mode_id {
        MODE_WAITING = 0,              // update_waiting: hovers high until a Dubchik of its room goes down
        MODE_PARTS_SPREAD = 1,         // update_parts_spread: part_spread grows to 1
        MODE_EFFECT_GROW = 2,          // update_effect_grow: effect_scale grows to 1, then it is hittable
        MODE_SPIN = 3,                 // update_spin
        MODE_EFFECT_SHRINK_UNUSED = 4, // update_effect_shrink: effect_scale shrinks to 0
        // update_parts_close: part_spread shrinks to 0; only set by the EFFECT_SHRINK_UNUSED handler
        MODE_PARTS_CLOSE = 5,
        MODE_DESTROY = 6, // complete_and_destroy once it is dead: brings down its room's Dubchiks
    };

    TOCtrlDubchik(TObject *parent, EnemyPlacement *set_data);
    virtual ~TOCtrlDubchik();
    virtual f32 receive_weapon_special_attack(TObjAction *, CollisionBody *);
    // The handlers run_task picks by mode.
    void update_waiting();      // hovers high until a Dubchik of its room goes down
    void update_parts_spread(); // sinks and spreads the parts apart
    void update_effect_grow();  // grows the effect part, then becomes hittable
    void update_spin();         // spins the effect part
    void kill_room_dubchiks();  // start_dying on every Dubchik (variant 0) of its room
    void run_demo_task();       // run_task's demo branch (empty)

    virtual s32 select_melee_contact_body(TObjAction *source, f32 factor) {
        if (mode != MODE_WAITING) {
            return TObjAction::select_melee_contact_body(source, factor);
        }
        return 0;
    }

    virtual f32 receive_direct_attack(TObjBase *attacker, DirectAttackPayload payload, CollisionBody *hit, s32, s32) {
        if (mode != MODE_WAITING) {
            return TObjAction::receive_direct_attack(attacker, payload, hit, -1, -1);
        }
        return 0.0f;
    }

    virtual s32 try_start_action(TObjAction *attacker, s32 collider, f32 accuracy) {
        if (mode != MODE_WAITING) {
            return TObjAction::try_start_action(attacker, collider, accuracy);
        }
        return 0;
    }

    virtual s32 roll_physical_accuracy(TObjAction *attacker, s32 collider, f32 accuracy) {
        if (mode != MODE_WAITING) {
            return TObjAction::roll_physical_accuracy(attacker, collider, accuracy);
        }
        return 0;
    }

    virtual void apply_knockback_from_attacker(TObjBase *, f32) {}

    virtual void render();
    f32 view_range;   // update_object_view_visibility's arguments
    f32 model_radius; // the model's bounding radius
    f32 hover_height; // apply_actor_gravity's height; 20 + sin(bob_phase), shrinks the shadow
    s32 bob_phase;    // advanced by 2184 per frame
    f32 part_spread;  // the parts' vertical spread in render
    f32 effect_scale; // the effect part's scale in render
    u32 spin_angle;   // the spinning part's y rotation
    Vec shadow_pos;   // apply_actor_gravity's position; the shadow is drawn there
    s32 visible;      // the last update_object_view_visibility result
    void complete_and_destroy();
    void update_parts_close();
    void update_effect_shrink();
    virtual void run_task();
    static TObjEnemy *create(EnemyPlacement *set_data);
    static void destroy_instance();
    static void load_shared_resource();
    static TFontSmallTask *create_font(Vec *pos, s32 color, s32 life, const char *text);
};

LAYOUT_ASSERT(TOCtrlDubchik_size, sizeof(TOCtrlDubchik) == 0x3A0);
#endif

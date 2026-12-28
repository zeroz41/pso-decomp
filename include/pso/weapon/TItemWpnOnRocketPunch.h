#ifndef PSO_WEAPON_TITEMWPNONROCKETPUNCH_H
#define PSO_WEAPON_TITEMWPNONROCKETPUNCH_H
#include "types.h"
#include "pso/weapon/TItemWpnOriginalName.h"
#include "pso/system/data/FlagWord.h"

class TItemShoot;

// The S-rank punch.
class TItemWpnOnRocketPunch : public TItemWpnOriginalName {
public:
    TItemWpnOnRocketPunch(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnOnRocketPunch();
    virtual void transform_model_node();
    virtual void draw_held_model();
    virtual void emit_marker_effects();
    // Item timer callback: the ring is no longer out.
    static void clear_rico_ring_flag(TObject *object);
    // The model its shots are drawn with: second_model while flag 4 is set, else model_data[1].
    NJS_OBJECT *get_punch_shot_model();
    FlagWord flags;      // 1: drawing the second barrel, 2: ring out, 4: firing
    Vec shot_origins[2]; // get_joint_position(1) per barrel, launch_shot origins
};

// The weapon's hit callback (hit_callback).
void s_rank_punch_hit_effect(TObject *layer, TItemEquipBase *weapon, u16 target_id, s32 body);

TItemShoot *spawn_shot_effect(TItemWeapon *owner, const Vec *origin, const Vec *end, f32 frames);

inline void debug_weapon_attack_hook(void) {}

// The weapon's wall impact callback (impact_callback).
void notify_hit_target(TObject *layer, TItemEquipBase *weapon, const Vec *start, Vec *end);

#endif

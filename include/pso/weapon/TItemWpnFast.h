#ifndef PSO_WEAPON_TITEMWPNFAST_H
#define PSO_WEAPON_TITEMWPNFAST_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/object/base/TObjColli.h"

// The Panzer Faust.
class TItemWpnFast : public TItemWeapon {
public:
    virtual ~TItemWpnFast();
    virtual void update_weapon();
    virtual void emit_marker_effects();
    // Clears reload_timer.
    virtual void on_equipped();
    virtual void init_weapon_effect_descriptor(WeaponEffectDescriptor *desc);
    // Draws the loaded projectile (second_model) while reload_timer is 0.
    virtual void transform_model_node();
    TItemWpnFast(TObject *parent, TItemData *item);
    Vec projectile_scale; // the scale transform_model_node writes out again when it draws the projectile
    u8 pad_204[0x234 - 0x204];
    s32 reload_timer; // 60 after a shot, counted down by update_weapon
    f32 pad_238;
    u32 descriptor_flags; // attack_col_flag bits ORed into the effect descriptor's flags
};

LAYOUT_ASSERT(TItemWpnFast_size, sizeof(TItemWpnFast) == 0x240);

TItem *create_panzer_faust(TItemData *item);
// The Panzer Faust's hit and wall-hit callbacks.
void spawn_faust_hit_explosion(s32 item_id, ActorBodyHit *hit, Vec *velocity);
void spawn_faust_wall_explosion(s32 item_id, const Vec *pos, Vec *velocity);

#endif

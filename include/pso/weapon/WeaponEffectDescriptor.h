#ifndef PSO_WEAPON_WEAPONEFFECTDESCRIPTOR_H
#define PSO_WEAPON_WEAPONEFFECTDESCRIPTOR_H

#include "pso/item/TItemAttackColBase.h"
#include "pso/system/NinjaTypes.h"
#include <stddef.h>

// Called when the collider hits a wall (or at once for an instant one):
// the weapon's item id, where it is and its velocity.
typedef void (*TItemAttackColHitWall)(s32 item_id, const Vec *position, Vec *velocity);
// Called for each target it hits: the weapon's item id, the target's
// ActorBodyHit entry and the collider's velocity.
typedef void (*TItemAttackColHitObject)(s32 item_id, ActorBodyHit *hit, Vec *velocity);

// WeaponEffectDescriptor::flags: how TItemAttackCol moves, draws and hits.
enum attack_col_flag {
    ATTACK_COL_FLAG_AIMED = 0x1,                // flies along direction (else straight ahead at rotation_y)
    ATTACK_COL_FLAG_STAR_LIGHT = 0x2,           // with a star light of star_width and color
    ATTACK_COL_FLAG_ROLL = 0x4,                 // turns about its z axis each frame (shift_collision_bounds)
    ATTACK_COL_FLAG_EXTRA_NODE_TRANSFORM = 0x8, // the model's second node gets extra_rotation and extra_scale
    ATTACK_COL_FLAG_REFRACTION_PARTICLE = 0x10, // trails a continuous refraction particle
    ATTACK_COL_FLAG_SPIN = 0x20,                // turns about its y axis each frame
    ATTACK_COL_FLAG_NO_DIRECT_HIT = 0x80,       // on_hit only runs hit_effect (and WEAPON_HIT)
    ATTACK_COL_FLAG_DAMAGE_FALLOFF = 0x100,     // damage_scale drops to 3/4 after each hit
    ATTACK_COL_FLAG_WEAPON_HIT = 0x200,         // with NO_DIRECT_HIT: the weapon's deliver_hit hits the target
    ATTACK_COL_FLAG_INSTANT = 0x800,            // checks its hits once at creation, then destroys itself
};

// Weapon overrides and the collider constructor share this shot record.
struct WeaponEffectDescriptor : AttackColParams {
    s32 rotation_y;
    Vec direction;
    f32 speed;
    f32 range;
    u32 flags; // attack_col_flag bits
    NJS_OBJECT *model;
    NJS_TEXLIST *texlist;
    f32 scale;
    s32 spin[3];
    f32 star_width;
    NJS_ARGB color;
    TItemAttackColHitWall wall_effect;
    TItemAttackColHitObject hit_effect;
    s32 particle;
    s32 trail_particle;
};

LAYOUT_ASSERT(WeaponEffectDescriptorSize, sizeof(WeaponEffectDescriptor) == 0x80);
LAYOUT_ASSERT(WeaponEffectDescriptorModelOffset, offsetof(WeaponEffectDescriptor, model) == 0x44);
LAYOUT_ASSERT(WeaponEffectDescriptorColorOffset, offsetof(WeaponEffectDescriptor, color) == 0x60);
LAYOUT_ASSERT(WeaponEffectDescriptorWallOffset, offsetof(WeaponEffectDescriptor, wall_effect) == 0x70);
LAYOUT_ASSERT(WeaponEffectDescriptorHitOffset, offsetof(WeaponEffectDescriptor, hit_effect) == 0x74);

WeaponEffectDescriptor *reset_weapon_effect_descriptor(WeaponEffectDescriptor *params);

#endif

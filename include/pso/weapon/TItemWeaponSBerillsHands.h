#ifndef PSO_WEAPON_TITEMWEAPONSBERILLSHANDS_H
#define PSO_WEAPON_TITEMWEAPONSBERILLSHANDS_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

struct NJS_TEXLIST;

// S-Berill's Hands (WEAPON_GROUP_S_BERILLS_HANDS): #1 sets WEAPON_FLAG_DEFERRED_DRAW once charge_ticks has counted
// down, and from then on transform_model_node sways the projected texture by sway_offset.
class TItemWeaponSBerillsHands : public TItemWeapon {
public:
    virtual ~TItemWeaponSBerillsHands();
    virtual void transform_model_node();
    virtual void draw_held_model();
    virtual void update_weapon();
    virtual void emit_marker_effects();
    TItemWeaponSBerillsHands(TObject *parent, TItemData *item);
    s32 charge_ticks; // 5 at construction and on emit_marker_effects, counted down by update_weapon
    s32 sway_offset;  // 182 * sin(sway_angle) once charge_ticks is 0
    s32 sway_angle;   // angle, +0xB6 per update_weapon
};

TItem *create_s_berills_hands_weapon(TItemData *item);

// The texture list holding the shared capture texture (defined in TObjPlayer_80083594.cpp).
extern NJS_TEXLIST shared_capture_texture_list;
NJS_TEXLIST *get_shared_capture_texture_list(void);

#endif

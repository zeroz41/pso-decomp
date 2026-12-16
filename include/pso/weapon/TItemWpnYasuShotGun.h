#ifndef PSO_WEAPON_TITEMWPNYASUSHOTGUN_H
#define PSO_WEAPON_TITEMWPNYASUSHOTGUN_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/WeaponOpenState.h"
#include <dolphin/mtx/GeoTypes.h>

// The Yasminkov 7000V.
class TItemWpnYasuShotGun : public TItemWeapon {
public:
    TItemWpnYasuShotGun(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnYasuShotGun();
    virtual void update_weapon();
    virtual void emit_marker_effects();
    virtual void transform_model_node();
    weapon_open_state state;
    Vec model_offset; // transform_model_node's translation; y slides 0..2.7 with the shot
};

#endif

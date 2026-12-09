#ifndef PSO_WEAPON_TITEMWPNWAND_H
#define PSO_WEAPON_TITEMWPNWAND_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The canes (WEAPON_GROUP_CANE). The Trial Edition calls this class TItemWpnWand and the wands TItemWpnCane.
class TItemWpnWand : public TItemWeapon {
public:
    TItemWpnWand(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnWand();
    virtual void transform_model_node();
    virtual void update_idle();
    virtual void update_attack();
    f32 scale;          // uniform model scale of item index 5, eased per state
    s32 attack_spawned; // set once update_attack has spawned its cane effect
};

#endif

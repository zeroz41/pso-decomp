#ifndef PSO_WEAPON_TITEMWPNNYOIBOU_H
#define PSO_WEAPON_TITEMWPNNYOIBOU_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include <dolphin/mtx/GeoTypes.h>

// The Monkey King Bar.
class TItemWpnNyoibou : public TItemWeapon {
public:
    TItemWpnNyoibou(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnNyoibou();
    virtual void transform_model_node();
    virtual void update_idle();
    virtual void update_attack();
    Vec scale; // scale_current_matrix of model 0; update_idle/update_attack ease z
};

#endif

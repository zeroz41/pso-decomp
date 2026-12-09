#ifndef PSO_WEAPON_TITEMWEAPONSRANKNEEDLE_H
#define PSO_WEAPON_TITEMWEAPONSRANKNEEDLE_H
#include "types.h"
#include "pso/weapon/TItemWeaponSRank.h"

class TItemWpnOnSpreadNeedle : public TItemWpnOriginalName {
public:
    TItemWpnOnSpreadNeedle(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnOnSpreadNeedle();
    virtual void emit_marker_effects();
};

#endif

#ifndef PSO_WEAPON_TITEMWEAPONSRANKNEEDLE_H
#define PSO_WEAPON_TITEMWEAPONSRANKNEEDLE_H
#include "types.h"
#include "pso/weapon/TItemWeaponSRank.h"

class TItemWeaponSRankNeedle : public TItemWeaponSRank {
public:
    TItemWeaponSRankNeedle(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWeaponSRankNeedle();
    virtual void emit_marker_effects();
};

#endif

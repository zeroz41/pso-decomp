#ifndef PSO_WEAPON_TITEMWEAPONSTRIKEROFCHAO_H
#define PSO_WEAPON_TITEMWEAPONSTRIKEROFCHAO_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWeaponStrikerOfChao : public TItemWeapon {
public:
    virtual ~TItemWeaponStrikerOfChao();
    virtual void draw_held_model();
    virtual void emit_marker_effects();
    virtual void update_weapon();
    TItemWeaponStrikerOfChao(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    s32 swing_angle; // BAMS, added to model node +0x18: rises 5 degrees per update from 0 to 30 once, then falls from 30 to 0 and restarts at 30
    s32 swing_rising; // 1 during the first rise; afterwards set for one update after each restart at 30
};

#endif

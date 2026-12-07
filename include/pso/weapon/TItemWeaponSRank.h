#ifndef PSO_WEAPON_TITEMWEAPONSRANK_H
#define PSO_WEAPON_TITEMWEAPONSRANK_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Base of the S-rank weapons (create_srank_common_weapon makes the plain one).
class TItemWeaponSRank : public TItemWeapon {
public:
    TItemWeaponSRank(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWeaponSRank();
    void send_srank_stat_extra(TObjChara *target, s32 body);
    void send_srank_stat_extra_to_locks();
    virtual void emit_marker_effects();
    virtual void on_equipped();
    virtual void deliver_hit(TObjPlayer *attacker, TObjChara *target, s32 attack_kind, f32 scale, s32 body);
    void set_special_selector(u8);
    // First virtual of its own, run first by emit_marker_effects: the weapon's
    // own effect or animation start. The empty base body sits at the end of
    // TItemWeaponSRankBlade's text.
    virtual void start_attack_effect();

    s32 kind; // get_item_index()
};

#endif

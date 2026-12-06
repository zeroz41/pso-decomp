#ifndef PSO_WEAPON_TITEMWEAPONSRANK_H
#define PSO_WEAPON_TITEMWEAPONSRANK_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// TItemWeaponSRank::kind, the S-rank weapon's special (its item index): Jellen and Zalure hit with those attack kinds,
// the regenerations start an HP or TP regeneration timer, the others set the weapon special of the same name.
enum TItemWeaponSRank_kind {
    SRANK_SPECIAL_NONE = 0,
    SRANK_SPECIAL_JELLEN = 1,
    SRANK_SPECIAL_ZALURE = 2,
    SRANK_SPECIAL_HP_REGENERATION = 3,
    SRANK_SPECIAL_TP_REGENERATION = 4,
    SRANK_SPECIAL_BURNING = 5,
    SRANK_SPECIAL_TEMPEST = 6,
    SRANK_SPECIAL_BLIZZARD = 7,
    SRANK_SPECIAL_ARREST = 8,
    SRANK_SPECIAL_CHAOS = 9,
    SRANK_SPECIAL_HELL = 10,
    SRANK_SPECIAL_SPIRIT = 11,
    SRANK_SPECIAL_BERSERK = 12,
    SRANK_SPECIAL_DEMONS = 13,
    SRANK_SPECIAL_GUSH = 14,
    SRANK_SPECIAL_GEIST = 15,
    SRANK_SPECIAL_KINGS = 16,
};

// Base of the S-rank weapons (create_srank_common_weapon makes the plain one).
class TItemWeaponSRank : public TItemWeapon {
public:
    TItemWeaponSRank(TObject *parent, u8 *item);
    static TItem *create(u8 *item);
    virtual ~TItemWeaponSRank();
    void send_srank_stat_extra(TObjChara *target, s32 body);
    void send_srank_stat_extra_to_locks();
    virtual void emit_marker_effects();
    virtual void on_equipped();
    virtual void deliver_hit(TObjPlayer *attacker, TObjChara *target, player_attack_kind attack_kind, f32 scale,
                             s32 body);
    void set_special_selector(u8);
    // First virtual of its own, run first by emit_marker_effects: the weapon's
    // own effect or animation start. The empty base body sits at the end of
    // TItemWeaponSRankBlade's text.
    virtual void start_attack_effect();

    TItemWeaponSRank_kind kind; // get_item_index()
};

#endif

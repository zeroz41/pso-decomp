#ifndef PSO_WEAPON_TITEMWPNORIGINALNAME_H
#define PSO_WEAPON_TITEMWPNORIGINALNAME_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Base of the S-rank weapons (create_srank_common_weapon makes the plain one).
class TItemWpnOriginalName : public TItemWeapon {
public:
    // kind, the S-rank weapon's special (its item index): Jellen and Zalure hit with those attack kinds,
    // the regenerations start an HP or TP regeneration timer, the others set the weapon special of the same name.
    enum kind_id {
        KIND_NONE = 0,
        KIND_JELLEN = 1,
        KIND_ZALURE = 2,
        KIND_HP_REGENERATION = 3,
        KIND_TP_REGENERATION = 4,
        KIND_BURNING = 5,
        KIND_TEMPEST = 6,
        KIND_BLIZZARD = 7,
        KIND_ARREST = 8,
        KIND_CHAOS = 9,
        KIND_HELL = 10,
        KIND_SPIRIT = 11,
        KIND_BERSERK = 12,
        KIND_DEMONS = 13,
        KIND_GUSH = 14,
        KIND_GEIST = 15,
        KIND_KINGS = 16,
    };

    TItemWpnOriginalName(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnOriginalName();
    void send_srank_stat_extra(TObjAction *target, s32 body);
    void send_srank_stat_extra_to_locks();
    virtual void emit_marker_effects();
    virtual void on_equipped();
    virtual void deliver_hit(TObjPlayer *attacker, TObjAction *target, player_attack_kind attack_kind, f32 scale,
                             s32 body);
    void set_special_selector(u8);
    // First virtual of its own, run first by emit_marker_effects: the weapon's
    // own effect or animation start. The empty base body sits at the end of
    // TItemWpnOnBlade's text.
    virtual void start_attack_effect();

    kind_id kind; // get_item_index()
};

#endif

#ifndef PSO_WEAPON_TITEMWEAPONYAMIGARASU_H
#define PSO_WEAPON_TITEMWEAPONYAMIGARASU_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Yamigarasu weapon class (old names
// yamigarasu_start_timers, init_vtable_804A3738): its equip hook (slot 57) starts the
// confusion curse timer and a 90-frame timer event on the equip effect
// objects. Made by TItemWpnMuramasa::create.
class TItemWpnMuramasa : public TItemWeapon {
public:
    virtual void on_equipped();
    virtual ~TItemWpnMuramasa();
    TItemWpnMuramasa(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif

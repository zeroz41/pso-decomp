#ifndef PSO_WEAPON_TITEMWPNONSLICER_H
#define PSO_WEAPON_TITEMWPNONSLICER_H
#include "types.h"
#include "pso/weapon/TItemWpnOriginalName.h"

// The S-rank slicer.
class TItemWpnOnSlicer : public TItemWpnOriginalName {
public:
    TItemWpnOnSlicer(TObject *parent, TItemData *item);
    virtual ~TItemWpnOnSlicer();
    virtual void emit_marker_effects();
};

TItem *create_s_rank_slicer_weapon(TItemData *item);

#endif

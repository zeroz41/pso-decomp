#ifndef PSO_WEAPON_TITEMWPNONSPREADNEEDLE_H
#define PSO_WEAPON_TITEMWPNONSPREADNEEDLE_H
#include "types.h"
#include "pso/weapon/TItemWpnOriginalName.h"

// The S-rank needle.
class TItemWpnOnSpreadNeedle : public TItemWpnOriginalName {
public:
    TItemWpnOnSpreadNeedle(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnOnSpreadNeedle();
    virtual void emit_marker_effects();
};

#endif

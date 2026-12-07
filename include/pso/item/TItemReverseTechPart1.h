#ifndef PSO_ITEM_TITEMREVERSETECHPART1_H
#define PSO_ITEM_TITEMREVERSETECHPART1_H

#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"
#include "types.h"

class TAdRicoRingCtrl;

// TItemReverseTechPart1::state.
enum reverse_tech_part1_state {
    REVERSE_TECH_PART1_WAIT = 0, // until TItemReverseTechPart2::destroy_and_flag
    REVERSE_TECH_PART1_FADE_IN = 1,
    REVERSE_TECH_PART1_HOLD = 2,
    REVERSE_TECH_PART1_FADE_OUT = 3,
    REVERSE_TECH_PART1_DONE = 4,
};

class TItemReverseTechPart1 : public TObject {
public:
    TItemReverseTechPart1(TObject *parent, NJS_TEXLIST *texlist);
    virtual ~TItemReverseTechPart1();
    virtual void run_task();

    reverse_tech_part1_state state;
    s32 timer;
    s32 fade_in_time;
    s32 hold_time;
    s32 fade_out_time;
    TAdRicoRingCtrl *ring;

    static TItemReverseTechPart1 *instance; // set by the constructor; TItemReverseTechPart2::destroy_and_flag starts it
    static const char *name;
};

LAYOUT_ASSERT(TItemReverseTechPart1Size, sizeof(TItemReverseTechPart1) == 0x34);

#endif

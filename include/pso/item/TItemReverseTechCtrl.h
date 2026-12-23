#ifndef PSO_ITEM_TITEMREVERSETECHCTRL_H
#define PSO_ITEM_TITEMREVERSETECHCTRL_H

#include "pso/system/task/TObject.h"
#include "types.h"

class TItemReverseTechCtrl : public TObject {
public:
    TItemReverseTechCtrl(TObject *parent);
    virtual ~TItemReverseTechCtrl();
    virtual void run_task();
    s32 key_progress[3];

    static TItemReverseTechCtrl *create(TObject *parent);
};

LAYOUT_ASSERT(TItemReverseTechCtrl_size, sizeof(TItemReverseTechCtrl) == 0x28);

struct ReverseTechCode {
    s8 *keys;
    s32 length;
    void (*activate)(void);
};

void activate_fast_rotation_code(void);
void activate_reverse_rotation_code(void);
void activate_uraending_code(void);

#endif

#ifndef PSO_QUEST_TQUESTDAMAGETASK_H
#define PSO_QUEST_TQUESTDAMAGETASK_H

#include "types.h"
#include "pso/system/task/TObject.h"

// The quest add_damage_to opcode's one-shot task: on its first update it
// hands the player with client_id a direct attack of ATTACK_KIND_FIXED_DAMAGE for `damage`
// and destroys itself.
class TQuestDamageTask : public TObject {
public:
    TQuestDamageTask(u16 client_id, TObject *parent, f32 damage);
    virtual ~TQuestDamageTask();
    virtual void run_task();
    f32 damage;
    u16 client_id;
    u8 pad_22[0x2];
};

LAYOUT_ASSERT(TQuestDamageTask_size, sizeof(TQuestDamageTask) == 0x24);

#endif

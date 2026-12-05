#ifndef PSO_OBJECT_BASE_STATSTATUSRECEIPT_H
#define PSO_OBJECT_BASE_STATSTATUSRECEIPT_H
#include "types.h"

// A status effect: the Shifta/Jellen or Deband/Zalure effect taken by the stat-status virtuals, and the 6x0C/6x0D
// status add/remove items.
struct StatStatusReceipt {
    // An attack_kind_id (ATTACK_KIND_SHIFTA/DEBAND raise, ATTACK_KIND_JELLEN/ZALURE lower; ailments and
    // ATTACK_KIND_ANTI in a 6x0C add), or a status_effect_slot in a 6x0D remove.
    s32 kind;
    f32 power;
};

#endif

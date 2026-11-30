#ifndef PSO_OBJECT_BASE_STATSTATUSRECEIPT_H
#define PSO_OBJECT_BASE_STATSTATUSRECEIPT_H
#include "types.h"

// The Shifta/Jellen or Deband/Zalure effect taken by the stat-status virtuals.
struct StatStatusReceipt {
    s32 kind; // attack kind (see DirectAttackPayload): 9 Shifta, 10 Deband raise; 11 Jellen, 12 Zalure lower
    f32 power;
};

#endif

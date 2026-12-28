#ifndef PSO_OBJECT_BASE_DIRECTATTACKPAYLOAD_H
#define PSO_OBJECT_BASE_DIRECTATTACKPAYLOAD_H
#include "types.h"

// What an attack does: the payload receive_direct_attack takes, the Shifta/Jellen or Deband/Zalure effect it hands
// the stat-status virtuals, and the 6x0C/6x0D status add/remove items.
struct DirectAttackPayload {
    // An attack_kind_id (AttackKind.h), not a technique id: ATTACK_KIND_SHIFTA/DEBAND raise,
    // ATTACK_KIND_JELLEN/ZALURE lower, ailments and ATTACK_KIND_ANTI in a 6x0C add. A status_effect_slot in a
    // 6x0D remove.
    s32 kind;
    f32 power;
    void bswap();
};

#endif

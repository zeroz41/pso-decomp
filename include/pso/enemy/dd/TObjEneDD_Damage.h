#ifndef PSO_ENEMY_DD_TOBJENEDD_DAMAGE_H
#define PSO_ENEMY_DD_TOBJENEDD_DAMAGE_H
#include "types.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/TObjAction.h"
#include "pso/enemy/AreaAttackContact.h"

class AreaAttackHistory;

class TObjEneDD_Damage : public TObjColli {
public:
    TObjEneDD_Damage(TObject *parent, TObjBase *owner);
    TObjEneDD_Damage(TObject *parent, TObjBase *owner, const CollisionBody *parts, s32 count);
    virtual ~TObjEneDD_Damage();
    void update_body_contact_flag(f32);
    virtual s32 call_vt13_with_default(const AreaAttackContact *contact, DirectAttackPayload *attack,
                                       AreaAttackHistory *history);
    virtual s32 area_attack_deliver_direct(const AreaAttackContact *contact, DirectAttackPayload *attack,
                                           AreaAttackHistory *history, f32 range);
    // Delivers attack to every eligible player in reach, with no hit history (inferred name).
    virtual s32 deliver_direct_no_history(const AreaAttackContact *contact, DirectAttackPayload *attack);
    virtual void call_vt16_with_default(const AreaAttackContact *contact, AreaAttackHistory *history);
    virtual s32 area_attack_deliver_physical(const AreaAttackContact *contact, AreaAttackHistory *history, f32 range);
    // Delivers a physical hit to every eligible player in reach, with no hit history (inferred name).
    virtual void deliver_physical_no_history(const AreaAttackContact *contact);
    virtual void area_attack_apply_recoil(TObjAction *target, f32 recoil);
    virtual void area_attack_receive_direct(TObjAction *target, const f32 *recoil, DirectAttackPayload *attack);
    virtual void apply_hit_if_active(TObjAction *target, const f32 *recoil);
    // Takes the firing actor and its room.
    void set_owner(TObjBase *actor);
    void set_position_from(const Vec *pos);
    s32 is_target_eligible(u32 actor_flags);
    TObjBase *owner; // the actor that fired this hitbox
};

LAYOUT_ASSERT(TObjEneDD_Damage_size, sizeof(TObjEneDD_Damage) == 0xB0);

#endif

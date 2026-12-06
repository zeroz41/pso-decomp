#include "types.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TAttackCollider.h"
#include "pso/enemy/mericarol/TObjEneBm9Mericarol_Bomb.h"
#include "pso/boss/goldragon/AreaAttackHistory.h"
#include "pso/system/vector.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/mericarol/TObjEneBm9Mericarol.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/object/base/ActorCollision.h"
#include <ginja/MatrixVector.h>
#include "pso/map/CsnQuery.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/TObjBase.h"
#include "AngleUnits.h"
#include "pso/object/base/AttackKind.h"

const char *TObjEneBm9Mericarol_Bomb::class_name = "TObjEneBm9Mericarol_Bomb";

TObjEneBm9Mericarol_Bomb::TObjEneBm9Mericarol_Bomb(TObjEneBm9Mericarol *owner, Vec *start, Vec *target, f32 power,
                                                   f32 speed, s32 final_blast)
    : TAttackCollider(owner, owner) {
    Vec d;
    f32 k;
    m_name = TObjEneBm9Mericarol_Bomb::class_name;
    if (TObjEneDD::check_v2_mode()) {
        attack.kind = ATTACK_KIND_DARK;
    } else {
        switch (owner->get_phase()) {
        case TObjEneBm9Mericarol::PHASE_MERIKLE:
            attack.kind = ATTACK_KIND_ICE;
            break;
        case TObjEneBm9Mericarol::PHASE_MERICUS:
            attack.kind = ATTACK_KIND_THUNDER;
            break;
        case TObjEneBm9Mericarol::PHASE_MERICAROL:
        default:
            this->final_blast = final_blast;
            attack.kind = ATTACK_KIND_PHYSICAL;
            break;
        }
    }
    this->attack.power = power;
    switch (owner->get_phase()) {
    case TObjEneBm9Mericarol::PHASE_MERIKLE:
        phase_effect_id = 522;
        break;
    case TObjEneBm9Mericarol::PHASE_MERICUS:
        phase_effect_id = 521;
        break;
    case TObjEneBm9Mericarol::PHASE_MERICAROL:
    default:
        phase_effect_id = 520;
        break;
    }
    bodies->radius = 2.0f;
    owner_id = owner->get_entity_id();
    VecCopy(&pos, start);
    VecCopy(&position, &pos);
    ground_normal.x = 0.0f;
    ground_normal.y = 0.0f;
    ground_normal.z = 0.0f;
    d.x = target->x - start->x;
    d.y = 12.0f + (target->y - start->y);
    d.z = target->z - start->z;
    if (0.0f != vector_length(&d)) {
        normalize_vector(&d);
    }
    velocity.x = d.x * speed;
    k = 3.0f + speed;
    velocity.y = d.y * speed;
    velocity.z = d.z * speed;
    look_ahead.x = d.x * k;
    look_ahead.y = d.y * k;
    look_ahead.z = d.z * k;
    contact.recoil = 0.0f;
    contact.contact_flags = 1;
    fall_speed = 0.0f;
    age = 0;
    state = 0;
    effect = NULL;
    phase_effect = NULL;
    shadow_visible = 1;
}

TObjEneBm9Mericarol_Bomb::~TObjEneBm9Mericarol_Bomb() {
    if (effect != NULL) {
        effect->queue_destruction();
        effect = NULL;
    }
    if (phase_effect != NULL) {
        phase_effect->queue_destruction();
        phase_effect = NULL;
    }
}

void TObjEneBm9Mericarol_Bomb::run_task() {
    Vec v;
    Angle3 r1;
    Angle3 r2;
    CsnHit *hit;
    f32 d;
    switch (state) {
    case 0:
        age++;
        if ((f32)age >= 150.0f) {
            queue_destruction();
            return;
        }
        fall_speed -= 0.15f;
        VecCopy(&v, &pos);
        vec3_add_to(&v, &look_ahead);
        v.y += fall_speed - 3.0f;
        if (csnVector(&pos, &v, 0x1EFF) != 0) {
            queue_destruction();
            return;
        }
        pos.x += velocity.x;
        pos.y += velocity.y;
        pos.z += velocity.z;
        hit = csnVecterUnder(&pos, 0x16EF);
        if (hit != NULL) {
            position.y = hit->contact->point.y;
            VecCopy(&ground_normal, &hit->contact->normal);
            shadow_visible = 1;
        } else {
            shadow_visible = 0;
        }
        position.x = pos.x;
        position.z = pos.z;
        d = pos.y - position.y;
        if (d > 20.0f) {
            bodies->flags |= COLLISION_BODY_HIGH;
            bodies->flags &= ~COLLISION_BODY_LOW;
        } else {
            bodies->flags &= ~COLLISION_BODY_HIGH;
            bodies->flags |= COLLISION_BODY_LOW;
        }
        bodies->offset.y = d;
        if (this->deliver_direct_no_history(&this->contact, &this->attack) != 0) {
            ((TObjEneBm9Mericarol *)(find_entity_by_id(owner_id)))->notify_bomb_hit();
            if (attack.kind == ATTACK_KIND_PHYSICAL && this->final_blast != 0) {
                attack.kind = ATTACK_KIND_CONFUSE;
                this->deliver_direct_no_history(&this->contact, &this->attack);
            }
            queue_destruction();
            return;
        }
    case 1:
    default:
        if (effect == NULL) {
            r1.x = 0;
            r1.y = this->yaw + ANGLE_DEGREES(90);
            r1.z = 0;
            effect = (TParticleCtrl *)spawn_particle_effect_with_rotation(&pos, &r1, 519, PARTICLE_FLAG_ANY_DISTANCE);
            if (effect != NULL) {
                effect->enable();
            }
        } else {
            effect->set_position(&pos);
        }
        if (phase_effect == NULL) {
            r2.x = 0;
            r2.y = this->yaw + ANGLE_DEGREES(90);
            r2.z = 0;
            phase_effect = (TParticleCtrl *)spawn_particle_effect_with_rotation(&pos, &r2, phase_effect_id,
                                                                                PARTICLE_FLAG_ANY_DISTANCE);
            if (phase_effect != NULL) {
                phase_effect->enable();
            }
        } else {
            phase_effect->set_position(&pos);
        }
        break;
    }
}

void TObjEneBm9Mericarol_Bomb::render() {
    if (shadow_visible != 0) {
        TObjEneDD::draw_oriented_shadow(&position, &ground_normal, 0, NULL);
    }
}

s32 TObjEneBm9Mericarol_Bomb::area_attack_deliver_direct(const AreaAttackContact *contact, DirectAttackPayload *attack,
                                                         AreaAttackHistory *history, f32 range) {
    s32 hit;
    u32 mask;
    TObjChara *obj;
    s32 i;
    s32 ok;
    hit = 0;
    mask = 0;
    if (this->owner == 0) {
        return 0;
    }
    clear_battle_param_slots();
    if (contact->contact_flags & 1) {
        update_body_contact_flag(range);
        mask |= COLLISION_BODY_TOUCHES_PLAYER;
    }
    if (contact->contact_flags & 2) {
        mark_enemy_body_contacts();
        mask |= COLLISION_BODY_TOUCHES_ENEMY;
    }
    if (this->bodies->flags & mask) {
        for (i = 0; i < 16; i++) {
            obj = TObjPlayer::get_battle_param(i);
            if (obj == 0) {
                break;
            }
            if (obj_is_hit_receivable(obj) && obj != this->owner && is_target_eligible(obj->actorFlags) &&
                !(fabs_float(pos.y - obj->body_center.y) > 30.0f)) {
                ok = 1;
                if (history != 0 && attack_target_history_add(history, obj) == 0) {
                    ok = 0;
                }
                if (ok != 0) {
                    area_attack_receive_direct(obj, &contact->recoil, attack);
                    hit = 1;
                }
            }
        }
    }
    return hit;
}

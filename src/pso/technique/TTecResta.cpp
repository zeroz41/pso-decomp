#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/technique/TechniqueParams.h"
#include "pso/technique/TTecResta.h"
#include "pso/technique/TTecRestaEff.h"
#include "pso/technique/TDelayedSoundEffect.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/vector.h"
#include "pso/technique/TTecReverser.h"

#include "pso/technique/TTecAnti.h"
#include "pso/technique/TTecLuker.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include "pso/technique/TTecCtrl.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/player/TargetCursorList.h"
#include "pso/object/base/TObjBase.h"
#include "pso/technique/TechniqueId.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/object/base/AttackKind.h"

const char *TTecResta::class_name = "TTecResta";

extern "C" {
RecoveryEffectRow resta_self_recovery_effect_table[3] = {
    { 0x14, 1, 0x2C, 0 },
    { 0, 1, 0x2D, 1 },
    { 0x14, 1, 0x2E, 0 },
};
}

void TTecReverser::apply_to_target(TObjChara *target) {
    DirectAttackPayload hit;
    hit.kind = ATTACK_KIND_REVIVE;
    hit.power = params.power;
    target->receive_direct_attack(source, hit, 0, -1, -1);
    new TDelayedSoundEffect(&target->position, 45, 0x4002AD13, tl_07);
}

TTecResta::TTecResta(TObjBase *owner, Vec *pos, s32 level) : TTecPlayerInfluence(owner, pos, level) {
    TObjCollidable *t;
    m_name = class_name;
    use_targets = 0;
    init_parameters();
    t = target;
    if (t != NULL) {
        t->bodies->radius = 5.0f + params.range;
    }
    if (source != NULL) {
        sourceId = source->get_entity_id();
    }
    if (show_effects != 0) {
        init_cast();
        play_launch_sound();
    }
}

#pragma push
#pragma opt_common_subs off

TTecResta::TTecResta(TObjBase *owner, Vec *pos, TargetCursorList *target_list, s32 level)
    : TTecPlayerInfluence(owner, pos, level) {
    TObjCollidable *t;
    m_name = class_name;
    use_targets = 1;
    copy_technique_target_list(&targets, target_list);
    init_parameters();
    t = target;
    if (t != NULL) {
        t->bodies->radius = 5.0f + params.range;
    }
    if (source != NULL) {
        sourceId = source->get_entity_id();
    }
    if (show_effects != 0) {
        init_cast();
        play_launch_sound();
    }
}

#pragma pop

TTecResta::~TTecResta() {}

void TTecResta::run_task() {
    TObjCollidable *member;
    s32 i;
    source = find_entity_by_id(sourceId);
    if (!TObject::is_parents_unqueued(source)) {
        queue_destruction();
        return;
    }
    if (use_targets != 0) {
        if (level <= 1) {
            apply_to_player((TObjPlayer *)source);
        } else {
            apply_to_player((TObjPlayer *)source);
            if (targets.count != 0) {
                for (i = 0; i < targets.count; i++) {
                    member = find_entity_by_id(targets.records[i].id);
                    if (TObject::is_parents_unqueued(member)) {
                        apply_to_player((TObjPlayer *)member);
                    }
                }
            }
        }
    } else if (level <= 1) {
        apply_to_player((TObjPlayer *)source);
    } else {
        deliver_technique_to_party_targets();
    }
    queue_destruction();
}

void TTecResta::render() {}

#pragma push
#pragma opt_common_subs off

void TTecResta::apply_to_player(TObjPlayer *player) {
    DirectAttackPayload hit;
    if (player->is_script_controlled()) {
        return;
    }
    hit.kind = ATTACK_KIND_HEAL;
    hit.power = params.power;
    if (!is_split_screen()) {
        TWindowCtrl::show_party_effect(source->get_entity_id(), player->get_entity_id(), ATTACK_KIND_HEAL);
    }
    player->receive_direct_attack(source, hit, 0, TECHNIQUE_RESTA, -1);
    if (source->get_entity_id() == player->get_entity_id()) {
        if (show_effects != 0) {
            new TTecRestaEff(&player->body_center, source, tl_07);
        }
    } else if (show_effects != 0) {
        TParticleCtrl *e = spawn_particle_effect_with_flags(&player->body_center, 502, 0x10);
        if (e != NULL) {
            e->set_owner_id(player->get_entity_id());
        }
        e = spawn_particle_effect_with_flags(&player->body_center, 503, 0x10);
        if (e != NULL) {
            e->set_owner_id(player->get_entity_id());
        }
    }
    if (show_effects != 0) {
        new TDelayedSoundEffect(&player->body_center, 20, 0x4002A80F, tl_07);
    }
}

#pragma pop

void TTecResta::create(TObjBase *owner, Vec *pos, s32 level) {
    new TTecResta(owner, pos, level);
}

void TTecResta::create(TObjBase *source, Vec *origin, TargetCursorList *targets, s32 level) {
    new TTecResta(source, origin, targets, level);
}

#pragma push
#pragma opt_common_subs off

TTecRestaEff::TTecRestaEff(Vec *pos, TObjBase *owner, TObject *parent) : TObject(parent) {
    Vec v;
    s32 i;
    RecoveryEffectRow *row;
    m_timer = 0;
    for (i = 0; i < ARRAY_COUNT(m_emitters); i++) {
        m_emitters[i] = 0;
    }
    m_owner = owner;
    for (i = 0; i < ARRAY_COUNT(resta_self_recovery_effect_table); i++) {
        VecCopy(&v, pos);
        row = &resta_self_recovery_effect_table[i];
        if (row->flags & 1) {
            v.y -= 5.0f;
        }
        if (i == 2) {
            m_emitters[i] = create_timed_particle_emitter_with_flags(&v, row->entry, row->delay, row->duration, 0x30);
        } else {
            m_emitters[i] = create_timed_particle_emitter_with_flags(&v, row->entry, row->delay, row->duration, 0x10);
        }
        if (m_emitters[i] != 0) {
            m_emitters[i]->set_owner_id(m_owner->get_entity_id());
        }
    }
}

#pragma pop

TTecRestaEff::~TTecRestaEff() {}

void TTecRestaEff::run_task() {
    if (m_timer++ > 180) {
        queue_destruction();
    }
}

void TTecResta::init_parameters() {
    TechniqueParams *res;
    res = calc_technique_parameters(TECHNIQUE_RESTA, level, NO_ENTITY_ID);
    params.copy(res);
    params.power = params.power + (f32)(params.power_per_level * level);
    if (is_technique_ready()) {
        params.power *= technique_scale_table[TECHNIQUE_RESTA].power;
    }
}

f32 TTecResta::calc_heal_amount(s32 level) {
    f32 amount;
    amount = calc_technique_parameters(TECHNIQUE_RESTA, level, NO_ENTITY_ID)->power;
    amount = amount + (f32)(level * 5);
    if (is_technique_ready()) {
        amount *= technique_scale_table[TECHNIQUE_RESTA].power;
    }
    return amount;
}

void TTecResta::init_cast() {
    spawn_support_tec_range_effect();
}

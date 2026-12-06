#include "types.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/technique/TechniqueParams.h"
#include "pso/technique/TTecSifta.h"
#include "pso/technique/TTecShot.h"

#include "pso/technique/TTecAnti.h"
#include "pso/technique/TTecLuker.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/player/TObjPlayer.h"

#include "pso/system/task/TObject.h"
#include "pso/audio/SoundRequests.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/player/TargetCursorList.h"
#include "pso/object/base/TObjBase.h"
#include "pso/technique/TechniqueId.h"
#include "pso/object/base/EntityId.h"
#include "pso/object/base/AttackKind.h"

const char *TTecSifta::class_name = "TTecSifta";

void TTecSifta::render() {}

TTecSifta::TTecSifta(TObjBase *owner, Vec *pos, s32 level) : TTecPlayerInfluence(owner, pos, level) {
    TObjCollidable *t;
    m_name = class_name;
    use_targets = 0;
    update_effect_params();
    t = target;
    if (t != NULL) {
        t->bodies->radius = 5.0f + params.range;
    }
    if (source != NULL) {
        sourceId = source->get_entity_id();
    }
    spawn_sifta_range_effect();
    play_sifta_cast_sound();
}

#pragma push
#pragma opt_common_subs off

TTecSifta::TTecSifta(TObjBase *owner, Vec *pos, TargetCursorList *target_list, s32 level)
    : TTecPlayerInfluence(owner, pos, level) {
    TObjCollidable *t;
    m_name = class_name;
    use_targets = 1;
    copy_technique_target_list(&targets, target_list);
    update_effect_params();
    t = target;
    if (t != NULL) {
        t->bodies->radius = 5.0f + params.range;
    }
    if (source != NULL) {
        sourceId = source->get_entity_id();
    }
    if (show_effects != 0) {
        spawn_sifta_range_effect();
        play_sifta_cast_sound();
    }
}

#pragma pop

void TTecSifta::run_task() {
    TObjCollidable *member;
    s32 i;
    source = find_entity_by_id(sourceId);
    if (source == NULL) {
        queue_destruction();
        return;
    }
    TObjPlayer *caster = (TObjPlayer *)source;
    if (use_targets != 0) {
        if (level <= 1) {
            apply_to_player(caster);
        } else {
            apply_to_player(caster);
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
        apply_to_player(caster);
    } else {
        deliver_technique_to_party_targets();
    }
    queue_destruction();
}

TTecSifta::~TTecSifta() {}

void TTecSifta::apply_to_player(TObjPlayer *player) {
    DirectAttackPayload hit;
    if (!player->is_script_controlled()) {
        hit.kind = ATTACK_KIND_SHIFTA;
        hit.power = params.power;
        if (!is_split_screen()) {
            TWindowCtrl::show_party_effect(source->get_entity_id(), player->get_entity_id(), ATTACK_KIND_SHIFTA);
        }
        player->receive_direct_attack(source, hit, 0, TECHNIQUE_SHIFTA, -1);
    }
}

void TTecSifta::create(TObjBase *owner, Vec *pos, s32 level) {
    new TTecSifta(owner, pos, level);
}

void TTecSifta::create_instance(TObjBase *source, Vec *origin, TargetCursorList *targets, s32 level) {
    new TTecSifta(source, origin, targets, level);
}

void TTecSifta::update_effect_params() {
    TechniqueParams *res;
    res = calc_technique_parameters(TECHNIQUE_SHIFTA, this->level, NO_ENTITY_ID);
    params.copy(res);
    this->params.power = (f32)(this->params.power_per_level * this->level);
}

void TTecSifta::play_sifta_cast_sound() {
    s32 r;
    switch (band) {
    case 0:
    case 1:
        r = play_sound_effect(0x4002AD14, &position, 0, 0);
        if (r >= 0) {
            set_sound_pitch_request(r, 0x100, 0);
        }
        break;
    case 2:
    case 3:
        play_sound_effect(0x4002AD14, &position, 0, 0);
        break;
    case 4:
    case 5:
        r = play_sound_effect(0x4002AD14, &position, 0, 0);
        if (r >= 0) {
            set_sound_pitch_request(r, -0x100, 0);
        }
        break;
    }
}

void TTecSifta::spawn_sifta_range_effect() {
    spawn_support_tec_range_effect();
}

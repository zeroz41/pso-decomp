#include "types.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/technique/TechniqueParams.h"
#include "pso/technique/TTecDeband.h"
#include "pso/technique/TTecLuker.h"

#include "pso/technique/TTecAnti.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/player/TObjPlayer.h"

#include "pso/system/task/TObject.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/player/TargetCursorList.h"
#include "pso/object/base/TObjBase.h"
#include "pso/technique/TechniqueId.h"
#include "pso/object/base/EntityId.h"
#include "pso/object/base/AttackKind.h"
#include "pso/audio/SoundRequests.h"
#include "pso/system/SoundEffect.h"

const char *TTecDeband::class_name = "TTecDeband";

TTecDeband::TTecDeband(TObjBase *owner, Vec *pos, s32 level) : TTecPlayerInfluence(owner, pos, level) {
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
    init_params();
    play_state_sound();
}

TTecDeband::TTecDeband(TObjBase *owner, Vec *pos, TargetCursorList *target_list, s32 level)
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
        init_params();
        play_state_sound();
    }
}

void TTecDeband::run_task() {
    TObjCollidable *member;
    s32 i;
    if (target == 0) {
        queue_destruction();
        return;
    }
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
                    if (TObject::is_parents_unqueued(member) && TObjCollidable::is_valid_and_active(member)) {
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

TTecDeband::~TTecDeband() {}

void TTecDeband::render() {}

void TTecDeband::create(TObjBase *owner, Vec *pos, s32 level) {
    new TTecDeband(owner, pos, level);
}

void TTecDeband::create(TObjBase *owner, Vec *pos, TargetCursorList *targets, s32 level) {
    new TTecDeband(owner, pos, targets, level);
}

void TTecDeband::apply_to_player(TObjPlayer *player) {
    DirectAttackPayload hit;
    hit.kind = ATTACK_KIND_DEBAND;
    hit.power = params.power;
    if (!player->is_script_controlled()) {
        player->receive_direct_attack(source, hit, 0, TECHNIQUE_DEBAND, -1);
        if (!is_split_screen()) {
            TWindowCtrl::show_party_effect(source->get_entity_id(), player->get_entity_id(), 0xA);
        }
    }
}

void TTecDeband::update_effect_params() {
    TechniqueParams *res;
    res = calc_technique_parameters(TECHNIQUE_DEBAND, this->level, NO_ENTITY_ID);
    params.copy(res);
    this->params.power = (f32)(this->params.power_per_level * this->level);
}

void TTecDeband::init_params() {
    spawn_support_tec_range_effect();
}

void TTecDeband::play_state_sound() {
    s32 r;
    switch (band) {
    case 0:
    case 1:
        r = play_sound_effect(0x4002AA16, &position, 0, 0);
        if (r >= 0) {
            set_sound_pitch_request(r, 0x100, 0);
        }
        break;
    case 2:
    case 3:
        play_sound_effect(0x4002AA16, &position, 0, 0);
        break;
    case 4:
    case 5:
        r = play_sound_effect(0x4002AA16, &position, 0, 0);
        if (r >= 0) {
            set_sound_pitch_request(r, -0x100, 0);
        }
        break;
    }
}

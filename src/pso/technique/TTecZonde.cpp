#include "pso/player/TargetCursorList.h"
#include "pso/technique/TTecZondeEff.h"
#include <ginja/MatrixVector.h>
#include "types.h"
#include "pso/enemy/beast/TObjEneBeastBase.h"
#include <stdlib.h>
#include "pso/technique/TechniqueParams.h"
#include "pso/player/TObjPlayer.h"
#include "pso/technique/TTecAnti.h"
#include "pso/technique/TTecZonde.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/technique/TTecCtrl.h"
#include "pso/audio/SoundRequests.h"
#include "pso/object/base/TObjBase.h"
#include "pso/technique/TechniqueId.h"
#include "pso/object/base/EntityId.h"
#include "pso/object/base/AttackKind.h"

const char *TTecZonde_class_name = "TTecZonde"; // TTecZonde__name

#include "pso/technique/TTecLuker.h"
#include <ginja/MatrixStack.h>
#include "pso/technique/TTecZondeHitEffect.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/CollisionActorLookup.h"
#include <ginja/MatrixVector.h>
#include "pso/system/task/TMainTask.h"
#include "ArrayCount.h"

TTecZonde::TTecZonde(TObjBase *source, Vec *origin, TargetCursorList *target_list, s32 level)
    : TTecShot(source, origin, 0, level) {
    m_name = TTecZonde_class_name;
    init_parameters();
    copy_technique_target_list(&targets, target_list);
    if (this->source != NULL) {
        sourceId = this->source->get_entity_id();
    }
}

void TTecZonde::run_task() {
    ZondeBolt segs[14];
    ZondeBolt *s;
    Vec *pb;
    s32 i;
    s32 j;
    s32 k;
    s32 l;
    TObjChara *t;
    f32 scale;

    source = find_entity_by_id(sourceId);
    if (source == NULL) {
        queue_destruction();
        return;
    }
    if (targets.count == 0) {
        queue_destruction();
        return;
    }
    t = static_cast<TObjChara *>(find_entity_by_id(targets.records[0].id));
    if (TObject::is_parents_unqueued(t)) {
        for (i = 0; i < ARRAY_COUNT(segs); i++) {
            s = &segs[i];
            s->start.y = 100.0f + t->position.y;
            if (band == 5 && i == 0) {
                s->start.y = 500.0f + t->position.y;
            }
            s->start.x = __fmadds(13.0f, (f32)i * ((1.0f / 32768.0f) * (f32)rand()), t->position.x);
            s->start.z = __fmadds(13.0f, (f32)i * ((1.0f / 32768.0f) * (f32)rand()), t->position.z);
            s->dir.x = t->position.x - s->start.x;
            s->dir.y = t->position.y - s->start.y;
            pb = &s->dir;
            s->dir.z = t->position.z - s->start.z;
            s->len = vector_length(pb);
            if (0.0f != s->len) {
                normalize_vector(pb);
            }
        }
        scale = 0.5f;
        switch (band) {
        case 0:
            new TTecZondeEff(tl_07, &segs[0].start, &segs[0].dir, 0x14000000, 20, segs[0].len, 0.5f);
            break;
        case 1:
            scale *= 1.2f;
            new TTecZondeEff(tl_07, &segs[0].start, &segs[0].dir, 0x14000000, 20, segs[0].len, scale);
            break;
        case 2:
            scale *= 1.4f;
            new TTecZondeEff(tl_07, &segs[0].start, &segs[0].dir, 0x14000000, 20, segs[0].len, scale);
            break;
        case 3:
            for (j = 0; j < 3; j++) {
                new TTecZondeEff(tl_07, &segs[j].start, &segs[j].dir, 0x14000000, 20, segs[j].len, 0.5f);
            }
            break;
        case 4:
            scale *= 1.4f;
            for (k = 0; k < 3; k++) {
                new TTecZondeEff(tl_07, &segs[k].start, &segs[k].dir, 0x14000000, 20, segs[k].len, scale);
            }
            break;
        case 5:
            for (l = 0; l < ARRAY_COUNT(segs); l++) {
                if (l == 0) {
                    new TTecZondeEff(tl_07, &segs[l].start, &segs[l].dir, 0x14000000, 20, segs[l].len, 5.0f);
                } else {
                    new TTecZondeEff(tl_07, &segs[l].start, &segs[l].dir, 0x14000000, 20, segs[l].len, 0.5f);
                }
            }
            break;
        }
        if (band != 5) {
            new TTecZondeHitEffect(&segs[0].start, &t->position, tl_07, 0x19F);
        }
        {
            s32 h;
            switch (band) {
            case 0:
                h = play_sound_effect(0x4002A408, &t->position, 0, 0);
                if (h >= 0) {
                    set_sound_pitch_request(h, 0x100, 0);
                }
                break;
            case 1:
                play_sound_effect(0x4002A408, &t->position, 0, 0);
                break;
            case 2:
            case 3:
                h = play_sound_effect(0x4002A408, &t->position, 0, 0);
                if (h >= 0) {
                    set_sound_pitch_request(h, -0x180, 0);
                }
                break;
            case 4:
                h = play_sound_effect(0x4002A408, &t->position, 0, 0);
                if (h >= 0) {
                    set_sound_pitch_request(h, -0x250, 0);
                }
                break;
            case 5:
                h = play_sound_effect(0x4002A408, &t->position, 0, 0);
                if (h >= 0) {
                    set_sound_pitch_request(h, -0x100, 0);
                }
                break;
            }
        }
    }
    if (t != NULL && TObject::is_parents_unqueued(t) && TObjCollidable::is_valid_and_active(t)) {
        apply_to_target(t);
    }
    queue_destruction();
}

void TTecZonde::render() {}

TTecZonde::~TTecZonde() {}

void TTecZonde::apply_to_target(TObjChara *target) {
    DirectAttackPayload hit;
    hit.kind = ATTACK_KIND_THUNDER;
    hit.power = this->params.power;
    if (!static_cast<TObjEneBeastBase *>(target)->test_elt_flag(0, COLLISION_BODY_IGNORE_ATTACK)) {
        target->receive_direct_attack(source, hit, 0, TECHNIQUE_ZONDE, -1);
    }
}

void TTecZonde::create(TObjBase *source, Vec *origin, TargetCursorList *targets, s32 level) {
    new TTecZonde(source, origin, targets, level);
}

void TTecZonde::init_parameters() {
    TechniqueParams *scaled = calc_technique_parameters(TECHNIQUE_ZONDE, level, NO_ENTITY_ID);
    params.copy(scaled);
    if (level >= 15 && !is_technique_ready()) {
        params.power = (f32)(tech_high_level_linear_power_table[TECHNIQUE_ZONDE].base +
                             tech_high_level_linear_power_table[TECHNIQUE_ZONDE].per_level * level);
        return;
    }
    params.power = params.power + (f32)(params.power_per_level * level);
    if (is_technique_ready()) {
        params.power = params.power * technique_scale_table[TECHNIQUE_ZONDE].power;
    }
}

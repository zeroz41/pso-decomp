#include "pso/system/memory.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/BmlAccessors.h"
#include "pso/technique/TechniqueBandSound.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/technique/TechniqueParams.h"
#include "types.h"
#include "pso/boss/galgryphon/TBoss5Gryphon.h"
#include "pso/system/BmlResource.h"
#include "pso/technique/TTecBarta.h"
#include "pso/technique/TTecCircle.h"
#include "pso/technique/TTecShot.h"
#include "pso/system/task/TObject.h"
#include "pso/technique/TTecCtrl.h"

#include "pso/ui/hud/TNowLoading.h"
#include "pso/technique/TTecAnti.h"
#include "pso/player/TObjPlayer.h"
#include "pso/audio/SoundRequests.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/object/base/TObjBase.h"
#include "AngleUnits.h"
#include "pso/technique/TechniqueId.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/object/base/AttackKind.h"

const TechniqueEmitterSourceRow barta_band0_emitters[3] = {
    { 400, TECHNIQUE_EMITTER_FORWARD, 1.0f },
    { 401, 0, 1.0f },
    { 402, 0, 1.0f },
};
const TechniqueEmitterSourceRow barta_band1_emitters[3] = {
    { 400, TECHNIQUE_EMITTER_FORWARD, 1.2f },
    { 401, TECHNIQUE_EMITTER_FORWARD, 1.2f },
    { 402, 0, 1.0f },
};
const TechniqueEmitterSourceRow barta_band2_emitters[3] = {
    { 400, TECHNIQUE_EMITTER_FORWARD, 1.4f },
    { 401, TECHNIQUE_EMITTER_FORWARD, 1.4f },
    { 402, 0, 1.0f },
};
const TechniqueEmitterSourceRow barta_band3_emitters[4] = {
    { 400, TECHNIQUE_EMITTER_FORWARD, 1.0f },
    { 401, TECHNIQUE_EMITTER_FORWARD, 1.0f },
    { 402, 0, 1.0f },
    { 408, TECHNIQUE_EMITTER_BACKWARD, 1.0f },
};
const TechniqueEmitterSourceRow barta_band4_emitters[4] = {
    { 400, TECHNIQUE_EMITTER_FORWARD, 1.2f },
    { 401, TECHNIQUE_EMITTER_FORWARD, 1.2f },
    { 402, 0, 1.0f },
    { 408, TECHNIQUE_EMITTER_BACKWARD, 1.0f },
};
const TechniqueEmitterSourceRow barta_band5_emitters[7] = {
    { 400, TECHNIQUE_EMITTER_FORWARD, 1.6f },
    { 401, TECHNIQUE_EMITTER_FORWARD, 1.6f },
    { 402, 0, 1.0f },
    { 408, TECHNIQUE_EMITTER_BACKWARD, 1.0f },
    { 403, TECHNIQUE_EMITTER_MODEL, 1.0f },
    { 472, TECHNIQUE_EMITTER_MODEL, 1.0f },
    { 471, TECHNIQUE_EMITTER_MODEL, 1.0f },
};
static const TechniqueEmitterSourceTable barta_emitter_bands[TECHNIQUE_LEVEL_TIER_COUNT] = {
    { barta_band0_emitters, 3 }, { barta_band1_emitters, 3 }, { barta_band2_emitters, 3 },
    { barta_band3_emitters, 4 }, { barta_band4_emitters, 4 }, { barta_band5_emitters, 7 },
};
const char *TTecBarta::class_name = "TTecBarta";
struct TechniqueParticleEmitter;

void TTecCircle::apply_technique_to_area_targets() {
    TechniqueContactList *list;
    s32 i;
    TObjChara *target;
    if (collidable == 0) {
        queue_destruction();
        return;
    }
    if (source->get_entity_id() < 4) {
        if (((TObjPlayer *)source)->pk_state.is_enabled()) {
            list = collect_body_contacts_for_target(source);
        } else {
            list = find_area_contact(source);
        }
    } else {
        list = collect_body_contacts_for_target(source);
    }
    for (i = 0; i < list->count; i++) {
        if (TObjCollidable::is_valid_and_active(list->actors[i])) {
            target = (TObjChara *)list->actors[i];
            contact = list->bodies[i];
            apply_to_target(target);
        }
    }
}

void TTecShot::spawn_miss_effect() {}

// The facing form starts 5 units higher.
TTecBarta::TTecBarta(TObjBase *source, Vec *pos, s32 angle, s32 level) : TTecShot(source, pos, angle, level) {
    s32 i;
    m_name = TTecBarta::class_name;
    init_parameters();
    for (i = 0; i < ARRAY_COUNT(hitIds); i++) {
        hitIds[i] = NO_ENTITY_ID;
    }
    hitCursor = 0;
    collisionBody.flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ATTACK;
    position.y += 5.0f;
    create_particle_emitters();
    update_technique_by_state();
    if (this->source) {
        sourceId = this->source->get_entity_id();
    }
}

TTecBarta::TTecBarta(TObjBase *source, Vec *pos, Vec *target, s32 level) : TTecShot(source, pos, target, level) {
    s32 i;
    m_name = TTecBarta::class_name;
    init_parameters();
    collisionBody.flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ATTACK;
    for (i = 0; i < ARRAY_COUNT(hitIds); i++) {
        hitIds[i] = NO_ENTITY_ID;
    }
    hitCursor = 0;
    create_particle_emitters();
    update_technique_by_state();
    if (this->source) {
        sourceId = this->source->get_entity_id();
    }
}

void TTecBarta::render() {}

void TTecBarta::run_task() {
    s32 i;
    this->source = find_entity_by_id(this->sourceId);
    if (this->source == NULL) {
        queue_destruction();
        return;
    }
    for (i = 0; i < barta_emitter_bands[this->band].count; i++) {
        Vec pos = this->position;
        if (barta_emitter_bands[this->band].rows[i].flags & TECHNIQUE_EMITTER_MODEL) {
            pos.y -= 10.0f;
        }
        if (this->emitters[i] != NULL) {
            ((TParticleCtrl *)this->emitters[i])->set_position(&pos);
        }
        if (this->band == 5 && i == 5 && this->emitters[i] != NULL) {
            ((TParticleCtrl *)this->emitters[i])->set_position(&pos);
        }
    }
    if (this->band == 5) {
        TechniqueParticleEmitter *e =
            (TechniqueParticleEmitter *)create_timed_particle_emitter(&this->position, 394, 20, 1);
        if (e != NULL) {
            attach_particle_model(reinterpret_cast<TParticleCtrl *>(e), get_bml_model(technique_effect_bml, 5),
                                  technique_texture_list, 0, 0, 1.0f);
        }
    }
    move_ground_technique_projectile();
    advance_lifetime_or_destroy();
    dispatch_all_technique_contacts();
}

TTecBarta::~TTecBarta() {
    for (u32 i = 0; i < barta_emitter_bands[band].count; ++i) {
        if (emitters[i]) {
            ((TObject *)emitters[i])->queue_destruction();
            emitters[i] = 0;
        }
    }
    delete[] emitters;
}

void TTecBarta::apply_to_target(TObjChara *target) {
    s32 found = 0;
    s32 i;
    for (i = 0; i < ARRAY_COUNT(hitIds); i++) {
        if (hitIds[i] == target->get_entity_id()) {
            found = 1;
        }
    }
    if (found == 0) {
        hitIds[hitCursor] = target->get_entity_id();
        hitCursor += 1;
        if (hitCursor >= ARRAY_COUNT(hitIds)) {
            hitCursor = ARRAY_COUNT(hitIds) - 1;
        }
        DirectAttackPayload hit;
        hit.kind = ATTACK_KIND_ICE_NO_FREEZE;
        hit.power = params.power;
        target->receive_direct_attack(source, hit, contact, TECHNIQUE_BARTA, -1);
    }
}

void TTecBarta::create_ex(TObjBase *source, Vec *origin, s32 angle, s32 level) {
    new TTecBarta(source, origin, angle, level);
}

void TTecBarta::create(TObjBase *source, Vec *origin, Vec *aim, s32 level) {
    new TTecBarta(source, origin, aim, level);
}

void TTecBarta::init_parameters() {
    TechniqueParams *scaled = calc_technique_parameters(TECHNIQUE_BARTA, level, NO_ENTITY_ID);
    params.copy(scaled);
    if (level >= 15 && !is_technique_ready()) {
        params.power = (f32)(tech_high_level_linear_power_table[TECHNIQUE_BARTA].base +
                             tech_high_level_linear_power_table[TECHNIQUE_BARTA].per_level * level);
    } else {
        params.power = params.power + (f32)(params.power_per_level * level);
        if (is_technique_ready()) {
            params.power = params.power * technique_scale_table[TECHNIQUE_BARTA].power;
        }
    }
    speed = params.speed + (f32)((level / 5) * 2);
    range = params.range;
}

void TTecBarta::create_particle_emitters() {
    Angle3 angles;
    Angle3 reverse;
    u32 i;
    const TechniqueEmitterSourceRow *row;
    u32 flags;
    angles.x = this->angles[0];
    angles.y = 0;
    angles.z = this->angles[2];
    this->emitters = new TechniqueParticleEmitter *[barta_emitter_bands[this->band].count];
    for (i = 0; i < barta_emitter_bands[this->band].count; i++) {
        row = &barta_emitter_bands[this->band].rows[i];
        flags = row->flags;
        if (flags & TECHNIQUE_EMITTER_FORWARD) {
            this->emitters[i] =
                (TechniqueParticleEmitter *)spawn_continuous_particle_with_direction(&position, &angles, row->entry);
        } else if (flags & TECHNIQUE_EMITTER_BACKWARD) {
            reverse.x = this->angles[0] + ANGLE_DEGREES(180);
            reverse.y = 0;
            reverse.z = this->angles[2];
            this->emitters[i] = (TechniqueParticleEmitter *)spawn_continuous_particle_with_direction(
                &position, &reverse, barta_emitter_bands[this->band].rows[i].entry);
        } else {
            this->emitters[i] = (TechniqueParticleEmitter *)create_particle_emitter(&position, row->entry);
        }
        if (this->emitters[i] != NULL) {
            row = &barta_emitter_bands[this->band].rows[i];
            if (row->flags & TECHNIQUE_EMITTER_MODEL) {
                attach_particle_model(reinterpret_cast<TParticleCtrl *>(this->emitters[i]),
                                      get_bml_model(technique_effect_bml, 0), technique_texture_list,
                                      get_bml_motion(technique_effect_bml, 0), 0, 1.0f);
            } else {
                ((TParticleCtrl *)(this->emitters[i]))->set_scale(row->scale, row->scale);
            }
        }
    }
}

#pragma push
#pragma dont_inline off
#pragma inline_depth(1)

void TTecBarta::update_technique_by_state() {
    s32 handle;

    switch (this->band) {
    case 0:
        handle = play_sound_effect(0x4002A604, &position, 0, 0);
        if (handle >= 0) {
            set_sound_pitch_request(handle, 0x100, 0);
        }
        return;
    case 1:
        play_sound_effect(0x4002A604, &position, 0, 0);
        return;
    case 2:
    case 3:
        handle = play_sound_effect(0x4002A604, &position, 0, 0);
        if (handle >= 0) {
            set_sound_pitch_request(handle, -0x180, 0);
        }
        break;
    case 4:
        handle = play_sound_effect(0x4002A604, &position, 0, 0);
        if (handle >= 0) {
            set_sound_pitch_request(handle, -0x250, 0);
        }
        break;
    case 5:
        handle = play_sound_effect(0x4002A604, &position, 0, 0);
        if (handle >= 0) {
            set_sound_pitch_request(handle, -0x100, 0);
        }
        break;
    }
}

#pragma pop

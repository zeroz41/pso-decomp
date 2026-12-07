#include "pso/system/SoundEffect.h"
#include "pso/system/memory.h"
#include "pso/technique/TechniqueBandSound.h"
#include "pso/system/BmlAccessors.h"
#include <ginja/MatrixStack.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/technique/TechniqueParams.h"
#include "types.h"
#include "pso/boss/galgryphon/TBoss5Gryphon.h"
#include "pso/technique/TTecShot.h"
#include "pso/technique/TTecMegid.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/technique/TTecAnti.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjChara.h"
#include "pso/technique/TTecCtrl.h"
#include "pso/technique/TTecBarta.h"
#include <ginja/MatrixStack.h>
#include "pso/audio/SoundRequests.h"
#include "pso/object/base/CollisionActorLookup.h"
#include <ginja/MatrixReflect.h>
#include <ginja/DebugFont.h>
#include <ginja/MatrixOps.h>
#include "pso/object/base/TObjBase.h"
#include "pso/technique/TechniqueId.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/object/base/AttackKind.h"

// The per-band emitter lists of megid_emitter_bands, named after their band (technique level tier)
static const TechniqueEmitterSourceRow megid_band0_emitters[2] = {
    { 453, 0, 0.0f },
    { 456, 0, 0.0f },
};
static const TechniqueEmitterSourceRow megid_band1_emitters[2] = {
    { 453, TECHNIQUE_EMITTER_SCALED, 1.4f },
    { 456, TECHNIQUE_EMITTER_SCALED, 1.4f },
};
static const TechniqueEmitterSourceRow megid_band2_emitters[2] = {
    { 453, TECHNIQUE_EMITTER_SCALED, 1.8f },
    { 456, TECHNIQUE_EMITTER_SCALED, 1.8f },
};
static const TechniqueEmitterSourceRow megid_band3_emitters[3] = {
    { 452, TECHNIQUE_EMITTER_FORWARD, 1.0f },
    { 453, TECHNIQUE_EMITTER_SCALED, 2.2f },
    { 456, TECHNIQUE_EMITTER_SCALED, 2.2f },
};
static const TechniqueEmitterSourceRow megid_band4_emitters[3] = {
    { 452, TECHNIQUE_EMITTER_FORWARD, 1.0f },
    { 453, TECHNIQUE_EMITTER_SCALED, 2.6f },
    { 456, TECHNIQUE_EMITTER_SCALED, 2.6f },
};
static const TechniqueEmitterSourceRow megid_band5_emitters[5] = {
    { 452, TECHNIQUE_EMITTER_FORWARD, 1.0f },
    { 453, TECHNIQUE_EMITTER_SCALED, 3.0f },
    { 456, TECHNIQUE_EMITTER_SCALED, 3.0f },
    { 455, 0, 1.0f },
    { 463, TECHNIQUE_EMITTER_FORWARD | TECHNIQUE_EMITTER_REFRACTION, 1.0f },
};
static const TechniqueEmitterSourceTable megid_emitter_bands[TECHNIQUE_LEVEL_TIER_COUNT] = {
    { megid_band0_emitters, 2 }, { megid_band1_emitters, 2 }, { megid_band2_emitters, 2 },
    { megid_band3_emitters, 3 }, { megid_band4_emitters, 3 }, { megid_band5_emitters, 5 },
};
// The class name string, as TTecBarta::class_name
const char *TTecMegid::class_name = "TTecMegid";
static const Vec tec_megid_offset_vec = { 0.0f, 0.0f, -5.0f };

// The facing form: the technique starts at `pos` and flies along the y angle `angle`.
TTecMegid::TTecMegid(TObjBase *source, Vec *pos, s32 angle, s32 level) : TTecShot(source, pos, angle, level) {
    s32 i;
    m_name = TTecMegid::class_name;
    init_parameters();
    pad_178 = 0.0f;
    for (i = 0; i < ARRAY_COUNT(hitIds); i++) {
        hitIds[i] = NO_ENTITY_ID;
    }
    hitCursor = 0;
    spawn_particle_emitters();
    update_by_state();
    if (TEffect::source != NULL) {
        sourceId = TEffect::source->get_entity_id();
    }
}

// The aimed form: the technique flies from `pos` towards `target`.
TTecMegid::TTecMegid(TObjBase *source, Vec *pos, Vec *target, s32 level) : TTecShot(source, pos, target, level) {
    s32 i;
    m_name = TTecMegid::class_name;
    init_parameters();
    pad_178 = 0.0f;
    for (i = 0; i < ARRAY_COUNT(hitIds); i++) {
        hitIds[i] = NO_ENTITY_ID;
    }
    hitCursor = 0;
    spawn_particle_emitters();
    update_by_state();
    if (TEffect::source != NULL) {
        sourceId = TEffect::source->get_entity_id();
    }
}

void TTecMegid::run_task() {
    u32 i;
    source = find_entity_by_id(sourceId);
    if (source == NULL) {
        queue_destruction();
        return;
    }
    for (i = 0; i < megid_emitter_bands[band].count; i++) {
        if (megid_emitter_bands[band].rows[i].flags & TECHNIQUE_EMITTER_OFFSET) {
            Vec off = tec_megid_offset_vec;
            Vec p;
            push_matrix_from(identity_matrix);
            rotate_matrix_y(0, angles[1]);
            matrix_mult_vec(0, &off, &off);
            pop_matrices(1);
            p.x = position.x + off.x;
            p.y = position.y + off.y;
            p.z = position.z + off.z;
            ((TParticleCtrl *)emitters[i])->set_position(&p);
        } else {
            ((TParticleCtrl *)emitters[i])->set_position(&position);
        }
    }
    move_technique_projectile();
    advance_lifetime_or_destroy();
    dispatch_technique_contact(1);
}

TTecMegid::~TTecMegid() {
    for (u32 i = 0; i < megid_emitter_bands[band].count; ++i) {
        if (emitters[i]) {
            ((TObject *)emitters[i])->queue_destruction();
        }
    }
    delete[] emitters;
}

void TTecMegid::render() {}

void TTecMegid::create_ex(TObjBase *source, Vec *pos, s32 angle, s32 level) {
    new TTecMegid(source, pos, angle, level);
}

void TTecMegid::create(TObjBase *source, Vec *pos, Vec *target, s32 level) {
    new TTecMegid(source, pos, target, level);
}

void TTecMegid::apply_to_target(TObjChara *target) {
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
        hit.kind = ATTACK_KIND_DARK;
        hit.power = params.power;
        if (target->get_entity_id() < 4 && target->obj_isState3_324()) {
            return;
        }
        target->receive_direct_attack(source, hit, contact, TECHNIQUE_MEGID, -1);
        play_sound_effect(0x4002AD29, &target->position, 0, 0);
        if (sourceId < CLIENT_SLOT_COUNT) {
            if ((get_technique_caster_flags(TECHNIQUE_MEGID, sourceId) & 1) == 0) {
                queue_destruction();
            }
        }
    }
}

void TTecMegid::init_parameters() {
    TechniqueParams *scaled = calc_technique_parameters(TECHNIQUE_MEGID, level, NO_ENTITY_ID);
    params.copy(scaled);
    if (level >= 15 && !is_technique_ready()) {
        params.power = (f32)(tech_high_level_linear_power_table[TECHNIQUE_MEGID].base +
                             tech_high_level_linear_power_table[TECHNIQUE_MEGID].per_level * level);
    } else {
        params.power = params.power + (f32)(params.power_per_level * level);
        if (is_technique_ready()) {
            params.power = params.power * technique_scale_table[TECHNIQUE_MEGID].power;
        }
    }
    speed = params.speed + (f32)((level / 5) * 2);
    range = params.range;
}

void TTecMegid::spawn_particle_emitters() {
    u32 flags;
    const TechniqueEmitterSourceRow *row;
    u32 i;
    long long model_index;
    s32 mode;
    Angle3 dir;
    dir.x = angles[0];
    dir.y = 0;
    dir.z = angles[2];
    emitters = new void *[megid_emitter_bands[band].count];
    for (i = 0; i < megid_emitter_bands[this->band].count; i++) {
        mode = 0;
        row = &megid_emitter_bands[this->band].rows[i];
        flags = row->flags;
        if (flags & TECHNIQUE_EMITTER_REFRACTION) {
            mode = PARTICLE_FLAG_REFRACTION;
        }
        if (flags & TECHNIQUE_EMITTER_FORWARD) {
            emitters[i] = spawn_particle_effect_with_rotation(&position, &dir, row->entry, mode | 0x1000);
        } else {
            emitters[i] = spawn_continuous_particle_effect_with_flags(&position, row->entry, mode | 0x1000);
        }
        if (emitters[i] != 0) {
            row = &megid_emitter_bands[this->band].rows[i];
            if (row->flags & TECHNIQUE_EMITTER_SCALED) {
                ((TParticleCtrl *)(emitters[i]))->set_scale(row->scale, row->scale);
            }
            if (megid_emitter_bands[this->band].rows[i].flags & TECHNIQUE_EMITTER_MODEL) {
                model_index = megid_emitter_bands[this->band].rows[i].flags >> TECHNIQUE_EMITTER_MODEL_NUMBER_SHIFT;
                attach_particle_model(static_cast<TParticleCtrl *>(emitters[i]),
                                      get_bml_model(technique_effect_bml, model_index), technique_texture_list, 0, 1,
                                      1.0f);
            }
        }
    }
}

#pragma push
#pragma dont_inline off
#pragma inline_depth(1)

void TTecMegid::update_by_state() {
    s32 handle;

    switch (this->band) {
    case 0:
        handle = play_sound_effect(0x4002A60B, &position, 0, 0);
        if (handle >= 0) {
            set_sound_pitch_request(handle, 0x100, 0);
        }
        return;
    case 1:
        play_sound_effect(0x4002A60B, &position, 0, 0);
        return;
    case 2:
    case 3:
        handle = play_sound_effect(0x4002A60B, &position, 0, 0);
        if (handle >= 0) {
            set_sound_pitch_request(handle, -0x180, 0);
        }
        break;
    case 4:
        handle = play_sound_effect(0x4002A60B, &position, 0, 0);
        if (handle >= 0) {
            set_sound_pitch_request(handle, -0x250, 0);
        }
        break;
    case 5:
        handle = play_sound_effect(0x4002A60B, &position, 0, 0);
        if (handle >= 0) {
            set_sound_pitch_request(handle, -0x100, 0);
        }
        break;
    }
}

#pragma pop

#include "pso/system/SoundEffect.h"
#include "pso/system/memory.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "types.h"
#include "pso/technique/TTecGiFoie.h"
#include "pso/technique/TechniqueParams.h"
#include "pso/system/task/TObject.h"
#include "pso/technique/TTecCtrl.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"
#include "pso/technique/TTecCircle.h"
#include "pso/technique/TTecBarta.h"
#include <ginja/DebugFont.h>

#include "pso/technique/TTecAnti.h"
#include "pso/technique/TTecLuker.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixVector.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include "pso/render/render_util.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/system/task/TMainTask.h"
#include "pso/audio/SoundRequests.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/object/base/TObjBase.h"
#include "pso/technique/TechniqueEmitterTable.h"
#include "AngleUnits.h"
#include "pso/technique/TechniqueId.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/object/base/AttackKind.h"

const char *TTecGiFoie::name = "TTecGiFoie";

// emitter_rows_N: the N particle parts an entry of gifoie_emitter_bands spawns.
static const TechniqueEmitterSourceRow emitter_rows_1[1] = { { 34, TECHNIQUE_EMITTER_FORWARD, 0.0f } };
static const TechniqueEmitterSourceRow emitter_rows_2[2] = { { 34, TECHNIQUE_EMITTER_FORWARD, 0.0f },
                                                             { 172, TECHNIQUE_EMITTER_BACKWARD, 0.0f } };
static const TechniqueEmitterSourceRow emitter_rows_3[3] = { { 34, TECHNIQUE_EMITTER_FORWARD, 0.0f },
                                                             { 172, TECHNIQUE_EMITTER_BACKWARD, 0.0f },
                                                             { 414, TECHNIQUE_EMITTER_REFRACTION, 1.0f } };

static const TechniqueEmitterSourceTable gifoie_emitter_bands[TECHNIQUE_LEVEL_TIER_COUNT] = {
    { emitter_rows_1, 1 }, { emitter_rows_1, 1 }, { emitter_rows_1, 1 },
    { emitter_rows_2, 2 }, { emitter_rows_2, 2 }, { emitter_rows_3, 3 },
};

// orbit_counts: per band, how many orbits TTecGiFoie__ct spaces evenly (360 / count degrees) around the caster.
static const u8 orbit_counts[TECHNIQUE_LEVEL_TIER_COUNT] = { 1, 1, 1, 2, 2, 3 };

void TTecGiFoie::render() {}

TTecGiFoie::TTecGiFoie(TObjBase *source, Vec *origin, s32 level) : TTecCircle(source, origin, origin, level) {
    s32 i;
    s32 j;
    s32 k;
    s32 r;
    this->m_name = TTecGiFoie::name;
    calc_params();
    if (this->collidable != NULL) {
        this->collidable->bodies->radius = 5.0f + this->params.range;
    }
    for (i = 0; i < ARRAY_COUNT(this->hitIds); i++) {
        this->hitIds[i] = NO_ENTITY_ID;
    }
    for (j = 0; j < ARRAY_COUNT(this->orbits); j++) {
        this->orbits[j] = NULL;
    }
    this->hitCursor = 0;
    for (k = 0; k < orbit_counts[this->band]; k++) {
        Vec v = { 0.0f, 0.0f, -10.0f };
        Vec p;
        s32 angle;
        s32 step;
        step = (s32)(DEGREES_TO_ANGLE * (f32)(360 / orbit_counts[this->band]));
        angle = step * k + ANGLE_DEGREES(90);
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, angle);
        matrix_mult_vec(0, &v, &v);
        pop_matrices(1);
        p.x = this->position.x + v.x;
        p.y = this->position.y + v.y;
        p.z = this->position.z + v.z;
        this->orbits[k] = new TTecGiFoieFlame(&p, angle, this->band, this->level, tl_07, 0);
    }
    switch (this->band) {
    case 0:
        r = play_sound_effect(0x4002A801, &this->position, 0, 0);
        if (r >= 0) {
            set_sound_pitch_request(r, 0x100, 0);
        }
        break;
    case 1:
        play_sound_effect(0x4002A801, &this->position, 0, 0);
        break;
    case 2:
    case 3:
        r = play_sound_effect(0x4002A801, &this->position, 0, 0);
        if (r >= 0) {
            set_sound_pitch_request(r, -0x180, 0);
        }
        break;
    case 4:
        r = play_sound_effect(0x4002A801, &this->position, 0, 0);
        if (r >= 0) {
            set_sound_pitch_request(r, -0x250, 0);
        }
        break;
    case 5:
        r = play_sound_effect(0x4002A801, &this->position, 0, 0);
        if (r >= 0) {
            set_sound_pitch_request(r, -0x100, 0);
        }
        break;
    default:
        play_sound_effect(0x4002A801, &this->position, 0, 0);
        break;
    }
    if (this->source != NULL) {
        this->sourceId = this->source->get_entity_id();
    }
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_dead_assignments off

void TTecGiFoie::run_task() {
    f32 distance;
    if (this->collidable == NULL) {
        queue_destruction();
        return;
    }
    this->source = find_entity_by_id(this->sourceId);
    if (this->source == NULL) {
        queue_destruction();
        return;
    }
    if (TObject::is_parents_unqueued(this->orbits[0])) {
        distance = newton_sqrtf(horizontal_distance_squared(&this->orbits[0]->pos, &this->position));
        if (this->collidable != NULL) {
            this->collidable->bodies->radius = 5.0f + distance;
        }
        apply_technique_to_area_targets();
        if (distance >= this->params.range) {
            queue_destruction();
        }
    }
}

#pragma pop

TTecGiFoie::~TTecGiFoie() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(this->orbits); i++) {
        if (TObject::is_parents_unqueued(this->orbits[i])) {
            this->orbits[i]->queue_destruction();
        }
    }
}

void TTecGiFoie::apply_to_target(TObjChara *target) {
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
        hit.kind = ATTACK_KIND_FIRE;
        hit.power = params.power;
        target->receive_direct_attack(source, hit, contact, TECHNIQUE_GIFOIE, -1);
    }
}

void TTecGiFoie::create(TObjBase *source, Vec *origin, s32 level) {
    new TTecGiFoie(source, origin, level);
}

TTecGiFoieFlame::TTecGiFoieFlame(Vec *pos, s32 angle, s32 band, s32 level, TObject *parent, u8 single)
    : TObject(parent) {
    this->planar = 0;
    this->center.x = pos->x;
    this->center.y = pos->y;
    this->center.z = pos->z;
    this->band = band;
    this->level = level;
    VecCopy(&this->pos, &this->center);
    this->angle = angle;
    this->radius = 0.0f;
    this->frames = 0;
    this->single = single;
    if (this->single != 0) {
        Angle3 r;
        this->particles = new TParticleCtrl *[1];
        r.x = 0;
        r.y = 0;
        r.z = ANGLE_DEGREES(90);
        this->particles[0] = (TParticleCtrl *)spawn_continuous_particle_with_direction(&this->center, &r, 413);
        this->radius = 5.0f;
    } else {
        s32 i;
        this->particles = new TParticleCtrl *[gifoie_emitter_bands[this->band].count];
        for (i = 0; i < gifoie_emitter_bands[this->band].count; i++) {
            Angle3 r;
            const TechniqueEmitterSourceRow *p;
            r.x = 0;
            r.y = 0;
            r.z = ANGLE_DEGREES(90);
            p = &gifoie_emitter_bands[this->band].rows[i];
            this->particles[i] = (TParticleCtrl *)spawn_particle_effect_with_rotation(
                &this->center, &r, p->entry,
                (p->flags & TECHNIQUE_EMITTER_REFRACTION) ? (u16)PARTICLE_FLAG_REFRACTION : (u16)0);
            if (this->band == 2) {
                if (level >= 15 && level < 25) {
                    if (i <= 1 && this->particles[i] != NULL) {
                        this->particles[i]->set_scale(1.3f, 1.3f);
                    }
                } else if (level >= 25 && level < 30) {
                    if (i <= 1 && this->particles[i] != NULL) {
                        this->particles[i]->set_scale(1.3f, 1.8f);
                    }
                }
            }
        }
    }
}

TTecGiFoieFlame::~TTecGiFoieFlame() {
    u32 i;
    if (this->single != 0) {
        this->particles[0]->queue_destruction();
    } else {
        for (i = 0; i < gifoie_emitter_bands[this->band].count; i++) {
            this->particles[i]->queue_destruction();
        }
    }
    delete[] this->particles;
}

// Flame bob height per orbit slot, scaled by the sine of the bob phase.
static const f32 flame_bob_heights[3] = { 0.0f, 3.5f, 7.0f };

void TTecGiFoieFlame::run_task() {
    Angle3 rot;
    s32 bob;
    switch (band) {
    case 0:
        bob = 0;
        break;
    case 1:
        bob = 1;
        break;
    case 2:
        bob = 2;
        break;
    case 3:
        bob = 0;
        break;
    case 4:
        bob = 1;
        break;
    case 5:
        bob = 2;
        break;
    default:
        bob = 0;
        break;
    }
    frames++;
    if (planar) {
        Vec offset;
        radius += 0.015;
        angle += ANGLE_DEGREES(40);
        offset.x = radius * cos_table_lookup(angle);
        offset.z = radius * sin_table_lookup(angle);
        offset.y = 0.0f;
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, yaw);
        rotate_matrix_x(0, ANGLE_DEGREES(90));
        rotate_vector_by_matrix(0, &offset, &offset);
        pop_matrix();
        pos.x = center.x + offset.x;
        pos.y = center.y + offset.y;
        pos.z = center.z + offset.z;
    } else {
        radius += 0.55f;
        angle += (s32)(DEGREES_TO_ANGLE * (band + 9));
        pos.y =
            __fmadds(flame_bob_heights[bob], sin_table_lookup((s32)(DEGREES_TO_ANGLE * (f32)(frames * 15))), center.y);
        pos.x = __fmadds(radius, cos_table_lookup(angle), center.x);
        pos.z = __fmadds(radius, sin_table_lookup(angle), center.z);
    }
    if (single) {
        Vec dir = { 0.0f, 0.0f, 1.0f };
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, yaw);
        rotate_vector_by_matrix(0, &dir, &dir);
        pop_matrix();
        rot.x = 0;
        rot.y = 0;
        rot.z = 0;
        direction_to_rotation_xz((u8 *)&dir, &rot.x, &rot.z);
        particles[0]->set_position(&pos);
        particles[0]->set_direction(&rot);
    } else {
        u32 i;
        s16 roll;
        rot.y = (s32)(RADIANS_TO_ANGLE * atan2_float(pos.x - center.x, pos.z - center.z));
        roll = i = 0;
        rot.x = rot.y - ANGLE_DEGREES(180);
        rot.y = roll;
        rot.z = ANGLE_DEGREES(90);
        for (; i < gifoie_emitter_bands[band].count; i++) {
            particles[i]->set_position(&pos);
            particles[i]->set_direction(&rot);
        }
    }
}

void TTecGiFoie::calc_params() {
    TechniqueParams *scaled = calc_technique_parameters(TECHNIQUE_GIFOIE, level, NO_ENTITY_ID);
    params.copy(scaled);
    if (level >= 15 && !is_technique_ready()) {
        params.power = (f32)(tech_high_level_linear_power_table[TECHNIQUE_GIFOIE].base +
                             tech_high_level_linear_power_table[TECHNIQUE_GIFOIE].per_level * level);
        return;
    }
    params.power = params.power + (f32)(params.power_per_level * level);
    if (is_technique_ready()) {
        params.power = params.power * technique_scale_table[TECHNIQUE_GIFOIE].power;
    }
}

#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/boss/galgryphon/TBoss5Gryphon.h"
#include "pso/system/BmlAccessors.h"
#include <ginja/MatrixStack.h>
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/technique/TTecCircle.h"
#include "pso/technique/TTecCtrl.h"
#include "pso/audio/SoundRequests.h"
#include "pso/technique/TTecRaFoie.h"
#include "pso/technique/TechniqueEmitter.h"
#include "pso/player/TargetCursorList.h"
#include "pso/technique/TFireExplosion.h"
#include <ginja/ChunkMaterialState.h>
#include "pso/render/render_util.h"
#include "pso/effect/TEffClitical.h"
#include "pso/effect/TEffIndirectCtrl.h"

#include "pso/system/vector.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/map/FloorArea.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/technique/TTecLuker.h"
#include "pso/system/SoundEffect.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/object/base/TObjBase.h"
#include "pso/technique/TechniqueId.h"
#include "pso/object/base/EntityId.h"
#include "pso/object/base/AttackKind.h"

// Per band: the particle bursts of the explosion. TECHNIQUE_EMITTER_AT_BASE bursts at the explosion's
// position instead of 8 above it.
extern const TechniqueEmitter rafoie_bursts_low[1] = { { 494, 0, 1.0f } };
extern const TechniqueEmitter rafoie_bursts_band_3[2] = { { 491, 0, 1.0f }, { 494, 0, 1.0f } };
extern const TechniqueEmitter rafoie_bursts_band_4[2] = { { 393, 0, 1.0f }, { 494, 0, 1.0f } };
extern const TechniqueEmitter rafoie_bursts_band_5[4] = { { 396, 0, 1.0f },
                                                          { 494, 0, 1.0f },
                                                          { 482, TECHNIQUE_EMITTER_REFRACTION, 1.0f },
                                                          { 486, TECHNIQUE_EMITTER_AT_BASE, 1.0f } };
extern const TechniqueEmitterSet rafoie_burst_table[TECHNIQUE_LEVEL_TIER_COUNT] = {
    { rafoie_bursts_low, 1 },    { rafoie_bursts_low, 1 },    { rafoie_bursts_low, 1 },
    { rafoie_bursts_band_3, 2 }, { rafoie_bursts_band_4, 2 }, { rafoie_bursts_band_5, 4 },
};
const char *TTecRaFoie_class_name = "TTecRaFoie";
// The colour the burst fades to (all clear).
extern const NJS_ARGB rafoie_fade_color = { 0.0f, 0.0f, 0.0f, 0.0f };

#include "pso/system/scene/TScene.h"
#include "pso/technique/TTecAnti.h"

#include "pso/technique/TechniqueParams.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/render/model_render_state.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/task/TMainTask.h"
#include <ginja/GinjaMaterial.h>

TTecRaFoie::TTecRaFoie(TObjBase *source, Vec *origin, TargetCursorList *list, s32 level)
    : TTecCircle(source, origin, origin, level) {
    m_name = TTecRaFoie_class_name;
    calc_area_parameters();
    bursts_in_place = 0;
    copy_technique_target_list(&m_targets, list);
    if (this->source != NULL) {
        sourceId = this->source->get_entity_id();
    }
    if (collidable != NULL) {
        collidable->bodies->radius = params.range;
    }
    spawn_effects(0);
    play_cast_sound();
}

#pragma push
#pragma opt_common_subs off

TTecRaFoie::TTecRaFoie(TObjBase *source, Vec *origin, Vec *pos, s32 level) : TTecCircle(source, origin, pos, level) {
    m_name = TTecRaFoie_class_name;
    calc_area_parameters();
    clear_target_cursor_list(&m_targets);
    bursts_in_place = 1;
    if (collidable != NULL) {
        collidable->bodies->radius = params.range;
    }
    if (this->source != NULL) {
        sourceId = this->source->get_entity_id();
    }
    spawn_effects(0);
    play_cast_sound();
}

#pragma pop

TTecRaFoie::~TTecRaFoie() {}

void TTecRaFoie::create_ex(TObjBase *source, Vec *origin, TargetCursorList *targets, s32 level) {
    new TTecRaFoie(source, origin, targets, level);
}

void TTecRaFoie::create(TObjBase *source, Vec *origin, Vec *pos, s32 level) {
    new TTecRaFoie(source, origin, pos, level);
}

void TTecRaFoie::update_detonation(Vec *pos) {
    s32 h;

    VecCopy(&position, VecCopy(&target, pos));
    age++;
    if (age != 10) {
        return;
    }
    new TFireExplosion((Vec *)&target, band, 10, tl_particle, (f32)level);
    switch (band) {
    case 0:
        h = play_sound_effect(0x4002A803, &target, 0, 0);
        if (h >= 0) {
            set_sound_pitch_request(h, 0x100, 0);
        }
        break;
    case 1:
        play_sound_effect(0x4002A803, &target, 0, 0);
        break;
    case 2:
    case 3:
        h = play_sound_effect(0x4002A803, &target, 0, 0);
        if (h >= 0) {
            set_sound_pitch_request(h, -0x180, 0);
        }
        break;
    case 4:
        h = play_sound_effect(0x4002A803, &target, 0, 0);
        if (h >= 0) {
            set_sound_pitch_request(h, -0x250, 0);
        }
        break;
    case 5:
        h = play_sound_effect(0x4002A803, &target, 0, 0);
        if (h >= 0) {
            set_sound_pitch_request(h, -0x100, 0);
        }
        break;
    }
    apply_technique_to_area_targets();
    queue_destruction();
}

void TTecRaFoie::run_task() {
    TObjChara *chara;
    if (collidable == 0) {
        queue_destruction();
        return;
    }
    source = find_entity_by_id(sourceId);
    if (source == NULL) {
        queue_destruction();
        return;
    }
    if (bursts_in_place == 1) {
        update_detonation(&target);
        return;
    }
    if (m_targets.count == 0) {
        queue_destruction();
        return;
    }
    chara = (TObjChara *)find_entity_by_id(m_targets.records[0].id);
    if (TObject::is_parents_unqueued(chara) && TObjCollidable::is_valid_and_active(chara)) {
        update_detonation(&chara->body_center);
    }
}

void TTecRaFoie::render() {}

void TTecRaFoie::apply_to_target(TObjChara *target) {
    DirectAttackPayload attack;
    attack.kind = ATTACK_KIND_FIRE;
    attack.power = params.power;
    target->receive_direct_attack(source, attack, contact, TECHNIQUE_RAFOIE, -1);
}

TFireExplosion::TFireExplosion(f32 radius, const Vec *pos, s16 band, TObject *parent) : TObject(parent) {
    Vec raised;
    this->band = band;
    level = 0;
    growing = 1;
    VecCopy(&position, pos);
    this->radius = radius;
    age = 0;
    anim_frame = 0;
    scale.x = 1.2f;
    scale.y = 1.2f;
    scale.z = 1.2f;
    color.a = 1.0f;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    VecCopy(&raised, &position);
    raised.y += 5.0f;
    VecCopy(&position, &raised);
    spawn_rafoie_explosion_bursts();
    indirect_effect = new TEffIndirect(0x11, this);
    target_scale = 1.9f;
}

TFireExplosion::TFireExplosion(Vec *pos, s16 band, s16 level, TObject *parent, f32 radius) : TObject(parent) {
    Vec raised;
    this->band = band;
    this->level = level;
    growing = 1;
    VecCopy(&position, pos);
    this->radius = radius;
    age = 0;
    anim_frame = 0;
    scale.x = 1.2f;
    scale.y = 1.2f;
    scale.z = 1.2f;
    color.a = 1.0f;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    VecCopy(&raised, &position);
    raised.y += 5.0f;
    VecCopy(&position, &raised);
    spawn_rafoie_explosion_bursts();
    indirect_effect = new TEffIndirect(0x11, this);
    target_scale = 1.9f;
}

TFireExplosion::~TFireExplosion() {}

#pragma push
#pragma opt_common_subs off

void TFireExplosion::run_task() {
    Vec target;
    f32 s;
    age = age + 1;
    anim_frame = anim_frame + 1;
    if (anim_frame >= 16) {
        anim_frame = 0;
    }
    if (age > 110) {
        queue_destruction();
    }
    NJS_ARGB fade_color = rafoie_fade_color;
    s = target_scale;
    target.x = s;
    target.y = s;
    target.z = s;
    if (scale.x >= s - 1.0f) {
        if (growing != 0) {
            growing = 0;
        }
        approach_position_if_far(&scale, &target, 0.05f);
    } else {
        approach_position_if_far(&scale, &target, 0.15f);
    }
    approach_alpha_clamped(&color.a, &fade_color.a, 0.035f);
}

void TFireExplosion::render() {
    f32 x;
    f32 y;
    f32 z;
    s32 id;
    u16 lv;
    if (get_current_floor_area() == AREA_PIONEER2_EP1 || get_current_floor_area() == AREA_PIONEER2_EP2 ||
        get_current_floor_area() == AREA_LOBBY) {
        return;
    }
    begin_effect_render();
    id = model_render_flags;
    saved_model_render_flags = id;
    model_render_flags = id | 0x200010;
    set_constant_material(&color);
    if (indirect_effect != 0) {
        enable_indirect_tev(indirect_effect, 2, 0, 0);
    }
    lv = level;
    x = scale.x;
    y = scale.y;
    z = scale.z;
    if (lv >= 15 && lv < 25) {
        x = 1.3f * x;
        y = 1.3f * y;
        z = 1.3f * z;
    } else if (lv >= 25 && lv < 30) {
        x = 1.8f * x;
        y = 1.8f * y;
        z = 1.8f * z;
    }
    push_matrix();
    post_translate_matrix((const f32 *)&position);
    scale_matrix(0, x, y, z);
    rotate_matrix_y(0, camera_ctrl_instance->yaw);
    set_texture_list(reinterpret_cast<NJS_TEXLIST *>(technique_texture_list));
    set_cull_back();
    set_draw_list_mask(3);
    draw_ginja_object(get_bml_model(technique_effect_bml, 11));
    restore_draw_list_mask();
    set_cull_none();
    pop_matrix();
    model_render_flags = saved_model_render_flags;
    if (indirect_effect != 0) {
        disable_indirect_tev(indirect_effect, 0);
    }
    end_effect_render();
}

void TTecRaFoie::calc_area_parameters() {
    TechniqueParams *scaled = calc_technique_parameters(TECHNIQUE_RAFOIE, level, NO_ENTITY_ID);
    params.copy(scaled);
    if (level >= 15 && !is_technique_ready()) {
        params.power = (f32)(tech_high_level_linear_power_table[TECHNIQUE_RAFOIE].base +
                             tech_high_level_linear_power_table[TECHNIQUE_RAFOIE].per_level * level);
        return;
    }
    params.power = params.power + (f32)(params.power_per_level * level);
    if (is_technique_ready()) {
        params.power = params.power * technique_scale_table[TECHNIQUE_RAFOIE].power;
    }
}

#pragma pop

void TTecRaFoie::spawn_effects(Vec *) {
    TParticleCtrl *emitter;
    TObjChara *chara;
    if (bursts_in_place == 1) {
        if (is_split_screen()) {
            spawn_particle_effect(&target, 57);
        } else {
            emitter = spawn_particle_effect(&target, 26);
            if (emitter != NULL) {
                attach_particle_model(emitter, get_bml_model(technique_effect_bml, 9), technique_texture_list, 0, 1,
                                      1.0f);
            }
        }
        spawn_particle_effect(&target, 58);
        spawn_particle_effect(&target, 59);
        return;
    }
    if (m_targets.count != 0) {
        chara = (TObjChara *)find_entity_by_id(m_targets.records[0].id);
        if (TObject::is_parents_unqueued(chara) && TObjCollidable::is_valid_and_active(chara)) {
            Vec point = chara->body_center;
            spawn_particle_effect(&point, 57);
            emitter = spawn_particle_effect(&point, 26);
            if (emitter != NULL) {
                attach_particle_model(emitter, get_bml_model(technique_effect_bml, 9), technique_texture_list, 0, 1,
                                      1.0f);
            }
        }
    }
}

void TTecRaFoie::play_cast_sound() {
    s32 handle;

    switch (band) {
    case 0:
        handle = play_sound_effect(0x4002A602, &target, 0, 0);
        if (handle >= 0) {
            set_sound_pitch_request(handle, 0x100, 0);
        }
        return;
    case 1:
        play_sound_effect(0x4002A602, &target, 0, 0);
        return;
    case 2:
    case 3:
        handle = play_sound_effect(0x4002A602, &target, 0, 0);
        if (handle >= 0) {
            set_sound_pitch_request(handle, -0x180, 0);
        }
        break;
    case 4:
        handle = play_sound_effect(0x4002A602, &target, 0, 0);
        if (handle >= 0) {
            set_sound_pitch_request(handle, -0x250, 0);
        }
        break;
    case 5:
        handle = play_sound_effect(0x4002A602, &target, 0, 0);
        if (handle >= 0) {
            set_sound_pitch_request(handle, -0x100, 0);
        }
        break;
    }
}

void TFireExplosion::spawn_rafoie_explosion_bursts() {
    Vec higher;
    u32 i;
    VecCopy(&higher, &position);
    higher.y = 8.0f + position.y;
    for (i = 0; i < rafoie_burst_table[band].count; i++) {
        const TechniqueEmitter *row = &rafoie_burst_table[band].emitters[i];
        u16 mode = 0;
        TParticleCtrl *p;
        if (row->flags & TECHNIQUE_EMITTER_REFRACTION) {
            mode = PARTICLE_FLAG_REFRACTION;
        }
        if (row->flags & TECHNIQUE_EMITTER_AT_BASE) {
            p = spawn_particle_effect_with_flags(&position, row->entry, mode);
        } else {
            p = spawn_particle_effect_with_flags(&higher, row->entry, mode);
        }
        if (p != NULL) {
            p->set_scale(rafoie_burst_table[band].emitters[i].scale, rafoie_burst_table[band].emitters[i].scale);
        }
    }
}

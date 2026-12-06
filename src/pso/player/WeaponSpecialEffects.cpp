#include "pso/system/BmlAccessors.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/technique/TFireExplosion.h"
#include "types.h"
#include <stdlib.h>
#include "pso/system/vector.h"
#include <ginja/MatrixVector.h>
#include "pso/technique/TTecZonde.h"
#include "pso/technique/TTecZondeEff.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/player/TMirrorPairParticle.h"
#include "pso/map/FloorArea.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/AngleLookup.h>

#include <stddef.h>
#include "pso/ui/hud/TNowLoading.h"
#include "pso/item/TItem.h"

#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/galgryphon/TBoss5Gryphon.h"
#include "pso/technique/TTecCtrl.h"
#include "pso/system/BmlResource.h"
#include <ginja/MatrixStack.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/WeaponSpecialEffectsTypes.h"
#include "pso/player/WeaponSpecialEffects.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/item/ItemType.h"
#include "pso/weapon/WeaponSpecialId.h"

static const Vec zonde_bolt_direction = { 0.0f, -1.0f, 0.0f };
static const Angle3 inward_orbit_particle_dir = { 0, 0, ANGLE_DEGREES(90) };

// The weapon special effects: dispatch_weapon_special_effect calls one with phase 0 on the
// attacker and phase 1 at the hit position (see weapon_special_effect_callbacks below).
typedef void (*WeaponSpecialEffect)(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void dispatch_attack_event(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void dispatch_by_type(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void dispatch_effect_by_type(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void handle_action(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void handle_action_by_type(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void handle_exp_steal_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void handle_hit_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void handle_stage_event(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void handle_symbol_chat_action(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void prepare_freeze_special_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void prepare_shock_special_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void spawn_effect_by_type(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void spawn_hit_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void spawn_mirror_pair(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void weapon_fire_explosion_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void weapon_special_lightning_bolt_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void trigger_biter_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void weapon_dark_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void weapon_dim_shadow_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void weapon_fractional_hp_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void weapon_hell_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

// Indexed by TItemWeapon::get_special_selector() (a weapon_special_id); slot 0 is a weapon without a special.
WeaponSpecialEffect weapon_special_effect_callbacks[WEAPON_SPECIAL_ID_COUNT] = {
    NULL,
    dispatch_effect_by_type,
    dispatch_effect_by_type,
    dispatch_effect_by_type,
    dispatch_effect_by_type,
    handle_action,
    handle_action,
    handle_action,
    handle_action,
    handle_exp_steal_effect,
    handle_exp_steal_effect,
    handle_exp_steal_effect,
    handle_stage_event,
    handle_symbol_chat_action,
    handle_action_by_type,
    prepare_freeze_special_effect,
    prepare_freeze_special_effect,
    spawn_hit_effect,
    spawn_effect_by_type,
    prepare_shock_special_effect,
    prepare_shock_special_effect,
    prepare_shock_special_effect,
    prepare_shock_special_effect,
    handle_hit_effect,
    handle_hit_effect,
    spawn_mirror_pair,
    weapon_fire_explosion_effect,
    weapon_special_lightning_bolt_effect,
    weapon_special_lightning_bolt_effect,
    dispatch_by_type,
    dispatch_attack_event,
    weapon_dim_shadow_effect,
    weapon_dim_shadow_effect,
    weapon_dark_effect,
    weapon_hell_effect,
    trigger_biter_effect,
    trigger_biter_effect,
    trigger_biter_effect,
    trigger_biter_effect,
    weapon_fractional_hp_effect,
    weapon_fractional_hp_effect,
};

void update_battle_control_on_unlock(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase);

void dispatch_weapon_special_effect(TObjChara *attacker, TObjBase *target, Vec *pos, s32 phase) {
    TObjPlayer *player;
    TItemWeapon *weapon;
    u8 selector;
    if (attacker == NULL && target == NULL) {
        return;
    }
    if ((s32)attacker->get_entity_id() >= CLIENT_SLOT_COUNT) {
        return;
    }
    if (!is_current_area_item_enabled()) {
        return;
    }
    player = static_cast<TObjPlayer *>(attacker);
    weapon = (TItemWeapon *)player->get_equipped_weapon();
    if (weapon == NULL) {
        return;
    }
    if (((TItem *)weapon)->get_item_type() != ITEM_TYPE_WEAPON) {
        return;
    }
    if (weapon->test_weapon_flags(WEAPON_FLAG_STATUS_SPECIAL_ATTACK | WEAPON_FLAG_SPECIAL_AS_HEAVY) != 0U) {
        update_battle_control_on_unlock(player, target, pos, phase);
        return;
    }
    selector = weapon->get_special_selector();
    if (selector < ARRAY_COUNT(weapon_special_effect_callbacks)) {
        WeaponSpecialEffect effect = weapon_special_effect_callbacks[selector];
        if (effect != NULL) {
            effect(player, target, pos, phase);
        }
    }
}

void handle_hit_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    Vec node;

    if (phase == 0) {
        player->get_anim_node_position(48, &node);
        spawn_particle_effect(&node, 104);
    }
    if (phase == 1) {
        create_timed_particle_emitter_with_flags(pos, 24, 0, 5, PARTICLE_FLAG_ANY_DISTANCE);
    }
}

void spawn_mirror_pair(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    if (phase == 0) {
        spawn_particle_effect(&player->body_center, 105);
    }
    if (phase == 1) {
        new TMirrorPairParticle(tl_05, pos, target->rotation.y);
        new TMirrorPairParticle(tl_05, pos, target->rotation.y - ANGLE_DEGREES(180));
    }
}

void weapon_fire_explosion_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    TFireExplosion *obj;
    if (phase == 0) {
        spawn_particle_effect(&player->body_center, 105);
    }
    if (phase == 1) {
        obj = new TFireExplosion(10.0f, pos, 0, tl_particle);
        if (obj != NULL) {
            obj->scale.x = 0.6f;
            obj->scale.y = 0.6f;
            obj->scale.z = 0.6f;
            obj->target_scale = 0.8f;
        }
    }
}

void prepare_freeze_special_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    Vec node;

    if (phase == 0) {
        player->get_anim_node_position(48, &node);
        spawn_particle_effect(&node, 106);
    }
}

void spawn_hit_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    TParticleCtrl *timed_particle_emitter;

    if (phase == 0) {
        spawn_particle_effect(&player->body_center, 189);
    }
    if (phase == 1) {
        timed_particle_emitter = create_timed_particle_emitter(pos, 154, 0, 15);
        if (timed_particle_emitter != 0) {
            attach_particle_model(timed_particle_emitter, get_bml_model(technique_effect_bml, 0),
                                  technique_texture_list, get_bml_motion(technique_effect_bml, 0), 0, 1.0f);
        }
    }
}

void spawn_effect_by_type(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    TParticleCtrl *temp_a;

    if (phase == 0) {
        spawn_particle_effect(&player->body_center, 189);
    }
    if (phase == 1) {
        temp_a = create_timed_particle_emitter(pos, 191, 0, 15);
        if (temp_a != 0) {
            attach_particle_model(temp_a, get_bml_model(technique_effect_bml, 0), technique_texture_list,
                                  get_bml_motion(technique_effect_bml, 0), 0, 1.0f);
        }
    }
}

void weapon_special_lightning_bolt_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    Vec node;
    Vec v;
    if (phase == 0) {
        player->get_anim_node_position(48, &node);
        spawn_particle_effect(&node, 190);
    }
    if (phase == 1) {
        VecCopy(&v, pos);
        v.y += 100.0f;
        {
            Vec t = zonde_bolt_direction;
            new TTecZondeEff(tl_07, &v, &t, 0x14000000, 20, 100.0f, 1.8f);
        }
    }
}

void spawn_scattered_lightning_strikes(Vec *origin, s32 pattern);

void dispatch_by_type(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    if (phase == 0) {
        spawn_particle_effect(&player->body_center, 160);
    }
    if (phase == 1) {
        spawn_scattered_lightning_strikes(pos, 4);
    }
}

void dispatch_attack_event(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    if (phase == 0) {
        spawn_particle_effect(&player->body_center, 160);
    }
    if (phase == 1) {
        spawn_scattered_lightning_strikes(pos, 4);
    }
}

void weapon_dim_shadow_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    Vec node;

    if (phase == 0) {
        player->get_anim_node_position(48, &node);
        spawn_particle_effect(&node, 424);
        spawn_particle_effect(&node, 425);
    }
    if (phase == 1) {
        spawn_particle_effect_with_flags(pos, 200, PARTICLE_FLAG_ANY_DISTANCE);
        create_timed_particle_emitter_with_flags(pos, 257, 0, 30, PARTICLE_FLAG_ANY_DISTANCE);
    }
}

void weapon_dark_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    if (phase == 0) {
        spawn_particle_effect(&player->body_center, 198);
        spawn_particle_effect(&player->body_center, 201);
    }
    if (phase == 1) {
        spawn_particle_effect(pos, 453);
        spawn_particle_effect(pos, 456);
    }
}

void weapon_hell_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    if (phase == 0) {
        spawn_particle_effect(&player->body_center, 198);
        spawn_particle_effect(&player->body_center, 201);
    }
    if (phase == 1) {
        {
            TParticleCtrl *particle = spawn_particle_effect(pos, 453);
            if (particle != NULL) {
                particle->set_scale(2.0f, 2.0f);
            }
        }
        {
            TParticleCtrl *particle = spawn_particle_effect(pos, 456);
            if (particle != NULL) {
                particle->set_scale(2.0f, 2.0f);
            }
        }
    }
}

void prepare_shock_special_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    Vec node;

    if (phase == 0) {
        player->get_anim_node_position(48, &node);
        spawn_particle_effect(&node, 426);
    }
}

void trigger_biter_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    Vec node;

    if (phase == 0) {
        player->get_anim_node_position(48, &node);
        spawn_particle_effect(&node, 427);
    }
}

void handle_stage_event(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    if (phase == 0) {
        player->update_battle_control_if_unlocked();
    }
    if (phase == 1) {
        spawn_particle_effect(&player->body_center, 102);
    }
}

void handle_action_by_type(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    if (phase == 0) {
        player->update_battle_control_if_unlocked();
    }
    if (phase == 1) {
        spawn_particle_effect(&player->body_center, 103);
    }
}

void handle_symbol_chat_action(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    if (phase == 0) {
        player->update_battle_control_if_unlocked();
    }
    if (phase == 1) {
        TParticleCtrl *particle = (TParticleCtrl *)spawn_particle_effect(&player->body_center, 103);
        if (particle != NULL) {
            particle->set_scale(0.2f, 0.3f);
        }
    }
}

void weapon_fractional_hp_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    if (phase == 0) {
        player->update_battle_control_if_unlocked();
    }
    if (phase == 1) {
        spawn_particle_effect(pos, 428);
    }
}

void dispatch_effect_by_type(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    if (phase == 0) {
        player->update_battle_control_if_unlocked();
    }
    if (phase == 1) {
        spawn_particle_effect(&player->body_center, 266);
    }
}

void handle_action(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    if (phase == 0) {
        player->update_battle_control_if_unlocked();
    }
    if (phase == 1) {
        TParticleCtrl *particle = (TParticleCtrl *)spawn_particle_effect(&player->body_center, 168);
        if (particle != NULL) {
            particle->set_scale(0.2f, 0.3f);
        }
    }
}

void handle_exp_steal_effect(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    if (phase == 0) {
        player->update_battle_control_if_unlocked();
    }
    if (phase == 1) {
        spawn_particle_effect(&player->body_center, 168);
    }
}

void update_battle_control_on_unlock(TObjPlayer *player, TObjBase *target, Vec *pos, s32 phase) {
    if (phase == 0) {
        player->update_battle_control_if_unlocked();
    }
}

TMirrorPairParticle::TMirrorPairParticle(TObject *parent, Vec *pos, s32 start_angle) : TObject(parent) {
    VecCopy(&origin, pos);
    center.x = __fmadds(5.0f, sin_table_lookup(start_angle), pos->x);
    center.y = pos->y;
    center.z = __fmadds(5.0f, cos_table_lookup(start_angle), pos->z);
    radius = 40.0f;
    angle = start_angle - ANGLE_DEGREES(90);
    frames_left = 10;
    update_inward_orbit_point();
    Angle3 dir = inward_orbit_particle_dir;
    particle = (TParticleCtrl *)spawn_continuous_particle_with_direction(&point, &dir, 10);
}

TMirrorPairParticle::~TMirrorPairParticle() {
    if (particle != NULL) {
        particle->queue_destruction();
    }
}

void TMirrorPairParticle::run_task() {
    angle -= ANGLE_DEGREES(36);
    radius -= 4.0f;
    update_inward_orbit_point();
    if (particle != NULL) {
        particle->set_position(&point);
    }
    if (frames_left > 0) {
        frames_left--;
        return;
    }
    queue_destruction();
}

void TMirrorPairParticle::render() {}

void TMirrorPairParticle::update_inward_orbit_point() {
    point.x = __fmadds(radius, sin_table_lookup(angle), center.x);
    point.y = center.y;
    point.z = __fmadds(radius, cos_table_lookup(angle), center.z);
}

void spawn_scattered_lightning_strikes(Vec *origin, s32 pattern) {
    WeaponSpecialStrike strikes[14];
    WeaponSpecialStrike *s;
    Vec *d;
    s32 i;
    f32 scale;
    s32 j;
    s32 k;
    s32 m;
    for (i = 0; i < ARRAY_COUNT(strikes); i++) {
        s = &strikes[i];
        s->pos.y = 100.0f + origin->y;
        if (pattern == 5 && i == 0) {
            s->pos.y = 500.0f + origin->y;
        }
        s->pos.x = __fmadds(13.0f, (f32)i * ((1.0f / 32768.0f) * (f32)rand()), origin->x);
        s->pos.z = __fmadds(13.0f, (f32)i * ((1.0f / 32768.0f) * (f32)rand()), origin->z);
        d = &s->dir;
        s->dir.x = origin->x - s->pos.x;
        s->dir.y = origin->y - s->pos.y;
        s->dir.z = origin->z - s->pos.z;
        s->len = vector_length(d);
        if (0.0f != s->len) {
            normalize_vector(d);
        }
    }
    scale = 0.5f;
    switch (pattern) {
    case 0:
        new TTecZondeEff(tl_07, &strikes[0].pos, &strikes[0].dir, 0x14000000, 20, strikes[0].len, 0.5f);
        break;
    case 1:
        scale *= 1.2f;
        new TTecZondeEff(tl_07, &strikes[0].pos, &strikes[0].dir, 0x14000000, 20, strikes[0].len, scale);
        break;
    case 2:
        scale *= 1.4f;
        new TTecZondeEff(tl_07, &strikes[0].pos, &strikes[0].dir, 0x14000000, 20, strikes[0].len, scale);
        break;
    case 3:
        for (j = 0; j < 3; j++) {
            new TTecZondeEff(tl_07, &strikes[j].pos, &strikes[j].dir, 0x14000000, 20, strikes[j].len, 0.5f);
        }
        break;
    case 4:
        scale *= 1.4f;
        for (k = 0; k < 3; k++) {
            new TTecZondeEff(tl_07, &strikes[k].pos, &strikes[k].dir, 0x14000000, 20, strikes[k].len, scale);
        }
        break;
    case 5:
        for (m = 0; m < ARRAY_COUNT(strikes); m++) {
            if (m == 0) {
                new TTecZondeEff(tl_07, &strikes[m].pos, &strikes[m].dir, 0x14000000, 20, strikes[m].len, 5.0f);
            } else {
                new TTecZondeEff(tl_07, &strikes[m].pos, &strikes[m].dir, 0x14000000, 20, strikes[m].len, 0.5f);
            }
        }
        break;
    }
}

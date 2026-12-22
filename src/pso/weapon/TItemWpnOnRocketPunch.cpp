#include "pso/weapon/shoot/TItemShootModel.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/system/data/FlagWord.h"
#include "pso/weapon/TItemWpnOnRocketPunch.h"
#include "pso/weapon/shoot/TItemShootRocketPunchON.h"
#include "pso/weapon/SpecialProjectileWeapons.h"
#include "pso/weapon/shoot/TItemShootParticle.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixReflect.h>
#include "pso/player/PrsTextureLoad.h"
#include "pso/ui/frontend/TAdRicoRing.h"
#include "pso/weapon/TItemAttacker.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjColli.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/SoundEffect.h"
#include "AngleUnits.h"

void TItemShootModel::set_render_model(NJS_OBJECT *new_model, NJS_TEXLIST *new_texture_list) {
    model = new_model;
    texture_list = new_texture_list;
}

NJS_OBJECT *get_punch_shot_model(TItemWpnOnRocketPunch *punch) {
    if (punch->flags.test_flags_any(4)) {
        return punch->second_model;
    }
    return punch->model_data[1];
}

void TItemWpnOnRocketPunch::clear_rico_ring_flag(TObject *object) {
    TItemWpnOnRocketPunch *weapon = (TItemWpnOnRocketPunch *)object;
    if (weapon != NULL) {
        weapon->flags.clear(2);
    }
}

TItemShootRocketPunchON::~TItemShootRocketPunchON() {}

TItem *TItemWpnOnRocketPunch::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnOnRocketPunch(tl_05, item);
    }
    return NULL;
}

TItemWpnOnRocketPunch::TItemWpnOnRocketPunch(TObject *parent, TItemData *item) : TItemWpnOriginalName(parent, item) {
    this->effect_flags.set(EQUIP_EFFECT_ATTACK_ITEM_EFFECT);
    set_weapon_flags(WEAPON_FLAG_BOTH_HANDS | WEAPON_FLAG_NO_DEFAULT_ATTACK | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
    impact_callback = notify_hit_target;
    hit_callback = s_rank_punch_hit_effect;
    shot_callback = spawn_shot_effect;
    shot_speed = 10.0f;
    flags.reset();
}

TItemWpnOnRocketPunch::~TItemWpnOnRocketPunch() {}

void TItemWpnOnRocketPunch::draw_held_model() {
    NJS_OBJECT *saved_model;

    saved_model = item_model;
    this->flags.set(1);
    draw_weapon_at_joint(48);
    get_joint_position(1, &shot_origins[0]);
    item_model = model_data[0];
    this->flags.clear(1);
    draw_weapon_at_joint(35);
    get_joint_position(1, &shot_origins[1]);
    item_model = saved_model;
}

void TItemWpnOnRocketPunch::transform_model_node() {
    NJS_OBJECT *p;
    switch (get_model_node_counter()) {
    case 1:
        if (!flags.test_flags_any(2)) {
            if (flags.test_flags_any(1)) {
                p = second_model;
            } else {
                p = model_data[1];
            }
            if (p) {
                draw_ginja_object(p);
            }
        }
        break;
    }
}

void TItemWpnOnRocketPunch::emit_marker_effects() {
    PlayerAttackController *attack_state;
    s32 i;
    TObjPlayer *player;
    debug_weapon_attack_hook();
    player = owner;
    if (player == NULL)
        return;
    attack_state = &player->attack_state;
    if (attack_state->get_burst_count() == 0) {
        i = 0;
        do {
            attack_state->increment_burst_count();
            i += 1;
        } while (i != 2);
        this->flags.set(2);
        TItemAttacker::spawn_item_timer(this, clear_rico_ring_flag, 60);
        this->flags.set(4);
        if (launch_shot(&shot_origins[0], 0, 0, 1) == 1) {
            this->flags.clear(4);
            launch_shot(&shot_origins[1], 0, 0, 0);
            return;
        }
        this->flags.clear(4);
        launch_shot(&shot_origins[1], 0, 0, 1);
    }
}

TItemShoot *spawn_shot_effect(TItemWeapon *owner, const Vec *origin, const Vec *end, f32 frames) {
    TItemShootRocketPunchON *model = NULL;
    TItemShootParticle *particle;
    if (owner != NULL) {
        model = new TItemShootRocketPunchON(owner, origin, end, frames);
        particle = TItemShootParticle::spawn_shoot_particle(owner, origin, end, frames);
        if ((model != NULL) && (particle != NULL)) {
            particle->spawn_slot_emitter(443, 0);
            particle->set_parent(model);
        }
    }
    return model;
}

TItemShootRocketPunchON::TItemShootRocketPunchON(TItemWeapon *owner, const Vec *pos, const Vec *dir, f32 life)
    : TItemShootModel(owner, pos, dir, life) {
    set_render_model(get_punch_shot_model((TItemWpnOnRocketPunch *)owner), owner->get_texlist());
}

void TItemShootRocketPunchON::hook() {}

void TItemShootRocketPunchON::render() {
    if (!is_owner_alive()) {
        return;
    }
    if (model == NULL) {
        return;
    }
    if (texture_list == NULL) {
        return;
    }
    push_matrix();
    set_texlist(texture_list);
    post_translate_matrix(&m_pos.x);
    rotate_matrix_y(NULL, rot.y);
    rotate_matrix_x(NULL, rot.x - ANGLE_DEGREES(90));
    draw_ginja_object(model);
    pop_matrix();
}

void notify_hit_target(TObject *layer, TItemEquipBase *weapon, const Vec *start, Vec *end) {
    if ((weapon != NULL) && (end != NULL)) {
        TItemWpnOnRocketPunch::clear_rico_ring_flag(weapon);
        spawn_particle_effect(end, 69);
        play_sound_effect(0x4001C112, 0, 0, 0);
    }
}

void s_rank_punch_hit_effect(TObject *layer, TItemEquipBase *weapon, u16 target_id, s32 body) {
    TObjColli *o;
    TItemWpnOnRocketPunch::clear_rico_ring_flag(weapon);
    o = find_entity_by_id(target_id);
    if (o == 0) {
        return;
    }
    if (o->bodies == 0) {
        return;
    }
    if (body >= o->body_count) {
        return;
    }
    spawn_particle_effect(&o->bodies[body].center, 69);
}

void debug_weapon_attack_hook(void) {}

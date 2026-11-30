#pragma readonly_strings on
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/NinjaTypes.h"
#include "pso/render/ChunkMaterialState.h"
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/render/MaterialColorFade.h"
#include "pso/weapon/TItemWeaponGuardianna.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/item/TItemWpnCardEffect.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/system/vector.h"
#include "pso/weapon/TItemAttackCol.h"
#include "pso/item/TItem.h"
#include "pso/player/PrsTextureLoad.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/system/MatrixStack.h"
#include "pso/render/model_render_state.h"
#include "pso/render/GinjaMaterial.h"
#include "pso/system/MatrixStack.h"
#include "pso/math/MatrixReflect.h"
#include "pso/item/TItemEquipBase.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/TObjBase.h"
#include "pso/effect/item/TItemEffCane.h"
#include "pso/object/base/EntityId.h"
#include "pso/math/AngleUnits.h"
#include "pso/system/ArrayCount.h"

const char *TItemWpnCardEffect::class_name = "TItemWpnCardEffect";


#pragma fp_contract on

void create_network_object(s32 item_id, ActorBodyHit *hit, Vec *velocity) {
    if (hit != NULL && hit->target != NULL) {
        new TItemWpnCardEffect(tl_05, hit, velocity, 0, item_id);
    }
}

void start_wall_card(s32 item_id, const Vec *position, Vec *velocity) {
    new TItemWpnCardEffect(tl_05, position, velocity, 0, item_id);
}

void create_aux_object(s32 item_id, ActorBodyHit *hit, Vec *velocity) {
    if (hit != NULL && hit->target != NULL) {
        new TItemWpnCardEffect(tl_05, hit, velocity, 0xFFFF0000, item_id);
    }
}

void start_red_wall_card(s32 item_id, const Vec *position, Vec *velocity) {
    new TItemWpnCardEffect(tl_05, position, velocity, 0xFFFF0000, item_id);
}

void start_guardianna_hit_card(s32 item_id, ActorBodyHit *hit, Vec *velocity) {
    if (hit != NULL && hit->target != NULL) {
        new TItemWpnCardEffect(tl_05, hit, velocity, 0xFFFFFF00, item_id);
    }
}

void start_guardianna_wall_card(s32 item_id, const Vec *position, Vec *velocity) {
    new TItemWpnCardEffect(tl_05, position, velocity, 0xFFFFFF00, item_id);
}

TItemWpnCardEffect::TItemWpnCardEffect(TObject *parent, ActorBodyHit *hit, Vec *direction, s32 tint, s32 item_id) : TObject(parent) {
    target_id = hit->target->get_entity_id();
    this->item_id = item_id;
    copy_actor_body_hit(&hit_target, hit);
    VecCopy(&this->direction, direction);
    VecCopy(&position, &hit->target->bodies[hit->body].center);
    rotation.y = RADIANS_TO_ANGLE * atan2_float(direction->x, direction->z);
    this->tint = tint;
    init();
}

TItemWpnCardEffect::TItemWpnCardEffect(TObject *parent, const Vec *position, Vec *direction, s32 tint, s32 item_id) : TObject(parent) {
    hit_target.target = NULL;
    hit_target.body = 0;
    target_id = NO_ENTITY_ID;
    this->item_id = item_id;
    VecCopy(&this->direction, direction);
    VecCopy(&this->position, position);
    rotation.y = (s32)(RADIANS_TO_ANGLE * atan2_float(direction->x, direction->z));
    this->tint = tint;
    init();
}


void TItemWpnCardEffect::init() {
    f32 radius;
    m_name = class_name;
    age = 0;
    particles[0] = NULL;
    particles[1] = NULL;
    particles[2] = NULL;
    rotation.x = 0;
    rotation.z = 0;
    normalize_vector(&direction);
    if (target_id != NO_ENTITY_ID) {
        radius = hit_target.target->bodies[hit_target.body].radius;
        anchor_offset.x = direction.x * radius;
        anchor_offset.y = direction.y * radius;
        anchor_offset.z = direction.z * radius;
    } else {
        anchor_offset.x = 0.0f;
        anchor_offset.y = 0.0f;
        anchor_offset.z = 0.0f;
    }
    anchor_card_effect();
}

TItemWpnCardEffect::~TItemWpnCardEffect() {
    destroy_effect_objects();
}


void TItemWpnCardEffect::run_task() {
    s32 i;
    TItem *card = find_item_by_id(item_id);
    if (card == NULL) {
        queue_destruction();
        return;
    }
    if (card->get_mode() != 2) {
        queue_destruction();
        return;
    }
    anchor_card_effect();
    for (i = 0; i != ARRAY_COUNT(particles); i++) {
        if (particles[i] != NULL) {
            ((TParticleCtrl *)particles[i])->set_position(&position);
        }
    }
    if (age == 0) {
        start_card_effect_flash();
    } else if (age == 6) {
        destroy_effect_objects();
        start_card_effect_trail();
    } else if (age == 12) {
        queue_destruction();
        return;
    }
    update_fade();
    age++;
}
#pragma push
#pragma fp_contract on
void TItemWpnCardEffect::start_card_effect_flash() {
    particles[0] = spawn_particle_effect_with_rotation(&position, &rotation, 441, 0x104);
    if (particles[0] != NULL) {
        ((TParticleCtrl *)particles[0])->set_scale(1.5f, 1.5f);
        if (tint != 0) {
            ((TParticleCtrl *)particles[0])->set_tint_color(tint);
        }
    }
    spawn_particle_effect(&position, 48);
}
#pragma pop
#pragma push
#pragma fp_contract on
void TItemWpnCardEffect::start_card_effect_trail() {
    particles[2] = create_particle_emitter(&position, 438);
    if (particles[2] != NULL) {
        ((TParticleCtrl *)(particles[2]))->set_tint_color(0xFFFFFF88);
    }
}
#pragma pop
void TItemWpnCardEffect::update_fade() {  }
void TItemWpnCardEffect::destroy_effect_objects() {
    s32 i;
    for (i = 0; i != ARRAY_COUNT(particles); i++) {
        if (particles[i] != 0) {
            ((TObject *)particles[i])->queue_destruction();
            particles[i] = 0;
        }
    }
}
void TItemWpnCardEffect::anchor_card_effect() {
    CollisionBody *body;
    if (target_id != NO_ENTITY_ID) {
        if (find_entity_by_id(target_id) != NULL) {
            body = &hit_target.target->bodies[hit_target.body];
            position.x = body->center.x - anchor_offset.x;
            position.y = body->center.y - anchor_offset.y;
            position.z = body->center.z - anchor_offset.z;
        }
    }
}
void create_and_init_effect(s32 item_id, ActorBodyHit *hit, Vec *velocity) {
    if (hit != NULL && hit->target != NULL) {
        new TItemWpnCardModelEffect(tl_05, hit, velocity, 0, item_id);
    }
}
void alloc_and_init(s32 item_id, const Vec *position, Vec *velocity) {
    new TItemWpnCardModelEffect(tl_05, position, velocity, 0, item_id);
}
TItemWpnCardModelEffect::TItemWpnCardModelEffect(TObject *parent, ActorBodyHit *hit, Vec *direction, s32 tint, s32 item_id)
    : TItemWpnCardEffect(parent, hit, direction, tint, item_id) {
    init_offset_vectors();
}
TItemWpnCardModelEffect::TItemWpnCardModelEffect(TObject *parent, const Vec *position, Vec *direction, s32 tint, s32 item_id)
    : TItemWpnCardEffect(parent, position, direction, tint, item_id) {
    init_offset_vectors();
}
void TItemWpnCardModelEffect::init_offset_vectors() {
    card_flags = 0;
    scale.x = 4.0f;
    scale.y = 4.0f;
    scale.z = 4.0f;
    color.a = -1.0f;
    color.r = 0.0f;
    color.g = 0.0f;
    color.b = 0.0f;
}
void TItemWpnCardModelEffect::start_card_effect_flash() { card_flags |= 1; }
void TItemWpnCardModelEffect::start_card_effect_trail() { card_flags &= ~1; }
#pragma push
#pragma opt_common_subs off
void TItemWpnCardModelEffect::update_fade() {
    if (card_flags & 1) {
        color.a += 0.25f;
        if (color.a > 0.0f) {
            color.a = 0.0f;
        }
    } else {
        color.a = color.a - 0.25f;
        if (color.a < -1.0f) {
            color.a = -1.0f;
        }
    }
}
#pragma pop
void TItemWpnCardModelEffect::render() {
    TItem *equipped_item;
    NJS_OBJECT *model;
    if (!(color.a <= -1.0f) && all_parents_unqueued_for_destruction()) {
        equipped_item = find_equipped_item(item_id);
        if (equipped_item != NULL) {
            model = ((TItemEquipBase *)equipped_item)->second_model;
            if (model != NULL) {
                saved_model_render_flags = model_render_flags;
                copy_argb(&saved_model_draw_color, &model_material_color);
                model_render_flags |= 0x20;
                set_constant_material(&color);
                set_texlist(equipped_item->get_texlist());
                push_matrix();
                post_translate_matrix(&position.x);
                rotate_matrix_y(NULL, rotation.y);
                scale_current_matrix(&scale.x);
                draw_ginja_object(model);
                pop_matrix();
                copy_argb(&model_material_color, &saved_model_draw_color);
                model_render_flags = saved_model_render_flags;
            }
        }
    }
}

TItemWpnCardModelEffect::~TItemWpnCardModelEffect() {}

TItemWeaponGuardianna::~TItemWeaponGuardianna() {}

TItem *create_guardianna(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponGuardianna(tl_05, item);
    }
    return NULL;
}


TItemWeaponGuardianna::TItemWeaponGuardianna(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    set_weapon_flags(2);
}
void TItemWeaponGuardianna::emit_marker_effects() {
    Vec origin;

    get_joint_position(4, &origin);
    if (owner->attack_state.get_validated_attack_stage() == 2) {
        fire_shot_at_target(&origin, item_model, 0);
        fire_shot_at_target(&origin, item_model, ANGLE_DEGREES(30));
        fire_shot_at_target(&origin, item_model, -ANGLE_DEGREES(30));
    } else {
        fire_shot_at_target(&origin, item_model, 0);
    }
    if (get_attack_stage() == 0) {
        TItemEffCane::spawn(tl_05, this, 4);
    }
}
void TItemWeaponGuardianna::init_weapon_effect_descriptor(WeaponEffectDescriptor *desc) {
    desc->particle = 374;
    desc->hit_effect = start_guardianna_hit_card;
    desc->wall_effect = start_guardianna_wall_card;
}

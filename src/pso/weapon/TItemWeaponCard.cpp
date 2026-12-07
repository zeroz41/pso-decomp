// The card weapons.
#include "pso/weapon/TItemWeaponCard.h"
#include "types.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/item/TItemEquipBase.h"
#include "pso/item/ItemType.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixOps.h>
#include "pso/system/vector.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixVector.h>
#include <ginja/GinjaMaterial.h>
#include "pso/item/TItem.h"
#include "pso/item/TItemLoad.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/effect/item/TItemEffNeedle.h"
#include "pso/boss/galgryphon/TBoss5Gryphon.h"
#include "pso/object/trap/TOTrap.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/effect/item/TItemEffCane.h"
#include "pso/effect/item/TItemWpnCardEffect.h"
#include <ginja/MatrixStack.h>
#include "AngleUnits.h"
#include "ArrayCount.h"

struct VecWords {
    s32 a;
    s32 b;
    s32 c;
};

TItemWeaponCard::~TItemWeaponCard() {}

TItemWeaponHitogata::~TItemWeaponHitogata() {}

TItemWeaponDancingHitogata::~TItemWeaponDancingHitogata() {}

TItemWeaponAmoreRose::~TItemWeaponAmoreRose() {}

TItemWeaponSectionIdCard::~TItemWeaponSectionIdCard() {}

TItemWeaponMahu::~TItemWeaponMahu() {}

TItemWeaponTalis::~TItemWeaponTalis() {}

TItem *TItemWeaponCard::create(TItemData *item) {
    if (item != NULL) {
        switch (item->data1.data_u8[1]) {
        case WEAPON_GROUP_TALIS:
            switch (item->data1.data_u8[2]) {
            case 0:
                break;
            case 1:
                return new TItemWeaponMahu(tl_05, item);
            case 2:
                return new TItemWeaponHitogata(tl_05, item);
            case 3:
                return new TItemWeaponDancingHitogata(tl_05, item);
            }
            break;
        case WEAPON_GROUP_SECTION_ID_CARD:
            return new TItemWeaponSectionIdCard(tl_05, item);
        case WEAPON_GROUP_AMORE_ROSE:
            return new TItemWeaponAmoreRose(tl_05, item);
        case WEAPON_GROUP_GAL_WIND:
            return new TItemWeaponGalWind(tl_05, item);
        }
        return new TItemWeaponTalis(tl_05, item);
    }
    return NULL;
}

TItemWeaponCard::TItemWeaponCard(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
    fan_flags = 0;
    effect_id = 445;
    wall_effect = start_wall_card;
    hit_effect = create_network_object;
    effect_scale = 4.0f;
}

void TItemWeaponCard::draw_held_model() {
    if (!test_weapon_flags(WEAPON_FLAG_ACTION_DONE)) {
        draw_weapon_model();
    }
}

void TItemWeaponCard::transform_model_node() {
    if (get_model_node_counter() == 0) {
        NJS_POINT3 offset = { 0.0f, 0.0f, 0.5f };
        post_translate_matrix(&offset.x);
        rotate_matrix_x(0, ANGLE_DEGREES(35));
        if (fan_flags & 1) {
            push_matrix();
            rotate_matrix_x(0, ANGLE_DEGREES(60));
            draw_model();
            pop_matrix();
            push_matrix();
            rotate_matrix_x(0, -ANGLE_DEGREES(60));
            draw_model();
            pop_matrix();
        }
    }
}

void TItemWeaponCard::emit_marker_effects() {
    Vec pos;
    owner->get_anim_node_position(48, &pos);
    if (owner->attack_state.get_validated_attack_stage() == 2) {
        fire_shot_at_target(&pos, item_model, 0);
        fire_shot_at_target(&pos, item_model, ANGLE_DEGREES(30));
        fire_shot_at_target(&pos, item_model, -ANGLE_DEGREES(30));
    } else {
        fire_shot_at_target(&pos, item_model, 0);
    }
    spawn_throw_effect(&pos);
}

void TItemWeaponCard::spawn_throw_effect(Vec *pos) {
    if (get_attack_stage() == 0) {
        TItemEffCane::create(tl_05, this, -1, effect_id);
    }
}

void TItemWeaponCard::update_weapon() {
    if (get_attack_stage() == 2) {
        fan_flags |= 1;
    } else {
        fan_flags &= ~1;
    }
}

void TItemWeaponCard::init_weapon_effect_descriptor(WeaponEffectDescriptor *desc) {
    desc->scale = effect_scale;
    desc->spin[2] = ANGLE_DEGREES(270);
    desc->flags |= ATTACK_COL_FLAG_STAR_LIGHT;
    // copy_argb reads the color get_weapon_color returns, with no named copy.
#ifdef __MWERKS__
    copy_argb(&desc->color, &get_weapon_color());
#else
    NJS_ARGB color = get_weapon_color();
    copy_argb(&desc->color, &color);
#endif
    desc->hit_effect = hit_effect;
    desc->wall_effect = wall_effect;
}

void get_hit_surface_point(const ActorBodyHit *hit, Vec *out, Vec *direction) {
    s32 *wsrc;
    s32 a;
    s32 b;
    s32 c;
    VecWords w;
    // Copy the input words before normalization so the output may alias it.
    wsrc = (s32 *)direction;
    c = wsrc[0];
    a = c;
    b = wsrc[1];
    c = wsrc[2];
    w.a = a;
    w.b = b;
    w.c = c;
    normalize_vector((Vec *)&w);
    const CollisionBody *body = &hit->target->bodies[hit->body];
    const f32 radius = body->radius;
    out->x = __fnmsubs(*(f32 *)&w.a, radius, body->center.x);
    out->y = __fnmsubs(*(f32 *)&w.b, radius, body->center.y);
    out->z = __fnmsubs(*(f32 *)&w.c, radius, body->center.z);
}

void spawn_hitogata_particle(Vec *pos) {
    NJS_OBJECT *model;
    NJS_TEXLIST *texture;
    TParticleCtrl *particle;

    particle = spawn_particle_effect(pos, 447);
    if (particle != NULL) {
        TItemLoad::get_item_model(13, &model);
        TItemLoad::get_item_texture_list(13, &texture);
        attach_particle_model(particle, model, texture, 0, 0, 1.0f);
        particle->set_scale(10.0f, 10.0f);
    }
}

TItemWeaponTalis::TItemWeaponTalis(TObject *parent, TItemData *item) : TItemWeaponCard(parent, item) {
    effect_scale = 5.0f;
}

TItemWeaponMahu::TItemWeaponMahu(TObject *parent, TItemData *item) : TItemWeaponCard(parent, item) {
    effect_id = 341;
    wall_effect = start_red_wall_card;
    hit_effect = create_aux_object;
}

TItemWeaponHitogata::TItemWeaponHitogata(TObject *parent, TItemData *item) : TItemWeaponCard(parent, item) {
    effect_id = 447;
    wall_effect = alloc_and_init;
    hit_effect = create_and_init_effect;
}

void TItemWeaponHitogata::spawn_throw_effect(Vec *pos) {
    spawn_hitogata_particle(pos);
}

TItemWeaponDancingHitogata::TItemWeaponDancingHitogata(TObject *parent, TItemData *item)
    : TItemWeaponCard(parent, item) {
    s32 i;
    Vec *origin;
    orbit_timer = 0;
    orbit_count = 0;
    origin = orbit_points;
    for (i = 0; i < ARRAY_COUNT(orbit_points); i++) {
        origin->x = 0.0f;
        origin->y = 0.0f;
        origin->z = 0.0f;
        origin++;
    }
    wall_effect = alloc_and_init;
    hit_effect = create_and_init_effect;
}

void TItemWeaponDancingHitogata::on_equipped() {
    orbit_timer = 0;
    orbit_count = 0;
    orbit_radius = 5.0f + owner->get_body_radius(0);
    orbit_angle = 0;
    update_orbit_points();
}

void TItemWeaponDancingHitogata::update_weapon() {
    s16 frames = orbit_timer;
    s16 count;
    frames += 1;
    orbit_timer = frames;
    if (frames == 150) {
        count = orbit_count;
        if (count < 5) {
            orbit_count = count + 1;
            send_activate_effect(orbit_count);
        }
        orbit_timer = 0;
    }
    update_orbit_points();
}

__declspec(section ".rodata") Vec ring_point_template = { 0 };
__declspec(section ".rodata") Vec player_pb_zero_vec_block = { 0 };

void TItemWeaponDancingHitogata::update_orbit_points() {
    Vec *axis_base;
    Vec *point_base;
    Vec *origin;
    f32 *center;
    s32 tilt;
    s16 n = orbit_count;
    s32 angle;
    s32 step;
    s32 tilt_step;
    s32 count;
    if (n != 0) {
        angle = orbit_angle;
        count = n;
        origin = orbit_points;
        center = &owner->body_center.x;
        point_base = &ring_point_template;
        axis_base = &player_pb_zero_vec_block;
        tilt = ANGLE_DEGREES(70);
        step = ANGLE_DEGREES(360) / n;
        tilt_step = ANGLE_DEGREES(50) / n;
        while (count != 0) {
            Vec point = *point_base;
            point.z = orbit_radius;
            Vec axis = *axis_base;
            axis.x = cos_table_lookup(tilt);
            axis.y = sin_table_lookup(tilt);
            push_matrix();
            set_matrix_identity(NULL);
            post_translate_matrix(center);
            rotate_matrix_about_axis(NULL, &axis, angle);
            transform_point_by_current_matrix(&point.x, origin);
            pop_matrix();
            angle += step;
            tilt += tilt_step;
            count--;
            origin++;
        }
        orbit_angle += ANGLE_DEGREES(5);
    }
}

void TItemWeaponDancingHitogata::activate_effect(s32 count) {
    if (count < 5) {
        orbit_count = count;
    }
}

void TItemWeaponDancingHitogata::draw_held_model() {
    Vec *origin;
    s32 n;
    draw_weapon_model();
    if (!is_hidden()) {
        n = orbit_count;
        origin = orbit_points;
        while (n != 0) {
            push_matrix();
            post_translate_matrix(&(origin++)->x);
            rotate_matrix_x(0, -ANGLE_DEGREES(90));
            draw_ginja_object(item_model);
            pop_matrix();
            n--;
        }
    }
}

void TItemWeaponDancingHitogata::emit_marker_effects() {
    Vec *origin = orbit_points;
    s32 angle;
    s32 step;
    s32 n;
    s32 count = orbit_count;
    n = count;
    angle = orbit_angle - owner->rotation.y;
    step = ANGLE_DEGREES(360) / count;
    while (n != 0) {
        fire_shot_at_target(origin++, item_model, angle);
        angle += step;
        n--;
    }
    spawn_throw_effect(&owner->body_center);
    orbit_count = 0;
    orbit_timer = 135;
}

void TItemWeaponDancingHitogata::spawn_throw_effect(Vec *pos) {
    spawn_hitogata_particle(pos);
}

void TItemWeaponDancingHitogata::init_weapon_effect_descriptor(WeaponEffectDescriptor *desc) {
    TItemWeaponCard::init_weapon_effect_descriptor(desc);
    desc->speed = 5.0f;
}

TItemWeaponSectionIdCard::TItemWeaponSectionIdCard(TObject *parent, TItemData *item) : TItemWeaponCard(parent, item) {
    effect_id = 341;
    hit_effect = spawn_hit_particles_at;
    wall_effect = spawn_hit_particles_at_vec;
}

void TItemWeaponSectionIdCard::spawn_hit_particles_at(s32 item_id, ActorBodyHit *hit, Vec *dir) {
    Vec pos;
    get_hit_surface_point(hit, &pos, dir);
    spawn_hit_particles(&pos, dir);
}

void TItemWeaponSectionIdCard::spawn_hit_particles_at_vec(s32 item_id, const Vec *point, Vec *dir) {
    Vec pos;
    VecCopy(&pos, point);
    spawn_hit_particles(&pos, dir);
}

extern const f64 radians_to_angle_scale[1] = { RADIANS_TO_ANGLE };

void TItemWeaponSectionIdCard::spawn_hit_particles(Vec *pos, const Vec *dir) {
    Angle3 angles;
    create_timed_particle_emitter(pos, 495, 0, 15);
    angles.x = 0;
    angles.y = (s32)(radians_to_angle_scale[0] * atan2_float(dir->x, dir->z));
    angles.z = 0;
    {
        TParticleCtrl *particle = create_timed_particle_emitter_with_angles(pos, &angles, 440, 0, 15, 4);
        if (particle != NULL) {
            particle->set_scale(1.5f, 1.5f);
        }
    }
}

TItemWeaponAmoreRose::TItemWeaponAmoreRose(TObject *parent, TItemData *item) : TItemWeaponCard(parent, item) {
    effect_scale = 1.0f;
    wall_effect = create_needle_pos_effect;
    hit_effect = create_needle_effect;
}

void TItemWeaponAmoreRose::init_weapon_effect_descriptor(WeaponEffectDescriptor *desc) {
    TItemWeaponCard::init_weapon_effect_descriptor(desc);
    desc->spin[0] = ANGLE_DEGREES(180);
}

TItemWeaponGalWind::TItemWeaponGalWind(TObject *parent, TItemData *item) : TItemWeaponCard(parent, item) {
    effect_scale = 5.0f;
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY);
    hit_effect = spawn_hit_effect;
    wall_effect = create_needle_pos_effect;
}

void TItemWeaponGalWind::init_weapon_effect_descriptor(WeaponEffectDescriptor *desc) {
    TItemWeaponCard::init_weapon_effect_descriptor(desc);
    if (is_mode_two_and_ready()) {
        drain_owner_hp_fraction(0.07f);
        desc->hits = 10;
        desc->model = second_model;
        desc->scale = 1.0f;
    }
}

void TItemWeaponGalWind::spawn_hit_effect(s32 item_id, ActorBodyHit *hit, Vec *dir) {
    Vec pos;
    get_hit_surface_point(hit, &pos, dir);
    spawn_hit_particle(&pos);
}

TParticleCtrl *TItemWeaponGalWind::spawn_hit_particle(Vec *pos) {
    return spawn_particle_effect(pos, 447);
}

TItemWeaponGalWind::~TItemWeaponGalWind() {}

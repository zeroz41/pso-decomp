#include "pso/system/BmlAccessors.h"
#include "types.h"
#include "pso/enemy/gee/TObjEneMe1Gee_NEEDLE.h"
#include "pso/enemy/gee/TObjEneMe1Gee.h"
#include "pso/enemy/TNeedleShoot.h"
#include "pso/object/base/TObjChara.h"
#include <ginja/TextureState.h>
#include "pso/system/BmlResource.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixOps.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixReflect.h>
#include <ginja/GinjaMaterial.h>
#include "pso/map/FloorArea.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/enemy/gigue/TObjEneMe1GiGueMissile.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/AttackKind.h"

const char *TObjEneMe1Gee_NEEDLE::name = "TObjEneMe1Gee_NEEDLE";
BmlResource *gee_needle_resource;

void TObjEneMe1Gee_NEEDLE::init_global() {
    gee_needle_resource = TObjEneMe1Gee::get_resource_bundle();
}

void TObjEneMe1Gee_NEEDLE::free_global() {}

TObjEneMe1Gee_NEEDLE::TObjEneMe1Gee_NEEDLE(TObjBase *owner, Vec *from, Vec *to, f32 speed, f32 power)
    : TNeedleShoot(owner, from, to) {
    m_name = TObjEneMe1Gee_NEEDLE::name;
    this->power = power;
    this->speed = speed;
    linger_frames = 150;
    contact_mode = 1;
    if (this->owner != NULL) {
        owner_id = this->owner->get_entity_id();
    }
}

void TObjEneMe1Gee_NEEDLE::run_task() {
    owner = find_entity_by_id(owner_id);
    if (owner == 0) {
        TObject::queue_destruction();
        return;
    }
    if (active == 1) {
        update_position();
        update_lifetime();
        check_target_hit(1);
        return;
    }
    update_stopped();
}

void TObjEneMe1Gee_NEEDLE::render() {
    if (gee_needle_resource == NULL) {
        TObject::queue_destruction();
        return;
    }
    push_matrix();
    begin_effect_render();
    post_translate_matrix(&pos.x);
    rotate_matrix_y(NULL, rotation_y);
    rotate_matrix_x(NULL, rotation_x);
    set_texture_list(get_bml_texlist(gee_needle_resource, 1));
    draw_ginja_object(get_bml_model(gee_needle_resource, 1));
    end_effect_render();
    pop_matrix();
}

TObjEneMe1Gee_NEEDLE::~TObjEneMe1Gee_NEEDLE() {}

void TObjEneMe1Gee_NEEDLE::on_target_hit(TObjCollidable *actor) {
    TObjChara *target = static_cast<TObjChara *>(actor);
    DirectAttackPayload attack;
    attack.kind = ATTACK_KIND_PHYSICAL;
    attack.power = power;
    DirectAttackPayload payload = attack;
    target->receive_direct_attack(owner, payload, contact_body, -1, -1);
    TObject::queue_destruction();
}

void TObjEneMe1Gee_NEEDLE::on_wall_hit() {
    if (get_current_floor_area() == AREA_SEASIDE_NIGHT) {
        play_sound_effect(0x4003B20E, &pos, 0, 0);
    } else {
        play_sound_effect(0x3A847, &pos, 0, 0);
    }
    active = 0;
}

void TObjEneMe1Gee_NEEDLE::queue_destruction() {
    s32 remaining;
    remaining = linger_frames - 1;
    linger_frames = remaining;
    if (remaining <= 0) {
        TObject::queue_destruction();
    }
}

Vec *TNeedleShoot::get_shoot_data() {
    return &prev_pos;
}

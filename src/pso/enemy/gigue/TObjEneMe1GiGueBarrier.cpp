#include "types.h"
#include "pso/enemy/gigue/TObjEneMe1GiGueBarrier.h"
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"
#include "pso/enemy/gigue/TObjEneMe1GiGue.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/map/FloorArea.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixStack.h>
#include "pso/system/BmlResource.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/TObjBase.h"

const char *me1_gi_gue_barrier_name = "TObjEneMe1GiGueBarrier";
BmlResource *me1_gi_gue_barrier_barrier_resource_object;
TObjMotionAction me1_gi_gue_barrier_animation_definitions[3] = {
    { MOTION_MODE_ONCE, 0, 6, 1.0f, 0x1 },
    { MOTION_MODE_LOOP, 0, 7, 1.0f, 0 },
    { MOTION_MODE_ONCE, 0, 8, 1.0f, 0x1 },
};

void TObjEneMe1GiGueBarrier::init_global() {
    me1_gi_gue_barrier_barrier_resource_object = TObjEneMe1GiGue::get_resource();
}

TObjEneMe1GiGueBarrier *TObjEneMe1GiGueBarrier::create(TObject *parent, TObjEneMe1GiGue *owner) {
    return new TObjEneMe1GiGueBarrier(parent, owner);
}

void TObjEneMe1GiGueBarrier::free_global() {}

TObjEneMe1GiGueBarrier::TObjEneMe1GiGueBarrier(TObject *parent, TObjEneMe1GiGue *owner_obj) : TObjMotion(parent) {
    BmlModelEntry *models;
    m_name = me1_gi_gue_barrier_name;
    owner = owner_obj;
    owner_id = owner->get_entity_id();
    VecCopy(&position, owner->update_and_get_pos());
    rotation.y = owner->get_rotation_y();
    timer = owner->get_barrier_duration();
    owner->set_barrier_active();
    phase = GIGUE_BARRIER_PHASE_OPEN;
    model = me1_gi_gue_barrier_barrier_resource_object->models[2].model;
    models = me1_gi_gue_barrier_barrier_resource_object->models;
    texlist = models[2].texlist;
    set_action_table(me1_gi_gue_barrier_animation_definitions);
    set_motion_list(me1_gi_gue_barrier_barrier_resource_object->motions);
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
}

TObjEneMe1GiGueBarrier::~TObjEneMe1GiGueBarrier() {
    if (owner != NULL) {
        owner->clear_barrier_active();
    }
}

void TObjEneMe1GiGueBarrier::run_task() {
    TObjEneMe1GiGue *gigue = owner;
    if (gigue == NULL) {
        queue_destruction();
        return;
    }
    VecCopy(&position, gigue->update_and_get_pos());
    rotation.y = owner->get_rotation_y();
    advance_animation();
    timer = timer - 1;
    switch (phase) {
    case GIGUE_BARRIER_PHASE_OPEN:
        if (motion_flags & MOTION_HELD) {
            phase = GIGUE_BARRIER_PHASE_HOLD;
            requested_action = 1;
            if (get_current_floor_area() == AREA_TOWER) {
                play_sound_effect(0x4003A316, reinterpret_cast<const Vec *>((u8 *)&position), 0, 0);
            } else {
                play_sound_effect(0x3A346, reinterpret_cast<const Vec *>((u8 *)&position), 0, 0);
            }
        }
        break;
    case GIGUE_BARRIER_PHASE_CLOSE:
        if (motion_flags & MOTION_HELD) {
            queue_destruction();
        }
        break;
    default:
    case GIGUE_BARRIER_PHASE_HOLD:
        if (timer <= 0 || owner->is_active_state()) {
            phase = GIGUE_BARRIER_PHASE_CLOSE;
            requested_action = 2;
        }
        break;
    }
}

void TObjEneMe1GiGueBarrier::render() {
    if (me1_gi_gue_barrier_barrier_resource_object == NULL) {
        queue_destruction();
        return;
    }
    if (get_current_floor_area() == AREA_TOWER) {
        if (classify_actor_view_detail(600.0f, 600.0f, 20.0f) == 0) {
            return;
        }
    } else if (classify_actor_view_detail(150.0f, 400.0f, 20.0f) == 0) {
        return;
    }
    if (defer_render() == 0) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        set_texture_list(texlist);
        end_effect_render();
        draw();
        pop_matrix();
    }
}

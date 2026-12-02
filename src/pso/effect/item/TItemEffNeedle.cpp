// The needle effects a weapon leaves where it hits. Built with deferred code
// generation, so its functions come out in reverse source order.
#pragma readonly_strings on
#include "pso/effect/item/TItemEffNeedle.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/item/TItemEquipBase.h"
#include "pso/math/MatrixTransforms.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/player/PrsTextureLoad.h"
#include "pso/render/model_render_state.h"
#include "pso/render/ChunkMaterialState.h"
#include "pso/render/GinjaMaterial.h"
#include "pso/system/MatrixStack.h"
#include "pso/system/vector.h"
#include <stdlib.h>
#include "pso/object/base/TObjBase.h"
#include "pso/math/AngleUnits.h"
#include "pso/object/base/EntityId.h"

const char *TItemEffNeedleBase::class_name = "TItemEffNeedleBase";
const char *TItemEffNeedle::class_name = "TItemEffNeedle";
const char *TItemEffNeedlePos::class_name = "TItemEffNeedlePos";

int TItemEffNeedleBase::update_attachment() {
    return 1;
}

TItemEffNeedleBase::~TItemEffNeedleBase() {}

TItemEffNeedle::~TItemEffNeedle() {}

TItemEffNeedleBase::TItemEffNeedleBase(TObject *parent, TItem *item) : TObject(parent) {
    m_name = class_name;
    item_id = item->get_item_id();
    rotation[1] = item->rotation.y;
    rotation[2] = 0;
    rotation[0] = 0;
    model = NULL;
    texlist = 0;
    material_color.b = 0.0f;
    material_color.g = 0.0f;
    material_color.r = 0.0f;
    material_color.a = 0.0f;
    disallow_rendering();
}

void TItemEffNeedleBase::run_task() {
    if (find_equipped_item(item_id) == NULL) {
        queue_destruction();
        disallow_rendering();
        return;
    }
    allow_rendering();
    if (update_attachment() != 0) {
        material_color.a -= 1.0f / 30.0f;
        if (material_color.a <= -1.0f) {
            queue_destruction();
        }
    }
}

void TItemEffNeedleBase::render() {
    if (!all_parents_unqueued_for_destruction() || find_equipped_item(item_id) == NULL) {
        return;
    }
    if (model != NULL) {
        saved_model_render_flags = model_render_flags;
        model_render_flags = saved_model_render_flags | 0x20;
        copy_argb(&saved_model_draw_color, &model_material_color);
        set_constant_material(&material_color);
        set_texlist(texlist);
        begin_effect_render();
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_by_node_angles(rotation, 1);
        draw_ginja_object(model);
        pop_matrix();
        end_effect_render();
        copy_argb(&model_material_color, &saved_model_draw_color);
        model_render_flags = saved_model_render_flags;
    }
}

void spawn_target_needle(TObject *parent, TItemEquipBase *weapon, u16 target_id, s32 body_index) {
    if (target_id != NO_ENTITY_ID && weapon != NULL) {
        TItemEffNeedle *needle = new TItemEffNeedle(parent, weapon, target_id, body_index);
        if (needle != NULL) {
            needle->model = weapon->second_model;
            needle->texlist = weapon->get_texlist();
        }
    }
}

void create_needle_effect(s32 item_id, ActorBodyHit *hit, Vec *velocity) {
    TItem *item = find_item_by_id(item_id);
    // The needle is given the target's body count as its body, not hit->body.
    TItemEffNeedle *needle = new TItemEffNeedle(tl_05, item, hit->target->get_entity_id(), hit->target->body_count);
    if (needle != NULL) {
        needle->model = item->get_item_model();
        needle->texlist = item->get_texlist();
        needle->rotation[0] += ANGLE_DEGREES(180);
    }
    create_timed_particle_emitter(&hit->target->bodies[hit->body].center, 384, 0, 60);
}

TItemEffNeedle::TItemEffNeedle(TObject *parent, TItem *item, u16 target_id, s32 body_index)
    : TItemEffNeedleBase(parent, item) {
    m_name = class_name;
    this->target_id = target_id;
    this->body_index = body_index;
    TObjCollidable *target = find_entity_by_id(this->target_id);
    if (target != NULL) {
        VecCopy(&position, &target->bodies[this->body_index].center);
        copy_xyz(rotation_offset, rotation);
        rotation_offset[1] -= target->rotation.y;
    }
}

int TItemEffNeedle::update_attachment() {
    TObjCollidable *target = find_entity_by_id(target_id);
    if (target == NULL) {
        queue_destruction();
        return 0;
    }
    VecCopy(&position, &target->bodies[body_index].center);
    rotation[1] = rotation_offset[1] + target->rotation.y;
    return 1;
}

void spawn_needle_wall_impact(TObject *parent, TItemEquipBase *weapon, const Vec *from, Vec *hit) {
    if (parent != NULL && from != NULL && weapon != NULL && hit != NULL) {
        Vec dir = *hit;
        subtract_vector(&dir, from);
        TItemEffNeedlePos *needle = new TItemEffNeedlePos(parent, weapon, hit, &dir);
        if (needle != NULL) {
            needle->model = weapon->second_model;
            needle->texlist = weapon->get_texlist();
        }
    }
}

void create_needle_pos_effect(s32 item_id, const Vec *pos, Vec *dir) {
    TItem *item = find_item_by_id(item_id);
    TItemEffNeedlePos *needle = new TItemEffNeedlePos(tl_05, item, pos, dir);
    if (needle != NULL) {
        needle->model = item->get_item_model();
        needle->texlist = item->get_texlist();
        needle->rotation[0] += ANGLE_DEGREES(180);
    }
    Vec at = *pos;
    create_timed_particle_emitter(&at, 384, 0, 60);
}

TItemEffNeedlePos::TItemEffNeedlePos(TObject *parent, TItem *item, const Vec *pos, Vec *dir)
    : TItemEffNeedleBase(parent, item) {
    m_name = class_name;
    VecCopy(&position, pos);
    position.x = __fmadds(1.0f / 32768.0f, rand(), position.x);
    position.y = __fmadds(1.0f / 32768.0f, rand(), position.y);
    position.z = __fmadds(1.0f / 32768.0f, rand(), position.z);
    rotation[1] = RADIANS_TO_ANGLE * atan2_float(dir->x, dir->z);
    if (0.0f != dir->y) {
        rotation[0] = RADIANS_TO_ANGLE * atan2_float(dir->y, newton_sqrtf(dir->x * dir->x + dir->z * dir->z));
        rotation[2] = 0;
    } else {
        rotation[2] = 0;
        rotation[0] = 0;
    }
}

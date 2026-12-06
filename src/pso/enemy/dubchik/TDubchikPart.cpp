#include "types.h"
#include "pso/enemy/dubchik/TDubchikPart.h"
#include "pso/enemy/dubchik/TObjEneDubchik.h"
#include "pso/system/BmlResource.h"
#include "pso/effect/enemy/TeneFakeTecThunderEff.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/vector.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/map/CsnQuery.h"
#include "pso/render/NinjaUtil.h"
#include "pso/render/model_render_state.h"
#include <ginja/TextureState.h>
#include "pso/object/base/TObjBase.h"

// The model node of each of the three parts in the dubchik's model.
static const s32 part_model_nodes[3] = { 20, 43, 23 };

TDubchikPart::TDubchikPart(s32 index, TObjEneDubchik *parent, NJS_TEXLIST *texlist, Vec *offset)
    : TObjCollidable(tl_06) {
    Vec v;
    Vec out;
    CsnHit *hit;
    s32 node;
    part_index = index;
    parent_id = parent->get_entity_id();
    state = DUBCHIK_PART_STATE_SLIDE;
    node = part_model_nodes[index];
    part_texlist = texlist;
    part_model = find_model_node(dubchik_resource->models[1].model, node);
    target = &parent->part_offsets[index];
    VecCopy(&pos, VecCopy(&origin, offset));
    floor_y = 3.0f + parent->position.y;
    push_matrix_from(&identity_matrix);
    v.x = v.y = 0.0f;
    v.z = -2.0f;
    rotate_matrix_y(0, parent->rotation.y + ((index - 1) << 13));
    rotate_vector_by_matrix(0, &v, &velocity);
    v.z = range = 30.0f;
    rotate_vector_by_matrix(0, &v, &out);
    vec3_add_to(&out, &pos);
    hit = csnLookAt(&pos, &out);
    if (hit != NULL) {
        range = (10.0f > vec_xz_distance(&pos, &hit->contact->point) - 5.0f)
                    ? 10.0f
                    : vec_xz_distance(&pos, &hit->contact->point) - 5.0f;
    }
    pop_matrix();
    velocity.y = 0.0f;
    thunder_effect = new TeneFakeTecThunderEff(this, target, &pos, 16);
    if (thunder_effect != NULL) {
        thunder_effect->clear_counter();
    }
}

TDubchikPart::~TDubchikPart() {
    if (thunder_effect != NULL) {
        thunder_effect->queue_destruction();
        thunder_effect = NULL;
    }
}

void TDubchikPart::run_task() {
    f32 t;
    f32 step;
    f32 dist_sq;
    switch (state) {
    case DUBCHIK_PART_STATE_SLIDE: {
        Vec v = pos;
        v.x += velocity.x;
        v.z += velocity.z;
        v.y += 5.0f;
        if (project_actor_to_ground(this, &v, 0) == 1) {
            pos.x = v.x;
            pos.z = v.z;
            if (pos.y < v.y) {
                pos.y = v.y;
                velocity.y = 0.6f * fabs_float(velocity.y);
            }
            if ((v.y - floor_y) > 2.0f) {
                state = DUBCHIK_PART_STATE_FALL;
            } else {
                floor_y = v.y;
            }
        }
        if (xz_distance_squared(&pos, &origin) >= range * range) {
            state = DUBCHIK_PART_STATE_FALL;
        }
    }
    case DUBCHIK_PART_STATE_FALL:
        pos.y += velocity.y;
        velocity.y += -0.10888889f;
        if (pos.y < floor_y) {
            pos.y = floor_y;
            velocity.y = 0.0f;
        }
        break;
    case DUBCHIK_PART_STATE_HOMING:
        VecCopy(&velocity, target);
        subtract_vector(&velocity, &pos);
        dist_sq = velocity.x * velocity.x + velocity.z * velocity.z;
        if (dist_sq > 25.0f) {
            t = 0.8f / newton_sqrtf(dist_sq);
            pos.x = __fmadds(velocity.x, t, pos.x);
            pos.z = __fmadds(velocity.z, t, pos.z);
        } else if (fabs_float(velocity.y) > 5.0f) {
            if (velocity.y > 0.0f) {
                step = 0.8f;
            } else {
                step = -0.8f;
            }
            pos.y += step;
        } else {
            state = DUBCHIK_PART_STATE_SETTLED;
        }
        break;
    case DUBCHIK_PART_STATE_SETTLED:
        VecCopy(&pos, target);
        break;
    }
}

void TDubchikPart::render() {
    set_texture_list(dubchik_texlist);
    set_texture_list(part_texlist);
    push_matrix();
    post_translate_matrix(&pos.x);
    rotate_matrix_y(0, rot_y);
    scale_matrix(0, 1.3f, 1.3f, 1.3f);
    model_render_flags &= 0xFFFFFBFF;
    draw_chunk_object(part_model);
    pop_matrix();
}

s32 TDubchikPart::get_action_priority() {
    if (state == DUBCHIK_PART_STATE_SETTLED) {
        return 1;
    }
    return 0;
}

void TDubchikPart::cancel_action() {
    if (get_action_priority() != 1) {
        if (thunder_effect != NULL) {
            thunder_effect->set_cancel_flag();
        }
        state = DUBCHIK_PART_STATE_HOMING;
    }
}

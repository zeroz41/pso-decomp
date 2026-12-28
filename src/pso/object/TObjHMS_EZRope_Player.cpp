#include "pso/system/memory.h"
#include <ginja/ChunkMaterialState.h>
#include "types.h"
#include "pso/render/TFadeBase.h"
#include "pso/system/vector.h"
#include "pso/object/TObjEZRopeBase.h"
#include "pso/object/TObjHMS_EZRope_Player.h"
#include "pso/player/TObjPlayer.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjAction.h"
#include <ginja/MatrixOps.h>
#include <ginja/ProjectedStripDraw.h>
#include <ginja/GinjaDrawUtil.h>
#include <ginja/MatrixVector.h>
#include <ginja/MatrixTransforms.h>
#include "pso/system/task/TObject.h"
#include "pso/object/TObjEZBoneRotPlayer.h"
#include <math.h>
#include <ginja/MatrixStack.h>
#include "pso/render/model_render_state.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/system/GameUtil.h"
#include "AngleUnits.h"
#include <ginja/DebugFont.h>

const char *ez_rope_base_name = "TObjEZRopeBase";
const char *TObjHMS_EZRope_Player::class_name = "TObjHMS_EZRope_Player";

// The colour the debug spheres of the colliders are drawn with.
NJS_ARGB ezrope_chunk_material_color_table = { 0.5f, 1.0f, 1.0f, 0.5f };
// inferred: the zeroed end and collider each new rope starts from.
TObjEZRopeEnd ezrope_default_end = { 0, { 0.0f, 0.0f, 0.0f } };
TObjEZRopeCollider ezrope_default_collider = { 0.0f, { 0.0f, 0.0f, 0.0f } };
Vec ez_bone_rot_player_chain_gravity = { 0.0f, -0.75f, 0.0f };

MtxP TObjMotion::get_joint_matrix(s32 joint) {
    return (MtxP)(this->joint_matrices[joint]);
}

TObjEZRopeBase::TObjEZRopeBase(TObject *parent) : TObject(parent) {
    m_name = ez_rope_base_name;
    segment_count = 0;
    segments = 0;
    ends = 0;
    colliders = 0;
    points = 0;
}

TObjEZRopeBase::~TObjEZRopeBase() {
    if (points != nullptr) {
        safe_free(points);
        points = nullptr;
    }
}

void TObjEZRopeBase::init_ropes(TObjEZRopeSegment *segment_list, TObjEZRopeEnd *end_list,
                                TObjEZRopeCollider *collider_list) {
    s32 total = 0;
    TObjEZRopeSegment *s;
    TObjEZRopeEnd *p;
    Vec *out;
    s32 n;
    segments = segment_list;
    ends = end_list;
    colliders = collider_list;
    segment_count = 0;
    for (s = segment_list; s->count >= 2; s++) {
        total += s->count;
        segment_count++;
    }
    points = (Vec *)alloc(total * sizeof(Vec));
    s = segments;
    p = ends;
    out = points;
    for (; s->count >= 2; s++, p++) {
        Vec v = p->pos;
        for (n = s->count; n > 0; n--, out++) {
            VecCopy(out, &v);
            vec3_add_to(&v, &s->step);
        }
    }
}

void TObjEZRopeBase::update_ropes(Vec *gravity) {
    TObjEZRopeSegment *seg;
    TObjEZRopeEnd *end;
    Vec *p;
    s32 n;
    f32 zero = 0.0f;
    f32 len;
    seg = segments;
    end = ends;
    p = points;
    while (seg->count >= 2) {
        len = vector_length(&seg->step);
        VecCopy(p, &end->pos);
        p++;
        n = seg->count - 1;
        while (n > 0) {
            vec3_add_to(p, gravity);
            subtract_vector(p, p - 1);
            if (zero == vector_length(p)) {
                p->x = zero;
                p->y = -1.0f;
                p->z = zero;
            } else {
                normalize_vector(p);
            }
            p->x *= len;
            p->y *= len;
            p->z *= len;
            vec3_add_to(p, p - 1);
            if (colliders != NULL) {
                resolve_collisions(p, len);
            }
            n--;
            p++;
        }
        seg++;
        end++;
    }
}

void TObjEZRopeBase::resolve_collisions(Vec *p, f32 len) {
    Vec v = *p;
    Vec hit;
    s32 iter;
    TObjEZRopeCollider *c;
    f32 push;
    f32 d;
    f32 best;
    f32 reach;

    iter = 16;
    while (1) {
        best = 0.0f;
        for (c = colliders; c->radius >= 0.0f; c++) {
            reach = 0.5f * len + c->radius;
            d = xyz_distance(&v, &c->center);
            if (d < reach && reach - d > best) {
                best = reach - d;
                push = reach;
                VecCopy(&hit, &c->center);
            }
        }
        if (iter <= 0 || best == 0.0f) {
            VecCopy(p, &v);
            return;
        }
        subtract_vector(&v, &hit);
        if (vector_length(&v) == 0.0f) {
            v.x = 0.0f;
            v.y = -1.0f;
            v.z = 0.0f;
        } else {
            normalize_vector(&v);
        }
        v.x *= push;
        v.y *= push;
        v.z *= push;
        vec3_add_to(&v, &hit);
        subtract_vector(&v, p - 1);
        if (vector_length(&v) == 0.0f) {
            v.x = 0.0f;
            v.y = -1.0f;
            v.z = 0.0f;
        } else {
            normalize_vector(&v);
        }
        v.x *= len;
        v.y *= len;
        v.z *= len;
        vec3_add_to(&v, p - 1);
        iter--;
    }
}

void TObjHMS_EZRope_Player::draw_rope() {
    Vec d;
    TObjEZRopeSegment *rec;
    TObjEZRopeEnd *ang;
    Vec *pt;
    s32 n;
    s32 yaw;
    TObjEZRopeCollider *b;
    if (segment_count == 0 || segments == NULL || ends == NULL || points == NULL) {
        return;
    }
    rec = segments;
    ang = ends;
    pt = points;
    for (; rec->count >= 2; rec++, ang++) {
        for (n = rec->count - 1; n > 0; n--, pt++) {
            push_matrix();
            translate_matrix_vec3(0, pt);
            VecCopy(&d, &pt[1]);
            subtract_vector(&d, pt);
            if (vector_length(&d) == 0.0f) {
                d.x = 0.0f;
                d.y = -1.0f;
                d.z = 0.0f;
            } else {
                normalize_vector(&d);
            }
            yaw = 0;
            if (fabs_float(d.x) + fabs_float(d.z) != 0.0f) {
                yaw = (s32)(RADIANS_TO_ANGLE * atan2_float(-d.x, -d.z));
                rotate_matrix_y(0, yaw);
            }
            rotate_matrix_x(0, (s32)(RADIANS_TO_ANGLE * acosf(-d.y)));
            rotate_matrix_y(0, ang->twist - yaw);
            if (n == 1) {
                if (rec->tip_model != NULL) {
                    draw_chunk_object(rec->tip_model);
                }
            } else if (rec->body_model != NULL) {
                draw_chunk_object(rec->body_model);
            }
            pop_matrix();
        }
        pt++;
    }
    if (colliders != NULL) {
        saved_model_render_flags = model_render_flags;
        saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
        saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
        model_render_flags |= 0x10;
        set_chunk_material_override_pair(0, NJD_FST_UA);
        set_constant_material(&ezrope_chunk_material_color_table);
        for (b = colliders; b->radius >= 0.0f; b++) {
            f32 s;
            push_matrix();
            translate_matrix_vec3(0, &b->center);
            s = 0.2f * b->radius;
            scale_matrix(0, s, s, s);
            draw_chunk_object(&debug_chunk_b_object);
            pop_matrix();
        }
        chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
        chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
        model_render_flags = saved_model_render_flags;
    }
}

TObjHMS_EZRope_Player *TObjHMS_EZRope_Player::create_hairmove(TObjPlayer *player, TObjHMSRopeSpec *rope_spec,
                                                              TObjHMSColliderSpec *collider_spec) {
    return new TObjHMS_EZRope_Player(player, rope_spec, collider_spec);
}

TObjHMS_EZRope_Player::TObjHMS_EZRope_Player(TObjMotion *parent, TObjHMSRopeSpec *ropes, TObjHMSColliderSpec *colliders)
    : TObjEZRopeBase(parent) {
    s32 rope_count = 0;
    s32 collider_count = 0;
    TObjHMSColliderSpec *collider;
    TObjHMSRopeSpec *rope;
    m_name = class_name;
    owner = parent;
    rope_specs = ropes;
    collider_specs = colliders;
    for (rope = rope_specs; rope->bone >= 0; rope++, rope_count++) {
    }
    if (collider_specs != NULL) {
        for (collider = collider_specs; collider->bone >= 0; collider++, collider_count++) {
        }
    }
    segment_buffer = (TObjEZRopeSegment *)alloc((rope_count + 1) * sizeof(TObjEZRopeSegment));
    end_buffer = (TObjEZRopeEnd *)alloc(rope_count * sizeof(TObjEZRopeEnd));
    if (collider_count == 0) {
        collider_buffer = NULL;
    } else {
        collider_buffer = (TObjEZRopeCollider *)alloc((collider_count + 1) * sizeof(TObjEZRopeCollider));
    }
    {
        TObjHMSRopeSpec *spec;
        TObjEZRopeSegment *segment = segment_buffer;
        TObjEZRopeEnd *end;
        spec = rope_specs;
        end = end_buffer;
        for (; spec->bone >= 0; spec++, segment++, end++) {
            *segment = *spec->segment;
            *end = ezrope_default_end;
        }
        segment->count = -1;
    }
    if (collider_buffer != NULL) {
        TObjHMSColliderSpec *spec = collider_specs;
        TObjEZRopeCollider *dst = collider_buffer;
        for (; spec->bone >= 0; spec++, dst++) {
            *dst = ezrope_default_collider;
        }
        *dst = ezrope_default_collider;
    }
    init_ropes(segment_buffer, end_buffer, collider_buffer);
}

TObjHMS_EZRope_Player::~TObjHMS_EZRope_Player() {
    if (segment_buffer != NULL) {
        safe_free(segment_buffer);
        segment_buffer = NULL;
    }
    if (end_buffer != NULL) {
        safe_free(end_buffer);
        end_buffer = NULL;
    }
    if (collider_buffer != NULL) {
        safe_free(collider_buffer);
        collider_buffer = NULL;
    }
}

void TObjHMS_EZRope_Player::run_task() {
    TObjHMSColliderSpec *rs;
    TObjEZRopeCollider *rd;
    TObjHMSRopeSpec *ps;
    TObjEZRopeEnd *pd;
    if (collider_buffer != NULL) {
        push_matrix();
        invert_matrix_in_place(0);
        rs = collider_specs;
        rd = collider_buffer;
        while (rs->bone >= 0) {
            rd->radius = rs->radius;
            push_matrix();
            concat_matrix(NULL, owner->get_joint_matrix(rs->bone));
            matrix_mult_vec(NULL, &rs->center, &rd->center);
            pop_matrix();
            rs++;
            rd++;
        }
        pop_matrix();
    }
    push_matrix();
    invert_matrix_in_place(0);
    ps = rope_specs;
    pd = end_buffer;
    while (ps->bone >= 0) {
        pd->twist = owner->rotation.y + ps->twist_offset;
        push_matrix();
        concat_matrix(NULL, owner->get_joint_matrix(ps->bone));
        matrix_mult_vec(NULL, &ps->pos, &pd->pos);
        pop_matrix();
        ps++;
        pd++;
    }
    pop_matrix();
    update_ropes(&ez_bone_rot_player_chain_gravity);
}

void TObjHMS_EZRope_Player::render() {
    draw_rope();
}

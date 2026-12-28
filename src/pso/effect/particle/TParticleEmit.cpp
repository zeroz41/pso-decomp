#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/effect/particle/ParticleDefinition.h"
#include "pso/effect/sprite/TQuadSprite.h"
#include "pso/system/GameUtil.h"
#include "pso/render/render_util.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/camera/CameraHelpers.h"
#include "pso/object/TTecLight.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/vector.h"
#include "pso/effect/particle/TParticleSpairal.h"
#include "pso/effect/particle/TParticleVacuum.h"
#include "pso/effect/particle/TParticleBehaiv.h"
#include "pso/effect/particle/TParticleEmit.h"

#include "types.h"
#include <stdlib.h>

#include "pso/effect/TEffIndirectFrameSet.h"
#include "pso/render/CameraCapture.h"
#include "pso/system/task/TObject.h"
#include "pso/camera/TCameraCtrl.h"

#include "pso/network/TLobby.h"
#include "pso/object/key/TOKeyMachine01.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/ModelDrawContext.h>
#include <ginja/MatrixReflect.h>
#include <ginja/DebugFont.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixVector.h>
#include "pso/render/model_render_state.h"
#include "AngleUnits.h"
#include "pso/system/scene/OfflineGameScene.h"

static const Vec ballistic_camera_yaw_axis = { 0.0f, 0.0f, -1.0f };
static const Vec ballistic_camera_pitch_axis = { 0.0f, 0.0f, -1.0f };
static const Vec ballistic_facing_axis = { 0.0f, 0.0f, 1.0f };
static const Angle3 ballistic_zero_angles = { 0, 0, 0 };

TParticleEmit::TParticleEmit(ParticleParam *entry, Vec *position, TObject *parent) : TParticleBehaiv(entry, parent) {
    ParticleParam *src = entry;
    Vec *at = position;
    s32 life;
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
    sprite.pos.x = __fmadds(src->spawn_spread.x, __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), at->x);
    sprite.pos.z = __fmadds(src->spawn_spread.z, __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), at->z);
    if (src->flags & 2) {
        sprite.pos.y = at->y + src->spawn_spread.y;
    } else {
        sprite.pos.y = __fmadds(src->spawn_spread.y, __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), at->y);
    }
    origin.x = at->x;
    origin.z = at->z;
    if (src->flags & 2) {
        origin.y = at->y;
    } else {
        origin.y = at->y;
    }
    size_x = __fmadds(src->size_range, (1.0f / 32768.0f) * (f32)rand(), src->size_min);
    size_y = size_x;
    life = (s32)__fmadds((f32)src->life_range, (1.0f / 32768.0f) * (f32)rand(), (f32)src->life_min);
    if (src->flags & 1) {
        age_rate = 1.0f / (f32)particle_sprites[sprite_index]->definition->uv_count;
    } else {
        age_rate = 1.0f / (f32)life;
    }
    step.x = __fmadds(src->speed_range, (1.0f / 32768.0f) * (f32)rand(), src->speed_min);
    step.y = __fmadds(src->rise_range, (1.0f / 32768.0f) * (f32)rand(), src->rise_min);
    step.z = 0.0f;
    rotate_vec_xz(&step, &step, (s32)(DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand()))));
    if (src->gravity == 0.0f && src->rise_min == 0.0f && src->speed_min == 0.0f) {
        sprite.angle = 0;
        speed = 0.0f;
    } else {
        sprite.angle = (s16)(DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand())));
        speed = __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f);
    }
    if (flags & PARTICLE_FLAG_REFRACTION) {
        request_indirect_effect(0x1F);
    }
}

TParticleEmit::TParticleEmit(ParticleParam *entry, Vec *position, Angle3 *direction, TObject *parent,
                             u16 particle_flags, u16 target)
    : TParticleBehaiv(entry, parent) {
    s32 life;
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
    flags = particle_flags;
    if (flags & 0x80) {
        sprite.type = QUAD_SPRITE_SCREEN_SPACE;
    }
    target_id = target;
    rot_x = direction->x;
    rot_y = direction->y;
    rot_z = direction->z;
    sprite.pos.x = __fmadds(entry->spawn_spread.x, __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), position->x);
    sprite.pos.z = __fmadds(entry->spawn_spread.z, __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), position->z);
    if (entry->flags & 2) {
        sprite.pos.y = position->y + entry->spawn_spread.y;
    } else {
        sprite.pos.y = __fmadds(entry->spawn_spread.y, __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), position->y);
    }
    origin.x = position->x;
    origin.z = position->z;
    if (entry->flags & 2) {
        origin.y = position->y;
    } else {
        origin.y = position->y;
    }
    size_x = __fmadds(entry->size_range, (1.0f / 32768.0f) * (f32)rand(), entry->size_min);
    size_y = size_x;
    life = (s32)__fmadds((f32)entry->life_range, (1.0f / 32768.0f) * (f32)rand(), (f32)entry->life_min);
    if (entry->flags & 1) {
        age_rate = 1.0f / (f32)particle_sprites[sprite_index]->definition->uv_count;
    } else {
        age_rate = 1.0f / (f32)life;
    }
    step.x = __fmadds(entry->speed_range, (1.0f / 32768.0f) * (f32)rand(), entry->speed_min);
    step.y = __fmadds(entry->rise_range, (1.0f / 32768.0f) * (f32)rand(), entry->rise_min);
    step.z = 0.0f;
    rotate_vec_xz(&step, &step, (s32)(DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand()))));
    if (entry->gravity == 0.0f && entry->rise_min == 0.0f && entry->speed_min == 0.0f) {
        sprite.angle = 0;
        speed = 0.0f;
    } else {
        sprite.angle = (s16)(DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand())));
        speed = __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f);
    }
    if (flags & PARTICLE_FLAG_REFRACTION) {
        request_indirect_effect(0x1F);
    }
}

TParticleEmit::~TParticleEmit() {}

void TParticleEmit::render() {
    u16 draw_flags;
    int id;
    if (!all_parents_unqueued_for_destruction()) {
        return;
    }
    if (param->flags & 4) {
        Vec end;
        Vec start;
        NJS_POINT2 start_screen;
        NJS_POINT2 end_screen;
        f32 len;
        if (flags & 0x10) {
            start.x = sprite.pos.x + sprite.offset.x;
            start.y = sprite.pos.y + sprite.offset.y;
            start.z = sprite.pos.z + sprite.offset.z;
        } else {
            VecCopy(&start, &sprite.pos);
        }
        end.x = start.x + velocity.x;
        end.y = start.y + velocity.y;
        end.z = start.z + velocity.z;
        len = vector_length(&velocity);
        project_world_to_screen(NULL, &start, &start_screen.x);
        project_world_to_screen(NULL, &end, &end_screen.x);
        end_screen.x -= start_screen.x;
        end_screen.y -= start_screen.y;
        sprite.angle = RADIANS_TO_ANGLE * atan2_float(end_screen.y, end_screen.x);
        sprite.scale_x = param->tilt * len;
        sprite.scale_y = param->ballistic_streak_height * len;
    } else if (param->flags & 0x40) {
        Vec yaw_axis = ballistic_camera_yaw_axis;
        Vec pitch_axis = ballistic_camera_pitch_axis;
        Vec facing = ballistic_facing_axis;
        f32 yaw_dot;
        f32 pitch_dot;
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, rot_y);
        rotate_vector_by_current_matrix(&facing, &facing);
        pop_matrix();
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, camera_ctrl_instance->yaw);
        rotate_vector_by_current_matrix(&yaw_axis, &yaw_axis);
        pop_matrix();
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, camera_ctrl_instance->pitch);
        rotate_vector_by_current_matrix(&pitch_axis, &pitch_axis);
        pop_matrix();
        yaw_dot = vec3_dot(&facing, &yaw_axis);
        pitch_dot = vec3_dot(&facing, &pitch_axis);
        if (pitch_dot < 0.0f) {
            pitch_dot *= -1.0f;
        }
        if (yaw_dot < 0.0f) {
            yaw_dot *= -1.0f;
        }
        draw_flags = flags;
        if (draw_flags & 8) {
            sprite.scale_x = size_x;
            sprite.scale_y = size_y * pitch_dot;
        } else if (draw_flags & 4) {
            sprite.scale_x = size_x * yaw_dot;
            sprite.scale_y = size_y;
        } else {
            sprite.scale_x = size_x * yaw_dot;
            sprite.scale_y = size_y * pitch_dot;
        }
    } else {
        sprite.scale_x = size_x;
        sprite.scale_y = size_y;
    }
    sprite.scale_x *= scale_x;
    sprite.scale_y *= scale_y;
    draw_flags = flags;
    if (draw_flags & 0x200) {
        Vec at;
        if (is_split_screen() && (flags & 0x400)) {
            return;
        }
        if (texlist == NULL) {
            return;
        }
        if (model == NULL) {
            return;
        }
        at.x = sprite.pos.x + sprite.offset.x;
        at.y = sprite.pos.y + sprite.offset.y;
        at.z = sprite.pos.z + sprite.offset.z;
        Angle3 angles = ballistic_zero_angles;
        direction_to_rotation_xz(&velocity, &angles.x, &angles.z);
        push_matrix();
        post_translate_matrix(&at.x);
        scale_matrix(0, sprite.scale_x, sprite.scale_x, sprite.scale_x);
        rotate_matrix_z(0, angles.z);
        rotate_matrix_x(0, angles.x);
        if (flags & 0x1000) {
            if (camera_ctrl_instance != NULL) {
                rotate_matrix_y(0, camera_ctrl_instance->yaw);
            }
        } else {
            rotate_matrix_y(0, angles.y);
            rotate_matrix_y(0, sprite.angle);
        }
        if (flags & 0x400) {
            load_projected_texture_matrix(1.33f);
        }
        begin_effect_render();
        if (flags & 0x400) {
            setup_particle_tev(0);
        } else {
            s32 render_flags = model_render_flags;
            saved_model_render_flags = render_flags;
            model_render_flags = render_flags | 0x8021;
            if (is_particle_sprite_additive(render_flags)) {
                apply_particle_model_fade_color(1);
            } else {
                apply_particle_model_fade_color(0);
            }
        }
        set_texture_list(texlist);
        set_draw_list_mask(3);
        if (motion != NULL) {
            draw_ginja_model_with_motion(model, motion, motion_frame);
        } else {
            draw_ginja_object(model);
        }
        if (flags & 0x400) {
            reset_particle_tev();
        } else {
            model_render_flags = saved_model_render_flags;
        }
        restore_draw_list_mask();
        end_effect_render();
        pop_matrix();
    } else if (draw_flags & PARTICLE_FLAG_REFRACTION) {
        draw_particle_refraction_quad();
    } else if (draw_flags & 0x800) {
        if (param->flags & 0x20) {
            id = sprite_index + 0x36;
        } else {
            id = sprite_index;
        }
        set_depth_buffer_settings_2();
        draw_sprite_quad(id);
        restore_saved_depth_alpha_state();
    } else if (param->flags & 0x20) {
        id = sprite_index + 0x36;
        particle_sprites[id]->append_node_to_tail(&sprite);
    } else {
        particle_sprites[sprite_index]->append_node_to_tail(&sprite);
    }
}

void TParticleEmit::run_task() {
    NJS_COLOR col;
    Vec toward_camera;
    ParticleParam *p;
    f32 t[2]; // [0] age this sprite.uv_index, [1] fade alpha
    f32 fade_in;
    f32 fade_out;
    f32 ch[3];
    f32 tilt;
    s32 frames;

    if (param->flags & 8) {
        if (age >= 0.5f) {
            approach_camera_vector(&sprite.pos, &origin, fabs_float(step.y));
        } else {
            vec3_add_to(&sprite.pos, &step);
            VecCopy(&velocity, &step);
        }
    } else {
        if (flags & 2) {
            push_matrix_from(&identity_matrix);
            rotate_matrix_x(0, rot_x);
            rotate_matrix_y(0, rot_y);
            rotate_matrix_z(0, rot_z);
            rotate_vector_by_current_matrix(&step, &velocity);
            pop_matrix();
        } else if (rot_x == 0 && rot_y == 0 && rot_z == 0) {
            VecCopy(&velocity, &step);
        } else {
            push_matrix_from(&identity_matrix);
            rotate_matrix_z(0, rot_z);
            rotate_matrix_x(0, rot_x);
            rotate_matrix_y(0, rot_y);
            rotate_vector_by_current_matrix(&step, &velocity);
            pop_matrix();
        }
        vec3_add_to(&sprite.pos, &velocity);
    }
    p = param;
    if ((p->flags & 2) && origin.y > sprite.pos.y) {
        step.y = p->bounce * __fmadds(p->rise_range, (1.0f / 32768.0f) * rand(), p->rise_min);
    }
    step.x *= param->speed_decay;
    step.z *= param->speed_decay;
    step.y += param->gravity;
    size_x *= param->scale_decay;
    size_y *= param->scale_decay;
    age += age_rate;
    p = param;
    t[0] = age;
    fade_in = 1.0f;
    fade_out = 1.0f;
    if (p->fade_in_end > t[0]) {
        fade_in = t[0] * fade_in_scale;
    }
    if (1.0f - t[0] < p->fade_out_start) {
        fade_out = (1.0f - t[0]) * fade_out_scale;
    }
    if (fade_in < fade_out) {
        t[1] = fade_in;
    } else {
        t[1] = fade_out;
    }
    if (particle_sprites[sprite_index]->definition->flags & 1) {
        if (flags & 0x100) {
            ch[0] = FADE_PARTICLE_CHANNEL(__fmadds(p->color_rate[0], t[0], tint.r), t[1]);
            ch[1] = FADE_PARTICLE_CHANNEL(__fmadds(p->color_rate[1], t[0], tint.g), t[1]);
            ch[2] = FADE_PARTICLE_CHANNEL(__fmadds(p->color_rate[2], t[0], tint.b), t[1]);
        } else {
            ch[0] = FADE_PARTICLE_CHANNEL(__fmadds(p->color_rate[0], t[0], p->color_base[0]), t[1]);
            ch[1] = FADE_PARTICLE_CHANNEL(__fmadds(p->color_rate[1], t[0], p->color_base[1]), t[1]);
            ch[2] = FADE_PARTICLE_CHANNEL(__fmadds(p->color_rate[2], t[0], p->color_base[2]), t[1]);
        }
        t[1] = 1.0f;
    } else {
        if (flags & 0x100) {
            ch[0] = __fmadds(p->color_rate[0], t[0], tint.r);
            ch[0] = CLAMP_PARTICLE_CHANNEL(ch[0]);
            ch[1] = __fmadds(p->color_rate[1], t[0], tint.g);
            ch[1] = CLAMP_PARTICLE_CHANNEL(ch[1]);
            ch[2] = __fmadds(p->color_rate[2], t[0], tint.b);
            ch[2] = CLAMP_PARTICLE_CHANNEL(ch[2]);
        } else {
            ch[0] = __fmadds(p->color_rate[0], t[0], p->color_base[0]);
            ch[0] = CLAMP_PARTICLE_CHANNEL(ch[0]);
            ch[1] = __fmadds(p->color_rate[1], t[0], p->color_base[1]);
            ch[1] = CLAMP_PARTICLE_CHANNEL(ch[1]);
            ch[2] = __fmadds(p->color_rate[2], t[0], p->color_base[2]);
            ch[2] = CLAMP_PARTICLE_CHANNEL(ch[2]);
        }
    }
    col.argb.a = 254.0f * t[1];
    col.argb.r = 254.0f * ch[0];
    col.argb.g = 254.0f * ch[1];
    col.argb.b = 254.0f * ch[2];
    sprite.color = col.color;
    p = param;
    if (p->gravity == 0.0f && p->rise_min == 0.0f && p->speed_min == 0.0f) {
        sprite.angle += (s32)(DEGREES_TO_ANGLE * p->bounce);
    } else if (!(p->flags & 4)) {
        tilt = step.y * (p->tilt * step.x);
        if (fabs_float(tilt) > 20.0f) {
            tilt = 20.0f;
        }
        if (speed < 0.0f) {
            sprite.angle += (s32)(DEGREES_TO_ANGLE * tilt);
        } else {
            sprite.angle -= (s32)(DEGREES_TO_ANGLE * tilt);
        }
    }
    frames = particle_sprites[sprite_index]->definition->uv_count;
    if (param->flags & 0x10) {
        sprite.uv_index = age * (frames - 1);
    } else {
        sprite.uv_index++;
        if (frames <= sprite.uv_index) {
            sprite.uv_index = 0;
        }
    }
    if (flags & 0x10) {
        TObjColli *target_obj = find_entity_by_id(target_id);
        if (target_obj == NULL) {
            queue_destruction();
            return;
        }
        Vec *center = target_obj->get_center();
        if (center != NULL) {
            if (flags & 0x20) {
                offset_point_toward_camera(center, &toward_camera, 8.0f);
                sprite.offset.x = toward_camera.x - origin.x;
                sprite.offset.y = toward_camera.y - origin.y;
                sprite.offset.z = toward_camera.z - origin.z;
            } else {
                sprite.offset.x = center->x - origin.x;
                sprite.offset.y = center->y - origin.y;
                sprite.offset.z = center->z - origin.z;
            }
        }
    }
    motion_frame += motion_speed;
    if (motion != NULL && (motion->nbFrame - 1) <= motion_frame) {
        motion_frame = motion->nbFrame - 1;
    }
    retire_ballistic_particle_if_done();
}

void TParticleEmit::retire_ballistic_particle_if_done() {
    Vec offset;
    if (param->flags & 8) {
        offset.x = sprite.pos.x - origin.x;
        offset.y = sprite.pos.y - origin.y;
        offset.z = sprite.pos.z - origin.z;
        if (vec_squared_length(&offset) == 0.0f) {
            queue_destruction();
            return;
        }
    }
    if (age >= 1.0f) {
        queue_destruction();
    }
}

TParticleBehaiv *create_random_spread(ParticleParam *param, Vec *pos, TObject *parent) {
    return new TParticleEmit(param, pos, parent);
}

TParticleBehaiv *create_ballistic_particle(ParticleParam *entry, Vec *position, Angle3 *direction, TObject *parent,
                                           u16 flags, u16 target_id) {
    return new TParticleEmit(entry, position, direction, parent, flags, target_id);
}

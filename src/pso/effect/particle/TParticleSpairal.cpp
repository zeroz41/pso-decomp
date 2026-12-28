#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/effect/particle/ParticleDefinition.h"
#include "pso/effect/sprite/TQuadSprite.h"
#include "pso/render/render_util.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/ModelDrawContext.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/AngleLookup.h>
#include <ginja/MatrixStack.h>
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/vector.h"
#include "pso/effect/particle/TParticleEmit.h"
#include "pso/effect/particle/TParticleVacuum.h"
#include "pso/effect/particle/TParticleBehaiv.h"
#include "pso/effect/particle/TParticleSpairal.h"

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
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixVector.h>
#include "pso/render/model_render_state.h"
#include "AngleUnits.h"
#include "pso/system/scene/OfflineGameScene.h"

TParticleSpairal::TParticleSpairal(ParticleParam *entry, Vec *position, Angle3 *direction, TObject *parent)
    : TParticleBehaiv(entry, parent) {
    ParticleParam *src = entry;
    Vec *at = position;
    Angle3 *dir = direction;
    s32 life;
    rot_x = dir->x;
    rot_y = dir->y;
    rot_z = dir->z;
    orbit_center_x = __fmadds(2.0f * src->spawn_spread.x, __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), at->x);
    orbit_center_z = __fmadds(2.0f * src->spawn_spread.z, __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), at->z);
    sprite.pos.y = __fmadds(2.0f * src->spawn_spread.y, __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), at->y);
    origin.x = at->x;
    origin.z = at->z;
    origin.y = sprite.pos.y;
    size_x = __fmadds(src->size_range, (1.0f / 32768.0f) * (f32)rand(), src->size_min);
    size_y = size_x;
    life = (s32)__fmadds((f32)src->life_range, (1.0f / 32768.0f) * (f32)rand(), (f32)src->life_min);
    if (src->flags & 1) {
        age_rate = 1.0f / (f32)particle_sprites[sprite_index]->definition->uv_count;
    } else {
        age_rate = 1.0f / (f32)life;
    }
    step.x = __fmadds(src->orbit.angular_speed_range, (1.0f / 32768.0f) * (f32)rand(), src->speed_min);
    step.y = __fmadds(src->orbit_rise_range, (1.0f / 32768.0f) * (f32)rand(), src->rise_min);
    orbit_angle = (s32)(DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand())));
    orbit_radius = __fmadds(src->orbit_radius_range, (1.0f / 32768.0f) * (f32)rand(), src->orbit_radius_min);
    pulse_angle = (s32)(DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand())));
    sprite.angle = orbit_angle;
    speed = __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f);
    orbit_height = 0.0f;
    if (flags & PARTICLE_FLAG_REFRACTION) {
        request_indirect_effect(0x1F);
    }
}

TParticleSpairal::TParticleSpairal(ParticleParam *entry, Vec *position, Angle3 *direction, TObject *parent,
                                   u16 particle_flags, u16 target)
    : TParticleBehaiv(entry, parent) {
    s32 life;
    rot_x = direction->x;
    rot_y = direction->y;
    rot_z = direction->z;
    orbit_center_x = __fmadds(2.0f * entry->spawn_spread.x, __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), position->x);
    orbit_center_z = __fmadds(2.0f * entry->spawn_spread.z, __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), position->z);
    sprite.pos.y = __fmadds(2.0f * entry->spawn_spread.y, __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f), position->y);
    origin.x = position->x;
    origin.z = position->z;
    origin.y = sprite.pos.y;
    flags = particle_flags;
    if (flags & 0x80) {
        sprite.type = QUAD_SPRITE_SCREEN_SPACE;
    }
    target_id = target;
    size_x = __fmadds(entry->size_range, (1.0f / 32768.0f) * (f32)rand(), entry->size_min);
    size_y = size_x;
    life = (s32)__fmadds((f32)entry->life_range, (1.0f / 32768.0f) * (f32)rand(), (f32)entry->life_min);
    if (entry->flags & 1) {
        age_rate = 1.0f / (f32)particle_sprites[sprite_index]->definition->uv_count;
    } else {
        age_rate = 1.0f / (f32)life;
    }
    step.x = __fmadds(entry->orbit.angular_speed_range, (1.0f / 32768.0f) * (f32)rand(), entry->speed_min);
    step.y = __fmadds(entry->orbit_rise_range, (1.0f / 32768.0f) * (f32)rand(), entry->rise_min);
    orbit_angle = (s32)(DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand())));
    orbit_radius = __fmadds(entry->orbit_radius_range, (1.0f / 32768.0f) * (f32)rand(), entry->orbit_radius_min);
    pulse_angle = (s32)(DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand())));
    sprite.angle = orbit_angle;
    speed = __fmsubs(1.0f / 32768.0f, (f32)rand(), 0.5f);
    orbit_height = 0.0f;
    if (flags & PARTICLE_FLAG_REFRACTION) {
        request_indirect_effect(0x1F);
    }
}

TParticleSpairal::~TParticleSpairal() {}

void TParticleSpairal::render() {
    Vec at;
    f32 pulse;
    f32 size;
    s32 render_flags;
    u16 draw_flags;
    if (all_parents_unqueued_for_destruction()) {
        pulse = param->orbit.pulse * cos_table_lookup(pulse_angle);
        sprite.scale_x = size_x * (1.0f + pulse);
        sprite.scale_y = size_y * (1.0f - pulse);
        sprite.scale_x *= scale_x;
        sprite.scale_y *= scale_y;
        draw_flags = flags;
        if (draw_flags & 0x200) {
            if ((!is_split_screen() || !(flags & 0x400)) && (texlist != NULL) && (model != NULL)) {
                at.x = sprite.pos.x + sprite.offset.x;
                at.y = sprite.pos.y + sprite.offset.y;
                at.z = sprite.pos.z + sprite.offset.z;
                push_matrix();
                post_translate_matrix(&at.x);
                size = sprite.scale_x;
                scale_matrix(0, size, size, size);
                rotate_matrix_z(0, rot_z);
                rotate_matrix_x(0, rot_x);
                rotate_matrix_y(0, rot_y);
                saved_model_render_flags = model_render_flags;
                if (flags & 0x400) {
                    begin_effect_render();
                    load_projected_texture_matrix(1.33f);
                }
                rotate_matrix_y(0, sprite.angle);
                if ((flags & 0x1000) && (camera_ctrl_instance != NULL)) {
                    rotate_matrix_y(0, camera_ctrl_instance->yaw);
                }
                end_effect_render();
                if (flags & 0x400) {
                    setup_particle_tev(0);
                } else {
                    render_flags = model_render_flags;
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
                }
                model_render_flags = saved_model_render_flags;
                end_effect_render();
                pop_matrix();
            }
        } else {
            if (draw_flags & PARTICLE_FLAG_REFRACTION) {
                draw_particle_refraction_quad();
                return;
            }
            if (param->flags & 0x20) {
                (particle_sprites + 54)[sprite_index]->append_node_to_tail(&sprite);
                return;
            }
            particle_sprites[sprite_index]->append_node_to_tail(&sprite);
        }
    }
}

void TParticleSpairal::run_task() {
    NJS_COLOR col;
    Vec follow_lift;
    Vec ring;
    Vec lift;
    ParticleParam *p;
    f32 t[2]; // [0] age this sprite.uv_index, [1] fade alpha
    f32 fade_in;
    f32 fade_out;
    f32 ch[3];
    f32 tilt;
    s32 frames;

    orbit_angle += (s32)(DEGREES_TO_ANGLE * step.x);
    if (flags & 0x10) {
        TObjColli *target_obj = find_entity_by_id(target_id);
        if (target_obj == NULL) {
            queue_destruction();
            return;
        }
        Vec *center = target_obj->get_center();
        if (rot_x != 0 && rot_y != 0 && rot_z != 0) {
            sprite.offset.x = orbit_center_x - origin.x;
            sprite.offset.z = orbit_center_z - origin.z;
            sprite.pos.x = __fmadds(orbit_radius, cos_table_lookup(orbit_angle), center->x);
            sprite.pos.z = __fmadds(orbit_radius, sin_table_lookup(orbit_angle), center->z);
        } else {
            sprite.offset.x = orbit_center_x - origin.x;
            sprite.offset.z = orbit_center_z - origin.z;
            sprite.pos.x = __fmadds(orbit_radius, cos_table_lookup(orbit_angle), center->x);
            sprite.pos.z = __fmadds(orbit_radius, sin_table_lookup(orbit_angle), center->z);
            sprite.pos.y = center->y;
            orbit_height += step.y;
            follow_lift.x = 0.0f;
            follow_lift.z = 0.0f;
            follow_lift.y = orbit_height;
            push_matrix_from(&identity_matrix);
            rotate_matrix_x(0, rot_x);
            rotate_matrix_y(0, rot_y);
            rotate_matrix_z(0, rot_z);
            rotate_vector_by_current_matrix(&follow_lift, &follow_lift);
            pop_matrix();
            sprite.pos.x += follow_lift.x;
            sprite.pos.y += follow_lift.y;
            sprite.pos.z += follow_lift.z;
        }
    } else if (rot_x != 0 && rot_y != 0 && rot_z != 0) {
        sprite.pos.x = __fmadds(orbit_radius, cos_table_lookup(orbit_angle), orbit_center_x);
        sprite.pos.z = __fmadds(orbit_radius, sin_table_lookup(orbit_angle), orbit_center_z);
    } else {
        ring.x = orbit_radius * cos_table_lookup(orbit_angle);
        ring.z = orbit_radius * sin_table_lookup(orbit_angle);
        ring.y = 0.0f;
        orbit_height += step.y;
        lift.x = 0.0f;
        lift.z = 0.0f;
        lift.y = orbit_height;
        push_matrix_from(&identity_matrix);
        rotate_matrix_x(0, rot_x);
        rotate_matrix_y(0, rot_y);
        rotate_matrix_z(0, rot_z);
        rotate_vector_by_current_matrix(&ring, &ring);
        rotate_vector_by_current_matrix(&lift, &lift);
        pop_matrix();
        sprite.pos.x = lift.x + (orbit_center_x + ring.x);
        sprite.pos.z = lift.z + (orbit_center_z + ring.z);
        sprite.pos.y = lift.y + (origin.y + ring.y);
    }
    if (rot_x != 0 && rot_y != 0 && rot_z != 0) {
        sprite.pos.y += step.y;
    }
    size_x *= param->scale_decay;
    size_y *= param->scale_decay;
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
            ch[0] = FADE_PARTICLE_CHANNEL(__fmadds(p->orbit_red_rate, t[0], tint.r), t[1]);
            ch[1] = FADE_PARTICLE_CHANNEL(__fmadds(p->orbit_green_rate, t[0], tint.g), t[1]);
            ch[2] = FADE_PARTICLE_CHANNEL(__fmadds(p->orbit_blue_rate, t[0], tint.b), t[1]);
        } else {
            ch[0] = FADE_PARTICLE_CHANNEL(__fmadds(p->orbit_red_rate, t[0], p->color_base[0]), t[1]);
            ch[1] = FADE_PARTICLE_CHANNEL(__fmadds(p->orbit_green_rate, t[0], p->color_base[1]), t[1]);
            ch[2] = FADE_PARTICLE_CHANNEL(__fmadds(p->orbit_blue_rate, t[0], p->color_base[2]), t[1]);
        }
        t[1] = 1.0f;
    } else {
        if (flags & 0x100) {
            ch[0] = __fmadds(p->orbit_red_rate, t[0], tint.r);
            ch[0] = CLAMP_PARTICLE_CHANNEL(ch[0]);
            ch[1] = __fmadds(p->orbit_green_rate, t[0], tint.g);
            ch[1] = CLAMP_PARTICLE_CHANNEL(ch[1]);
            ch[2] = __fmadds(p->orbit_blue_rate, t[0], tint.b);
            ch[2] = CLAMP_PARTICLE_CHANNEL(ch[2]);
        } else {
            ch[0] = __fmadds(p->orbit_red_rate, t[0], p->color_base[0]);
            ch[0] = CLAMP_PARTICLE_CHANNEL(ch[0]);
            ch[1] = __fmadds(p->orbit_green_rate, t[0], p->color_base[1]);
            ch[1] = CLAMP_PARTICLE_CHANNEL(ch[1]);
            ch[2] = __fmadds(p->orbit_blue_rate, t[0], p->color_base[2]);
            ch[2] = CLAMP_PARTICLE_CHANNEL(ch[2]);
        }
    }
    col.argb.a = 254.0f * t[1];
    col.argb.r = 254.0f * ch[0];
    col.argb.g = 254.0f * ch[1];
    col.argb.b = 254.0f * ch[2];
    sprite.color = col.color;
    pulse_angle += (s32)(DEGREES_TO_ANGLE * param->orbit.spin_rate);
    age += age_rate;
    tilt = 8.0f * step.x * step.y;
    if (fabs_float(tilt) > 10.0f) {
        tilt = 10.0f;
    }
    if (speed < 0.0f) {
        sprite.angle += (s32)(DEGREES_TO_ANGLE * tilt);
    } else {
        sprite.angle -= (s32)(DEGREES_TO_ANGLE * tilt);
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
    size_x *= scale_x;
    size_y *= scale_y;
    if (motion != NULL) {
        motion_frame += motion_speed;
        if ((motion->nbFrame - 1) <= motion_frame) {
            motion_frame = motion->nbFrame - 1;
        }
    }
    retire_orbit_particle();
}

void TParticleSpairal::retire_orbit_particle() {
    if (age >= 1.0f) {
        queue_destruction();
    }
}

TParticleBehaiv *alloc_child_particle(ParticleParam *param, Vec *pos, Angle3 *dir, TObject *parent) {
    return new TParticleSpairal(param, pos, dir, parent);
}

TParticleBehaiv *create_orbit_particle(ParticleParam *entry, Vec *position, Angle3 *direction, TObject *parent,
                                       u16 flags, u16 target_id) {
    return new TParticleSpairal(entry, position, direction, parent, flags, target_id);
}

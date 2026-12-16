#include "pso/system/BmlResource.h"
#include "pso/render/StripBufferPair.h"
#include "pso/object/city/TObjCitySeasonEventCtrl.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/dragon/TObjBoss1MokoHill.h"
#include "pso/object/city/CitySeason.h"
#include <ginja/ChunkModelDraw.h>
#include <ginja/MatrixStack.h>
#include <ginja/ProjectedStripDraw.h>
#include "pso/system/vector.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/npc/TObjNpcEnemy.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/city/TObjCity_Season_Base.h"
#include "pso/object/city/TObjCity_Season_XmasWreath.h"
#include "pso/object/city/TObjCity_Season_EasterEgg.h"
#include "pso/object/city/TObjCity_Season_ValentineHeart.h"
#include "pso/object/city/TObjCity_Season_XmasTree.h"
#include "pso/object/city/TObjCity_Season_HalloweenPumpkin.h"
#include "pso/object/city/TObjCity_Season_21_21.h"
#include "pso/object/city/TObjCity_Season_SonicAdv2.h"
#include "pso/object/city/TObjCity_Season_Board.h"
#include "pso/object/city/TObjCity_Season_FireWorkCtrl.h"
#include "pso/object/city/TObjCity_Season_FireWork.h"
#include <ginja/MatrixReflect.h>
#include <stdlib.h>
#include <stddef.h>
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/DebugFont.h>
#include "pso/render/render_util.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/NinjaTypes.h"
#include "pso/boss/derolle/RandomAngle.h"

const CollisionBody city_season_collision_template = { { 0.0f, 0.0f, 0.0f },
                                                       0.0f,
                                                       0.0f,
                                                       COLLISION_SHAPE_SPHERE,
                                                       COLLISION_BODY_ENABLED | COLLISION_BODY_LOW |
                                                           COLLISION_BODY_OBJECT,
                                                       { 0.0f, 0.0f, 0.0f },
                                                       0.0f };
const char *TObjCity_Season_EasterEgg::class_name = "TObjCity_Season_EasterEgg";
const char *TObjCity_Season_ValentineHeart::class_name = "TObjCity_Season_ValentineHeart";
const char *TObjCity_Season_XmasTree::class_name = "TObjCity_Season_XmasTree";
const char *TObjCity_Season_XmasWreath::class_name = "TObjCity_Season_XmasWreath";
const char *TObjCity_Season_HalloweenPumpkin::class_name = "TObjCity_Season_HalloweenPumpkin";
const char *TObjCity_Season_21_21::class_name = "TObjCity_Season_21_21";
const char *TObjCity_Season_SonicAdv2::class_name = "TObjCity_Season_SonicAdv2";
const char *TObjCity_Season_Board::class_name = "TObjCity_Season_Board";
const char *TObjCity_Season_FireWorkCtrl::class_name = "TObjCity_Season_FireWorkCtrl";
const char *TObjCity_Season_FireWork::class_name = "TObjCity_Season_FireWork";
// The firework area's debug box colour.
const NJS_ARGB firework_area_box_color = { 0.8f, 0.2f, 1.0f, 0.9f };

TObjCity_Season_Base::TObjCity_Season_Base(TObject *parent, ObjectSetData *set_data, s32 kind, f32 radius)
    : TObjColli(parent) {
    apply_object_set_data(set_data);
    model_index = kind;
    if (get_anim_frame() != NULL) {
        CollisionBody body = city_season_collision_template;
        body.radius = radius;
        init_collision_body_parts(this, &body, 1);
        register_object_by_id();
    } else {
        bodies = NULL;
    }
    anim_time = 0.0f;
}

TObjCity_Season_Base::~TObjCity_Season_Base() {
    if (bodies != NULL) {
        unregister_object_by_id();
        free_collision_body_parts(this);
    }
}

BmlResource *TObjCity_Season_Base::get_anim_frame() {
    return TObjCitySeasonEventCtrl::resources[model_index];
}

s32 TObjCity_Season_Base::advance_anim_time(s32 motion, f32 step) {
    BmlResource *resource = get_anim_frame();
    f32 last_frame;
    if (resource != NULL) {
        last_frame = resource->motions[motion].motion->nbFrame - 1;
        anim_time += step;
        if (anim_time >= last_frame) {
            anim_time -= last_frame;
        }
        return 1;
    }
    return 0;
}

TObjCity_Season_EasterEgg::TObjCity_Season_EasterEgg(TObject *parent, ObjectSetData *set_data)
    : TObjCity_Season_Base(parent, set_data, 0, 13.0f) {
    Vec pos;
    m_name = class_name;
    uv_scroll = 0;
    if (get_anim_frame() != NULL) {
        VecCopy(&pos, &position);
        pos.y += 4.0f;
        emitter = create_particle_emitter(&pos, 144);
        VecCopy(&pos, &position);
        pos.y += 25.0f;
        upper_emitter = create_particle_emitter(&pos, 145);
    } else {
        emitter = NULL;
        upper_emitter = NULL;
    }
}

TObjCity_Season_EasterEgg::~TObjCity_Season_EasterEgg() {
    if (emitter != NULL) {
        emitter->queue_destruction();
        emitter = NULL;
    }
    if (upper_emitter != NULL) {
        upper_emitter->queue_destruction();
        upper_emitter = NULL;
    }
}

TObjBase *TObjCity_Season_EasterEgg::create(ObjectSetData *set) {
    return new TObjCity_Season_EasterEgg(tl_05, set);
}

void TObjCity_Season_EasterEgg::run_task() {
    if (get_anim_frame() != NULL) {
        uv_scroll += 2;
        if (uv_scroll >= 0xFF) {
            uv_scroll -= 0xFF;
        }
    }
}

void TObjCity_Season_EasterEgg::render() {
    BmlResource *resource = get_anim_frame();
    if (resource != NULL && update_object_view_visibility(800.0f, 50.0f) != 0) {
        set_texture_list(TObjCitySeasonEventCtrl::texlists[0]);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        draw_chunk_object(resource->models[1].model);
        draw_chunk_object(resource->models[0].model);
        pop_matrix();
    }
}

TObjCity_Season_ValentineHeart::TObjCity_Season_ValentineHeart(TObject *parent, ObjectSetData *set_data)
    : TObjCity_Season_Base(parent, set_data, 1, 13.0f) {
    Vec pos;
    m_name = class_name;
    if (get_anim_frame() != NULL) {
        VecCopy(&pos, &position);
        pos.y += 4.0f;
        emitter = create_particle_emitter(&pos, 144);
    } else {
        emitter = NULL;
    }
}

TObjCity_Season_ValentineHeart::~TObjCity_Season_ValentineHeart() {
    if (emitter != NULL) {
        emitter->queue_destruction();
        emitter = NULL;
    }
}

TObjBase *TObjCity_Season_ValentineHeart::create(ObjectSetData *set) {
    return new TObjCity_Season_ValentineHeart(tl_05, set);
}

void TObjCity_Season_ValentineHeart::run_task() {
    advance_anim_time(1, 0.2f);
}

void TObjCity_Season_ValentineHeart::render() {
    BmlResource *resource = get_anim_frame();
    if (resource != NULL && update_object_view_visibility(800.0f, 50.0f) != 0) {
        set_texture_list(TObjCitySeasonEventCtrl::texlists[1]);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        draw_model_motion(resource->models[2].model, resource->motions[2].motion, anim_time);
        pop_matrix();
    }
}

TObjCity_Season_XmasTree::TObjCity_Season_XmasTree(TObject *parent, ObjectSetData *set_data)
    : TObjCity_Season_Base(parent, set_data, 2, 22.5f) {
    Vec pos;
    m_name = class_name;
    if (get_anim_frame() != NULL) {
        VecCopy(&pos, &position);
        pos.y += 4.0f;
        emitter = create_particle_emitter(&pos, 144);
    } else {
        emitter = NULL;
    }
}

TObjCity_Season_XmasTree::~TObjCity_Season_XmasTree() {
    if (emitter != NULL) {
        emitter->queue_destruction();
        emitter = NULL;
    }
}

TObjBase *TObjCity_Season_XmasTree::create(ObjectSetData *set) {
    return new TObjCity_Season_XmasTree(tl_05, set);
}

void TObjCity_Season_XmasTree::run_task() {
    advance_anim_time(1, 0.2f);
}

void TObjCity_Season_XmasTree::render() {
    BmlResource *resource = get_anim_frame();
    if (resource != NULL && update_object_view_visibility(800.0f, 50.0f) != 0) {
        set_texture_list(TObjCitySeasonEventCtrl::texlists[2]);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        draw_model_motion(resource->models[7].model, resource->motions[1].motion, anim_time);
        draw_model_motion(resource->models[6].model, resource->motions[0].motion, anim_time);
        draw_chunk_object(resource->models[8].model);
        draw_chunk_object(resource->models[9].model);
        pop_matrix();
    }
}

TObjCity_Season_XmasWreath::TObjCity_Season_XmasWreath(TObject *parent, ObjectSetData *set_data) : TObjBase(parent) {
    m_name = class_name;
    apply_object_set_data(set_data);
}

TObjCity_Season_XmasWreath::~TObjCity_Season_XmasWreath() {}

TObjBase *TObjCity_Season_XmasWreath::create(ObjectSetData *set) {
    return new TObjCity_Season_XmasWreath(tl_05, set);
}

void TObjCity_Season_XmasWreath::render() {
    BmlResource *resource = TObjCitySeasonEventCtrl::resources[2];
    if ((resource != NULL) && (update_object_view_visibility(400.0f, 20.0f) != 0)) {
        set_texture_list(TObjCitySeasonEventCtrl::texlists[2]);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        draw_chunk_object(resource->models[5].model);
        pop_matrix();
    }
}

TObjCity_Season_HalloweenPumpkin::TObjCity_Season_HalloweenPumpkin(TObject *parent, ObjectSetData *set_data)
    : TObjBase(parent) {
    m_name = class_name;
    apply_object_set_data(set_data);
}

TObjCity_Season_HalloweenPumpkin::~TObjCity_Season_HalloweenPumpkin() {}

TObjBase *TObjCity_Season_HalloweenPumpkin::create(ObjectSetData *set) {
    return new TObjCity_Season_HalloweenPumpkin(tl_05, set);
}

void TObjCity_Season_HalloweenPumpkin::run_task() {
    if (TObjCitySeasonEventCtrl::resources[3] != NULL) {
        this->rotation.y = (this->rotation.y + 0x40);
    }
}

void TObjCity_Season_HalloweenPumpkin::render() {
    BmlResource *resource = TObjCitySeasonEventCtrl::resources[3];
    if ((resource != NULL) && (update_object_view_visibility(800.0f, 80.0f) != 0)) {
        set_texture_list(TObjCitySeasonEventCtrl::texlists[3]);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        draw_chunk_object(resource->models[0].model);
        pop_matrix();
    }
}

TObjCity_Season_21_21::TObjCity_Season_21_21(TObject *parent, ObjectSetData *set_data)
    : TObjCity_Season_Base(parent, set_data, 4, 23.0f) {
    Vec pos;
    m_name = class_name;
    uv_scroll = 0;
    if (get_anim_frame() != NULL) {
        VecCopy(&pos, &position);
        pos.y += 20.0f;
        emitter = create_particle_emitter(&pos, 144);
    } else {
        emitter = NULL;
    }
}

TObjCity_Season_21_21::~TObjCity_Season_21_21() {
    if (emitter != NULL) {
        emitter->queue_destruction();
        emitter = NULL;
    }
}

TObjBase *TObjCity_Season_21_21::create(ObjectSetData *set) {
    return new TObjCity_Season_21_21(tl_05, set);
}

void TObjCity_Season_21_21::run_task() {
    if (advance_anim_time(0, 0.3f) != 0) {
        uv_scroll += 2;
        if (uv_scroll >= 0xFF) {
            uv_scroll -= 0xFF;
        }
    }
}

void TObjCity_Season_21_21::render() {
    BmlResource *resource = get_anim_frame();
    if (resource != NULL) {
        if (update_object_view_visibility(800.0f, 60.0f) != 0) {
            set_texture_list(TObjCitySeasonEventCtrl::texlists[4]);
            TObjCitySeasonEventCtrl::strips->scroll_uvs(0, uv_scroll);
            push_matrix();
            post_translate_matrix(&position.x);
            rotate_matrix_y(NULL, rotation.y);
            draw_chunk_object(resource->models[1].model);
            draw_model_motion(resource->models[0].model, resource->motions[0].motion, anim_time);
            pop_matrix();
        }
    }
}

TObjCity_Season_SonicAdv2::TObjCity_Season_SonicAdv2(TObject *parent, ObjectSetData *set_data)
    : TObjCity_Season_Base(parent, set_data, 5, 3.0f) {
    m_name = class_name;
}

TObjCity_Season_SonicAdv2::~TObjCity_Season_SonicAdv2() {}

TObjBase *TObjCity_Season_SonicAdv2::create(ObjectSetData *set) {
    return new TObjCity_Season_SonicAdv2(tl_05, set);
}

s32 TObjCity_Season_SonicAdv2::get_model_variant() {
    if (this->set_params[0] < 0) {
        return 0;
    }
    if (this->set_params[0] < 4) {
        return this->set_params[0];
    }
    return 3;
}

void TObjCity_Season_SonicAdv2::run_task() {
    advance_anim_time(get_model_variant(), 0.3f);
}

void TObjCity_Season_SonicAdv2::render() {
    BmlResource *resource;
    s32 model;
    Vec pos;
    Vec normal;
    Vec scale;
    resource = get_anim_frame();
    if (resource != NULL && update_object_view_visibility(800.0f, 20.0f) != 0) {
        set_texture_list(TObjCitySeasonEventCtrl::texlists[5]);
        model = get_model_variant();
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        draw_model_motion(resource->models[model].model, resource->motions[model].motion, anim_time);
        pop_matrix();
        VecCopy(&pos, &position);
        pos.y += 0.037f;
        normal.x = 0.0f;
        normal.y = 1.0f;
        normal.z = 0.0f;
        scale.x = 1.0f;
        scale.y = 0.0f;
        scale.z = 1.3f;
        TObjEneDD::draw_oriented_shadow(&pos, &normal, rotation.y, &scale);
    }
}

void TObjCity_Season_SonicAdv2::debug_draw_model_index() {
    get_model_variant();
    set_debug_text_color(0xFF00FF);
    debug_printf_at(0x130020, "<- MDL IDX");
    set_debug_text_color(0xF0F0F0FF);
}

TObjCity_Season_Board::TObjCity_Season_Board(TObject *parent, ObjectSetData *set_data) : TObjBase(parent) {
    m_name = class_name;
    apply_object_set_data(set_data);
    uv_scroll = 0;
}

TObjCity_Season_Board::~TObjCity_Season_Board() {}

TObjBase *TObjCity_Season_Board::create(ObjectSetData *set) {
    return new TObjCity_Season_Board(tl_05, set);
}

void TObjCity_Season_Board::run_task() {
    uv_scroll += 2;
    if (uv_scroll >= 256) {
        uv_scroll -= 256;
    }
}

void TObjCity_Season_Board::render() {
    if ((TObjCitySeasonEventCtrl::board_resource != NULL) && (update_object_view_visibility(800.0f, 200.0f) != 0)) {
        set_texture_list(TObjCitySeasonEventCtrl::board_texlist);
        TObjCitySeasonEventCtrl::board_strips->scroll_uvs(uv_scroll, 0);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        draw_chunk_object(TObjCitySeasonEventCtrl::board_model);
        draw_chunk_object(TObjCitySeasonEventCtrl::board_pillar_model);
        pop_matrix();
    }
}

TObjCity_Season_FireWorkCtrl::TObjCity_Season_FireWorkCtrl(TObject *parent, ObjectSetData *set_data)
    : TObjBase(parent) {
    m_name = class_name;
    apply_object_set_data(set_data);
    spawn_delay = 0;
}

TObjCity_Season_FireWorkCtrl::~TObjCity_Season_FireWorkCtrl() {}

TObjBase *TObjCity_Season_FireWorkCtrl::create(ObjectSetData *set) {
    return new TObjCity_Season_FireWorkCtrl(tl_05, set);
}

void TObjCity_Season_FireWorkCtrl::run_task() {
    Vec to_camera;
    Vec pos;
    f32 dx;
    f32 dz;
    f32 rise;
    if (is_active()) {
        spawn_delay--;
        if (spawn_delay < 0) {
            VecCopy(&to_camera, &position);
            subtract_vector(&to_camera, (Vec *)&camera_ctrl_instance->pos.x);
            if (normalize_vector_safe(&to_camera) < 450.0f && vec3_dot(&to_camera, (Vec *)&ninja_camera.vx) > 0.0f) {
                dx = scale.x * rand_signed_unit();
                dz = scale.z * rand_signed_unit();
                rise = __fmadds(50.0f, (1.0f / 32768.0f) * rand(), scale.y);
                VecCopy(&pos, &position);
                pos.x += dx;
                pos.z += dz;
                new TObjCity_Season_FireWork(this, &pos, rise);
            }
            spawn_delay = 3.0f * ((set_params[0] + 60) * ((1.0f / 32768.0f) * rand()));
        }
    }
}

void TObjCity_Season_FireWorkCtrl::draw_area_box() {
    if (update_object_view_visibility(250.0f, 10.0f) != 0) {
        Vec size;
        NJS_ARGB color = firework_area_box_color;
        rotation.z = 0;
        rotation.x = 0;
        size.x = scale.x;
        size.y = 3.0f;
        size.z = scale.z;
        debug_draw_box(&position, &rotation.x, &size, &color);
    }
}

void TObjCity_Season_FireWorkCtrl::draw_debug_labels(s32) {
    draw_area_box();
    set_debug_text_color(0xFF00FF);
    debug_printf_at(0x13001C, "<- AREA WIDTH");
    debug_printf_at(0x13001D, "<- RISE HEIGHT");
    debug_printf_at(0x13001E, "<- AREA DEPTH");
    debug_printf_at(0x130020, "<- FREQ");
    set_debug_text_color(0xF0F0F0FF);
}

TObjCity_Season_FireWork::TObjCity_Season_FireWork(TObject *parent, const Vec *position, f32 riseHeight)
    : TObject(parent) {
    m_name = class_name;
    VecCopy(&pos, position);
    state = STATE_RISE;
    handle = NULL;
    limit = riseHeight;
    timer = 0;
    burstEffectId = 0;
    riseDistance = 0.0f;
}

TObjCity_Season_FireWork::~TObjCity_Season_FireWork() {
    if (handle != NULL) {
        handle->queue_destruction();
        handle = NULL;
    }
}

void TObjCity_Season_FireWork::run_task() {
    switch (state) {
    case STATE_RISE:
        if (handle == NULL) {
            handle = spawn_continuous_particle_effect_with_flags(&pos, 132, PARTICLE_FLAG_ANY_DISTANCE);
        }
        if (handle != NULL) {
            riseDistance += 4.0f;
            pos.y += 4.0f;
            if (riseDistance >= limit) {
                riseDistance = 0.0f;
                timer = 0;
                state = STATE_BURST;
                handle->queue_destruction();
                handle = NULL;
            } else {
                handle->set_position(&pos);
            }
        }
        break;
    case STATE_BURST:
        if (timer == 10) {
            spawn_particle_effect_with_flags(&pos, 133, PARTICLE_FLAG_ANY_DISTANCE);
            spawn_particle_effect_with_flags(&pos, 134, PARTICLE_FLAG_ANY_DISTANCE);
        }
        timer++;
        if (timer >= 15) {
            f32 r = (1.0f / 32768.0f) * (f32)rand();
            timer = 0;
            if (r < 0.33f) {
                burstEffectId = 135;
                state = STATE_SPARK_EFFECTS;
            } else if (r < 0.66f) {
                burstEffectId = 136;
                state = STATE_SPARK_EFFECTS;
            } else {
                state = STATE_SPARK_EMITTERS;
            }
        }
        break;
    case STATE_SPARK_EFFECTS:
        if (timer == 0 || timer == 4 || timer == 8) {
            spawn_particle_effect_with_flags(&pos, burstEffectId, PARTICLE_FLAG_ANY_DISTANCE);
        }
        timer++;
        pos.y -= 0.8f;
        if (timer > 8) {
            state = STATE_DONE;
        }
        break;
    case STATE_SPARK_EMITTERS:
        if (timer == 0 || timer == 4 || timer == 8) {
            Angle3 angle;
            angle.x = 0;
            angle.y = random_angle();
            angle.z = random_angle();
            create_oneshot_particle_emitter(&pos, &angle, 137, 0x40);
        }
        timer++;
        pos.y -= 0.8f;
        if (timer > 8) {
            state = STATE_DONE;
        }
        break;
    case STATE_DONE:
        queue_destruction();
        break;
    }
}

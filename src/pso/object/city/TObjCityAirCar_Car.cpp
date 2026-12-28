#include "pso/system/BmlResource.h"
#include "pso/render/StripBufferPair.h"
#include "pso/system/NinjaTypes.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/GinjaMaterialState.h>
#include <ginja/ChunkModelDraw.h>
#include "types.h"
#include "pso/render/StripBufferPair.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/city/CityTraffic.h"
#include "pso/object/city/CityTrafficTables.h"
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"
#include "pso/object/city/TObjCityAirCar_Car.h"
#include "pso/object/city/TObjCityAirCar_Ctrl.h"
#include "pso/boss/dragon/TObjBoss1MokoHill.h"
#include "pso/math/FloatRounding.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/ui/hud/TNowLoading.h"
#include <ginja/TextureState.h>
#include <ginja/MotionContext.h>
#include <ginja/GinjaView.h>
#include "pso/object/city/TObjCitySeasonEventCtrl.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjAction.h"
#include <ginja/AngleLookup.h>
#include <stdlib.h>
#include "pso/render/render_util.h"
#include "pso/audio/SoundRequests.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "AngleUnits.h"
#include "ArrayCount.h"

// .rodata block, between TObjChip and TObjCityAirCar_Car: TObjCityAirCar_Car.cpp
// addresses each table on its own (no shared .rodata base), so it did not compile them itself.

const s32 city_traffic_path_motion_index_table[5] = { 0, 1, 2, 3, 4 };
const s32 city_aircar_model_indices[5] = { 15, 16, 17, 18, 19 };
const s32 city_air_car_model_index_table[5] = { 4, 2, 5, 6, 7 };
const s32 city_traffic_car_chunk_index_table[5] = { 0, 1, 2, 3, 4 };

extern "C" {
BmlResource *city_air_car_model_resource;
NJS_TEXLIST *city_air_car_model_handle;
}

const char *TObjCityAirCar_Ctrl::class_name = "TObjCityAirCar_Ctrl";
const char *TObjCityAirCar_Car::class_name = "TObjCityAirCar_Car";

f32 air_car_lane_spacing_table[5];
f32 air_car_lane_speed_scale_table[5];
StripBufferPair *air_car_buffer_pair_table[6];

void measure_traffic_path_lengths(void) {
    Vec prev;
    Vec cur;
    Vec a;
    Vec b;
    f32 q[4];
    Vec a2;
    Vec b2;
    f32 q2[4];
    NJS_MOTION *m;
    s32 i;
    s32 j;
    for (i = 0; i < ARRAY_COUNT(city_traffic_path_motion_index_table); i++) {
        m = TObjCityCommon::get_motion(city_traffic_path_motion_index_table[i]);
        f32 frame;
        f32 end = (m->nbFrame - 1);
        frame = 0.0f;
        f32 total = frame;
        bind_motion_context(m, frame);
        sample_motion_node_transform(TObjCityCommon::get_model(city_aircar_model_indices[i]), &prev.x, (s32 *)&a, &b.x,
                                     q);
        for (frame += 0.5f; frame < end; frame += 0.5f) {
            bind_motion_context(m, frame);
            sample_motion_node_transform(TObjCityCommon::get_model(city_aircar_model_indices[i]), &cur.x, (s32 *)&a2,
                                         &b2.x, q2);
            subtract_vector(&prev, &cur);
            total += normalize_vector_safe(&prev);
            VecCopy(&prev, &cur);
        }
        air_car_lane_spacing_table[i] = total;
        air_car_lane_speed_scale_table[i] = end / total;
    }
    city_air_car_model_resource = 0;
    city_air_car_model_handle = 0;
    for (i = 0; i < 5; i++) {
        air_car_buffer_pair_table[i] = 0;
    }
    city_air_car_model_resource = TObjCitySeasonEventCtrl::get_resource(2);
    if (city_air_car_model_resource != 0) {
        city_air_car_model_handle = TObjCitySeasonEventCtrl::get_texlist(2);
        for (j = 0; j < ARRAY_COUNT(city_traffic_car_chunk_index_table); j++) {
            air_car_buffer_pair_table[j] = new StripBufferPair(
                city_air_car_model_resource->models[city_traffic_car_chunk_index_table[j]].model, 1);
        }
    }
}

void free_buffer_pair_table(void) {
    s32 i;
    for (i = 4; i >= 0; i--) {
        if (air_car_buffer_pair_table[i] != 0) {
            delete air_car_buffer_pair_table[i];
            air_car_buffer_pair_table[i] = 0;
        }
    }
}

s32 sample_aircar_path_position(s32 lane, Vec *pos, f32 frame) {
    Vec ang;
    Vec scale;
    f32 quat[4];
    f32 lim;
    s32 r;
    NJS_MOTION *m = TObjCityCommon::get_motion(city_traffic_path_motion_index_table[lane]);
    u32 n = m->nbFrame;
    r = 1;
    lim = (n - 1);
    if (frame > lim) {
        frame = lim;
        r = 0;
    }
    bind_motion_context(m, frame);
    NJS_OBJECT *t = TObjCityCommon::get_model(city_aircar_model_indices[lane]);
    sample_motion_node_transform(t, &pos->x, (s32 *)&ang, &scale.x, quat);
    return r;
}

TObjCityAirCar_Ctrl::TObjCityAirCar_Ctrl(TObject *parent) : TObject(parent) {
    s32 i;
    s32 j;
    Lane *lane;
    m_name = class_name;
    pad_1C = 0;
    pad_20 = 0.0f;
    rare_car_counter = 20;
    for (i = 0; i < ARRAY_COUNT(lanes); i++) {
        lane = &lanes[i];
        lane->timer = 0;
        lane->count = 0;
        for (j = 0; j < 2; j++) {
            lane->cars[j] = NULL;
        }
    }
}

TObjCityAirCar_Ctrl::~TObjCityAirCar_Ctrl() {}

void TObjCityAirCar_Ctrl::run_task() {
    s32 i;
    Lane *r;
    s32 timer;
    s32 count;
    s32 j;
    s32 k;
    s32 type;
    f32 speed;
    TObjCityAirCar_Car *last;
    for (i = 0; i < ARRAY_COUNT(lanes); i++) {
        r = &lanes[i];
        count = r->count;
        timer = r->timer;
        for (j = 0; j < count; j++) {
            if (r->cars[j] == NULL || !r->cars[j]->all_parents_unqueued_for_destruction()) {
                count--;
                for (k = j; k < count; k++) {
                    r->cars[k] = r->cars[k + 1];
                }
                r->cars[count] = NULL;
                j--;
            }
        }
        if (count < 2 && --timer <= 0) {
            timer = random_range(180.0f, 900.0f);
            if (i == 0 || i == 1) {
                type = floor_to_float(5.0f * ((1.0f / 32768.0f) * rand()));
            } else {
                type = (s32)floor_to_float(4.0f * ((1.0f / 32768.0f) * rand())) + 1;
            }
            if (i == 1 || i == 2) {
                rare_car_counter++;
                if (type == 4) {
                    if (rare_car_counter >= 40) {
                        rare_car_counter = 0;
                    } else {
                        type = 2;
                    }
                }
            }
            speed = air_car_lane_speed_scale_table[i] * random_range(2.0f, 5.0f);
            if (count > 0) {
                last = r->cars[count - 1];
                if (last->get_path_frame() < 0.5f * air_car_lane_spacing_table[i]) {
                    speed = last->get_path_speed();
                }
            }
            r->cars[count++] = new TObjCityAirCar_Car(this, i, type, speed);
        }
        r->count = count;
        r->timer = timer;
    }
}

void TObjCityAirCar_Ctrl::render() {}

TObjCityAirCar_Car::TObjCityAirCar_Car(TObject *parent, s32 lane, s32 model_type, f32 path_speed) : TObjBase(parent) {
    m_name = class_name;
    path_frame = 0.0f;
    this->lane = lane;
    this->model_type = model_type;
    this->path_speed = path_speed;
    uv_scroll = 0;
    light_blink = 0;
    light = NULL;
    update_path_motion();
    rotation.z = 0;
}

TObjCityAirCar_Car::~TObjCityAirCar_Car() {
    if (light != NULL) {
        light->queue_destruction();
    }
}

f32 TObjCityAirCar_Car::get_path_frame() {
    return path_frame;
}

f32 TObjCityAirCar_Car::get_path_speed() {
    return path_speed;
}

s32 TObjCityAirCar_Car::update_path_motion() {
    Vec a;
    Vec b;
    s32 ang;
    s32 ok;
    s32 d;
    s32 p;
    s32 r;
    sample_aircar_path_position(lane, &a, path_frame);
    ok = sample_aircar_path_position(lane, &b, 2.0f + path_frame);
    VecCopy(&position, &b);
    vec3_add_to(&position, &a);
    position.x *= 0.5f;
    position.y *= 0.5f;
    position.z *= 0.5f;
    ang = RADIANS_TO_ANGLE * atan2_float(b.x - a.x, b.z - a.z);
    d = angle_diff_s16(rotation.y, ang);
    rotation.y = ang;
    p = rotation.z;
    r = rotation.x;
    if (d > 48) {
        if (r > 0) {
            r = 0;
        }
        r -= 64;
        if (r < -512) {
            r = -512;
        }
        p += r;
        if (p < -0x3800) {
            p = -0x3800;
        }
    } else if (d < -48) {
        if (r < 0) {
            r = 0;
        }
        r += 64;
        if (r > 512) {
            r = 512;
        }
        p += r;
        if (p > 0x3800) {
            p = 0x3800;
        }
    } else {
        r = 0;
        if (p > 256) {
            p -= 256;
        } else if (p < -256) {
            p += 256;
        } else {
            p = 0;
        }
    }
    rotation.z = p;
    rotation.x = r;
    return ok;
}

void TObjCityAirCar_Car::run_task() {
    Vec v;
    f32 scale;
    path_frame += path_speed;
    if (this->update_path_motion() == 0) {
        queue_destruction();
    }
    if ((lane == 1 && path_frame >= 15.5f && path_frame <= 35.5f) ||
        (lane == 2 && path_frame >= 15.0f && path_frame <= 35.0f)) {
        if (model_type == 4) {
            play_persistent_sound(0x4004CB02, this, &position, 0, 0);
        } else if (model_type == 0) {
            set_sound_pitch_request(play_persistent_sound(0x4004C101, this, &position, 0, 0), -0x200, 0);
        } else {
            play_persistent_sound(0x4004C101, this, &position, 0, 0);
        }
    }
    if (city_air_car_model_resource != 0) {
        uv_scroll -= 10;
        if (uv_scroll < 0) {
            uv_scroll += 256;
        }
        light_blink++;
        if (light_blink >= 40) {
            light_blink = 0;
        }
        if (light == 0) {
            light = spawn_continuous_particle_effect_with_flags(&position, 138, PARTICLE_FLAG_ANY_DISTANCE);
        }
        if (light != 0) {
            if (model_type == 0) {
                scale = 20.0f;
            } else {
                scale = 10.0f;
            }
            VecCopy(&v, &position);
            v.x = __fnmsubs(scale, sin_table_lookup(rotation.y), v.x);
            v.z = __fnmsubs(scale, cos_table_lookup(rotation.y), v.z);
            light->set_position(&v);
        }
    }
}

void TObjCityAirCar_Car::render() {
    u32 texture_index;
    NJS_TEXNAME *texture_entries;
    if (this->update_object_view_visibility(800.0f, 50.0f) != 0) {
        end_effect_render();
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(0, this->rotation.y);
        if (model_type != 0) {
            rotate_matrix_z(0, this->rotation.z);
        }
        set_texture_list(texture_list);
        draw_chunk_object(get_model(city_aircar_model_indices[model_type]));
        begin_effect_render();
        draw_ginja_object(get_model(city_air_car_model_index_table[model_type]));
        if (city_air_car_model_resource != NULL) {
            texture_entries = city_air_car_model_handle->textures;
            texture_index = texture_entries[2].global_index;
            if (light_blink >= 20) {
                texture_entries[2].global_index = texture_entries[0].global_index;
            }
            set_texture_list(city_air_car_model_handle);
            air_car_buffer_pair_table[model_type]->scroll_uvs(uv_scroll, 0);
            draw_chunk_object(
                city_air_car_model_resource->models[city_traffic_car_chunk_index_table[model_type]].model);
            city_air_car_model_handle->textures[2].global_index = texture_index;
        }
        pop_matrix();
        end_effect_render();
    }
}

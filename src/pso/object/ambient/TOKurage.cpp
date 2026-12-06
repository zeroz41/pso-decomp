#include "pso/system/BmlAccessors.h"
#include "types.h"
#include <stdlib.h>
#include "pso/system/task/TMainTask.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixVector.h>
#include "pso/object/ambient/TOKurage.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/render/render_util.h"
#include <ginja/GinjaDrawUtil.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/render/model_render_state.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/render/ChunkMaterialColor.h"
#include <ginja/ChunkMaterialState.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"
#include "pso/object/TObjRoomId.h"
#include <ginja/DebugFont.h>
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include "fused.h"

const char *bm_fs_obj_kurage_model_names[] = { "fs_obj_kurage.nj", NULL };
const char *bm_fs_obj_kurage_motion_names[] = { "fs_obj_kurage.njm", "fs_obj_kurage.njs", NULL };
BmlResourceDescriptor bm_fs_obj_kurage_resource_descriptor = {
    "bm_fs_obj_kurage.bml", bm_fs_obj_kurage_model_names, bm_fs_obj_kurage_motion_names, 1, 2,
};
const char *kurage_class_name = "TOKurage";
BmlResource *kurage_bml_resource;

TOKurage::TOKurage(TObject *parent, ObjectSetData *set_data) : TObjMapObject(parent) {
    m_name = kurage_class_name;
    apply_object_set_data(set_data);
    model = get_bml_model(kurage_bml_resource, 0);
    texlist = get_bml_texlist(kurage_bml_resource, 0);
    motion = get_bml_motion(kurage_bml_resource, 0);
    motion2 = get_bml_motion(kurage_bml_resource, 1);
    animation_step = 0.5f;
    animation_end_frame = (f32)motion->nbFrame - 1.0f;
    view_range = 500.0f;
    model_radius = 100.0f;
    init();
}

TOKurage::~TOKurage() {}

void TOKurage::load_static_resource() {
    BmlResource *resource = new BmlResource(1, &bm_fs_obj_kurage_resource_descriptor, 0, 0, NULL);
    kurage_bml_resource = resource;
}

void TOKurage::destroy_static_instance() {
    if (kurage_bml_resource != NULL) {
        delete kurage_bml_resource;
        kurage_bml_resource = NULL;
    }
}

void *TOKurage::create(ObjectSetData *set_data) {
    return new TOKurage(tl_05, set_data);
}

void TOKurage::render() {
    if (update_object_view_visibility(view_range, model_radius) != 0) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_zyx(NULL, rotation.x, rotation.y, rotation.z);
        set_texture_list(texlist);
        switch (state) {
        case KURAGE_VANISH:
            saved_model_render_flags = model_render_flags;
            model_render_flags |= 0x10;
            if (color.a < 0.0f) {
                state = KURAGE_RETURN_HOME;
            } else {
                color.a -= 0.01f;
            }
            break;
        default:
            if (!is_any_player_within_radius_xz(scale.z * scale.z) && color.a < 0.0f) {
                color.a = 1.0f;
            }
            saved_model_render_flags = model_render_flags;
            model_render_flags |= 0x10;
            break;
        }
        set_constant_material(&color);
        draw_chunk_model_with_shape_motion(model, motion, (NJS_MOTION *)motion2, (f32)animation_frame);
        set_constant_material(&chunk_material_color_half_alpha_f32);
        model_render_flags = saved_model_render_flags;
        pop_matrix();
    }
}

#pragma fp_contract on

void TOKurage::run_task() {
    f32 y;
    VecCopy(&prev_position, &position);
    if (check_demo_mode() == 1) {
        debug_print_ranges();
        return;
    }
    if (motion != 0) {
        update_anim_phase();
    }
    y = __fmadds(3.2f, sin_table_lookup(bob_phase), bob_base.y);
    if (rising == 0) {
        lift = 5.0f * (y - position.y);
        if (lift < 0.1f) {
            lift = 0.1f;
        } else if (lift > 4.0f) {
            lift = 4.0f;
        }
        bob_speed = FUSED_MUL_ADD(2.0f, (0.01f * lift), 0.3f);
        velocity.y = __fmadds(0.1f, 0.027f * lift, velocity.y);
        velocity.y = velocity.y - 0.027f;
    } else {
        lift = -7.0f * (y - position.y);
        if (lift < 0.1f) {
            lift = 0.1f;
        } else if (lift > 4.0f) {
            lift = 4.0f;
        }
        bob_speed = __fmadds(2.0f, 0.1f * lift, 0.32f);
        velocity.y = __fnmsubs(0.5f, 0.027f * lift, velocity.y);
        velocity.y = velocity.y - 0.027f;
        bob_pos = bob_pos + bob_speed;
        if (bob_pos > 5.0f) {
            bob_pos = 0.0f;
            rising = 0;
        }
    }
    switch (state) {
    case KURAGE_HOVER:
        velocity.x *= 0.8f;
        velocity.z *= 0.8f;
        break;
    case KURAGE_DRIFT:
        if (rising == 0) {
            Vec dir;
            Vec out;
            dir.x = 2.0f * (0.0015f * __fmsubs(2.0f, (1.0f / 32768.0f) * (f32)rand(), 1.0f));
            dir.y = 0.0f;
            dir.z = __fmadds(2.0f, 0.0015f * ((1.0f / 32768.0f) * (f32)rand()), 0.05f);
            push_matrix_from(&identity_matrix);
            rotate_matrix_y(NULL, rotation.y);
            rotate_vector_by_matrix(NULL, &dir, &out);
            pop_matrices(1);
            velocity.x += out.x;
            velocity.z += out.z;
            velocity.x *= 0.72f;
            velocity.z *= 0.72f;
        } else {
            velocity.x *= 0.85f;
            velocity.z *= 0.85f;
        }
        break;
    case KURAGE_TURN:
        if (turn_dir == 0) {
            rotation.y = (f32)rotation.y + __fmadds(200.0f, (1.0f / 32768.0f) * (f32)rand(), 200.0f);
        } else {
            rotation.y = (f32)rotation.y - __fmadds(200.0f, (1.0f / 32768.0f) * (f32)rand(), 200.0f);
        }
        if (rising == 0) {
            Vec dir;
            Vec out;
            dir.x = 2.0f * (0.025f * __fmsubs(2.0f, (1.0f / 32768.0f) * (f32)rand(), 1.0f));
            dir.y = 0.0f;
            dir.z = __fmadds(2.0f, 0.025f * ((1.0f / 32768.0f) * (f32)rand()), 0.05f);
            push_matrix_from(&identity_matrix);
            rotate_matrix_y(NULL, rotation.y);
            rotate_vector_by_matrix(NULL, &dir, &out);
            pop_matrices(1);
            velocity.x += out.x;
            velocity.z += out.z;
            velocity.x *= 0.85f;
            velocity.z *= 0.85f;
        } else {
            velocity.x *= 0.75f;
            velocity.z *= 0.75f;
        }
        break;
    case KURAGE_RETURN_HOME: {
        Vec d;
        VecCopy(&d, &home);
        subtract_vector(&d, &position);
        normalize_vector(&d);
        d.x /= 5.0f;
        d.y /= 5.0f;
        d.z /= 5.0f;
        VecCopy(&velocity, &d);
        if (xyz_distance(&home, &position) < scale.y / 5.0f) {
            state = KURAGE_DRIFT;
        }
        break;
    }
    case KURAGE_VANISH: {
        Vec d;
        VecCopy(&d, &position);
        subtract_vector(&d, &home);
        normalize_vector(&d);
        d.x /= 5.0f;
        d.y /= 5.0f;
        d.z /= 5.0f;
        VecCopy(&velocity, &d);
        break;
    }
    }
    vec3_add_to(&position, &velocity);
    if (position.y > 12.0f + y) {
        position.y = 12.0f + y;
    } else if (position.y < y - 6.0f) {
        position.y = y - 6.0f;
    }
    if (timer != 0) {
        timer--;
    } else {
        switch (state) {
        case KURAGE_HOVER:
            state = KURAGE_DRIFT;
            timer = __fmadds(2.0f, 20.0f * ((1.0f / 32768.0f) * (f32)rand()), 20.0f);
            break;
        case KURAGE_DRIFT:
            if ((1.0f / 32768.0f) * (f32)rand() < 0.5f) {
                state = KURAGE_TURN;
                timer = __fmadds(50.0f, (1.0f / 32768.0f) * (f32)rand(), 50.0f);
                if ((1.0f / 32768.0f) * (f32)rand() < 0.5f) {
                    turn_dir = 0;
                } else {
                    turn_dir = 1;
                }
            } else {
                state = KURAGE_HOVER;
                timer = __fmadds(30.0f, (1.0f / 32768.0f) * (f32)rand(), 30.0f);
            }
            break;
        case KURAGE_TURN:
            if ((1.0f / 32768.0f) * (f32)rand() < 0.4f) {
                state = KURAGE_TURN;
                timer = __fmadds(50.0f, (1.0f / 32768.0f) * (f32)rand(), 50.0f);
                if ((1.0f / 32768.0f) * (f32)rand() < 0.5f) {
                    turn_dir = 0;
                } else {
                    turn_dir = 1;
                }
            } else {
                state = KURAGE_DRIFT;
                timer = __fmadds(2.0f, 30.0f * ((1.0f / 32768.0f) * (f32)rand()), 30.0f);
            }
            break;
        case KURAGE_RETURN_HOME:
            if (turn_dir == 0) {
                rotation.y = (f32)rotation.y + __fmadds(200.0f, (1.0f / 32768.0f) * (f32)rand(), 200.0f);
            } else {
                rotation.y = (f32)rotation.y - __fmadds(200.0f, (1.0f / 32768.0f) * (f32)rand(), 200.0f);
            }
            if (rising == 0) {
                push_matrix_from(&identity_matrix);
                rotate_matrix_y(NULL, rotation.y);
                pop_matrices(1);
            }
            if (xyz_distance(&home, &position) < scale.y / 5.0f) {
                state = KURAGE_DRIFT;
            }
            break;
        case KURAGE_VANISH: {
            Vec d;
            VecCopy(&d, &position);
            subtract_vector(&d, &home);
            normalize_vector(&d);
            d.x /= 5.0f;
            d.y /= 5.0f;
            d.z /= 5.0f;
            VecCopy(&velocity, &d);
            break;
        }
        }
    }
    check_player_distance();
    update_state();
    update_tilt();
    bob_phase += (s32)FUSED_MUL_ADD(40.0f, ((1.0f / 32768.0f) * (f32)rand()), 160.0f);
}

#pragma fp_contract reset

void TOKurage::init() {
    VecCopy(&bob_base, &position);
    VecCopy(&home, &position);
    velocity.x = 0.0f;
    velocity.y = 0.0f;
    velocity.z = 0.0f;
    lift = 0.0f;
    state = KURAGE_HOVER;
    rising = 0;
    timer = 30;
    bob_phase = 0;
    color.a = 1.0f;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
}

void TOKurage::debug_print_ranges() {
    if (is_current_room(this) == 1) {
        debug_printf_at(0x13001C, "VANISH_RENGE");
        debug_printf_at(0x13001D, "MOVE_RENGE");
        debug_printf_at(0x13001E, "REBIRTH_RENGE");
    }
}

void TOKurage::update_state() {
    if (is_any_player_within_radius_xz(scale.x * scale.x) == 1) {
        state = KURAGE_VANISH;
    }
}

void TOKurage::check_player_distance() {
    if ((xyz_distance(&home, &position) > scale.y) && (state != KURAGE_VANISH)) {
        state = KURAGE_RETURN_HOME;
    }
}

// Tilts the body toward this frame's movement (x by the z step, z by the
// x step), at most 0x40 a frame.
void TOKurage::update_tilt() {
    s32 old_rotation[3];
    copy_xyz(old_rotation, &rotation);
    rotation.x = (s32)(6000.0f * (position.z - prev_position.z));
    rotation.z = (s32)(-6000.0f * (position.x - prev_position.x));
    rotation.x = approach_angle_limited(old_rotation[0], rotation.x, 0x40);
    rotation.z = approach_angle_limited(old_rotation[2], rotation.z, 0x40);
}

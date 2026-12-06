#include "types.h"
#include "pso/object/fence/TOFenceBase.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/switch/TSwitch.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/ModelDrawContext.h>
#include <ginja/GinjaMaterial.h>
#include "pso/system/NinjaTypes.h"
#include <ginja/MatrixReflect.h>

// TSwitch.h declares is_current_floor_switch_set(u32); these callers saw a
// u16 id (clrlwi before the call), hence the (u16) below.

void TOFenceBase::update_demo() {}

void TOFenceBase::close() {}

void TOFenceBase::open() {}

TOFenceBase::TOFenceBase(TObject *parent) : TObjMapObject(parent) {
    object_state = FENCE_CLOSED;
    switch_id = -1;
    trigger_mode = FENCE_TRIGGER_NEVER;
    is_open = 0;
    texture_variant = 0;
}

TOFenceBase::~TOFenceBase() {}

// Closed, the fence loops its motion; open, it draws its root model in the
// root node's own pose.
void TOFenceBase::render() {
    NJS_OBJECT *node;

    if (update_object_view_visibility(view_range, model_radius) != 0) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        set_texture_list(texlist);
        if (is_open == 0) {
            draw_ginja_model_with_motion(model, motion, animation_frame);
        } else {
            node = model;
            push_matrix();
            post_translate_matrix(node->pos);
            rotate_matrix_z(NULL, node->ang[2]);
            rotate_matrix_x(NULL, node->ang[0]);
            rotate_matrix_y(NULL, node->ang[1]);
            scale_current_matrix(node->scl);
            draw_ginja_model(node->model);
            pop_matrix();
        }
        pop_matrix();
    }
}

void TOFenceBase::run_task() {
    f32 frame;
    f32 end_frame;

    if (check_demo_mode() == 1) {
        update_demo();
        return;
    }
    switch (object_state) {
    case FENCE_CLOSED:
        check_trigger();
        break;
    case FENCE_OPEN:
        update_trigger();
        break;
    }
    animation_frame += 1.0f;
    end_frame = animation_end_frame;
    frame = animation_frame;
    if (end_frame < frame) {
        animation_frame = frame - end_frame;
    }
}

// Open: closes once no player is within 100 or the switch is cleared.
void TOFenceBase::update_trigger() {
    switch (trigger_mode) {
    case FENCE_TRIGGER_NEVER:
        break;
    case FENCE_TRIGGER_PLAYER_NEAR:
        if (is_any_player_within_radius_xz(10000.0f) != 1) {
            close();
        }
        break;
    case FENCE_TRIGGER_SWITCH:
        if (is_current_floor_switch_set((u16)switch_id) != 1) {
            close();
        }
        break;
    }
    play_persistent_sound(0x4004C10F, this, &position, 0, 0);
}

// Closed: opens once a player is within 70 (FENCE_TRIGGER_PLAYER_NEAR) or the
// switch is set (FENCE_TRIGGER_SWITCH).
void TOFenceBase::check_trigger() {
    switch (trigger_mode) {
    case FENCE_TRIGGER_NEVER:
        break;
    case FENCE_TRIGGER_PLAYER_NEAR:
        if (is_any_player_within_radius_xz(4900.0f) == 1) {
            open();
        }
        break;
    case FENCE_TRIGGER_SWITCH:
        if (is_current_floor_switch_set((u16)switch_id) == 1) {
            open();
        }
        break;
    }
}

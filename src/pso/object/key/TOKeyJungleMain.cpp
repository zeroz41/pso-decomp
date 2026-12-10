#include "pso/system/BmlAccessors.h"
#include "types.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/NinjaTypes.h"
#include "pso/map/FloorArea.h"
#include "pso/object/key/TOKeyJungleMain.h"
#include "pso/npc/TObjNpcEnemy.h"
#include <ginja/TextureState.h>
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include <ginja/ModelDrawContext.h>
#include "pso/system/SoundEffect.h"
#include <ginja/DebugFont.h>
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjActionHelpers.h"
#include "pso/quest/QuestStoryFlags.h"
#include "ArrayCount.h"

const char *bm_obj_jungle_mkey_model_names[] = { "fe_obj_start_sw_naka.gj", "fe_obj_start_switch.gj", NULL };
const char *bm_obj_jungle_mkey_motion_names[] = { "fe_obj_start_sw_naka.njm", "fe_obj_start_switch.njm", NULL };
BmlResourceDescriptor bm_obj_jungle_mkey_resource_descriptor = {
    "bm_obj_jungle_mkey.bml", bm_obj_jungle_mkey_model_names, bm_obj_jungle_mkey_motion_names, 2, 2,
};
// clang-format off
CollisionBody TOKeyJungleMain_collision_body_parts[] = {
    { { 0.0f, 10.0f, 0.0f }, 5.0f, 5.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT | COLLISION_BODY_INTERACT, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on
const char *key_jungle_main_class_name = "TOKeyJungleMain";
BmlResource *key_jungle_main_static_model_resource;

TOKeyJungleMain::TOKeyJungleMain(TObject *parent, ObjectSetData *set_data) : TOKey(parent) {
    m_name = key_jungle_main_class_name;
    apply_object_set_data(set_data);
    init_switch_id();
    init_collision_body_parts(this, TOKeyJungleMain_collision_body_parts, 1);
    refresh_collision_body_centers(this);
    register_object_by_id();
    mode = KEY_MODE_ONCE;
    switch_id = set_params[0];
    if (switch_id < 0) {
        switch_id = 0;
    }
    if (switch_id > 2) {
        switch_id = 2;
    }
    switch_frame = 0.0f;
    sw_naka_frame = 0.0f;
}

TOKeyJungleMain::~TOKeyJungleMain() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TOKeyJungleMain::update_switch_off() {
    submit_cursor_target();
}

// Plays the switch motion once and loops the sw_naka motion.
void TOKeyJungleMain::update_switch_on() {
    NJS_MOTION *motion = get_bml_motion(key_jungle_main_static_model_resource, 1);

    switch_frame += 1.0f;
    if (switch_frame > (motion->nbFrame - 1)) {
        switch_frame = motion->nbFrame - 1;
    }
    motion = get_bml_motion(key_jungle_main_static_model_resource, 0);
    sw_naka_frame += 1.0f;
    if (sw_naka_frame > (motion->nbFrame - 1)) {
        sw_naka_frame = 0.0f;
    }
}

void TOKeyJungleMain::update_lock_state() {
    if (mode != KEY_MODE_NONE) {
        s32 was_on = is_on;

        if (get_story_flag_in_bank(game_difficulty_selection, story_flags[switch_id]) != 0) {
            is_on = 1;
        } else {
            is_on = 0;
        }
        if (was_on != is_on) {
            play_activate_sound();
        }
    }
}

void TOKeyJungleMain::send_switch_on() {
    set_story_flag_in_bank_or_send_quest_flag(game_difficulty_selection, story_flags[switch_id]);
}

void TOKeyJungleMain::render() {
    if (update_object_view_visibility(view_range, model_radius) == 1) {
        switch (is_on) {
        case 0:
            set_texture_list(get_bml_texlist(key_jungle_main_static_model_resource, 1));
            push_matrix();
            post_translate_matrix(&position.x);
            rotate_matrix_y(0, rotation.y);
            draw_ginja_object(get_bml_model(key_jungle_main_static_model_resource, 1));
            pop_matrix();
            return;
        case 1:
            set_texture_list(get_bml_texlist(key_jungle_main_static_model_resource, 1));
            push_matrix();
            post_translate_matrix(&position.x);
            rotate_matrix_y(0, rotation.y);
            draw_ginja_model_with_motion(get_bml_model(key_jungle_main_static_model_resource, 1),
                                         get_bml_motion(key_jungle_main_static_model_resource, 1), switch_frame);
            begin_effect_render();
            draw_ginja_model_with_motion(get_bml_model(key_jungle_main_static_model_resource, 0),
                                         get_bml_motion(key_jungle_main_static_model_resource, 0), sw_naka_frame);
            end_effect_render();
            pop_matrix();
            break;
        }
    }
}

void TOKeyJungleMain::debug_draw_key_id() {
    switch_id = set_params[0];
    if (switch_id < 0) {
        switch_id = 0;
    }
    if (switch_id > ARRAY_COUNT(story_flags) - 1) {
        switch_id = ARRAY_COUNT(story_flags) - 1;
    }
    set_debug_text_color(0xFF00FF);
    debug_printf_at(0x130020, "<- GLOBAL FLAG : %d", story_flags[switch_id]);
    set_debug_text_color(0xF0F0F0FF);
}

void TOKeyJungleMain::load_static_resource() {
    BmlResource *resource = new BmlResource(5, &bm_obj_jungle_mkey_resource_descriptor, 0, 0, NULL);

    key_jungle_main_static_model_resource = resource;
}

void TOKeyJungleMain::release_static_resource() {
    if (key_jungle_main_static_model_resource != NULL) {
        delete key_jungle_main_static_model_resource;
        key_jungle_main_static_model_resource = NULL;
    }
}

TObjBase *TOKeyJungleMain::create(ObjectSetData *set_data) {
    return new TOKeyJungleMain(tl_05, set_data);
}

void TOKeyJungleMain::play_activate_sound() {
    s32 sound = 0x4AD12;

    switch (get_current_floor_area()) {
    case AREA_SEASIDE_NIGHT:
        sound = 0x4004AD12;
        break;
    case AREA_TOWER:
        sound = 0x4004AD12;
        break;
    }
    play_sound_effect(sound, &position, 0, 0);
}

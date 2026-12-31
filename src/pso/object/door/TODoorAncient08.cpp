#include "pso/quest/QuestFloorDesignation.h"
#include "pso/map/FloorPopulation.h"
#include "pso/object/door/TODoorAncient08.h"

#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/map/FloorArea.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/network/TLobby.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/object/fence/TOBarrierEnergy01.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/object/switch/TSwitch.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjAction.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include <ginja/ModelDrawContext.h>
#include "pso/system/NinjaTypes.h"
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixReflect.h>
#include "ArrayCount.h"
#include "pso/system/scene/OfflineGameScene.h"
#include "pso/network/protocol/subcmd_6x_player.h"

const char *fs_obj_o_door06l_model_names[] = { "fs_obj_o_door06l.gj", NULL };
const char *fs_obj_o_door06l_motion_names[] = { "fs_obj_o_door06l.njm", NULL };
BmlResourceDescriptor door_ancient08_resource_descriptor = {
    "fs_obj_o_door06l.bml", fs_obj_o_door06l_model_names, fs_obj_o_door06l_motion_names, 1, 1,
};

const char *door_ancient08_class_name = "TODoorAncient08";

// clang-format off
static CollisionBody door_ancient08_collision_body[1] = {
    { { 0.0f, 20.0f, 0.0f }, 10.0f, 20.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT },
};
// clang-format on

BmlResource *TODoorAncient08::bml_resource;
NJS_TEXLIST **TODoorAncient08::texture_lists;

TODoorAncient08::TODoorAncient08(TObject *parent, ObjectSetData *set_data) : TODoor(parent) {
    m_name = door_ancient08_class_name;
    apply_object_set_data(set_data);
    texlist = texture_lists[0];
    model = bml_resource->models[0].model;
    motion = bml_resource->motions[0].motion;
    animation_end_frame = (f32)motion->nbFrame - 1.0f;
    animation_step = animation_end_frame / 30.0f;
    init_collision_body_parts(door_ancient08_collision_body, 1);
    refresh_collision_body_centers(this);
    register_object_by_id();
    if (set_params[0] < 0) {
        set_params[0] = 0;
    } else if (set_params[0] > 252) {
        set_params[0] = 252;
    }
    init_door_switch_binding();
    extra_switch_ids[0] = set_params[0] + 1;
    extra_switch_ids[1] = set_params[0] + 2;
    extra_switch_ids[2] = set_params[0] + 3;
    all_switches_set = 0;
    pad_e0 = 0;
    is_open = 0;
    pad_e8 = 0;
}

TODoorAncient08::~TODoorAncient08() {
    unregister_object_by_id();
    free_collision_body_parts();
}

void TODoorAncient08::load_resources() {
    BmlResource *resource = new BmlResource(1, &door_ancient08_resource_descriptor, 0, 0, NULL);
    bml_resource = resource;
    texture_lists = new NJS_TEXLIST *[2];
    texture_lists[0] = bml_resource->models[0].texlist;
    texture_lists[1] = LoadPvmFileTls("fs_obj_o_door06l_r.gvm");
}

void TODoorAncient08::destroy() {
    if (texture_lists != NULL) {
        free_if_valid(texture_lists[1]);
        if (texture_lists != NULL) {
            delete[] texture_lists;
            texture_lists = NULL;
        }
    }
    if (bml_resource != NULL) {
        delete bml_resource;
        bml_resource = NULL;
    }
}

TObjBase *TODoorAncient08::create(ObjectSetData *set_data) {
    return new TODoorAncient08(tl_05, set_data);
}

void TODoorAncient08::update_closed() {
    if ((door_flags & DOOR_FLAG_UNLOCKED) && is_any_player_within_radius_xz(4900.0f) == 1) {
        object_state = DOOR_OPENING;
        texlist = texture_lists[0];
        set_collision_body_flags(0, COLLISION_BODY_IGNORE_PLAYER);
        is_open = 1;
        switch (get_current_floor_area()) {
        case AREA_CAVE1:
        case AREA_CAVE2:
        case AREA_CAVE3:
            play_sound_effect(0x42807, &position, 0, 0);
            break;
        case AREA_MINE1:
        case AREA_MINE2:
            play_sound_effect(0x4004BC01, &position, 0, 0);
            break;
        case AREA_RUINS1:
        case AREA_RUINS2:
        case AREA_RUINS3:
            play_sound_effect(0x4004B708, &position, 0, 0);
            break;
        case AREA_PIONEER2_EP1:
        case AREA_LOBBY:
            break;
        }
    }
}

void TODoorAncient08::update_open() {
    if (door_flags & DOOR_FLAG_UNLOCKED) {
        texlist = texture_lists[0];
        if (is_any_player_within_radius_xz(10000.0f) == 1) {
            return;
        }
        object_state = DOOR_CLOSING;
        clear_collision_body_flags(0, COLLISION_BODY_IGNORE_PLAYER);
        is_open = 0;
        switch (get_current_floor_area()) {
        case AREA_CAVE1:
        case AREA_CAVE2:
        case AREA_CAVE3:
            play_sound_effect(0x42807, &position, 0, 0);
            break;
        case AREA_MINE1:
        case AREA_MINE2:
            play_sound_effect(0x4004BC01, &position, 0, 0);
            break;
        case AREA_RUINS1:
        case AREA_RUINS2:
        case AREA_RUINS3:
            play_sound_effect(0x4004B708, &position, 0, 0);
            break;
        case AREA_PIONEER2_EP1:
        case AREA_LOBBY:
            break;
        }
    } else {
        object_state = DOOR_CLOSING;
        texlist = texture_lists[1];
        clear_collision_body_flags(0, COLLISION_BODY_IGNORE_PLAYER);
        is_open = 0;
    }
}

void TODoorAncient08::update_demo() {}

void TODoorAncient08::render() {
    if (update_object_view_visibility(view_range, model_radius) != 0 && is_in_view_depth(30.0f)) {
        switch (object_state) {
        case DOOR_OPENING:
        case DOOR_CLOSING:
            push_matrix();
            post_translate_matrix(&position.x);
            rotate_matrix_y(NULL, rotation.y);
            set_texture_list(texlist);
            draw_ginja_model_with_motion(model, motion, animation_frame);
            pop_matrix();
            return;
        case DOOR_OPEN:
            push_matrix();
            post_translate_matrix(&position.x);
            rotate_matrix_y(NULL, rotation.y);
            set_texture_list(texlist);
            draw_ginja_model_with_motion(model, motion, animation_end_frame - 1.0f);
            pop_matrix();
            return;
        case DOOR_CLOSED:
            draw_switch_lights();
            break;
        }
    }
}

void TODoorAncient08::draw_switch_lights() {
    s32 on[4];
    NJS_OBJECT *pairs[4][2];
    NJS_OBJECT *root;
    u8 lit = 0;
    u8 set;
    NJS_OBJECT **pair;
    s32 i;
    root = model;
    pairs[0][0] = root->child->child;
    pairs[0][1] = root->child->child->sibling;
    pairs[1][0] = root->child->child->sibling->sibling;
    pairs[1][1] = root->child->child->sibling->sibling->sibling;
    pairs[2][0] = root->child->sibling;
    pairs[2][1] = root->child->sibling->sibling->sibling;
    pairs[3][0] = root->child->sibling->sibling;
    pairs[3][1] = root->child->sibling->sibling->sibling->sibling;
    if (is_current_floor_switch_set((u16)switch_id) || (door_flags & DOOR_FLAG_UNLOCKED)) {
        lit = 1;
    }
    on[0] = lit;
    set = 0;
    if (is_current_floor_switch_set(extra_switch_ids[0]) || (door_flags & DOOR_FLAG_UNLOCKED)) {
        set = 1;
    }
    on[1] = set;
    set = 0;
    if (is_current_floor_switch_set(extra_switch_ids[1]) || (door_flags & DOOR_FLAG_UNLOCKED)) {
        set = 1;
    }
    on[2] = set;
    set = 0;
    if (is_current_floor_switch_set(extra_switch_ids[2]) || (door_flags & DOOR_FLAG_UNLOCKED)) {
        set = 1;
    }
    on[3] = set;
    push_matrix();
    set_texture_list(reinterpret_cast<NJS_TEXLIST *>(texture_lists[1]));
    post_translate_matrix(&position.x);
    post_translate_matrix(root->pos);
    rotate_matrix_y(NULL, rotation.y);
    draw_ginja_model(root->model);
    draw_ginja_model(root->child->model);
    begin_effect_render();
    for (i = 0; i < ARRAY_COUNT(on); i++) {
        if (on[i] != 0) {
            set_texture_list(reinterpret_cast<NJS_TEXLIST *>(texture_lists[0]));
        } else {
            set_texture_list(reinterpret_cast<NJS_TEXLIST *>(texture_lists[1]));
        }
        push_matrix();
        pair = pairs[i];
        post_translate_matrix(pair[0]->pos);
        draw_ginja_model(pair[0]->model);
        pop_matrix();
        push_matrix();
        post_translate_matrix(pair[1]->pos);
        draw_ginja_model(pair[1]->model);
        pop_matrix();
    }
    end_effect_render();
    pop_matrix();
}

void TODoorAncient08::update_door_switch_state() {
    QuestObjectEntry state;
    switch (lock_mode) {
    case LOCK_UNLOCKED:
        play_open_sound();
        door_flags |= DOOR_FLAG_UNLOCKED;
        return;
    case LOCK_SWITCH:
        if (is_current_floor_switch_set((u16)switch_id) == 1 && is_current_floor_switch_set(extra_switch_ids[0]) == 1 &&
            is_current_floor_switch_set(extra_switch_ids[1]) == 1 &&
            is_current_floor_switch_set(extra_switch_ids[2]) == 1) {
            play_open_sound();
            door_flags |= DOOR_FLAG_UNLOCKED;
            all_switches_set = 1;
            return;
        }
        door_flags &= ~DOOR_FLAG_UNLOCKED;
        all_switches_set = 0;
        return;
    case LOCK_SWITCH_LATCH:
        if (is_current_floor_switch_set((u16)switch_id) == 1 && is_current_floor_switch_set(extra_switch_ids[0]) == 1 &&
            is_current_floor_switch_set(extra_switch_ids[1]) == 1 &&
            is_current_floor_switch_set(extra_switch_ids[2]) == 1) {
            play_open_sound();
            door_flags |= DOOR_FLAG_UNLOCKED;
            if (set_entry != NULL && access_object_saved_state(&state, 1) != 0) {
                state.flags = 1;
                door_ancient08_sync_state(&state);
                access_object_saved_state(&state, 0);
            }
        }
        return;
    default:
        door_flags &= ~DOOR_FLAG_UNLOCKED;
        break;
    }
}

void TODoorAncient08::play_open_sound() {
    if (!(door_flags & DOOR_FLAG_UNLOCKED)) {
        switch (get_current_floor_area()) {
        case AREA_PIONEER2_EP1:
            play_sound_effect(0x42A04, &position, 0, 0);
            break;
        case AREA_FOREST1:
        case AREA_FOREST2:
            play_sound_effect(0x4BC07, &position, 0, 0);
            break;
        case AREA_CAVE1:
        case AREA_CAVE2:
        case AREA_CAVE3:
            play_sound_effect(0x42807, &position, 0, 0);
            break;
        case AREA_MINE1:
        case AREA_MINE2:
            play_sound_effect(0x4004BC00, &position, 0, 0);
            break;
        case AREA_RUINS1:
        case AREA_RUINS2:
        case AREA_RUINS3:
            play_sound_effect(0x4004BC07, &position, 0, 0);
            break;
        case AREA_LOBBY:
            break;
        }
    }
}

s32 TODoorAncient08::init_door_switch_binding() {
    switch_id = set_params[0];
    if (switch_id > 256) {
        lock_mode = LOCK_LOCKED;
    } else if (switch_id < 0) {
        lock_mode = LOCK_UNLOCKED;
    } else if (set_params[2] < 0 && (get_main_phase() == MAIN_PHASE_ONLINE || is_split_screen() == 1)) {
        lock_mode = LOCK_SWITCH_LATCH;
    } else {
        lock_mode = LOCK_SWITCH;
    }
    return switch_id;
}

void TODoorAncient08::apply_saved_state(QuestObjectEntry *state, s32) {
    if (state->flags == 1) {
        door_flags |= DOOR_FLAG_UNLOCKED;
    }
}

// Sends the 6x0B object-state message for the saved state (or src when given).

void TODoorAncient08::door_ancient08_sync_state(QuestObjectEntry *source) {
    QuestObjectEntry state;
    FloorObjectSetRow *entry;
    if (source != NULL) {
        state = *source;
    } else {
        access_object_saved_state(&state, 1);
    }
    entry = (FloorObjectSetRow *)set_entry;
    if (entry != NULL) {
        G_UpdateObjectState_6x0B pkt;
        init_collision_subcommand_header(&pkt);
        pkt.entity_id = entity_id;
        pkt.flags = state.flags;
        pkt.object_index = entry->placement.set_index;
        send_object_state(&pkt);
    }
}

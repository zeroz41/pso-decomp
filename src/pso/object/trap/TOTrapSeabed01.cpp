#include "pso/system/memory.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/system/BmlAccessors.h"
#include "pso/object/base/AttackKind.h"
#include "pso/render/GinjaTexture.h"
#include "AngleUnits.h"
#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/TObjAction.h"
#include "pso/object/trap/TOTrap.h"
#include "pso/object/trap/TOTrapSeabed01.h"
#include "pso/object/TObjChip.h"
#include "pso/object/seabed/TObjSuisoChip.h"
#include "pso/object/door/TObjDoorJung.h"
#include <ginja/TextureState.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/render/CameraCapture.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/player/PlayerCommands.h"
#include "pso/boss/volopt/TObjVoloptCage.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/render/TEffParticleModelListCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/audio/SoundRequests.h"
#include <ginja/DebugFont.h>
#include <ginja/MatrixReflect.h>
#include "pso/map/FloorArea.h"
#include <ginja/MatrixVector.h>
#include "pso/network/client_id.h"
#include <ginja/GinjaMaterial.h>
#include "pso/render/GinjaUvScroll.h"
#include <ginja/ModelDrawContext.h>
#include "pso/render/NinjaUtil.h"
#include "pso/render/render_util.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/MatrixStack.h>
#include "pso/system/SoundEffect.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/vector.h"
#include <dolphin/base/PPCArch.h>
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/system/GameModeQueries.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/system/scene/OfflineGameScene.h"

const char *seabed_trap_model_filenames[] = {
    "obj_o_seaturigane2.gj",
    "obj_o_seaturigane2_hahen01.gj",
    "obj_o_seaturigane2_hahen02.gj",
    NULL,
};
const char *seabed_trap_motion_filenames[] = { "obj_o_seaturigane2.njm", NULL };
BmlResourceDescriptor seabed_trap_resource_descriptor = {
    "bm_obj_seabed_turigane.bml", seabed_trap_model_filenames, seabed_trap_motion_filenames, 3, 1,
};
CollisionBody seabed_trap_collision_body = {
    { 0.0f, 20.0f, 0.0f },
    14.0f,
    0.0f,
    COLLISION_SHAPE_SPHERE,
    COLLISION_BODY_HIGH | COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_NO_RESPONSE_NPC |
        COLLISION_BODY_NO_RESPONSE_ENEMY | COLLISION_BODY_NO_RESPONSE_OBJECT | COLLISION_BODY_NO_RESPONSE_ATTACK |
        COLLISION_BODY_OBJECT | COLLISION_BODY_NO_LOCK_ON,
    { 0.0f, 0.0f, 0.0f },
    0.0f,
};
SeabedTrapFragmentSpawn seabed_trap_fragment_spawns[6] = {
    { 2, { 9.0f, 21.0f, 9.0f }, -ANGLE_DEGREES(135) },
    { 2, { 9.0f, 21.0f, -9.0f }, -ANGLE_DEGREES(45) },
    { 2, { -9.0f, 21.0f, 9.0f }, ANGLE_DEGREES(135) },
    { 2, { -9.0f, 21.0f, -9.0f }, ANGLE_DEGREES(45) },
    { 1, { -4.0f, 0.0f, -4.0f }, 0 },
    { 1, { 4.0f, 0.0f, 4.0f }, ANGLE_DEGREES(180) },
};
static const TObjChipParams trap_seabed01_transform_params = {
    0.35f, 0.07f, 0.54f, { 0.0f, 0.0f, 0.0f }, { 2.5f, 6.5f, 2.5f }, { 0x300, 0x250, 0x300 }, 1, 60, 0.0f, 1.0f,
    0,     0,     0x11,
};
static const s32 trap_seabed01_param_index_table[6] = { 0, 1, 2, 3, 4, 5 };
const char *TOTrapSeabed01_class_name = "TOTrapSeabed01";

BmlResource *trap_seabed01_bml_resource;
NJS_TEXLIST *trap_seabed01_texture_file;
NJS_OBJECT *trap_seabed01_ginja_model;
s32 effect_uv_scroll_last_tick;
s32 seabed01_ginja_mesh_index;

TOTrapSeabed01::TOTrapSeabed01(TObject *parent, ObjectSetData *set_data) : TOTrap(parent) {
    m_name = TOTrapSeabed01_class_name;
    apply_object_set_data(set_data);
    model = get_bml_model(trap_seabed01_bml_resource, 0);
    current_motion = get_bml_motion(trap_seabed01_bml_resource, 0);
    play_speed = 1.0f;
    frame = 0.0f;
    clamp_params_and_init();
    init_collision_body_parts(&seabed_trap_collision_body, 1);
    refresh_collision_body_centers(this);
    this->register_object_by_id();
    actorFlags |= ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_ENEMY | ACTOR_FLAG_OBJECT;
    pad_344 = 0;
    sound_handle = -1;
}

TOTrapSeabed01::~TOTrapSeabed01() {
    unregister_object_by_id();
    free_collision_body_parts();
}

void TOTrapSeabed01::apply_saved_state(QuestObjectEntry *state, s32 live) {
    if (state->flags == MODE_DESTROYED) {
        if (live == 1) {
            this->play_sounds();
        }
        if (sound_handle >= 0) {
            stop_sound_request(sound_handle);
            sound_handle = -1;
        }
        release_trapped_player();
        finish_set_entry();
        queue_destruction();
    }
}

void TOTrapSeabed01::load_resources() {
    BmlResource *resource = new BmlResource(5, &seabed_trap_resource_descriptor, 0, 0, NULL);
    trap_seabed01_bml_resource = resource;
    trap_seabed01_texture_file = LoadPvmFileTls("obj_seabed_turigane.gvm");
    trap_seabed01_ginja_model = find_object_node(get_bml_model(trap_seabed01_bml_resource, 0), 5);
    effect_uv_scroll_last_tick = 0;
    seabed01_ginja_mesh_index = -1;
    if (trap_seabed01_texture_file != NULL) {
        seabed01_ginja_mesh_index = find_texture_entry_by_name(trap_seabed01_texture_file, "apk_o064_seaturigane03");
    }
}

void TOTrapSeabed01::free_static_resources() {
    if (trap_seabed01_texture_file != NULL) {
        release_texture_list(trap_seabed01_texture_file);
        safe_free(trap_seabed01_texture_file);
        trap_seabed01_texture_file = NULL;
    }
    if (trap_seabed01_bml_resource != NULL) {
        delete trap_seabed01_bml_resource;
        trap_seabed01_bml_resource = NULL;
    }
}

TObjBase *TOTrapSeabed01::create(ObjectSetData *set_data) {
    return new TOTrapSeabed01(tl_05, set_data);
}

void TOTrapSeabed01::clamp_params_and_init() {
    f32 speed;
    if (0.1f > scale.x) {
        speed = 0.1f;
    } else if (10.0f < scale.x) {
        speed = 10.0f;
    } else {
        speed = scale.x;
    }
    scale.x = speed;
    {
        s32 r;
        s32 v = set_params[0];
        if (v < 1) {
            r = 1;
        } else {
            r = 60;
            if (v <= 60) {
                r = v;
            }
        }
        set_params[0] = r;
    }
    {
        s32 r;
        s32 v = set_params[1];
        if (v < 0) {
            r = 0;
        } else {
            r = 1;
            if (v <= 1) {
                r = v;
            }
        }
        set_params[1] = r;
    }
    mode = MODE_FIND_TARGET;
    range = 15.0f;
    dist = 15.0f;
    strike_timer = (s32)(30.0f * (f32)set_params[0]);
    if (set_params[1] != 0) {
        projected = 1;
    } else {
        projected = 0;
    }
    play_speed = scale.x;
    if (scale.y < 0.0f) {
        scale.y = 0.0f;
    }
    payload.power = scale_by_table_value(scale.y);
    {
        s32 r;
        s32 v = set_params[2];
        if (v < 0) {
            r = 0;
        } else {
            r = 5;
            if (v <= 5) {
                r = v;
            }
        }
        set_params[2] = r;
    }
    payload.kind = trap_seabed01_param_index_table[set_params[2]];
}

void TOTrapSeabed01::update_effects() {}

void TOTrapSeabed01::render() {
    if (TMainTask::get_render_pass() == 1) {
        return;
    }
    if (projected != 0 && !is_split_screen() && TEffParticleModelListCtrl::enqueue_in_instance(this) != 0) {
        return;
    }
    if (visible != 1) {
        return;
    }
    switch (mode) {
    case MODE_FIND_TARGET:
    case MODE_SPOTTED:
        draw();
        break;
    case MODE_SPRINGING:
    case MODE_HOLDING:
        render_effect_layers();
        break;
    }
}

void TOTrapSeabed01::draw() {
    if (is_split_screen_active() != 1 || projected == 0) {
        set_depth_buffer_settings_3();
        set_draw_list_mask(1);
        begin_effect_render();
        set_texture_list(trap_seabed01_texture_file);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        draw_object_tree(model);
        pop_matrix();
        end_effect_render();
        restore_draw_list_mask();
        restore_saved_depth_alpha_state();
    }
}

void TOTrapSeabed01::draw_object_tree(NJS_OBJECT *object) {
    u32 flags;
    do {
        flags = object->evalflags;
        push_matrix();
        if (!(flags & 1)) {
            post_translate_matrix(object->pos);
        }
        if (!(flags & 2)) {
            rotate_matrix_by_node_angles(object->ang, flags & 0x20);
        }
        if (!(flags & 4)) {
            scale_current_matrix(object->scl);
        }
        if (!(flags & 8)) {
            if (projected != 0) {
                setup_particle_tev(0);
                set_texture_list(trap_seabed01_texture_file);
                load_projection_tex_matrix(ANGLE_DEGREES(5));
                draw_ginja_model(object->model);
                reset_particle_tev();
            } else {
                draw_ginja_model(object->model);
            }
        }
        if (!(flags & 0x10) && object->child != NULL) {
            draw_object_tree(object->child);
        }
        pop_matrix();
        object = object->sibling;
    } while (object != NULL);
}

void TOTrapSeabed01::render_effect_layers() {
    set_texture_list(trap_seabed01_texture_file);
    if (actor_frame_tick != effect_uv_scroll_last_tick) {
        if (trap_seabed01_ginja_model != NULL && seabed01_ginja_mesh_index != -1) {
            scroll_ginja_mesh_uvs(trap_seabed01_ginja_model->ginja_model, 0, -20, seabed01_ginja_mesh_index, 1);
            PPCSync();
        }
        effect_uv_scroll_last_tick = actor_frame_tick;
    }
    set_model_node_callback(trigger_by_id);
    push_matrix();
    post_translate_matrix(&position.x);
    rotate_matrix_y(NULL, rotation.y);
    set_depth_buffer_settings_3();
    set_draw_list_mask(1);
    draw_ginja_model_with_motion(model, current_motion, frame);
    restore_draw_list_mask();
    restore_saved_depth_alpha_state();
    begin_effect_render();
    set_depth_buffer_settings_1();
    set_draw_list_mask(2);
    draw_ginja_model_with_motion(model, current_motion, frame);
    restore_draw_list_mask();
    restore_saved_depth_alpha_state();
    end_effect_render();
    pop_matrix();
    set_model_node_callback(NULL);
}

// The model node callback of render_effect_layers: the glowing node draws
// with the effect render state.
void TOTrapSeabed01::trigger_by_id(NJS_OBJECT *node) {
    if (node == trap_seabed01_ginja_model) {
        begin_effect_render();
    } else {
        end_effect_render();
    }
}

void TOTrapSeabed01::update_springing() {
    frame += play_speed;
    if (frame > (current_motion->nbFrame - 1)) {
        frame = (current_motion->nbFrame - 1);
        mode = MODE_HOLDING;
        calc_attach_pos();
        clear_collision_body_flags(0, COLLISION_BODY_HIGH | COLLISION_BODY_NO_RESPONSE_PLAYER |
                                          COLLISION_BODY_NO_RESPONSE_NPC | COLLISION_BODY_NO_RESPONSE_ENEMY |
                                          COLLISION_BODY_NO_RESPONSE_OBJECT | COLLISION_BODY_NO_RESPONSE_ATTACK |
                                          COLLISION_BODY_NO_LOCK_ON);
        set_collision_body_flags(0, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY);
        clear_actor_flags(ACTOR_FLAG_UNTARGETABLE);
        check_hold_player();
    }
}

void TOTrapSeabed01::update_holding() {
    if (--strike_timer < 0) {
        bodies->radius = 15.0f;
        set_collision_body_flags(0, COLLISION_BODY_NO_RESPONSE_PLAYER);
        clear_hit_actors();
        this->check_player_collisions();
        deliver_attack_hits(1.0f);
        receive_physical_attack(target, 1.0f);
    }
    submit_cursor_candidate(this, -1);
}

void TOTrapSeabed01::check_hold_player() {
    TObjPlayer *held;
    f32 distance;
    target = NULL;
    player = find_nearest_visible_player(NULL, range);
    if (player != NO_ENTITY_ID) {
        held = get_player_by_client_id(player);
        target = held;
        if (target != NULL) {
            distance = horizontal_distance_squared(&target->position, &position);
            dist -= held->get_body_radius(0);
            if (distance < dist * dist) {
                if (is_split_screen_active() == 1) {
                    send_6x2C_impose_hold(dist, held, &position, -1, 0);
                } else if (player == local_client_id) {
                    send_6x2C_impose_hold(dist, held, &position, -1, 0);
                }
                play_floor_sound(0);
                return;
            }
            player = NO_ENTITY_ID;
            target = NULL;
        }
    }
}

int TOTrapSeabed01::deliver_attack_hits(f32) {
    s32 i;
    TObjAction *chara;
    for (i = 0; i < 16; i++) {
        chara = TObjPlayer::get_hit_actor(i);
        if (is_valid_and_active(chara) && chara->has_name(TObjPlayer_name)) {
            chara->receive_direct_attack(this, payload, NULL, -1, -1);
            if (payload.kind < ATTACK_KIND_DARK) {
                chara->apply_knockback_from_attacker(this, 0.0f);
            }
        }
    }
    return 1;
}

void TOTrapSeabed01::play_sounds() {
    f32 m[3][4];
    TObjChipSpawnParams params;
    SeabedTrapFragmentSpawn *fragment;
    s32 i;
    TObjChip::copy_transform(&params, const_cast<TObjChipParams *>(&trap_seabed01_transform_params));
    params.chip.textures = trap_seabed01_texture_file;
    for (i = 0; i < ARRAY_COUNT(seabed_trap_fragment_spawns); i++) {
        fragment = &seabed_trap_fragment_spawns[i];
        VecCopy(&params.chip.pos, &fragment->pos);
        params.chip.model = get_bml_model(trap_seabed01_bml_resource, fragment->model);
        params.angle_y = fragment->angle_y;
        new TObjSuisoChip(this, &params);
        Vec v = params.chip.pos;
        v.y = 0.0f;
        set_matrix_identity(m);
        translate_matrix_vec3(m, &position);
        rotate_matrix_y(m, rotation.y);
        matrix_mult_vec(m, &v, &v);
        TParticleCtrl *particle = spawn_particle_effect(&v, 139);
        if (particle != NULL) {
            particle->set_scale(0.5f, 0.5f);
        }
    }
    play_floor_sound(1);
}

f32 TOTrapSeabed01::receive_physical_attack(TObjAction *attacker, f32 damage) {
    release_trapped_player();
    return TOTrap::receive_physical_attack(attacker, damage);
}

// Lets the held player go (the twin of TOTrapAncient01::release_trapped_player).
void TOTrapSeabed01::release_trapped_player() {
    TObjPlayer *held;
    if (is_split_screen_active() == 1) {
        if (target != NULL) {
            held = get_player_by_client_id(target->get_entity_id());
            if (held != NULL) {
                if (held->has_movement_hold()) {
                    send_release_hold(held);
                }
                enable_actions(held);
            }
        }
    } else if (target != NULL && local_client_id == target->get_entity_id()) {
        held = get_player_by_client_id(local_client_id);
        if (held != NULL && held->has_movement_hold()) {
            send_release_hold(held);
        }
    }
}

// Plays the trap's sound for the floor: 0 when it grabs a player, 1 when it breaks.
void TOTrapSeabed01::play_floor_sound(s32 which) {
    const s32 sounds[4][2] = {
        { 0x4B71E, 0x4BC16 },
        { 0x4004B71E, 0x4004BC16 },
        { 0x4004B71E, 0x4004BC16 },
        { 0x4004B71E, 0x4004BC16 },
    };
    switch (get_current_floor_area()) {
    case AREA_CENTRAL_CONTROL_AREA:
    case AREA_JUNGLE_NORTH:
    case AREA_JUNGLE_EAST:
    case AREA_MOUNTAIN:
    case AREA_SEASIDE:
        sound_handle = play_sound_effect(sounds[0][which], &position, 0, 0);
        break;
    case AREA_SEABED_UPPER:
    case AREA_SEABED_LOWER:
        sound_handle = play_sound_effect(sounds[1][which], &position, 0, 0);
        break;
    case AREA_SEASIDE_NIGHT:
        sound_handle = play_sound_effect(sounds[2][which], &position, 0, 0);
        break;
    case AREA_TOWER:
        sound_handle = play_sound_effect(sounds[3][which], &position, 0, 0);
        break;
    }
}

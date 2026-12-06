#pragma defer_codegen off
#include "pso/enemy/EnemyMovement.h"
#include "pso/quest/TQuestManager.h"
#include <ginja/MatrixStack.h>
#include "types.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/vector.h"
#include "pso/npc/TObjNpcBase.h"
#include "pso/player/TPlyDispData.h"
#include "pso/npc/TObjNpcFemaleBase.h"
#include "pso/system/task/TObject.h"
#include "pso/camera/TCameraConversation.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/npc/TNpcPlayer.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerCommands.h"
#include "pso/quest/TQuestThread.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include <ginja/TextureState.h>
#include "pso/object/base/TObjChara.h"
#include "pso/map/FloorArea.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/network/TGameProtocol.h"
#include "pso/system/byteswap.h"
#include "pso/npc/TObjNpcBringer.h"
#include "pso/npc/TObjNpcEnemy.h"
#include <ginja/MatrixStack.h>
#include "pso/object/base/ActorCollision.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/system/SoundEffect.h"
#include "pso/camera/TCameraFollow.h"
#include "pso/network/client_id.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixVector.h>
#include "pso/render/render_util.h"
#include "pso/render/model_render_state.h"
#include "pso/enemy/EnemyTargeting.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/render/render_util.h"
#include "pso/render/model_render_state.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixVector.h>
#include <ginja/MatrixReflect.h>
#include <ginja/DebugFont.h>
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/enemy/EnemyTargeting.h"
#include "pso/object/CursorAction.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"

const char *TObjNpcBase::class_name = "TObjNpcBase";

#pragma pool_data off

void TObjNpcBase::vfunc_92() {}

void TObjNpcBase::vfunc_91() {}

void TObjNpcBase::draw_debug_info() {
    home_rotation_y = rotation.y;
    uses_area_flags = 0;
    if (1000.0f <= parameters[1]) {
        uses_area_flags = 1;
        disp_on_flag = parameters[1] - 1000.0f;
    } else {
        disp_on_flag = parameters[1];
    }
    if (1000.0f <= parameters[2]) {
        uses_area_flags = 1;
        disp_off_flag = parameters[2] - 1000.0f;
    } else {
        disp_off_flag = parameters[2];
    }
    message_label = parameters[4];
    object_number = parameters[3];
    set_debug_text_color(0xFF00FF);
    debug_printf_at(0x1A001D, "<- DISP ON FLAG NO : %4.0f", parameters[1]);
    debug_printf_at(0x1A001E, "<- DISP OFF FLAG NO: %4.0f", parameters[2]);
    debug_printf_at(0x1A001F, "<- OBJECT NUMBER : %4d", object_number);
    debug_printf_at(0x1A0020, "<- MESSAGE LABEL : %4d", message_label);
    set_debug_text_color(0xF0F0F0FF);
}

#pragma pool_data reset

player_stats npc_default_battle_stats = { { 0 }, 0, 20.0f, 0.0f, 0, 0, 0 };
EnemyMoveParams npc_movement_parameters = { 100.0f, 0.5f, 0x400 };
CollisionBody npc_base_collision_body_desc = { { 0.0f, 10.0f, 0.0f },
                                               5.0f,
                                               0.0f,
                                               COLLISION_SHAPE_SPHERE,
                                               COLLISION_BODY_ENABLED | COLLISION_BODY_LOW |
                                                   COLLISION_BODY_NO_RESPONSE_NPC | COLLISION_BODY_OBJECT |
                                                   COLLISION_BODY_INTERACT };

void TObjNpcBase::setup_common() {
    set_motion_params(&npc_default_battle_stats);
    movementParameters = &npc_movement_parameters;
    init_collision_body_parts(this, &npc_base_collision_body_desc, 1);
    register_object_by_id();
    update_prev_position();
    copy_position();
    apply_set_params(0, 1);
}

void TObjNpcBase::interact(u16 client) {
    TObjPlayer *player;

    if (message_label > 0) {
        if (client == local_client_id) {
            player = get_player_by_client_id(client);
            if ((player != NULL) && (mode != NPC_MODE_CONVERSATION)) {
                mode = NPC_MODE_CONVERSATION;
                phase = NPC_CONVERSATION_FACE_PLAYER;
                interactor = client;
                targetId = client;
                target = player;
                if ((s32)targetId == local_client_id) {
                    send_impose_hold(player, -1);
                }
                request_action(NPC_MOTION_WALK);
                move_timer = 0;
            }
        } else {
            interactor = NO_ENTITY_ID;
            targetId = NO_ENTITY_ID;
        }
    }
}

void TObjNpcBase::debug_draw_talk() {
    if (has_interactor() && (get_player_by_client_id(interactor) != NULL)) {
        debug_printf_at(0x1A0020, "TALK");
    }
}

void TObjNpcBase::apply_set_params(s32 min_variant, s32 max_variant) {
    s32 current = variant;
    if (current <= min_variant) {
        variant = min_variant;
    } else if (max_variant <= current) {
        variant = max_variant;
    }
    if (1000.0f <= parameters[1]) {
        uses_area_flags = 1;
        disp_on_flag = (s32)(parameters[1] - 1000.0f);
    } else {
        disp_on_flag = (s32)parameters[1];
    }
    if (1000.0f <= parameters[2]) {
        uses_area_flags = 1;
        disp_off_flag = (s32)(parameters[2] - 1000.0f);
    } else {
        disp_off_flag = (s32)parameters[2];
    }
    set_message_label((s32)parameters[4]);
    set_object_number((s32)parameters[3]);
    home_rotation_y = rotation.y;
    if (object_number > 0) {
        view_distance = 400.0f;
        return;
    }
    view_distance = 250.0f;
}

void TObjNpcBase::update_conversation() {
    G_StopAtPosition_6x3E pkt1;
    G_StopAtPosition_6x3E pkt2;
    Vec d;
    s32 ang;
    TObjPlayer *player;
    if (interactor != local_client_id || target == 0 || message_label <= 0) {
        phase = NPC_CONVERSATION_END;
    }
    switch (phase) {
    case NPC_CONVERSATION_FACE_PLAYER:
        VecCopy(&d, &target->position);
        subtract_vector(&d, &position);
        ang = RADIANS_TO_ANGLE * atan2_float(d.x, d.z);
        switch (object_number) {
        case 0x3E9:
        case 0x3EA:
        case 0x3EB:
        case 0x41A:
        case 0x41B:
        case 0x41F:
            phase = NPC_CONVERSATION_BEGIN;
            request_action(NPC_MOTION_STAND);
            pkt1.init();
            pkt1.header.client_id = target->get_entity_id();
            VecCopy(&pkt1.pos, &target->position);
            pkt1.angle = ang + ANGLE_DEGREES(180);
            pkt1.send();
            break;
        default:
            if (angle_difference_abs(rotation.y, ang) < movementParameters->turn_speed) {
                phase = NPC_CONVERSATION_BEGIN;
                rotation.y = ang;
                request_action(NPC_MOTION_STAND);
                pkt2.init();
                pkt2.header.client_id = target->get_entity_id();
                VecCopy(&pkt2.pos, &target->position);
                pkt2.angle = rotation.y + ANGLE_DEGREES(180);
                pkt2.send();
            } else {
                rotation.y = approach_angle_limited(rotation.y, ang, movementParameters->turn_speed);
            }
            break;
        }
        break;
    case NPC_CONVERSATION_BEGIN:
        phase = NPC_CONVERSATION_WAIT_QUEST_THREAD;
        if (!is_split_screen_active()) {
            switch (object_number) {
            case 0x3E9:
                conversation_camera = create_conversation_camera(7);
                deactivate_local_player_collision();
                break;
            case 0x3EA:
                conversation_camera = create_conversation_camera(9);
                deactivate_local_player_collision();
                break;
            case 0x3EB:
                conversation_camera = create_conversation_camera(8);
                deactivate_local_player_collision();
                break;
            case 0x41A:
                conversation_camera = create_conversation_camera(17);
                deactivate_local_player_collision();
                break;
            case 0x41B:
                conversation_camera = create_conversation_camera(18);
                deactivate_local_player_collision();
                break;
            case 0x41F:
                conversation_camera = create_conversation_camera(19);
                deactivate_local_player_collision();
                break;
            default:
                begin_conversation_camera();
                break;
            }
        }
        if (object_number >= 100 && object_number < 1000 && quest_mission_manager != 0 &&
            (quest_mission_manager)->all_parents_unqueued_for_destruction()) {
            quest_thread = new TQuestThread(quest_mission_manager, message_label);
        } else if (object_number >= 1000 && quest_area_manager != 0 &&
                   (quest_area_manager)->all_parents_unqueued_for_destruction()) {
            quest_thread = new TQuestThread(quest_area_manager, message_label);
        }
        break;
    case NPC_CONVERSATION_WAIT_QUEST_THREAD:
        if ((quest_thread != 0 && !quest_thread->all_parents_unqueued_for_destruction()) || quest_thread == 0) {
            phase = NPC_CONVERSATION_END;
            move_timer = 0;
            switch (object_number) {
            case 0x3E9:
            case 0x3EA:
            case 0x3EB:
            case 0x41A:
            case 0x41B:
            case 0x41F:
                activate_local_player_collision();
                if (conversation_camera != 0) {
                    conversation_camera->queue_destruction();
                    conversation_camera = 0;
                }
                break;
            default:
                end_conversation_camera();
                break;
            }
            if (target != 0 && local_client_id == target->get_entity_id()) {
                player = get_player_by_client_id(local_client_id);
                if (player != NULL && player->check_player_flag1()) {
                    send_release_hold(player);
                }
            }
        }
        break;
    case NPC_CONVERSATION_END:
        mode = NPC_MODE_IDLE;
        phase = 0;
        targetId = NO_ENTITY_ID;
        interactor = NO_ENTITY_ID;
        target = 0;
        quest_thread = 0;
        break;
    }
    update_collisions();
}

void TObjNpcBase::update_wandering() {
    switch (phase) {
    case NPC_WANDERING_PICK_DESTINATION: {
        Vec v;
        s32 angle;
        f32 s;
        v.y = 0.0f;
        v.x = 0.0f;
        v.z = 1.0f;
        angle = (s32)(DEGREES_TO_ANGLE * (360.0f * this->random_ratio()));
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, angle);
        rotate_vector_by_matrix(0, &v, &v);
        pop_matrix();
        v.x = v.x * parameters[0];
        v.z = v.z * parameters[0];
        vec3_add_to(&v, &home_position);
        if (100.0f < horizontal_distance_squared(&v, &position)) {
            select_enemy_destination(this, v, 0);
            velocity.x = velocity.z = 0.0f;
            phase = NPC_WANDERING_WALK;
            request_action(NPC_MOTION_WALK);
        }
        break;
    }
    case NPC_WANDERING_WALK: {
        f32 r;
        enemy_turn_toward_dest(movementParameters->turn_speed);
        enemy_set_heading_velocity(movementParameters->move_speed, this, rotation.y);
        move_with_wall_slide(this);
        if (is_passing_frame(1.0f) || is_passing_frame(15.0f)) {
            play_voice();
        }
        {
            f32 dist = horizontal_distance_squared(&move_destination, &body_center);
            r = movementParameters->move_speed + bodies->radius;
            if (dist < r * r || (bodies->flags & (COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_TOUCHES_ENEMY |
                                                  COLLISION_BODY_TOUCHES_OBJECT))) {
                phase = NPC_WANDERING_PAUSE;
                request_action(NPC_MOTION_STAND);
            }
        }
        break;
    }
    case 2:
        break;
    case NPC_WANDERING_PAUSE:
        move_timer++;
        if (120.0f < (f32)move_timer) {
            phase = NPC_WANDERING_PICK_DESTINATION;
            move_timer = 0;
        }
        break;
    }
    update_collisions();
}

void TObjNpcBase::update_standing() {
    switch (phase) {
    case NPC_STANDING_START:
        if (rotation.y != home_rotation_y) {
            phase = NPC_STANDING_TURN_HOME;
            request_action(NPC_MOTION_WALK);
        } else {
            phase = NPC_STANDING_STILL;
            request_action(NPC_MOTION_STAND);
        }
        break;
    case NPC_STANDING_STILL:
        break;
    case NPC_STANDING_TURN_HOME:
        if (rotation.y != home_rotation_y) {
            rotation.y = approach_angle_limited(rotation.y, home_rotation_y, movementParameters->turn_speed);
        } else {
            phase = NPC_STANDING_STILL;
            request_action(NPC_MOTION_STAND);
        }
        break;
    }
}

void TObjNpcBase::run_move_action() {
    s16 current = mode;
    if ((current >= NPC_MODE_COUNT) || (current < NPC_MODE_STANDING)) {
        if (variant != 1) {
            mode = NPC_MODE_STANDING;
            phase = NPC_STANDING_START;
            request_action(NPC_MOTION_STAND);
            return;
        }
        mode = NPC_MODE_WANDERING;
        phase = NPC_WANDERING_PICK_DESTINATION;
        request_action(NPC_MOTION_STAND);
    }
}

void TObjNpcBase::update_idle() {}

void TObjNpcBase::run_idle_action() {
    if (mode != NPC_MODE_IDLE) {
        mode = NPC_MODE_IDLE;
        phase = 0;
        request_action(NPC_MOTION_STAND);
    }
}

void TObjNpcBase::refresh_target() {
    if (mode != NPC_MODE_CONVERSATION) {
        if (is_actor_cadence_frame(30)) {
            targetId = find_nearest_visible_player(this, NULL, movementParameters->search_range);
            {
                u32 id = targetId;
                if (id != NO_ENTITY_ID) {
                    target = get_player_by_client_id(id);
                } else {
                    target = 0;
                }
            }
        }
    }
}

void TObjNpcBase::render() {
    if ((update_object_view_visibility(view_distance, view_radius) != 0) && (visible == 1)) {
        select_actor_lighting(this);
        model_render_flags |= 1;
        set_texture_list(reinterpret_cast<NJS_TEXLIST *>(texlist));
        push_matrix_from(0);
        translate_matrix_vec3(0, (u8 *)&position);
        rotate_matrix_y(0, rotation.y);
        set_motion_packed_rotation();
        if (draws_chunk_model != 0) {
            draw_chunk_object(model);
        } else {
            draw();
        }
        clear_motion_packed_rotation();
        pop_matrix();
        model_render_flags &= ~1;
        restore_scene_lighting();
        draw_ground_shadow(0, 0);
    }
}

void TObjNpcBase::run_task() {
    s32 on_flag;
    s32 off_flag;
    TQuestManager *root;
    if (disp_on_flag <= 0 && disp_off_flag <= 0) {
        visible = 1;
        set_indexed_flags(0, COLLISION_BODY_ENABLED);
    } else {
        if (uses_area_flags == 0) {
            root = quest_mission_manager;
        } else {
            root = quest_area_manager;
        }
        on_flag = disp_on_flag;
        if (on_flag > 0) {
            if (TQuestThread::get_register(root, on_flag) != 0) {
                visible = 1;
                set_indexed_flags(0, COLLISION_BODY_ENABLED);
            } else {
                visible = 0;
                clear_player_status_flag(0, (u32)COLLISION_BODY_ENABLED);
            }
        }
        off_flag = disp_off_flag;
        if ((off_flag > 0) && (TQuestThread::get_register(root, off_flag) != 0)) {
            visible = 0;
            clear_player_status_flag(0, (u32)COLLISION_BODY_ENABLED);
        }
    }
    switch (mode) {
    case NPC_MODE_IDLE:
        update_idle();
        break;
    case NPC_MODE_STANDING:
        update_standing();
        break;
    case NPC_MODE_WANDERING:
        update_wandering();
        break;
    case NPC_MODE_CONVERSATION:
        update_conversation();
        break;
    }
    advance_animation();
    update_prev_position();
    copy_position();
    if (message_label > 0 && !is_split_screen_active()) {
        submit_cursor_candidate(this, -1);
    }
    clear_actor_flags(0x1B3FU);
}

BmlMotionEntry **npc_town_motion_data;

void TObjNpcBase::free_static() {
    if (npc_town_motion_data != NULL) {
        TLobby::free_nodes_with_id(npc_town_motion_data);
        npc_town_motion_data = NULL;
    }
}

void TObjNpcBase::load_resources() {
    npc_town_motion_data = (BmlMotionEntry **)load_encrypted_archive_data("PlyMotionNpcTown.cpt");
}

TObjNpcBase::~TObjNpcBase() {
    free_collision_body_parts(this);
}

TObjNpcBase::TObjNpcBase(TObject *parent) : TObjEnemy(parent) {
    m_name = class_name;
    pad_388 = 0;
    visible = 1;
    switch (get_current_floor_area()) {
    case AREA_LOBBY:
        draws_chunk_model = 1;
        break;
    default:
        draws_chunk_model = 0;
        break;
    }
    mode = NPC_MODE_IDLE;
    actorFlags = ACTOR_FLAG_INVULNERABLE | ACTOR_FLAG_OBJECT;
    uses_area_flags = 0;
    if (1000.0f <= parameters[1]) {
        uses_area_flags = 1;
        disp_on_flag = parameters[1] - 1000.0f;
    } else {
        disp_on_flag = parameters[1];
    }
    if (1000.0f <= parameters[2]) {
        uses_area_flags = 1;
        disp_off_flag = parameters[2] - 1000.0f;
    } else {
        disp_off_flag = parameters[2];
    }
    message_label = parameters[4];
    object_number = parameters[3];
    view_distance = 400.0f;
    view_radius = 20.0f;
    cursor_action.set_npc_talk();
    quest_thread = 0;
    conversation_camera = 0;
}

void TObjNpcBase::request_action(s32) {}

void TObjNpcBase::play_voice() {
    play_sound_effect(0x40003804, &position, 0, 0);
}

void TObjNpcBase::set_object_number(s32 number) {
    object_number = number;
}

void TObjNpcBase::set_message_label(s32 label) {
    message_label = label;
}

void CursorAction::set_npc_talk() {
    kind = CURSOR_ACTION_NPC_TALK;
}

void G_StopAtPosition_6x3E::send() {
    bswap();
    send_subcommand(this);
}

void G_StopAtPosition_6x3E::bswap() {
    header.bswap();
    bswap_16((u16 *)&is_near_enemy);
    bswap_16((u16 *)&angle);
    bswap_16((u16 *)&floor);
    bswap_16((u16 *)&room);
    bswap_32((u32 *)&pos.x);
    bswap_32((u32 *)&pos.y);
    bswap_32((u32 *)&pos.z);
}

void G_StopAtPosition_6x3E::init() {
    is_near_enemy = 0;
    angle = 0;
    floor = -1;
    room = -1;
    pos.z = 0.0f;
    pos.y = 0.0f;
    pos.x = 0.0f;
    header.subcommand = SUBCMD_6x3E_STOP_AT_POSITION;
    header.size = sizeof(G_StopAtPosition_6x3E) / 4;
}

void TObjNpcBringer::request_action(s32) {
    if ((s16)this->mode != NPC_MODE_WANDERING) {
        this->requested_action = NPC_MOTION_STAND;
        return;
    }
    this->requested_action = NPC_MOTION_WALK;
}

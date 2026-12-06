#include "types.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/quest/TOQuestTalkBase.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/camera/TCameraFollow.h"
#include "pso/network/TLobby.h"
#include "pso/object/switch/TSwitch.h"
#include "pso/quest/TQuestManager.h"
#include "pso/network/client_id.h"
#include "pso/object/CursorAction.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerCommands.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/system/NinjaTypes.h"
#include "pso/quest/TQuestThread.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixReflect.h>
#include <ginja/ProjectedStripDraw.h>
#include "pso/player/PlayerSlots.h"
#include "pso/object/base/EntityId.h"

void CursorAction::set_talk() {
    kind = CURSOR_ACTION_TALK;
}

TOQuestTalkBase::TOQuestTalkBase(TObject *parent) : TObjMapObject(parent) {
    switch_id = -1;
    activation = 0;
    object_state = QUEST_TALK_STATE_WAIT;
    active = 0;
    script_id = 0;
    quest_label = 0;
    cursor_action.set_talk();
    quest_thread = NULL;
    visible = 1;
}

TOQuestTalkBase::~TOQuestTalkBase() {}

void TOQuestTalkBase::render() {
    visible = update_object_view_visibility(view_range, model_radius);
    if (visible == 1) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        set_texture_list(reinterpret_cast<NJS_TEXLIST *>(texlist));
        if (active == 1) {
            if (motion != NULL) {
                draw_model_motion(model, motion, animation_frame);
            } else {
                draw_chunk_object(model);
            }
        } else {
            draw_chunk_model(model->model);
        }
        pop_matrix();
    }
}

void TOQuestTalkBase::run_task() {
    TObjPlayer *player;
    f32 frame;
    f32 end;
    if (check_demo_mode() == 1) {
        update_demo();
        return;
    }
    switch (object_state) {
    case QUEST_TALK_STATE_WAIT:
        if (update_active_state() != 0 && is_any_player_within_radius_xz(4900.0f) && quest_label > 0) {
            object_state = QUEST_TALK_STATE_READY;
        }
        break;
    case QUEST_TALK_STATE_READY:
        submit_cursor_candidate(this, -1);
        break;
    case QUEST_TALK_STATE_INTERACT:
        if (interactor == local_client_id) {
            object_state = QUEST_TALK_STATE_CONVERSATION;
            begin_conversation_camera();
            if (script_id >= 100 && script_id < 1000 && quest_mission_manager != NULL &&
                quest_mission_manager->all_parents_unqueued_for_destruction()) {
                quest_thread = new TQuestThread(quest_mission_manager, quest_label);
                if (quest_thread != NULL) {
                    quest_thread->set_parent(tl_00);
                }
            } else if (quest_area_manager != NULL && quest_area_manager->all_parents_unqueued_for_destruction()) {
                quest_thread = new TQuestThread(quest_area_manager, quest_label);
                if (quest_thread != NULL) {
                    quest_thread->set_parent(tl_00);
                }
            }
        } else {
            object_state = QUEST_TALK_STATE_READY;
            interactor = NO_ENTITY_ID;
        }
        break;
    case QUEST_TALK_STATE_CONVERSATION:
        if ((quest_thread != NULL && !quest_thread->all_parents_unqueued_for_destruction()) || quest_thread == NULL) {
            object_state = QUEST_TALK_STATE_WAIT;
            quest_thread = NULL;
            end_conversation_camera();
            if (interactor == local_client_id) {
                player = get_player_by_client_id(local_client_id);
                if (player != NULL && player->check_player_flag1()) {
                    send_release_hold(player);
                }
            }
        }
        break;
    }
    animation_frame += 1.0f;
    end = animation_end_frame;
    frame = animation_frame;
    if (end < frame) {
        animation_frame = frame - end;
    }
    animate();
}

// Set entry params: 4 the switch (-1 a nearby player, above 0xFF never), 5 the
// script id, 6 the quest label.
s32 TOQuestTalkBase::read_set_params() {
    switch_id = set_params[0];
    if (switch_id > 0xFF) {
        activation = 0;
    } else if (switch_id < 0) {
        activation = 1;
    } else {
        activation = 2;
    }
    set_script_id(set_params[1]);
    set_quest_label(set_params[2]);
    return switch_id;
}

void TOQuestTalkBase::set_script_id(s32 id) {
    if (id < 0) {
        id = 0;
    }
    script_id = id;
}

void TOQuestTalkBase::set_quest_label(s32 label) {
    if (label < 0) {
        label = 0;
    }
    quest_label = label;
}

s32 TOQuestTalkBase::update_active_state() {
    switch (activation) {
    case 1:
        if (is_any_player_within_radius_xz(4900.0f)) {
            active = 1;
        } else {
            active = 0;
        }
        break;
    case 2:
        if (is_current_floor_switch_set((u16)switch_id) == 1) {
            active = 1;
        } else {
            active = 0;
        }
        break;
    }
    return active;
}

void TOQuestTalkBase::interact(u16 client) {
    TObjPlayer *player;
    if (quest_label > 0) {
        if (client == local_client_id) {
            player = get_player_by_client_id(client);
            if (player == NULL || (s32)object_state != QUEST_TALK_STATE_READY) {
                return;
            }
            object_state = QUEST_TALK_STATE_INTERACT;
            interactor = client;
            send_impose_hold(player, -1);
        } else {
            interactor = NO_ENTITY_ID;
        }
    }
}

void TOQuestTalkBase::apply_saved_state(QuestObjectEntry *state, s32) {
    object_state = state->flags;
}

void TOQuestTalkBase::update_demo() {}

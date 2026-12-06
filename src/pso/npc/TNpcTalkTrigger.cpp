#include "types.h"
#include "pso/npc/TNpcTalkTrigger.h"
#include "pso/system/vector.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/npc/TNpcPlayerSpawner.h"
#include "pso/network/TLobby.h"
#include "pso/npc/TNpcPlayer.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/render/render_util.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/network/client_id.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/TObjPlayerActions.h"
#include "pso/player/PlayerCommands.h"
#include "pso/system/AsyncFileRead.h"
#include "pso/object/base/EntityId.h"

CollisionBody npc_player_collision_body_part = { { 0.0f, 5.0f, 0.0f },
                                                 7.0f,
                                                 50.0f,
                                                 COLLISION_SHAPE_SPHERE,
                                                 COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT |
                                                     COLLISION_BODY_INTERACT,
                                                 { 0.0f, 0.0f, 0.0f },
                                                 0.0f };

int npc_proximity_target_id = -1;
int hashi_versus2_flag;

// The quest opcodes p_noncol and p_col.
void clear_hashi_versus2_flag(void) {
    hashi_versus2_flag = 0;
}

void set_hashi_versus2_flag(void) {
    hashi_versus2_flag = 1;
}

void set_player_quest_control_flag(TObjPlayer *player) {
    player->set_state_flags(0x8000);
}

void reset_npc_proximity_target_on_floor_load(void) {
    npc_proximity_target_id = -1;
}

void reset_npc_proximity_target_on_floor_free(void) {
    npc_proximity_target_id = -1;
}

TObjBase *create_npc(ObjectSetData *set_data) {
    return new TNpcTalkTrigger(tl_05, set_data);
}

TNpcTalkTrigger::TNpcTalkTrigger(TObject *parent, ObjectSetData *set_data) : TObjCollidable(parent) {
    apply_object_set_data(set_data);
    npc_slot = 3;
    record = set_params[0];
    spawned = 0;
    init_collision_body_parts(this, &npc_player_collision_body_part, 1);
    register_object_by_id();
}

TNpcTalkTrigger::~TNpcTalkTrigger() {
    unregister_object_by_id();
    free_collision_body_parts(this);
    if (npc_slot != NO_ENTITY_ID) {
        TObjPlayer *player = get_player_by_client_id(npc_slot);
        if (player != NULL) {
            delete player;
        }
    }
}

void TNpcTalkTrigger::run_task() {
    TObjPlayer *player;
    if (npc_proximity_target_id == set_params[2]) {
        queue_destruction();
        return;
    }
    player = get_player_by_client_id(local_client_id);
    if (player == NULL) {
        return;
    }
    if (horizontal_distance_squared(&position, &player->position) <= scale.x * scale.x) {
        set_collision_body_flags(0, COLLISION_BODY_ENABLED);
        if (spawned == 0) {
            spawned = 1;
            new TNpcPlayerSpawner(&position, rotation.y, npc_slot, record, set_params[1], tl_07);
        }
    } else {
        player = get_player_by_client_id(npc_slot);
        if (player != NULL && spawned == 1 && player->is_inactive() == 1) {
            clear_collision_body_flags(0, COLLISION_BODY_ENABLED);
            spawned = 0;
            player = get_player_by_client_id(npc_slot);
            if (player != NULL) {
                player->TObject::queue_destruction();
            }
        }
    }
}

void TNpcTalkTrigger::render() {}

void set_npc_proximity_target_id(int id) {
    npc_proximity_target_id = id;
}

TNpcPlayerSpawner::TNpcPlayerSpawner(const Vec *position, s32 heading, s32 slot, s32 record, s32 mode, TObject *parent)
    : TObject(parent) {
    VecCopy(&this->position, position);
    this->heading = heading;
    this->slot = slot;
    this->record = record;
    load_state = 0;
    this->mode = mode;
    TNpcPlayer::ensure_rock_singleton();
    request_file_read("npcplayerchar.dat", npc_player_char_data_buffer, (s32 *)&load_state, (void **)0);
}

TNpcPlayerSpawner::~TNpcPlayerSpawner() {
    TObjPlayer *player =
        create_player_object(slot, PLAYER_CONTROL_ROLE_SCRIPT, TNpcPlayer::build_npc_player_record(record));
    if (player != NULL) {
        player->control_state = CONTROL_STATE_SCRIPT;
        if (mode == 1) {
            queue_player_injured_pose(player);
            set_player_quest_control_flag(player);
        }
        send_6x24_teleport_player(slot, &position, heading);
    }
}

void TNpcPlayerSpawner::run_task() {
    if (this->load_state == 1) {
        queue_destruction();
    }
}

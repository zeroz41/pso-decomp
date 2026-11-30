#include "pso/player/PlayerCommands.h"
#include "pso/system/NinjaTypes.h"
#include "pso/render/render_util.h"
#include "types.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/container/TContainerAncient01.h"
#include "pso/network/TLobby.h"
#include "pso/technique/TTecLuker.h"
#include "pso/player/TObjPlayer.h"
#include "pso/map/FloorArea.h"
#include "pso/math/MatrixReflect.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/system/MatrixStack.h"
#include "pso/render/DebugFont.h"
#include "pso/system/task/TObject.h"
#include "pso/system/MatrixStack.h"
#include "pso/object/TObjRoomId.h"
#include "pso/system/task/TMainTask.h"
#include "pso/player/PlayerSlots.h"
#include "pso/network/client_id.h"
#include "pso/render/gjSystem.h"
#include "pso/object/base/EntityId.h"


// The class name, then the direction run_task rotates by the object's yaw into normal, the plane
// normal its vec3_dot side test uses (room_id_base_normal is an inferred name).
const char *room_id_name = "TObjRoomId";
static const Vec room_id_base_normal = {0.0f, 0.0f, -1.0f};


s32 TObjRoomId::is_player_in_range(u16 id, f32 range_squared) {
    TObjPlayer *p = get_player_by_client_id(id);
    if (p == 0) {
        return 0;
    }
    return horizontal_distance_squared(&p->position, &position) < range_squared;
}

// The trigger sphere is scale.x * 10 around the object; normal is the facing
// run_task turns by the yaw (set param 5).
#pragma push
#pragma fp_contract on
void TObjRoomId::render() {
    if (check_demo_mode()) {
        NJS_ARGB c1 = { 0.5f, 1.0f, 1.0f, 0.0f };
        NJS_ARGB c2 = { 0.5f, 0.0f, 1.0f, 1.0f };
        Vec end;
        debug_draw_sphere(&position, &c2, 2.0f * (10.0f * scale.x));
        debug_draw_uniform_scaled(&position, &c1, 10.0f * scale.x);
        end.x = 10.0f * normal.x + position.x;
        end.y = 10.0f * normal.y + position.y;
        end.z = 10.0f * normal.z + position.z;
        debug_draw_line(&position, &end, 0xFFFF0000, 0xFFFF0000);
        debug_draw_sphere(&end, &c2, 2.0f);
        draw_debug_line(0x13, 0x1C, "<- SCL_TAMA");
        draw_debug_line(0x13, 0x1D, "<- + NUMBER");
        draw_debug_line(0x13, 0x1E, "<- - NUMBER");
        draw_debug_line(0x13, 0x22, "<- - 10000 : BLOCK ID ");
    }
}
void set_player_room_control_flag(TObjPlayer *player);
#pragma pop

#pragma push
#pragma fp_contract on
void TObjRoomId::run_task() {
    Vec v = room_id_base_normal;
    Vec d;
    s32 absent;
    f32 r;

    absent = 1;
    if (!check_demo_mode()) {
        for (s32 i = 0; i < 4; i++) {
            if (get_player_by_client_id(i) != NULL) {
                r = 10.0f * this->scale.x + 30.0f;
                if (this->is_player_in_range(i, r * r) != 0) {
                    absent = 0;
                }
            }
        }
    }
    if (!check_demo_mode() && absent != 0) {
        return;
    }
    push_matrix_from(identity_matrix);
    rotate_matrix_y(0, this->set_params[1]);
    matrix_mult_vec(0, &v, &this->normal);
    pop_matrices(1);
    for (s32 i = 0; i < 4; i++) {
        TObjPlayer *p = get_player_by_client_id(i);
        if (p == NULL) {
            continue;
        }
        r = 10.0f * this->scale.x;
        if (this->is_player_in_range(i, r * r) == 0) {
            continue;
        }
        d.x = p->position.x - this->position.x;
        d.y = 0.0f;
        d.z = p->position.z - this->position.z;
        if (vec3_dot(&d, &this->normal) > 0.0f) {
            if (this->set_params[2] == 0x10000) {
                p->room = (s16)this->scale.y;
                set_player_room_control_flag(p);
            } else {
                p->set_room((s16)this->scale.y);
            }
        } else {
            if (this->set_params[2] == 0x10000) {
                p->room = (s16)this->scale.z;
                set_player_room_control_flag(p);
            } else {
                p->set_room((s16)this->scale.z);
            }
        }
    }
}
#pragma pop

TObjRoomId::~TObjRoomId() {}


TObjRoomId::TObjRoomId(TObject *parent, ObjectSetData *set_data) : TObjBase(parent) {
    m_name = room_id_name;
    apply_object_set_data(set_data);
    normal.x = 0.0f;
    normal.y = 0.0f;
    normal.z = 0.0f;
}

void *TObjRoomId::create(ObjectSetData *set_data) {
    return new TObjRoomId(tl_05, set_data);
}

void set_player_room_control_flag(TObjPlayer *player) {
    player->set_state_flags(0x02000000);
}


u16 get_entity_id_kind(u16 entity_id) {
    u16 r;
    if (entity_id == NO_ENTITY_ID) {
        r = NO_ENTITY_ID;
    } else {
        r = entity_id & 0x5000;
    }
    return r;
}

s32 TObjPlayer::is_local_or_split_screen() {
    if (is_split_screen()) {
        return (u8)(1U);
    }
    return (u8)((u8) (this->entity_id == local_client_id));
}

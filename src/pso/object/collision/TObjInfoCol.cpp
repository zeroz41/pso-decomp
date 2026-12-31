#include "pso/player/PlayerCommands.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/render/NinjaUtil.h"
#include "pso/system/ControllerInputState.h"
#include "types.h"
#include "pso/object/collision/TObjInfoCol.h"
#include "pso/network/TPlyJoinLobbyEntry.h"
#include "pso/system/byteswap.h"
#include "pso/object/base/TObjMotion.h"

#include "pso/player/TObjPlayer.h"
#include "pso/system/ControllerInput.h"
#include "pso/network/TLobby.h"
#include "pso/network/client_id.h"
#include "pso/player/PlayerSlots.h"
#include "pso/network/protocol/subcmd_6x_player.h"

extern "C" {
const char *info_col_class_name = "TObjInfoCol";
}

TObjInfoCol::~TObjInfoCol() {}

TObjInfoCol::TObjInfoCol(TObject *parent, ObjectSetData *set_data) : TObjColli(parent) {
    this->m_name = info_col_class_name;
    apply_object_set_data(set_data);
    this->interaction_radius = this->scale.x;
}

void TObjInfoCol::run_task() {
    f32 radius = interaction_radius;
    TObjPlayer *player;
    if (is_target_in_range(radius * radius) != 1) {
        return;
    }
    if (!test_pressed_buttons_with_cstick(&controller_input_state.controllers[0], BUTTON_A)) {
        return;
    }
    player = get_player_by_client_id(local_client_id);
    if (player != NULL && player->is_controls_locked()) {
        return;
    }
    if (player != NULL && !player->is_inactive()) {
        return;
    }
    if (!TLobby::is_idle()) {
        return;
    }
    TLobby::open_lobby_warp_menu();
}

s32 TObjInfoCol::is_target_in_range(f32 radius_squared) {
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if (player != 0 && xyz_distance_squared(&player->position, &position) < radius_squared) {
        return 1;
    }
    return 0;
}

void G_ToggleClientTimer_6x78::bswap() {
    bswap_header();
    bswap_16(&client_id);
    bswap_16(&unused1);
    bswap_32(&unused2);
}

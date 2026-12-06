#include "pso/network/protocol/GameplaySoundPacket.h"
#include <cri/adx/AdxTalk.h>
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerSlots.h"
#include "pso/system/SoundEffect.h"
#include "types.h"
#include <cri/adx/AdxManager.h>
#include "pso/audio/SoundPlayback.h"
#include "pso/object/base/EntityId.h"
#include "pso/audio/SoundRequests.h"
#include "pso/network/TLobby.h"
#include "pso/map/FloorArea.h"
#include "pso/map/FloorMapSelection.h"
#include "pso/audio/SoundControlState.h"
#include "pso/audio/SoundBankTables.h"
#include "pso/object/base/TObjCharaHelpers.h"

#include <stddef.h>
#include "pso/system/scene/TScene.h"
#include "pso/system/main_loop.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/network/client_id.h"
#include "pso/ui/LoadingInfoIcon.h"
#include "pso/audio/MusicControl.h"
#include "pso/system/MallocLoadFilePrc.h"

extern "C" {

extern const s32 floor_sound_bank_table[AREA_COUNT] = {
    SOUND_ROUTE_CITY,      SOUND_ROUTE_FOREST,       SOUND_ROUTE_FOREST,        SOUND_ROUTE_CAVE,
    SOUND_ROUTE_CAVE,      SOUND_ROUTE_CAVE,         SOUND_ROUTE_MINE,          SOUND_ROUTE_MINE,
    SOUND_ROUTE_RUINS,     SOUND_ROUTE_RUINS,        SOUND_ROUTE_RUINS,         SOUND_ROUTE_DRAGON,
    SOUND_ROUTE_DE_ROL_LE, SOUND_ROUTE_VOL_OPT,      SOUND_ROUTE_DARK_FALZ,     -1,
    SOUND_ROUTE_BATTLE1,   SOUND_ROUTE_BATTLE2,      SOUND_ROUTE_CITY,          SOUND_ROUTE_VR_TEMPLE,
    SOUND_ROUTE_VR_TEMPLE, SOUND_ROUTE_VR_SPACESHIP, SOUND_ROUTE_VR_SPACESHIP,  SOUND_ROUTE_JUNGLE,
    SOUND_ROUTE_JUNGLE,    SOUND_ROUTE_JUNGLE,       SOUND_ROUTE_JUNGLE,        SOUND_ROUTE_JUNGLE,
    SOUND_ROUTE_SEABED,    SOUND_ROUTE_SEABED,       SOUND_ROUTE_GAL_GRYPHON,   SOUND_ROUTE_OLGA_FLOW,
    SOUND_ROUTE_BARBA_RAY, SOUND_ROUTE_GOL_DRAGON,   SOUND_ROUTE_SEASIDE_NIGHT, SOUND_ROUTE_TOWER,
};
extern const f32 floor_reverb_level_table[AREA_COUNT] = {
    0.0f, 0.0f, 0.0f, 0.5f,  0.4f,  0.3f, 0.2f, 0.2f, 0.35f, 0.35f, 0.35f, 0.1f, 0.4f, 0.0f, 0.2f, 0.0f, 0.05f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.05f, 0.05f, 0.1f, 0.1f, 0.1f, 0.1f,  0.1f,  0.5f,  0.5f, 0.1f, 0.5f, 0.0f, 0.1f, 0.1f,  0.2f,
};
}

void wait_for_sound_init() {
    sound_control_state.init_sound_aux_effects();
    sound_control_state.validate_and_set_selection(SOUND_ROUTE_COMMON);
    do {
        draw_loading_compass();
        run_disk_error_check();
        exec_adx_server();
        render_tick();
    } while (!is_sound_enabled());
}

void reset_sound_control_state(void) {
    sound_control_state.reset_sound_state();
}

void update_global_sound_frame(void) {
    sound_control_state.update_sound_frame();
}

void run_sound_retrace(void) {
    sound_control_state.sound_retrace_stub();
}

void load_floor_sound_bank(s32 area) {
    s32 route;

    if (area >= 0) {
        // Only the reverb level lookup checks area < AREA_COUNT; the route lookup does not.
        route = floor_sound_bank_table[area];
        if (route >= 0) {
            if (area < AREA_COUNT) {
                set_sound_reverb_level(floor_reverb_level_table[area]);
            }
            sound_control_state.validate_and_set_selection(route);
            do {
                run_disk_error_check();
                exec_adx_server();
                run_frame();
            } while (!sound_control_state.is_ready());
            enable_sound_requests(0);
        }
    }
}

void refresh_render_state() {
    sound_control_state.pop_sound_groups(0);
    set_sound_reverb_level(0.0f);
    render_tick();
}

s32 is_sound_enabled(void) {
    return sound_control_state.is_ready();
}

s32 play_packed_sound_once(u32 id, const Vec *position, s32 offset, s32 options) {
    s32 r;
    s32 m;
    s32 flags;
    s32 v;
    s32 h;
    flags = 0;
    if (position == 0) {
        flags |= 0xE;
    }
    if (options & 1) {
        flags |= 0xC;
    }
    if (options & 2) {
        v = -(s32)((id >> 8U) & 0x7F);
        if (offset >= 0) {
            offset = 0;
        }
        v += offset;
    } else {
        v = -(s32)((id >> 8U) & 0x7F);
    }
    if (v < -0x7F) {
        r = -0x7F;
    } else {
        r = v < 0 ? v : 0;
    }
    if (!((id >> 15U) & 1)) {
        flags |= 8;
    }
    if (!(id & 0x40000000)) {
        flags |= 0x10;
    }
    m = id & 0xBFFF00FF;
    if (is_sound_enabled() == 1) {
        h = alloc_one_shot_sound_slot(m, position, r, flags);
        if (is_special_sound_id(m)) {
            set_sound_slot_special_scale(h, 1.0f);
        }
        return h;
    }
    return -1;
}

s32 normalize_sound_request(u32 id, const void *actor, const Vec *position, s32 offset, s32 options) {
    s32 r;
    s32 m;
    s32 flags;
    s32 v;
    s32 h;
    flags = 0;
    if (position == 0) {
        flags |= 0xE;
    }
    if (options & 1) {
        flags |= 0xC;
    }
    if (options & 2) {
        v = -(s32)((id >> 8U) & 0x7F);
        if (offset >= 0) {
            offset = 0;
        }
        v += offset;
    } else {
        v = -(s32)((id >> 8U) & 0x7F);
    }
    if (v < -0x7F) {
        r = -0x7F;
    } else {
        r = v < 0 ? v : 0;
    }
    if (!((id >> 15U) & 1)) {
        flags |= 8;
    }
    if (!(id & 0x40000000)) {
        flags |= 0x10;
    }
    m = id & 0xBFFF00FF;
    if (is_sound_enabled() == 1) {
        h = alloc_looping_sound_slot(m, actor, position, r, flags);
        if (is_special_sound_id(m)) {
            set_sound_slot_special_scale(h, 1.0f);
        }
        return h;
    }
    return -1;
}

void fade_all_voice_channels(void) {
    fade_voice_channels(0);
}

void release_sound_with_fade(s32 slot) {
    fade_out_sound_slot(slot, 64);
}

void set_menu_index_main(s32 index) {
    sound_control_state.set_voice_volume_adjustment(index);
}

s32 get_sound_voice_volume_adjustment(void) {
    return sound_control_state.get_voice_volume_adjustment();
}

void apply_sound_output_mode(s32 mode) {
    switch (mode) {
    case SOUND_OUTPUT_MONO:
        adxt_set_output_mono(1);
        break;
    case SOUND_OUTPUT_STEREO:
        adxt_set_output_mono(0);
        break;
    case SOUND_OUTPUT_SURROUND:
        adxt_set_output_mono(0);
        break;
    }
    sound_control_state.set_output_mode(mode);
}

s32 is_camera_state_active() {
    if ((TCameraCtrl::get_active_controller() == CAMERA_MODE_SCRIPTED) ||
        (TCameraCtrl::get_active_controller() == CAMERA_MODE_FIXED)) {
        return 1;
    }
    return 0;
}

void handle_6xB2_play_sound_from_player(game_command_header *header) {
    G_PlaySound_6xB2 *command = reinterpret_cast<G_PlaySound_6xB2 *>(header);
    bswap_6xB2_play_sound(command);
    if (command->area == get_current_floor_area()) {
        if (reinterpret_cast<const s16 &>(command->client_id) == NO_ENTITY_ID) {
            play_sound_effect(command->sound_id, 0, 0, 0);
            return;
        }
        TObjPlayer *player = get_player_by_client_id(local_client_id);
        if (player != NULL) {
            play_sound_effect(command->sound_id, &player->position, 0, 0);
        }
    }
}

void set_sound_reverb_level(f32 level) {
    sound_control_state.set_reverb_level(level);
}

s32 is_special_sound_id(u32 x) {
    s32 lo = x & 0xffff;
    s32 hi = x >> 16;
    if (hi == 2 && (lo == 39 || lo == 47)) {
        return 1;
    }
    return 0;
}

void set_sound_request_position(s32 slot, const Vec *position) {
    set_sound_voice_position(slot, position);
}

void update_voice_stream_mix(AdxtPlayer *tracks) {
    sound_control_state.set_stream_mix(tracks, get_sound_voice_volume_adjustment() + 85, 64, 64, 0);
}

int get_music_base_gain(void) {
    return music_stream_base_gain;
}

SoundControlState sound_control_state;

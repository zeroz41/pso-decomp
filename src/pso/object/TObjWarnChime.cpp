#include "pso/object/TObjWarnChime.h"
#include "pso/object/base/TObjChara.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/player/PlayerSlots.h"
#include "pso/network/TLobby.h"
#include "pso/map/FloorArea.h"
#include "pso/network/client_id.h"
#include "ArrayCount.h"

extern const char TObjWarnChime_class_name[] = "TObjWarnChime";
const char *TObjWarnChime_name = TObjWarnChime_class_name;

s16 TObjChara::get_hpmax() {
    return hpmax;
}

TObjWarnChime *TObjWarnChime::create(TObject *parent) {
    return new TObjWarnChime(parent);
}

TObjWarnChime::TObjWarnChime(TObject *parent) : TObject(parent) {
    s32 i;
    m_name = TObjWarnChime_name;
    m_countdown = -1;
    m_chime_interval = 0;
    for (i = 0; i < ARRAY_COUNT(m_player_hp_ratios); i++) {
        m_player_hp_ratios[i] = 1.0f;
    }
    m_state = WARN_CHIME_STATE_RESET;
}

TObjWarnChime::~TObjWarnChime() {}

void TObjWarnChime::run_task() {
    switch (m_state) {
    case WARN_CHIME_STATE_RESET:
        reset_state();
        return;
    case WARN_CHIME_STATE_UPDATE_WHEN_CAMERA_ACTIVE:
        update_when_camera_active();
        return;
    }
}

void TObjWarnChime::reset_state() {
    m_countdown = -1;
    m_chime_interval = 0;
    if (should_update()) {
        m_state = WARN_CHIME_STATE_UPDATE_WHEN_CAMERA_ACTIVE;
    }
}

void TObjWarnChime::update_when_camera_active() {
    if (!should_update()) {
        m_state = WARN_CHIME_STATE_RESET;
        return;
    }
    update_player_hp_ratios();
    update_chime_countdown();
}

void TObjWarnChime::update_player_hp_ratios() {
    s32 changed;
    s32 i;
    TObjPlayer *player;
    f32 min;
    f32 max;
    f32 cur;
    min = 1.0f;
    changed = 0;
    for (i = 0; i < ARRAY_COUNT(m_player_hp_ratios); i++) {
        player = get_player_by_client_id(i);
        if (player == NULL || player->find_revival_item() != 0) {
            m_player_hp_ratios[i] = 1.0f;
            continue;
        }
        cur = player->get_actor_hp();
        max = player->get_hpmax();
        if (0.0f == cur) {
            m_player_hp_ratios[i] = 1.0f;
            continue;
        }
        if (max <= 0.0f) {
            m_player_hp_ratios[i] = 1.0f;
            continue;
        }
        max = cur / max;
        if (m_player_hp_ratios[i] > max) {
            changed = 1;
            if (min > max) {
                min = max;
            }
        }
        m_player_hp_ratios[i] = max;
    }
    if (changed == 0 || min >= 1.0f) {
        return;
    }
    m_countdown = 90;
    m_chime_interval = (s32)(12.0f * min) + 3;
}

void TObjWarnChime::update_chime_countdown() {
    if (m_countdown < 0 || m_chime_interval <= 0) {
        return;
    }
    if (m_countdown % m_chime_interval == 0) {
        play_sound_effect(0x23230, 0, 0, 0);
    }
    m_countdown--;
}

s32 TObjWarnChime::should_update() {
    TObjPlayer *player;

    if (!is_split_screen()) {
        player = get_player_by_client_id(local_client_id);
        if (player == NULL || player->check_player_state_flag_2()) {
            return 0;
        }
        if (!is_quest_active()) {
            return 0;
        }
    }
    switch (get_current_floor_area()) {
    case AREA_PIONEER2_EP1:
    case AREA_LOBBY:
    case AREA_BATTLE1:
    case AREA_BATTLE2:
    case AREA_PIONEER2_EP2:
        return 0;
    }
    return 1;
}

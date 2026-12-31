#include "pso/quest/challenge/ChallengeStageLoadouts.h"
#include "pso/player/PlayerClassFlags.h"
#include "pso/object/quest/TObjTagChallenge.h"
#include <string.h>
#include "pso/ui/window/TObjCHTimeWin.h"
#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/npc/TNpcPlayer.h"
#include "pso/object/TObjWarnChime.h"
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/ChallengeRank.h"
#include "pso/ui/window/TObjSoloPlayWin.h"
#include "types.h"
#include "pso/network/TLobby.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/quest/challenge/ChallengeModeState.h"
#include "pso/quest/challenge/TChallenge4P.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/chat/ChatLogText.h"
#include "pso/object/TObjChallenge4PRetry.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/TPlyCharData.h"
#include "pso/object/TObjTombstone.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/map/FloorArea.h"
#include "pso/object/base/TObjAction.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/ui/window/TObjNewFloorWin.h"
#include "IntLimits.h"
#include "ArrayCount.h"
#include "pso/system/scene/OfflineGameScene.h"
#include "pso/system/scene/TScene.h"

ChallengeModeState challenge_default_settings = {
    -1, 1.0f, -1, 0, 0x39383814, -10, -1, 0, 0, -1,
};
ChallengeModeState challenge4p_mode_state = challenge_default_settings;
char the_best_text[] = "theBest";

TChallenge4P *challenge_retry_object;
s32 split_screen_challenge_created; // setup_split_screen sets it once it has created the TChallenge4P
s32 split_screen_flag;
s32 challenge_mode_active_flag;

const char *challenge4p_class_name = "TChallenge4P";

TChallenge4P::TChallenge4P(TObject *parent) : TObject(parent) {
    m_name = challenge4p_class_name;
    challenge4p_mode_state = challenge_default_settings;
    restore_challenge_from_save();
    frame_count = 0;
    missing_records_timer = 0;
    records_save_pending = 1;
    quest_send_timer = 0;
    TObjWarnChime::create(this);
}

TChallenge4P::~TChallenge4P() {
    challenge4p_mode_state = challenge_default_settings;
    challenge_retry_object = NULL;
}

void TChallenge4P::run_task() {
    if (get_card_wait_state() != 1) {
        if (destroy_on_phase_change() == 1) {
            queue_destruction();
        }
        update_active();
        frame_count++;
    }
}

void TChallenge4P::update_active() {
    if (destroy_on_phase_change() == 0) {
        refresh_challenge_windows();
    }
}

s32 TChallenge4P::destroy_on_phase_change() {
    switch (get_main_phase()) {
    case MAIN_PHASE_ONLINE:
        queue_destruction();
        return 1;
    case MAIN_PHASE_OFFLINE_GAME:
        return is_split_screen() != 1 ? 1 : 0;
    default:
        queue_destruction();
        return 1;
    }
}

void TChallenge4P::restore_challenge_from_save() {
    s32 i;
    clear_four_slots();
    for (i = 0; i < ARRAY_COUNT(challenge4p_mode_state.client_records); i++) {
        if (get_player_by_client_id(i) != NULL && get_character_save_record(i) != NULL) {
            ChallengeClientRecords *r = &challenge4p_mode_state.client_records[i];
            r->present = 1;
            r->records = get_character_save_record(i)->challenge;
        }
    }
}

void TChallenge4P::clear_four_slots() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(challenge4p_mode_state.client_records); i++)
        challenge4p_mode_state.client_records[i].present = 0;
}

void TChallenge4P::refresh_challenge_windows() {
    s32 old;
    s32 v;
    switch (get_current_floor_area()) {
    case AREA_PIONEER2_EP1:
    case AREA_PIONEER2_EP2:
        old = challenge4p_mode_state.current_floor;
        challenge4p_mode_state.current_floor = -1;
        if (old != -1) {
            create_obj_tag_challenge(tl_07);
            if (challenge4p_mode_state.failed == 0) {
                create_ch_time_win(tl_07);
            }
        }
        break;
    case AREA_LOBBY:
        challenge4p_mode_state.current_floor = -1;
        break;
    case AREA_BATTLE1:
    case AREA_BATTLE2:
        challenge4p_mode_state.current_floor = -1;
        break;
    default:
        v = get_current_floor();
        if (challenge4p_mode_state.current_floor != v) {
            challenge4p_mode_state.current_floor = v;
            create_time_window();
        }
        break;
    }
}

void TChallenge4P::create_time_window() {
    spawn_player_tombstones2();
    create_ch_time_win(tl_07);
    create_new_floor_windows(tl_07);
    if (challenge4p_mode_state.solo_play_notice_shown == 0) {
        TObjSoloPlayWin::create(tl_07);
    }
}

void spawn_player_tombstones2() {
    s32 i;
    ChallengeClientRecords *r;
    TObjTombstoneSpot *t;
    reset_tombstone_values();
    for (i = 0; i < ARRAY_COUNT(challenge4p_mode_state.client_records); i++) {
        r = &challenge4p_mode_state.client_records[i];
        if (r->present != 0 && get_player_by_client_id(i) != NULL) {
            t = &r->records.tombstone_spot;
            if (t->phase == resolve_challenge_record_set(RECORD_SET_CURRENT) &&
                t->layout == challenge4p_mode_state.stage && t->floor == challenge4p_mode_state.current_floor) {
                TObjTombstone::create_tombstone(tl_07, i, t);
            }
        }
    }
}

void save_challenge_tombstone_spot(s32 client) {
    TObjPlayer *p = get_player_by_client_id(client);
    if (p != NULL) {
        ChallengeClientRecords *r = &challenge4p_mode_state.client_records[client];
        if (r->present != 0) {
            TObjTombstoneSpot *spot = &r->records.tombstone_spot;
            spot->phase = resolve_challenge_record_set(RECORD_SET_CURRENT);
            spot->layout = challenge4p_mode_state.stage;
            spot->floor = challenge4p_mode_state.current_floor;
            VecCopy(&spot->position, &p->position);
            TObjTombstoneSpot *saved = &get_character_save_record(client)->challenge.tombstone_spot;
            *saved = *spot;
        }
    }
}

void setup_split_screen(void) {
    u32 i;
    TObjPlayer *player;
    TPlyCharData *char_data;

    split_screen_flag = 1;
    split_screen_challenge_created = 0;
    if (challenge_retry_object != NULL) {
        split_screen_flag = 0;
        return;
    }
    if (!is_split_screen()) {
        split_screen_flag = 0;
        return;
    }
    if (split_screen_flag != 0) {
        challenge_retry_object = TChallenge4P::create();
        split_screen_challenge_created = 1;
        split_screen_flag = 0;
        set_split_screen_name("Area00");
        i = 0;
        do {
            player = get_player_by_client_id(i);
            char_data = TAdSinglePlyChrSelectGC::get_char_index(i);
            if ((player != NULL) && (char_data != NULL)) {
                player->export_character_data(char_data);
            }
            i += 1;
        } while (i != 4U);
    }
}

void load_tombstone_resources() {
    TObjTombstone::load_resources();
}

void destroy_tombstone() {
    TObjTombstone::destroy();
}

TChallenge4P *TChallenge4P::create() {
    return new TChallenge4P(tl_su);
}

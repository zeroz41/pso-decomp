#include "pso/system/SoundEffect.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/network/TGameProtocol.h"
#include "types.h"
#include "pso/audio/SoundRequests.h"
#include "pso/audio/MusicControl.h"
#include "pso/system/byteswap.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/network/TLobby.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerSlots.h"
#include "pso/network/client_id.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/object/TObjChallengeRetry.h"
#include "pso/quest/challenge/ChallengeCommands.h"
#include "pso/map/FloorArea.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/system/ControllerInput.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "ArrayCount.h"
#include "pso/system/ControllerInputState.h"

extern "C" {
s32 challenge_retry_cmd_table[3] = { 1, 0, 0 };
__declspec(section ".data") f32 challenge_retry_window_pos[2] = { 360.0f, 125.0f };
}

const char *obj_challenge_retry_class_name = "TObjChallengeRetry";
void build_6x9D_packet(u8 *packet);
void build_6x97_packet(u8 *packet);
extern "C" {

TObjChallengeRetry *TObjChallengeRetry::create(TObject *parent) {
    return new TObjChallengeRetry(parent);
}

TObjChallengeRetry::TObjChallengeRetry(TObject *parent) : TObject(parent) {
    m_name = obj_challenge_retry_class_name;
    is_designated = is_designated_client();
    selection_sent = 0;
    menu = NULL;
    message = NULL;
    state = CHALLENGE_RETRY_STATE_WAIT_IN_PIONEER2;
}

TObjChallengeRetry::~TObjChallengeRetry() {
    if (is_designated != 0 && selection_sent == 0) {
        send_challenge_retry_cmd(0);
    }
}

void TObjChallengeRetry::run_task() {
    this->is_designated = is_designated_client();
    switch (this->state) {
    case CHALLENGE_RETRY_STATE_WAIT_IN_PIONEER2:
        this->update_state_0();
        break;
    case CHALLENGE_RETRY_STATE_CONFIRM:
        this->handle_challenge_retry_confirm();
        break;
    case CHALLENGE_RETRY_STATE_RETRY_MENU:
        this->update_challenge_retry();
        break;
    case CHALLENGE_RETRY_STATE_LOSS_SEQUENCE:
        this->handle_loss_sequence();
        break;
    case CHALLENGE_RETRY_STATE_DESTROY_COUNTDOWN:
        this->update_destroy_countdown();
        break;
    }
    if (!is_ready_to_draw()) {
        send_45_and_close_windows();
        this->close_window_2c();
        this->close_message();
        this->queue_destruction();
    }
}

void TObjChallengeRetry::update_state_0() {
    s32 no_player_flagged;
    s32 client;
    TObjPlayer *player;

    switch (get_current_floor_area()) {
    case AREA_PIONEER2_EP1:
    case AREA_PIONEER2_EP2:
        if (has_window_task_root()) {
            play_player_default_effect();
            no_player_flagged = 1;
            for (client = 0; client < 4; client++) {
                player = get_player_by_client_id(client);
                if (player != NULL && player->test_actor_flags(ACTOR_FLAG_HIDDEN)) {
                    no_player_flagged = 0;
                    break;
                }
            }
            if (no_player_flagged != 0) {
                if (this->is_designated != 0) {
                    send_45_and_close_windows();
                    show_ctrl_and_play_effect();
                    this->state = CHALLENGE_RETRY_STATE_RETRY_MENU;
                    return;
                }
                send_45_and_close_windows();
                play_player_default_effect();
                open_message();
                this->state = CHALLENGE_RETRY_STATE_LOSS_SEQUENCE;
            }
        }
        break;
    }
}

void TObjChallengeRetry::handle_challenge_retry_confirm() {
    TObjPlayer *player;
    play_default_effect();
    player = get_player_by_client_id(local_client_id);
    if ((player != NULL) && !player->is_controls_locked() &&
        test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_A)) {
        send_45_and_close_windows();
        show_ctrl_and_play_effect();
        this->state = CHALLENGE_RETRY_STATE_RETRY_MENU;
    }
}

void TObjChallengeRetry::update_challenge_retry() {
    s32 selected_menu_value;
    s32 close_requested;
    show_ctrl_and_play_effect();
    if (this->menu == NULL) {
        open_loss_menu();
    }
    close_requested = 0;
    if (this->menu->is_decided()) {
        selected_menu_value = this->menu->get_selected_value();
        if (selected_menu_value == 2) {
            close_requested = 1;
        } else {
            send_challenge_retry_cmd(challenge_retry_cmd_table[selected_menu_value]);
            send_45_and_close_windows();
            play_player_default_effect();
            this->selection_sent = 1;
            this->state = CHALLENGE_RETRY_STATE_LOSS_SEQUENCE;
            return;
        }
    }
    if ((close_requested != 0) || test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B)) {
        close_window_2c();
        send_45_and_close_windows();
        play_default_effect();
        this->state = CHALLENGE_RETRY_STATE_CONFIRM;
    }
}

void TObjChallengeRetry::handle_loss_sequence() {
    play_player_default_effect();
    switch (get_challenge_failure_choice()) {
    case 0:
        play_cue_stream_file("lose.adx");
        send_45_and_close_windows();
        close_window_2c();
        close_message();
        queue_destruction();
        return;
    case 1:
        play_sound_effect(0x52812, 0, 0, 0);
        send_45_and_close_windows();
        play_default_effect();
        close_message();
        close_window_2c();
        this->countdown = 30;
        this->state = CHALLENGE_RETRY_STATE_DESTROY_COUNTDOWN;
        return;
    default:
        if ((this->is_designated != 0) && (this->selection_sent == 0)) {
            send_45_and_close_windows();
            show_ctrl_and_play_effect();
            close_message();
            open_loss_menu();
            this->state = CHALLENGE_RETRY_STATE_RETRY_MENU;
        }
        return;
    }
}

void TObjChallengeRetry::update_destroy_countdown() {
    s32 countdown;
    play_default_effect();
    countdown = this->countdown - 1;
    this->countdown = countdown;
    if (countdown <= 0) {
        confirm_challenge_retry();
        send_45_and_close_windows();
        close_window_2c();
        close_message();
        queue_destruction();
    }
}

s32 TObjChallengeRetry::is_designated_client() {
    return local_client_id == designated_client_id;
}

void TObjChallengeRetry::play_player_default_effect() {
    TObjPlayer *player;
    player = get_player_by_client_id(local_client_id);
    if ((player != NULL) && !player->check_player_flag1()) {
        send_impose_hold(player, -1);
    }
}

void TObjChallengeRetry::play_default_effect() {
    TWindowCtrl::disable_client_main_menu(local_client_id);
    play_player_default_effect();
}

void TObjChallengeRetry::show_ctrl_and_play_effect() {
    TWindowCtrl::suppress_slot(local_client_id);
    play_player_default_effect();
}

void TObjChallengeRetry::send_45_and_close_windows() {
    TObjPlayer *player;
    player = get_player_by_client_id(local_client_id);
    if ((player != NULL) && player->check_player_flag1()) {
        send_release_hold(player);
    }
    TWindowCtrl::unsuppress_slot(local_client_id);
    TWindowCtrl::enable_client_main_menu(local_client_id);
}

void TObjChallengeRetry::open_loss_menu() {
    if (this->menu != NULL) {
        this->menu->close();
        this->menu = NULL;
    }
    this->menu =
        reinterpret_cast<TWindowSubComCardList *>(create_window_menu_default(get_window_layout_position(58), 3));
    if (this->menu != NULL) {
        this->menu->add_text_entry(get_message_text(TEXT_GAME_MESSAGES_TRY_AGAIN), 5, 0);
        this->menu->add_text_entry(get_message_text(TEXT_GAME_MESSAGES_QUIT), 5, 1);
        this->menu->add_text_entry(get_message_text(TEXT_GAME_MESSAGES_JOIN_A_CHAT), 5, 2);
        this->menu->calc_window_size();
        this->menu->set_loss_flag();
        this->menu->set_selected_index(2);
    }
}

void TObjChallengeRetry::close_window_2c() {
    if (this->menu != NULL) {
        this->menu->close();
        this->menu = NULL;
    }
}

void TObjChallengeRetry::open_message() {
    if (this->message != NULL) {
        this->message->close();
        this->message = NULL;
    }
    this->message = TWindowMessage::create(get_window_layout_position(57), challenge_retry_window_pos, 1);
    if (this->message != NULL) {
        this->message->set_depth(70200.0f);
        this->message->append_line(get_message_text(TEXT_GAME_MESSAGES_LEADER_SELECTING_RETRY), 1);
    }
}

void TObjChallengeRetry::close_message() {
    if (this->message != NULL) {
        this->message->close();
        this->message = NULL;
    }
}
}

s32 is_ready_to_draw() {
    if (is_challenge_retry_menu_disabled() || (count_challenge_players() <= 1)) {
        return 0;
    }
    return 1;
}

void bswap_packet_field(s32 *value) {
    bswap_32((u32 *)value);
}

void TObjTombstoneRecord::bswap() {
    bswap_16((u16 *)&deaths);
    bswap_32(&date);
    bswap_32((u32 *)&rt_index);
    bswap_32((u32 *)&position.x);
    bswap_32((u32 *)&position.y);
    bswap_32((u32 *)&position.z);
}

void TObjTombstoneSpot::bswap() {
    bswap_32((u32 *)&position.x);
    bswap_32((u32 *)&position.y);
    bswap_32((u32 *)&position.z);
}

void ChallengeStageRank::bswap() {
    bswap_32(&award_flags);
    bswap_32((u32 *)&rank);
}

void ChallengeRecord::bswap() {
    s32 i;
    bswap_16(&title_color);
    for (i = 0; i < 23; i++) {
        bswap_packet_field(&stage_times[i]);
    }
    tombstone.bswap();
    tombstone_spot.bswap();
    for (i = 0; i < ARRAY_COUNT(ranks); i++) {
        ranks[i].bswap();
    }
    ep2_split_rank.bswap();
    for (i = 0; i < ARRAY_COUNT(ep2_split_stage_times); i++) {
        bswap_packet_field(&ep2_split_stage_times[i]);
    }
}

G_SetChallengeRecords_V3_6x7C::G_SetChallengeRecords_V3_6x7C() {
    __base_G_SetChallengeRecordsBase_6x7C.header.subcommand = SUBCMD_6x7C_SET_CHALLENGE_RECORDS;
    __base_G_SetChallengeRecordsBase_6x7C.header.size = 66;
}

void G_SetChallengeRecords_V3_6x7C::send() {
    bswap();
    send_subcommand(this);
}

void G_SetChallengeRecords_V3_6x7C::bswap() {
    __base_G_SetChallengeRecordsBase_6x7C.header.bswap();
    bswap_16(&__base_G_SetChallengeRecordsBase_6x7C.client_id);
    records.bswap();
}

void build_6x8A_packet(G_ShowChallengeTimeRecordsWindow_6x8A *packet) {
    packet->header.subcommand = SUBCMD_6x8A_SHOW_CHALLENGE_TIME_RECORDS_WINDOW;
    packet->header.size = sizeof(G_ShowChallengeTimeRecordsWindow_6x8A) / 4;
}

void G_ShowChallengeTimeRecordsWindow_6x8A::send() {
    bswap();
    send_subcommand(this);
}

void G_ShowChallengeTimeRecordsWindow_6x8A::bswap() {
    header.bswap();
    bswap_32((u32 *)&which);
}

void build_6x95_packet(G_SetChallengeTime_6x95 *packet) {
    packet->header.subcommand = SUBCMD_6x95_SET_CHALLENGE_TIME;
    packet->header.size = sizeof(G_SetChallengeTime_6x95) / 4;
}

void G_SetChallengeTime_6x95::send() {
    bswap();
    send_subcommand(this);
}

void G_SetChallengeTime_6x95::bswap() {
    header.bswap();
    bswap_32((u32 *)&client_id);
    bswap_32((u32 *)&time);
    bswap_32(&unused[0]);
    bswap_32(&unused[1]);
}

void build_6x97_packet(u8 *packet) {
    G_ClientIDHeader *header = (G_ClientIDHeader *)packet;
    header->subcommand = SUBCMD_6x97_SELECT_CHALLENGE_MODE_FAILURE_OPTION;
    header->size = 5;
}

void bswap_client_id_packet(G_SelectChallengeModeFailureOption_6x97 *packet) {
    packet->header.bswap();
    bswap_32(&packet->client_id);
    bswap_32(&packet->is_retry);
    bswap_32(&packet->unused1);
    bswap_32(&packet->unused2);
}

void send_and_handle_60_wrapper(G_SelectChallengeModeFailureOption_6x97 *packet) {
    bswap_client_id_packet(packet);
    send_subcommand(packet);
}

void build_6x9D_packet(u8 *packet) {
    G_ClientIDHeader *header = (G_ClientIDHeader *)packet;
    header->subcommand = SUBCMD_6x9D_SET_CHALLENGE_DEAD_FLAG;
    header->size = 2;
}

void send_challenge_dead_flag_packet(G_SetChallengeDeadFlag_6x9D *packet) {
    packet->bswap();
    send_subcommand((u8 *)packet);
}

void G_SetChallengeDeadFlag_6x9D::bswap() {
    header.bswap();
    bswap_32(&client_id);
}

#include "pso/system/CharacterSaveRecordLookup.h"
#include "types.h"
#include "pso/quest/challenge/ChallengeCommands.h"
#include "pso/network/TLobby.h"
#include "pso/object/TObjChallengeRetry.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/quest/challenge/TChallenge.h"
#include "pso/quest/challenge/ChallengeModeState.h"
#include "pso/object/TObjChallengeRetry.h"
#include "pso/player/PlayerSlots.h"
#include "pso/network/client_id.h"

#include <stddef.h>

#include "pso/network/protocol/subcmd_6x.h"
#include "pso/network/protocol/SubcommandHandlers.h"
#include "pso/quest/challenge/ChallengeCommands.h"
#include "ArrayCount.h"

// 6x7C client_id asking every client to send its challenge records.
enum challenge_records_request { CHALLENGE_RECORDS_REQUEST_ALL = 0xFFFF };

void TLobby::send_challenge_records(TChallenge *challenge) {
    G_SetChallengeRecords_V3_6x7C packet;
    packet.__base_G_SetChallengeRecordsBase_6x7C.client_id = (s16)local_client_id;
    packet.records = get_character_save_record(0xFFFF)->challenge;
    packet.send();
}

void send_own_challenge_records(void) {
    ChallengeClientRecords *own;
    if (is_challenge_mode()) {
        own = &challenge_mode_state.client_records[local_client_id];
        if (get_character_save_record(0xFFFF) != NULL) {
            own->records = get_character_save_record(0xFFFF)->challenge;
            if (challenge_task != NULL) {
                TLobby::send_challenge_records(challenge_task);
            }
        }
    }
}

void TChallenge::send_6x7c_request_all_records() {
    G_SetChallengeRecords_V3_6x7C packet;
    packet.__base_G_SetChallengeRecordsBase_6x7C.client_id = CHALLENGE_RECORDS_REQUEST_ALL;
    packet.send();
}

void handle_6x7C_set_challenge_records(game_subcommand *subcommand) {
    s32 id;
    ChallengeClientRecords *rec;
    if (!is_challenge_mode()) {
        return;
    }
    G_SetChallengeRecords_V3_6x7C *command = static_cast<G_SetChallengeRecords_V3_6x7C *>(subcommand);
    command->bswap();
    id = command->__base_G_SetChallengeRecordsBase_6x7C.client_id;
    if (id == local_client_id) {
        return;
    }
    if (id == CHALLENGE_RECORDS_REQUEST_ALL) {
        TLobby::send_challenge_records(challenge_task);
        return;
    }
    if (id < 0 || id >= ARRAY_COUNT(challenge_mode_state.client_records)) {
        return;
    }
    rec = &challenge_mode_state.client_records[id];
    if (rec->present == 0) {
        TLobby::send_challenge_records(challenge_task);
    }
    rec->present = 1;
    rec->records = command->records;
}

void send_challenge_with_value(TChallenge *challenge, s32 window_mode) {
    G_ShowChallengeTimeRecordsWindow_6x8A packet;
    build_6x8A_packet(&packet);
    packet.which = window_mode;
    packet.send();
}

void handle_6x8A_show_challenge_time_records_window(game_subcommand *subcommand) {
    G_ShowChallengeTimeRecordsWindow_6x8A *command = static_cast<G_ShowChallengeTimeRecordsWindow_6x8A *>(subcommand);
    if (!is_challenge_mode()) {
        return;
    }
    command->bswap();
    if (command->which < 0 || command->which >= 17) {
        return;
    }
    challenge_task->set_challenge_record_page(command->which);
}

void send_challenge_time(s32 clear_time) {
    G_SetChallengeTime_6x95 packet;
    build_6x95_packet(&packet);
    packet.time = encode_challenge_time(clear_time);
    packet.client_id = local_client_id;
    packet.send();
}

void handle_6x95_set_challenge_time(game_subcommand *subcommand) {
    G_SetChallengeTime_6x95 *command = static_cast<G_SetChallengeTime_6x95 *>(subcommand);
    s32 idx;
    s32 t;
    s32 r;
    if (!is_challenge_mode()) {
        return;
    }
    command->bswap();
    t = command->time;
    idx = command->client_id;
    r = decode_challenge_time(t);
    if (idx < 0 || idx >= ARRAY_COUNT(challenge_mode_state.client_time_records)) {
        return;
    }
    if (is_challenge_time_invalid(r)) {
        t = encode_challenge_time(0x8C9F);
    }
    challenge_mode_state.client_time_records[idx] = t;
}

void handle_6x97_select_challenge_mode_failure_option(game_subcommand *subcommand) {
    G_SelectChallengeModeFailureOption_6x97 *packet =
        static_cast<G_SelectChallengeModeFailureOption_6x97 *>(subcommand);
    s32 choice;

    if (is_challenge_mode()) {
        bswap_client_id_packet(packet);
        choice = packet->is_retry;
        if ((choice < 0) || (choice > 1)) {
            choice = 0;
        }
        challenge_mode_state.retry_choice = choice;
    }
}

void send_challenge_retry_cmd(s32 choice) {
    G_SelectChallengeModeFailureOption_6x97 packet;
    if (is_challenge_mode()) {
        build_6x97_packet((u8 *)&packet);
        packet.is_retry = choice;
        packet.client_id = local_client_id;
        send_and_handle_60_wrapper(&packet);
    }
}

void send_challenge_dead_flag(s32 index) {
    ChallengeDeadFlagStack stack;
    if (!is_challenge_mode()) {
        return;
    }
    if (index < 0 || index >= 4) {
        return;
    }
    build_6x9D_packet((u8 *)&stack);
    stack.client_id = index;
    send_challenge_dead_flag_packet((G_SetChallengeDeadFlag_6x9D *)&stack);
}

void handle_6x9D_set_challenge_dead_flag(game_subcommand *subcommand) {
    G_SetChallengeDeadFlag_6x9D *command = static_cast<G_SetChallengeDeadFlag_6x9D *>(subcommand);
    s32 idx;
    if (!is_challenge_mode()) {
        return;
    }
    command->bswap();
    idx = command->client_id;
    if (idx < 0 || idx >= ARRAY_COUNT(challenge_mode_state.client_died)) {
        return;
    }
    if (get_player_by_client_id(idx) != NULL) {
        challenge_mode_state.client_died[idx] = 1;
    }
}

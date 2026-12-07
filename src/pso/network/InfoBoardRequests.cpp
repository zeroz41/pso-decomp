#include "pso/system/CharacterSaveRecordLookup.h"
#include "types.h"
#include "pso/network/InfoBoardState.h"
#include "pso/network/InfoBoardRequests.h"
#include <string.h>
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/network/TProtocol.h"

void reset_info_board() {
    (info_board_state_flags) = 0;
    (information_board_response_buffer) = 0;
}

void set_info_board_text(char *text) {
    char *board_text;
    board_text = get_character_save_record(0xFFFFU)->info_board_text;
    mask_profanity_words(text, get_shared_text_buffer());
    strncpy(board_text, get_shared_text_buffer(), SHORT_MAIL_TEXT_SIZE - 1);
    board_text[SHORT_MAIL_TEXT_SIZE - 1] = 0;
    info_board_state_flags |= 1;
}

char *TLobby::get_info_board_text() {
    return get_character_save_record(0xFFFF)->info_board_text;
}

void flush_pending_send() {
    if (info_board_state_flags & 1) {
        if (TLobby::protocol_instance != NULL) {
            TLobby::protocol_instance->send_text_packet_D9(TLobby::get_info_board_text());
        }
        info_board_state_flags &= 0xFFFFFFFE;
    }
}

void request_info_board(TRecvInfoBoard *buffer) {
    if (information_board_response_buffer == NULL) {
        information_board_response_buffer = buffer;
        info_board_state_flags &= 0xFFFFFFFD;
        if (TLobby::protocol_instance != NULL) {
            TLobby::protocol_instance->send_info_board_request();
        }
    }
}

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
#include "pso/ui/window/TWindowSubInformationBoard.h"
#include "pso/ui/window/TextBuilder.h"

void reset_info_board_on_load() {
    reset_info_board();
}

void reset_info_board_on_unload() {
    reset_info_board();
}

void reset_info_board() {
    (info_board_state_flags) = 0;
    (information_board_response_buffer) = 0;
}

void set_info_board_text(char *text) {
    char *board_text = get_character_save_record(0xFFFFU)->info_board_text;
    mask_profanity_words(text, get_shared_text_buffer());
    strncpy(board_text, get_shared_text_buffer(), SHORT_MAIL_TEXT_SIZE - 1);
    board_text[SHORT_MAIL_TEXT_SIZE - 1] = 0;
    info_board_state_flags |= 1;
}

char *get_info_board_text() {
    return get_character_save_record(0xFFFF)->info_board_text;
}

void flush_pending_send() {
    if (info_board_state_flags & 1) {
        if (TLobby::protocol_instance != NULL) {
            TLobby::protocol_instance->send_text_packet_D9(get_info_board_text());
        }
        info_board_state_flags &= ~0x1;
    }
}

void request_info_board(TRecvInfoBoard *buffer) {
    if (information_board_response_buffer == NULL) {
        information_board_response_buffer = buffer;
        info_board_state_flags &= ~0x2;
        if (TLobby::protocol_instance != NULL) {
            TLobby::protocol_instance->send_info_board_request();
        }
    }
}

void TWindowSubInformationBoard::clear_if_current(TRecvInfoBoard *board) {
    if (information_board_response_buffer == board) {
        information_board_response_buffer = NULL;
    }
}

s32 info_board_state_flags;
TRecvInfoBoard *information_board_response_buffer;

TRecvInfoBoard *get_info_board_ptr() {
    TRecvInfoBoard *p;
    if (!(info_board_state_flags & 2)) {
        return NULL;
    }
    p = information_board_response_buffer;
    if (p != NULL) {
        return p;
    }
    return NULL;
}

void store_info_board_response(TRecvInfoBoard *info_board) {
    if (!(info_board_state_flags & 2) && (information_board_response_buffer != NULL)) {
        info_board_state_flags |= 2;
        *information_board_response_buffer = *info_board;
    }
}

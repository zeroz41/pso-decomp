#ifndef PSO_NETWORK_INFOBOARDSTATE_H
#define PSO_NETWORK_INFOBOARDSTATE_H

#include "types.h"

struct TRecvInfoBoard;

TRecvInfoBoard *get_info_board_ptr();

extern s32 info_board_state_flags;
extern TRecvInfoBoard *information_board_response_buffer;

// The info board (InfoBoardState.cpp): the player's own text (CharacterSaveRecord), and the reply to
// request_info_board.
char *get_info_board_text();
void store_info_board_response(TRecvInfoBoard *info_board);

#endif

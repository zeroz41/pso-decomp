#ifndef PSO_UI_CHAT_SYMBOLCHATCOMMAND_H
#define PSO_UI_CHAT_SYMBOLCHATCOMMAND_H

#include "types.h"

extern "C" {
const char *get_technique_name(s32 id);
}

struct game_subcommand;

void handle_6x07_symbol_chat(game_subcommand *subcommand);

#endif

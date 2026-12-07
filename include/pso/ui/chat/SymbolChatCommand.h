#ifndef PSO_UI_CHAT_SYMBOLCHATCOMMAND_H
#define PSO_UI_CHAT_SYMBOLCHATCOMMAND_H

#include "types.h"

// Unsigned, unlike the long ids of the menu entries: draw_technique_row widens its short id for each apart.
const char *get_technique_name(u32 id);

struct game_subcommand;

void handle_6x07_symbol_chat(game_subcommand *subcommand);

#endif

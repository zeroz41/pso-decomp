#ifndef PSO_NETWORK_TPLYJOINLOBBYENTRY_H
#define PSO_NETWORK_TPLYJOINLOBBYENTRY_H

#include "types.h"
#include "pso/network/TLobby.h"
#include "pso/network/protocol/subcmd_6x.h"

class TPlyCharData;
class TPlyDispConfig;
class ActionPalette;
class TProtocol;
struct gc_tag;
struct TAdScrollWinGC;
struct TKeyBoardControl;
struct TLobby;
struct TWindowMakeTeam;
struct TWindowMenu;

extern TWindowMenu *TLobby_warp_menu_window;
extern TWindowMenu *lobby_submenu_window;
extern TWindowMenu *lobby_make_team_menu_window;
extern TWindowMakeTeam *lobby_make_team_window;
extern TWindowMenu *lobby_keyboard_prompt_window;
extern TKeyBoardControl *lobby_keyboard_controller;
extern TAdScrollWinGC *lobby_scroll_text_window;
// The idle-timeout warning window TDialCut::run_task opens.
extern TWindowMessage *lobby_idle_timeout_window;

void handle_lobby_text(const char *text);
void handle_server_message(const char *text, u8 unused);
void handle_error(const char *text);
void update_state_with_location(void);
void lobby_init_hook(void);

void show_dialog_value_line(const char *text);
void bswap_extended_subcommand_header(extended_game_command_header *header);
void handle_6x6F_set_quest_flags_v2(game_subcommand *subcommand);
void handle_6x71_unblock_game_join(game_subcommand *subcommand);
void handle_6x72_resume_game(game_subcommand *subcommand);
void send_6x6F_quest_flags(s32 client_id);

extern char lobby_ship_name[40];

#endif

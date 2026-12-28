#ifndef PSO_SYSTEM_SCENE_ONLINELOBBYSCENE_H
#define PSO_SYSTEM_SCENE_ONLINELOBBYSCENE_H

#include "types.h"

void run_online_lobby_scene(void);
void cleanup_online_lobby_scene(void);
void send_and_handle();
void blocking_vsync();
void start_udp_test_game();
void run_online_lobby_frame();

// Set by the city area warp confirm, the battle end cleanup and a lobby player leaving: while it is 1 the lobby
// packet handlers wait and run_online_non_quest_frame runs reload_lobby_floor_scene (floor_reload_pending:
// reload_floor_scene).
extern s16 lobby_floor_reload_pending;
void init_chr_select();
void reset_to_chr_select();
void reload_floor_scene();
void update_periodic_tick();
void start_quest_mission(void);
void change_floor_reload_area(void);
void reload_lobby_floor_scene(void);
int online_lobby_check_stub(void);

// One peer of the UDP test game (start_udp_test_game): its address, and the
// copy bswap_udp_test_header byte-swaps into the ip_addr a join entry takes.
struct UdpTestGameEntry {
    u32 address;
    u32 ip_addr;
    void bswap_udp_test_header();
};

void set_new_game_setup_ready();

void free_floor_game_state();
void clear_challenge_task_created();

#endif

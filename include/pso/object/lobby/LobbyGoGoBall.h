#ifndef PSO_OBJECT_LOBBY_LOBBYGOGOBALL_H
#define PSO_OBJECT_LOBBY_LOBBYGOGOBALL_H

#include "types.h"
#include "dolphin/mtx/GeoTypes.h"
#include "pso/network/protocol/protocol_types.h"

// G_GoGoBall_6x79::mode and GoGoBallSyncState::mode: ALT (A held at the throw) selects the *_alt throw speeds of
// the configuration.
enum gogo_ball_throw_mode {
    GOGO_BALL_THROW_NORMAL = 0,
    GOGO_BALL_THROW_ALT = 1,
};

// GoGoBallSyncState::goal_flags: the ball rests in a goal (update_goal_checks; one-point goals team0_goal /
// team1_goal, three-point goals three_point_goal_team0 / _team1). The 4 and 8 bits are tested but never set.
enum gogo_ball_goal_flag {
    GOGO_BALL_GOAL_TEAM0 = 0x1,
    GOGO_BALL_GOAL_TEAM1 = 0x2,
    GOGO_BALL_GOAL_THREE_POINT_TEAM0 = 0x10,
    GOGO_BALL_GOAL_THREE_POINT_TEAM1 = 0x20,
};

// 6x79: where the lobby Go-Go ball was thrown from.
struct G_GoGoBall_6x79 : game_subcommand {
    G_ClientIDHeader header;
    s32 sequence;
    s32 angle;
    f32 x;
    f32 z;
    u8 mode; // a gogo_ball_throw_mode
    void init();
    void send();
    void bswap();
};

LAYOUT_ASSERT(G_GoGoBall_6x79_size, sizeof(G_GoGoBall_6x79) == 0x18);

// The lobby Go-Go ball as last received from the 6x79 subcommand, plus the goals it scored.
struct GoGoBallSyncState {
    Vec position;   // ball position from the packet (y is always 0)
    s32 angle;      // passed to the ball's throw setup
    s16 goal_flags; // gogo_ball_goal_flag bits
    s16 applied;    // 0 while a received packet waits to be applied to the ball
    s32 sequence;   // the ball takes a packet only when this is not older than its own
    u8 mode;        // a gogo_ball_throw_mode
};

LAYOUT_ASSERT(GoGoBallSyncState_size, sizeof(GoGoBallSyncState) == 0x1C);

// GoGoBallConfig::ball_type, named after the texture list each draws with (lobby_gvm_texture_handles has the same
// index); a goal with GOGO_BALL_CHU launches TGoGoBallRocket, one with GOGO_BALL_BOMB shakes the camera.
enum gogo_ball_type_id {
    GOGO_BALL_CHU = 0,  // robby_chu.gvm
    GOGO_BALL_BIRI = 1, // biri_ball.gvm
    GOGO_BALL_BOMB = 2, // bom_ball.gvm
    GOGO_BALL_SOFT = 3, // soft_ball.gvm
    GOGO_BALL_CAT = 6,  // robby_cat.gvm
};

// One of the ten lobby Go-Go ball setups, copied from the table by the internet beat.
struct GoGoBallConfig {
    f32 gravity;
    f32 restitution; // the ball keeps this much of its speed on each bounce
    f32 pad_8;
    f32 throw_forward_speed;
    f32 throw_up_speed;
    s16 lifetime; // frames before the ball says "Good Bye"; also the goal effects' lifetime
    u8 pad_16;
    u8 pad_17;
    u8 pad_18;
    u8 pad_19;
    f32 radius;
    Vec start_position;
    Vec team1_goal; // a ball resting here scores one point for team 1
    Vec team0_goal; // a ball resting here scores one point for team 0
    f32 goal_radius;
    u16 ball_type;               // gogo_ball_type_id: selects the ball's model and textures
    f32 throw_forward_speed_alt; // used instead when the sync state's mode is GOGO_BALL_THROW_ALT
    f32 throw_up_speed_alt;
    void copy_state(GoGoBallConfig *src);
};

LAYOUT_ASSERT(GoGoBallConfig_size, sizeof(GoGoBallConfig) == 0x54);

extern GoGoBallConfig gogo_ball_configuration;
extern GoGoBallSyncState gogo_ball_sync_state;

// The two teams' scores, shown in the lobby timer window.
extern s32 gogo_ball_team_scores[];
s16 get_gogo_ball_score(s32 team);
void set_gogo_ball_score(s32 team, s32 score);
void add_gogo_ball_one_point_score(s32 team);
void add_gogo_ball_three_point_score(s32 team);
void close_gogo_ball_timer();

// Sends the 6x79 throw of the ball at position; handle_6x79_gogo_ball receives it.
void throw_gogo_ball(Vec *position, s32 angle, s32 sequence);
void handle_6x79_gogo_ball(game_subcommand *subcommand);

// The Go-Go ball's model and the lobby textures (biri_ball.bml, robby_*.gvm, ...).
void load_lobby_textures();
void free_lobby_textures();

#endif

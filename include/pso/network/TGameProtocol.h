#ifndef PSO_NETWORK_TGAMEPROTOCOL_H
#define PSO_NETWORK_TGAMEPROTOCOL_H

#include "pso/system/task/TObject.h"
#include "types.h"

class TGameProtocol : public TObject {
public:
    TGameProtocol(TObject *parent);
    virtual ~TGameProtocol();
    virtual void run_task();
    static const char *class_name;
    static TGameProtocol *instance;
    // Counts 0..3 each frame; packets whose slot matches it are flushed (inferred name).
    u32 frame_slot;
};

LAYOUT_ASSERT(TGameProtocol_size, sizeof(TGameProtocol) == 0x20);

// The TObject whose children are the game packets TGameProtocol::run_task flushes.
extern TObject *game_protocol_instance;

struct game_subcommand;
struct G_ParameterHeader;

// Runs a 6x subcommand through pso_command_dispatch_table here.
void dispatch_6x_subcommand(G_ParameterHeader *command);

// Runs the `size` bytes of subcommands of a received 60, 62, 6C or 6D command through
// pso_command_dispatch_table, the handlers allowed on the current floor area only.
void recv_pso_data_buf(u8 *cursor, size_t size);

// Sends a 6x subcommand to every client and runs it here too.
void send_subcommand(game_subcommand *cmd);
// Sends a 6x subcommand to the leader (or runs it here offline).
void send_subcommand_to_leader(game_subcommand *cmd);
// Sends a 6x subcommand to every client (queued per client in a game) and runs it here too.
void broadcast_subcommand(void *cmd);

void handle_6x02(game_subcommand *subcommand);
void handle_6x03(game_subcommand *subcommand);
void handle_6x04_legacy_activate_switch_by_token(game_subcommand *subcommand);
void handle_6x9E_player_camera_shutter_sound(game_subcommand *subcommand);

#endif

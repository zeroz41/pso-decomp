#ifndef PSO_TECHNIQUE_TTECLUKER_H
#define PSO_TECHNIQUE_TTECLUKER_H

#include "types.h"
#include "pso/technique/TTecBomb.h"
#include "pso/technique/TTecLukerCol.h"
#include "pso/player/PlayerTelepipe.h"

class TPutPosCtrl;
class TTecLukerEff;

// The telepipe technique: places a pipe (field + visual) near its caster and, once a player
// selects it, warps everyone back to the city. Field names below follow their use.
struct TTecLuker : public TTecBomb {
    // phase: run_task's steps from placing the pipe to the warp.
    enum phase_id {
        PHASE_PLACING = 0, // setup_telepipe_field once a spot is found
        PHASE_OPEN = 1,    // waits for the traveller to select the field
        PHASE_WARPING = 2, // counts warp_frames
        PHASE_WARP = 3,    // sends the inter-level warp
        PHASE_DONE = 4,    // queue_destruction
    };

    // The level a TTecLuker is created with for a pipe that already has its place: it stands at
    // `target` at once. A cast passes 0 and searches a spot near the caster.
    enum level_id { LEVEL_PLACED = 10 };

    static const char *name;
    static u8 visit_counts[4];
    TTecLuker(TObjBase *source, Vec *pos, Vec *target, s32 level);
    virtual ~TTecLuker();
    virtual void apply_to_target(TObjAction *);
    virtual void run_task();
    TPutPosCtrl *placement; // the placement search a local caster starts for the pipe
    TTecLukerCol *field;    // the selectable field at pipe_pos
    s16 floor;              // get_current_floor() when cast
    u16 traveller;          // the client the pipe belongs to (local_client_id or the caster)
    TTecLukerEff *visual;
    Vec pipe_pos;
    phase_id phase;
    s32 warp_frames; // frames spent in PHASE_WARPING
    static void apply_all_players();
    static void create_for_player(int client, Vec *pos);
    static void create(TObjBase *source, Vec *pos, Vec *target, s32 level);
    void setup_telepipe_field();
    // Session resource callbacks (TLobby's floor load/release table).
    static void reset_visit_counts_on_floor_load();
    static void reset_visit_counts_on_floor_free();
};

// The telepipe arrival spot of player slot (and its heading), taken once; NULL when none is pending.
const Vec *consume_telepipe_arrival(u16 slot, s32 *heading);
// Whether a telepipe record is on another floor or more than 0.2 away (on the ground plane) from p.
struct PlayerTelepipe;
s32 telepipe_record_differs(PlayerTelepipe *r, s16 floor, Vec *p, u16 unused);

LAYOUT_ASSERT(TTecLuker_size, sizeof(TTecLuker) == 0x110);

void create_quest_telepipe_for_client(u16 client);
void restore_floor_telepipes();
struct game_subcommand;

void handle_6x68_set_telepipe_state(game_subcommand *subcommand);

void reset_telepipe_visit_counts(void);

// TTecLuker.cpp implements the telepipe record and the selectable field too: their accessors.
inline s32 PlayerTelepipe::get_floor() {
    return floor;
}

inline s32 TTecLukerCol::get_interacted() {
    return interacted;
}

inline void TTecLukerCol::clear_interacted() {
    interacted = 0;
}

#endif

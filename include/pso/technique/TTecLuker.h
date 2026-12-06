#ifndef PSO_TECHNIQUE_TTECLUKER_H
#define PSO_TECHNIQUE_TTECLUKER_H

#include "types.h"
#include "pso/technique/TTecCircle.h"

class PositionPlacementQueue;
class TTelepipeSelectField;
class TTelepipeEffect;

// TTecLuker::phase: run_task's steps from placing the pipe to the warp.
enum TTecLuker_phase {
    TELEPIPE_PHASE_PLACING = 0, // setup_telepipe_field once a spot is found
    TELEPIPE_PHASE_OPEN = 1,    // waits for the traveller to select the field
    TELEPIPE_PHASE_WARPING = 2, // counts warp_frames
    TELEPIPE_PHASE_WARP = 3,    // sends the inter-level warp
    TELEPIPE_PHASE_DONE = 4,    // queue_destruction
};

// The level a TTecLuker is created with for a pipe that already has its place: it stands at
// `target` at once. A cast passes 0 and searches a spot near the caster.
enum TTecLuker_level { TELEPIPE_LEVEL_PLACED = 10 };

// The telepipe technique: places a pipe (field + visual) near its caster and, once a player
// selects it, warps everyone back to the city. Field names below follow their use.
struct TTecLuker : public TTecCircle {
    static const char *name;
    static u8 visit_counts[4];
    TTecLuker(TObjBase *source, Vec *pos, Vec *target, s32 level);
    virtual ~TTecLuker();
    virtual void apply_to_target(TObjChara *);
    virtual void run_task();
    PositionPlacementQueue *placement; // the placement search a local caster starts for the pipe
    TTelepipeSelectField *field;       // the selectable field at pipe_pos
    s16 floor;                         // get_current_floor() when cast
    u16 traveller;                     // the client the pipe belongs to (local_client_id or the caster)
    TTelepipeEffect *visual;
    Vec pipe_pos;
    TTecLuker_phase phase;
    s32 warp_frames; // frames spent in TELEPIPE_PHASE_WARPING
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
struct TelepipeState;
s32 telepipe_record_differs(TelepipeState *r, s16 floor, Vec *p, u16 unused);

LAYOUT_ASSERT(TTecLuker_size, sizeof(TTecLuker) == 0x110);

void create_quest_telepipe_for_client(u16 client);
void restore_floor_telepipes();
struct G_SetTelepipeState_6x68;

void handle_6x68_set_telepipe_state(G_SetTelepipeState_6x68 *command);

void reset_telepipe_visit_counts(void);

#endif

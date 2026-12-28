#ifndef PSO_BOSS_BARBARAY_TOBJBOSS7TUNNEL_H
#define PSO_BOSS_BARBARAY_TOBJBOSS7TUNNEL_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/boss/barbaray/TObjBoss7Common.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include <dolphin/mtx/GeoTypes.h>

// Barba Ray's tunnel, the twin of TObjBoss2Tunnel: it builds TObjBoss7TunnelCol, two
// TObjBoss7RaftSplash and TObjBoss7Dust, and runs the same sway state machine.
class TObjBoss7Tunnel : public TObject, public TObjBoss7Common {
public:
    // phase, the index into run_task's phase handlers.
    enum phase_id {
        PHASE_LOOP = 0,    // update_loop: cycles the spawn table until the REQUEST_ARRIVAL flag
        PHASE_ARRIVAL = 1, // update_arrival
        PHASE_STOPPED = 2, // update_stopped
    };

    // The tunnel's state flags (boss2_tunnel_state_flags).
    enum flag_id {
        FLAG_END_SEGMENT_SPAWNED = 0x8, // notify_end_segment_spawned: update_arrival starts braking
        FLAG_REQUEST_ARRIVAL = 0x200,   // request_arrival
        FLAG_SWAY_NEGATIVE_X = 0x1000,  // start_sway_negative_x
        FLAG_SWAY_POSITIVE_X = 0x2000,  // start_sway_positive_x
        FLAG_STOPPED = 0x8000,          // has_stopped: the tunnel reached its end
    };

    TObjBoss7Tunnel(TObject *parent);
    virtual ~TObjBoss7Tunnel();
    virtual void run_task();
    void update_phase_motion();
    void spawn(s32 kind, Vec *position);
    // the constructor builds the starting segment rows with one of these
    void spawn_segment_row_a();
    void spawn_segment_row_b();
    virtual void render();
    // run_task's phase handlers (indexed by phase)
    void update_loop();
    // PHASE_ARRIVAL (name inferred): spawns from table b and slows the scroll as the kind-4 segment
    // comes within 300/200/100; below 1 it stops the tunnel and moves on to PHASE_STOPPED.
    void update_arrival();
    // PHASE_STOPPED (name inferred): the tunnel has stopped; nothing to do.
    void update_stopped();
    void run_task_stub();
    void update_dust_spawn();
    // spawns table[spawn_index] each 800 units of scroll; at count it wraps to 0, or holds
    // the last entry when hold_last is set
    void update_spawn_timer(const s32 *table, s32 count, s32 hold_last);
    void double_scroll_speed();
    void advance_effect_timer();
    // Helpers at the end of the tunnel file, called by its segments (TObjBoss7TunnelSegment).
    void copy_position(const Vec *position);
    f32 get_scroll_speed();
    f32 get_segment_x();
    // The tunnel's state flags (boss2_tunnel_state_flags): the two sway flags pick the sway direction
    // (update_phase_motion swings to -x on SWAY_NEGATIVE_X), END_SEGMENT_SPAWNED is set by the kind-4 segment (the end
    // of the tunnel).
    s32 check_both();
    s32 is_phase_active();
    static s32 is_swaying_positive_x();
    static void notify_end_segment_spawned();
    // Set SWAY_NEGATIVE_X or SWAY_POSITIVE_X and clear the other (TBoss7DeRolLeC picks
    // by the side its position slot is on); stop_sway ends the sway.
    static void start_sway_negative_x();
    static void start_sway_positive_x();
    // Sets REQUEST_ARRIVAL, which moves update_loop on to PHASE_ARRIVAL, and clears the sway.
    static void request_arrival();
    static void stop_sway();
    // FLAG_STOPPED: set when the tunnel reaches its end (PHASE_STOPPED).
    static s32 has_stopped();

    // Twins of TObjBoss2Tunnel's detach_children/release_children/create_parent_object (TObjBoss7Tunnel_ParticleParent.cpp).
    static void detach_children(TParticleCtrl *particle, const Vec *offset) {
        TParticleBehaiv *child;
        while ((child = (TParticleBehaiv *)particle->m_down) != NULL) {
            vec3_add_to(&child->step, offset);
            child->set_parent(particle_parent);
        }
    }

    static void release_children(TParticleCtrl *particle, f32 speed) {
        TParticleBehaiv *child;
        while ((child = (TParticleBehaiv *)particle->m_down) != NULL) {
            child->step.z += speed;
            child->set_parent(particle_parent);
        }
    }

    static void create_parent_object();
    static TObject *particle_parent;
    // Clears boss2_tunnel_state_flags (init_boss7_tunnel).
    static void clear_state_flags();
    // Creates the tunnel under tl_04.
    static void create();
    // Empty.
    static void free_state();
    // Size 0x94 (create's operator new).
    phase_id phase;       // index into run_task's phase handlers
    PiecewiseCurve curve; // update_phase_motion's sideways sway
    boss_tunnel_sway_state sway_state;
    f32 sway_sign;     // 1.0 or -1.0, the sway direction
    f32 segment_x;     // get_segment_x: a segment's position.x
    f32 scroll_offset; // update_spawn_timer adds scroll_speed, spawns a segment per 800
    f32 scroll_speed;  // get_scroll_speed: a segment's z step per frame
    u8 pad_60[0x10];
    s32 spawn_index;    // update_spawn_timer's index into its spawn table
    s32 dust_timer;     // update_dust_spawn spawns a TObjBoss7Dust every 30 frames
    Vec kind4_position; // copy_position: the kind-4 segment's position; the tunnel stops when its z < 1
    f32 half_length;
    TObject *tunnel_col;   // the TObjBoss7TunnelCol the constructor creates
    TObject *effect_nodes; // parent of the segments spawn creates
    TObject *render_nodes; // parent of the three TObjBoss7TunnelNode; render walks its children
};

LAYOUT_ASSERT(TObjBoss7Tunnel_size, sizeof(TObjBoss7Tunnel) == 0x94);

// count + index list; the TObjBoss7TunnelSegment constructor copies both into the segment it builds
struct Boss2TunnelEffectEntry {
    s32 count;
    const s32 *indices;
};

#endif

#ifndef PSO_BOSS_DEROLLE_TOBJBOSS2TUNNEL_H
#define PSO_BOSS_DEROLLE_TOBJBOSS2TUNNEL_H

#include "types.h"
#include "pso/boss/derolle/TObjBoss2Common.h"
#include <dolphin/mtx/GeoTypes.h>
#include "pso/system/task/TObject.h"
#include <ginja/MatrixOps.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/effect/particle/TParticleBehaiv.h"

class TParticleCtrl;
struct Vec;

// A velocity/position ramp: accelerate from v0 to peak, cruise, brake to rest over dist.
// init fills it, speed_at reads the speed and sample the distance at a time; advance samples
// the distance at t and steps t by one frame.
// TObjBoss2Tunnel (+0x68) and TObjBoss7Tunnel (+0x20) hold one as a member.
struct PiecewiseCurve {
    PiecewiseCurve();
    ~PiecewiseCurve();
    void reset_floats();
    void init(f32 accel, f32 decel, f32 dist, f32 v0, f32 peak);
    f32 speed_at(f32 time);
    f32 current_speed();
    s32 sample(f32 *out, f32 time);
    s32 advance(f32 *out);

    f32 accel;
    f32 decel;
    f32 v0;
    f32 peak;
    f32 accelEnd;
    f32 decelStart;
    f32 end;
    f32 t;
    f32 accelDist;
    f32 decelPos;
    f32 dist;
};

class TObjBoss2RaftSplash;
class TParticleCtrl;
struct Vec;

// What memcard_check_snapshot and TObjBoss2Tunnel::check_snapshot_file find for the PSO_SCREEN file in slot B. The
// quoted texts are the TEXT_GROUP_SNAPSHOT messages TSnapshotFileSetup shows for each.
enum snapshot_file_check {
    SNAPSHOT_FILE_CHECK_FOUND = 1,
    SNAPSHOT_FILE_CHECK_NO_FILE = 0,             // room for one: "Creating new Snapshot file."
    SNAPSHOT_FILE_CHECK_NO_SPACE = -1,           // fewer than 15 free blocks: "There is insufficient space ..."
    SNAPSHOT_FILE_CHECK_DAMAGED = -2,            // "... is damaged and cannot be used."
    SNAPSHOT_FILE_CHECK_CORRUPT = -3,            // "... is corrupt or formatted for another market ..."
    SNAPSHOT_FILE_CHECK_NO_CARD = -4,            // "No Memory Card detected in Slot B."
    SNAPSHOT_FILE_CHECK_CARD_REMOVED = -5,       // the card went away while check_snapshot_file read the file
    SNAPSHOT_FILE_CHECK_UNSUPPORTED_DEVICE = -6, // "The device in Slot B is not supported."
    SNAPSHOT_FILE_CHECK_NO_FREE_FILE = -7,       // no free file entry: "There is insufficient space ..."
    SNAPSHOT_FILE_CHECK_INCOMPATIBLE = -8,       // MEMCARD_RESULT_INCOMPATIBLE
    SNAPSHOT_FILE_CHECK_FILE_CORRUPT = -9,       // "The Snapshot file in Slot B is corrupt and must be deleted."
};

// sway_state of both boss tunnels (TObjBoss2Tunnel::run_task, TObjBoss7Tunnel::update_phase_motion): the sideways
// swing of the tunnel while the boss asks for it.
enum boss_tunnel_sway_state {
    BOSS_TUNNEL_SWAY_REST = 0,   // centered; starts OUT when a sway is requested
    BOSS_TUNNEL_SWAY_OUT = 1,    // the curve carries it out to the full offset
    BOSS_TUNNEL_SWAY_HOLD = 2,   // at the full offset until the request ends
    BOSS_TUNNEL_SWAY_RETURN = 3, // the curve brings it back to the center
};

// The De Rol Le tunnel the raft travels through: it scrolls the tunnel segments past the
// camera (segment_queue, models of the bm_obj_boss2_common resource), sways and rolls them,
// flickers the fog and drives the brake to the boss arena (TObjBoss2Tunnel::STATE_BRAKE).
struct TObjBoss2Tunnel : public TObject, public TObjBoss2Common {
    // state, the scroll.
    enum state_id {
        STATE_WAIT_START = 0,  // until FLAG_REQUEST_SCROLL_START
        STATE_LEAVE_START = 1, // speeds up through the boss2_tunnel_queue_table segments
        STATE_LOOP = 2,        // cycles the ring queue until FLAG_REQUEST_BRAKE
        STATE_BRAKE = 3,       // slows through the boss2_tunnel_shift_queue_table segments
        STATE_STOPPED = 4,
    };

    // fog_state, the fog flicker.
    enum fog_state_id {
        FOG_OFF = 0, // the saved fog, until FLAG_REQUEST_FOG_ON
        FOG_FLICKER_ON = 1,
        FOG_ON = 2, // the tunnel fog, until FLAG_REQUEST_FOG_RESTORE
        FOG_FLICKER_OFF = 3,
    };

    // Values of global_flags.
    enum flag_id {
        FLAG_FOG_ON = 0x1,         // the tunnel fog is on (is_fog_on)
        FLAG_FOG_TURNED_ON = 0x2,  // enable_fog ran: run_task sets FOG_ON
        FLAG_FOG_TURNED_OFF = 0x4, // restore_fog ran: run_task clears FOG_ON
        FLAG_REQUEST_SCROLL_START = 0x100,
        FLAG_REQUEST_BRAKE = 0x200,
        FLAG_REQUEST_FOG_ON = 0x400,
        FLAG_REQUEST_FOG_RESTORE = 0x800,
        FLAG_SWAY_NEGATIVE_X = 0x1000,
        FLAG_SWAY_POSITIVE_X = 0x2000,
    };

    // snapshot_state, the memory card access the snapshot code started.
    enum snapshot_state_id {
        SNAPSHOT_STATE_IDLE = 0,
        SNAPSHOT_STATE_WRITING = 1, // start_snapshot_write's write_card_file
        SNAPSHOT_STATE_READING = 2, // start_snapshot_read's read_card_file
    };

    static void free_resources();
    TObjBoss2Tunnel(TObject *parent);
    virtual ~TObjBoss2Tunnel();
    virtual void run_task();
    virtual void render();
    void init_queue_from_start();
    void copy_ring_buffer_window();
    void shift_queue_push_next();
    void enable_fog();
    void restore_fog();
    // 0, or texture_frame + 31: the texture render swaps into TObjBoss2Common::texture_list's first entry.
    s32 current_texture_index();
    s32 is_swaying();
    // FLAG_SWAY_NEGATIVE_X and FLAG_SWAY_POSITIVE_X; is_swaying is either.
    s32 is_swaying_negative_x();
    s32 is_swaying_positive_x();
    void update_particles();

    f32 segment_pos;
    f32 scroll_speed;
    state_id state;
    s32 queue_pos;
    s32 segment_queue[6];
    s32 shift_index;
    s32 brake_frame;
    f32 brake_pos;
    f32 brake_end;
    f32 brake_speed;
    s32 pad_58;
    s32 texture_frame;
    f32 start_offset;
    boss_tunnel_sway_state sway_state;
    PiecewiseCurve sway_curve;
    f32 sway_dir;
    f32 sway_offset;
    s32 bob_angle;
    s32 roll_angle;
    s32 roll_phase;
    s32 inner_roll_angle;
    f32 bob_height;
    s32 saved_fog;
    fog_state_id fog_state;
    s32 fog_timer;
    s32 fog_step;
    TObjBoss2RaftSplash *raft_splashes[2];
    TParticleCtrl *particles[4];
    s32 dust_timer;

    // Requests run_task takes up (DE_ROL_LE_TUNNEL_FLAG_REQUEST_*): BRAKE brakes the scroll to a stop (spawning
    // the slide), FOG_ON flickers the tunnel fog on and FOG_RESTORE back to the saved fog; stop_sway clears both
    // sway flags.
    static void request_brake();
    static void stop_sway();
    static void request_fog_restore();
    static void request_fog_on();
    static TObjBoss2Tunnel *create();
    static s32 is_fog_on();
    static void clear_target_flags();
    static s32 run_confirm_message_loop();
    static void poll_pso_screen_load();
    static void show_message_and_wait(s32 message);
    static BOOL verify_snapshot_checksum();
    static s32 poll_snapshot_card_access();
    static s32 start_snapshot_write();
    static s32 check_snapshot_file();
    static void free_buffers();
    static void reset_state();
    static s32 decrement_packed_timer(u32 *packed, s32 step);
    // Drops from 20 units above from to the ground: out gets the ground point and normal its
    // normal, or out = from and 0 when there is no ground.
    static s32 adjust_to_ground_with_normal(const Vec *from, Vec *out, Vec *normal);
    static s32 adjust_to_ground(const Vec *from, Vec *out);
    static s32 turn_toward_angle_limited(s32 angle, s32 cur, s32 target, s32 step, s32 limit);
    static f32 calc_scaled_value(s32 angle, f32 length);

    // Hand the emitter's particles over to particle_parent, adding offset to their
    // step or speed to its z, so they outlive the emitter (TObjBoss2Tunnel_ParticleParent.cpp).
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

    // Creates particle_parent under tl_07 (TObjBoss2Tunnel_ParticleParent.cpp).
    static void create_parent_object();
    // The object detach_children and release_children re-parent the particles to.
    static TObject *particle_parent;
    // Empty; called by free_boss2_tunnel.
    static void free_state();
    // Set FLAG_SWAY_NEGATIVE_X and clear FLAG_SWAY_POSITIVE_X, and the reverse.
    static void start_sway_negative_x();
    static void start_sway_positive_x();
    // FLAG_REQUEST_SCROLL_START: STATE_WAIT_START starts the scroll.
    static void request_scroll_start();
    static const Vec raft_splash_offset_table[2];
    static const char *name;
    static u32 global_flags;

    // The snapshot's card file takes 15 blocks; snapshot_buffer holds its image.
    enum SnapshotCardBlocks { SNAPSHOT_CARD_BLOCKS = 15 };

    static void *snapshot_buffer;
    static u16 snapshot_state;
    static s32 snapshot_file_corrupt;
};

LAYOUT_ASSERT(TObjBoss2Tunnel_size, sizeof(TObjBoss2Tunnel) == 0xDC);

struct NJS_OBJECT;
// The number of nodes in the model tree under `node` (itself, children and siblings).
s32 count_tree_nodes(NJS_OBJECT *node);
// The nodes of that tree that are drawn: NJD_EVAL_HIDE (8) skips a node, NJD_EVAL_BREAK
// (0x10) its children.
s32 count_visible_nodes(NJS_OBJECT *node);
// Two debug chunk models other units draw with draw_chunk_object: debug_chunk_object (TObjEneBm3FlyNest,
// TObjEneRecobox, and TObjHMS_EZRope_Player through debug_chunk_b_object) and debug_cylinder_object, an 8-sided
// cylinder (radius 2, y -5..5) that TBoss1Dragon, TBoss2Mine, TObjFogCollision and TBoss8Dragon draw scaled to show
// hit volumes. Each is a strip list and an NJD_CV_VN vertex list (extracted from the DOL at build time), an
// NJS_CNK_MODEL and its NJS_OBJECT.
extern NJS_OBJECT *debug_chunk_object;
extern NJS_OBJECT *debug_cylinder_object;
extern NJS_OBJECT debug_chunk_b_object;

struct DebugChunkVertexVN {
    f32 pos[3];
    f32 nrm[3];
};

struct DebugChunkVertices16 {
    s32 head;  // NJD_CV_VN chunk header
    s32 range; // index offset 0, vertex count
    DebugChunkVertexVN vertex[16];
    s32 end; // NJD_CE
};

struct DebugChunkVertices58 {
    s32 head;
    s32 range;
    DebugChunkVertexVN vertex[58];
    s32 end;
};

struct ScreenQuad {
    f32 x0;
    f32 y0;
    f32 x1;
    f32 y1;
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
};

// screen.bin / the PSO_SCREEN card file: a 256x192 capture and who was in the room.
struct ScreenSnapshot {
    u32 checksum;
    u16 width;
    u16 height;
    u8 pixels[0x18000];
    u8 bits_per_pixel;
    u8 format;
    u16 player_count;
    u32 class_flags[12];
    u32 levels[12];
    char names[12][24];
};

// The "GetFrameBuffer" temp buffer: the snapshot, then its card file image at the next 32-byte boundary.
struct SnapshotFrameBuffer {
    ScreenSnapshot snapshot;
    u8 pad_1818C[0x14];
    u8 save_image[0x1E000];
};

// An RGB fog colour; `a` is not read.
struct Boss2TunnelColor {
    f32 a;
    f32 r;
    f32 g;
    f32 b;
};

#endif

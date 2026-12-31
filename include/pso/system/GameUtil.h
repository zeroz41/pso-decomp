#ifndef PSO_SYSTEM_GAMEUTIL_H
#define PSO_SYSTEM_GAMEUTIL_H

#include "types.h"
#include "pso/system/MotionCurves.h"

// The game's general utility file (file name inferred): the screen snapshot and its memory card file, vector, angle
// and ground helpers, model node counts and the 6xB2 sound packet helpers. The two motion curves it also defines
// are in MotionCurves.h.

struct NJS_OBJECT;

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
    u32 head;  // NJD_CV_VN chunk header
    u32 range; // index offset 0, vertex count
    DebugChunkVertexVN vertex[16];
    s32 end; // NJD_CE
};

struct DebugChunkVertices58 {
    u32 head;
    u32 range;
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

// The screen snapshot's memory card file: its image buffer, the card access in progress and the checks
// around it (class name inferred).
class ScreenSnapshotCard {
public:
    // snapshot_state, the memory card access the snapshot code started.
    enum snapshot_state_id {
        SNAPSHOT_STATE_IDLE = 0,
        SNAPSHOT_STATE_WRITING = 1, // start_snapshot_write's write_card_file
        SNAPSHOT_STATE_READING = 2, // start_snapshot_read's read_card_file
    };

    // The snapshot's card file takes 15 blocks; snapshot_buffer holds its image.
    enum SnapshotCardBlocks { SNAPSHOT_CARD_BLOCKS = 15 };

    static void *snapshot_buffer;
    static u16 snapshot_state;
    static s32 snapshot_file_corrupt;
    static void poll_pso_screen_load();
    static BOOL verify_snapshot_checksum();
    static s32 poll_snapshot_card_access();
    static s32 start_snapshot_write();
    static s32 check_snapshot_file();
    static void free_buffers();
    static void free_resources();
    static void reset_state();
};

// pos is the top-left corner (x, y); NULL draws at 192, 144.
void draw_screen_snapshot(NJS_POINT2 *pos);
s32 start_snapshot_read(void);
// The snapshot messages (TEXT_GROUP_SNAPSHOT): one that waits for a button, and the Yes / No prompt.
void show_snapshot_message_and_wait(s32 message);
s32 run_snapshot_confirm_message_loop();

// Takes a snapshot of the screen inside the C stick frame and saves it to the memory card.
s32 take_snapshot(void);
// Moves the capture frame with the C stick and keeps it on screen.
void move_snapshot_frame(void);
void draw_snapshot_capture_overlay(void);
void load_data_buffers(void);
s32 memcard_check_snapshot(s32 for_save, s32 *error);

struct Vec;
struct NJS_CAMERA;
struct CameraMatrix;

// True when b lies clockwise of a in the XZ plane (a.z * b.x - a.x * b.z < 0).
s32 is_vec_xz_cross_negative(const Vec *a, const Vec *b);
void rotate_vec_xz(const Vec *in, Vec *out, s32 angle);
void rotate_xz_pair_by_angle(f32 *x, f32 *z, s32 angle);

// Carries in through the current matrix and then TCameraCtrl's view matrix into out.
// camera is not read.
void transform_vec_by_camera(NJS_CAMERA *camera, const Vec *in, Vec *out);
// Stores the inverse of the current matrix in view. camera is not read.
void store_inverse_current_matrix(NJS_CAMERA *camera, CameraMatrix *view);

s32 turn_toward_angle_limited(s32 angle, s32 cur, s32 target, s32 step, s32 limit);

f32 calc_scaled_value(s32 angle, f32 length);
s32 decrement_packed_timer(u32 *packed, s32 step);
// Drops from 20 units above from to the ground: out gets the ground point and normal its
// normal, or out = from and 0 when there is no ground.
s32 adjust_to_ground_with_normal(const Vec *from, Vec *out, Vec *normal);
s32 adjust_to_ground(const Vec *from, Vec *out);

// The number of nodes in the model tree under `node` (itself, children and siblings).
s32 count_tree_nodes(NJS_OBJECT *node);

// The nodes of that tree that are drawn: NJD_EVAL_HIDE (8) skips a node, NJD_EVAL_BREAK
// (0x10) its children.
s32 count_visible_nodes(NJS_OBJECT *node);

#endif

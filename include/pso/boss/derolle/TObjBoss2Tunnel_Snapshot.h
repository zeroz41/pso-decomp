#ifndef PSO_BOSS_DEROLLE_TOBJBOSS2TUNNEL_SNAPSHOT_H
#define PSO_BOSS_DEROLLE_TOBJBOSS2TUNNEL_SNAPSHOT_H

#include "types.h"

// The screen snapshot's memory card file: its image buffer, the card access in progress and the checks
// around it (class name ours).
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
void draw_screen_snapshot(f32 *pos);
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

#endif

#ifndef PSO_CAMERA_TCAMZELDA_H
#define PSO_CAMERA_TCAMZELDA_H

#include "types.h"
#include "pso/camera/TCamera.h"

// Four records the constructor clears; nothing else reads or writes them.
struct FollowCameraSlot {
    void clear();
    f32 pad_0[6];
    s32 pad_18;
};

// TCamZelda::follow_flags, set each frame by update_follow_settings.
enum follow_camera_flag {
    // predict_obstruction found the view blocked.
    FOLLOW_FLAG_OBSTRUCTED = 1,
    // The eye is 23 or more (horizontally) from the camera's look-at point.
    FOLLOW_FLAG_EYE_FAR = 4,
    // set_pos_target gave the offsets: select_follow_camera_offsets keeps them.
    FOLLOW_FLAG_OFFSETS_REQUESTED = 8,
    // Blocked with the eye within 20 of the actor.
    FOLLOW_FLAG_OBSTRUCTED_CLOSE = 0x10,
};

// Camera modes 0-3, the default camera, one per view: follows the actor from
// eye_offset behind it, turned by yaw, and looks at target_offset in front of it.
class TCamZelda : public TCamera {
public:
    // TCamera::state in run_task.
    enum state_id {
        STATE_START = 0, // the first frame: target and yaw are taken from the actor
        STATE_FOLLOW = 1,
    };

    // What update_follow_motion_state does with the camera (motion_state).
    enum motion_state_id {
        MOTION_STATE_STILL,
        MOTION_STATE_MOVING,
        // Idle long enough: swing back behind the actor.
        MOTION_STATE_RECENTERING,
    };

    TCamZelda();
    virtual ~TCamZelda();
    virtual void run_task();
    static TCamera *create();
    s32 get_target_yaw();
    void clear_follow_flags();
    void set_close_up(s32 on);
    // Sets both offsets (FOLLOW_FLAG_OFFSETS_REQUESTED keeps them from select_follow_camera_offsets)
    // and the yaw to turn to.
    void set_pos_target(Vec *target_offset, Vec *eye_offset, s32 yaw);
    void update_manual_camera();
    s32 apply_override_pose();
    // The keyboard pad holds the button that hands the camera to update_manual_camera
    // (never in split screen).
    s32 is_manual_camera_held();
    void rotate_heading_by_stick();
    // The eye turned to heading beside the actor is cut off by collision from the current
    // eye or from the target.
    s32 is_side_obstructed(s32 heading);
    void update_follow_motion_state();
    void calc_follow_position();
    void compute_follow_target();
    // Each frame: the controller flags, the easing rates, the follow_flags and the offsets.
    virtual void update_follow_settings();
    virtual void select_follow_camera_offsets();
    virtual void set_target_yaw(s32 yaw);
    virtual void reset_to_actor_offset(TObjPlayer *actor, Vec *offset);
    virtual void init_pose();
    virtual void reset_to_actor(TObjPlayer *actor);
    virtual void apply_camera_params(s32 pass);

    FollowCameraSlot slots[4];
    Vec eye_offset;         // calc_follow_position: the eye is the actor plus this, turned by yaw
    Vec target_offset;      // compute_follow_target: the look point, turned by the actor's facing
    s32 idle_frames;        // cleared whenever the actor acts; over 250 the camera recenters
    s32 motion_state;       // motion_state_id
    s32 follow_flags;       // follow_camera_flag
    s32 close_up;           // begin_conversation_camera: narrow view, lowered target
    s32 recenter_requested; // request_follow_camera_recenter
    f32 target_y_offset;
    s32 target_yaw;
};

LAYOUT_ASSERT(TCamZelda_size, sizeof(TCamZelda) == 0x110);

// Pose overrides the quest camera opcodes set (camera_override_flags).
enum camera_override_flag {
    // Fixed position and target (set_fixed_camera_override).
    CAMERA_OVERRIDE_FIXED = 1,
    // Position looking at camera_override_client_id's player (set_locked_camera_override).
    CAMERA_OVERRIDE_LOCKED = 2,
};

extern u8 camera_override_flags; // camera_override_flag
extern Vec camera_override_position;
extern Vec camera_fixed_target_position;
extern u16 camera_override_client_id;

// The quest camera opcodes' overrides: back to following the local
// player, an eye looking at client_id's player, a fixed eye and target.
void reset_camera_to_local_player();
void set_locked_camera_override(const Vec *position, u16 client_id);
void set_fixed_camera_override(const Vec *position, const Vec *target);
// Turns the follow camera back behind its player while it is the active controller
// (the quest cam_adj opcode).
void request_follow_camera_recenter();

void end_conversation_camera();
void begin_conversation_camera();
// The pad button that turns the follow camera back behind client_id's player; which of
// the two depends on that player's button config option.
s32 get_camera_reset_button(s32 client_id);

// client_id value that addresses the follow camera of every split-screen view.
enum camera_view_client { CAMERA_ALL_VIEWS = 0xFFFF };

// Eases the follow camera to these offsets from the player, turned by the player's
// facing (the local player's, or client_id's in split screen).
void request_follow_camera_offsets(Vec *target_offset, Vec *eye_offset, u16 client_id);
// Hands the offsets to the follow camera of each view (client_id CAMERA_ALL_VIEWS: every view, each
// turned by its player's facing plus angle).
void apply_follow_camera_offsets(Vec *target_offset, Vec *eye_offset, s32 angle, u16 client_id);

#endif

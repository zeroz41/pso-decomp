#ifndef PSO_CAMERA_TCAMERA_H
#define PSO_CAMERA_TCAMERA_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include <dolphin/mtx.h>

class TObjPlayer;

// One camera behaviour of TCameraCtrl (an entry of camera_controller_registry).
// Each frame TCameraCtrl runs the active controller, then copies its pose into the
// view with apply_camera_controller_pose.
class TCamera : public TObject {
public:
    // flags: how TCameraCtrl::update_active_controller moves the view to the pose.
    enum Flag {
        FLAG_CHECK_OBSTRUCTION = 1,      // keep the eye and target clear of walls
        FLAG_SMOOTH_POSE = 4,            // ease the eye and the target
        FLAG_SMOOTH_TARGET = 8,          // snap the eye, ease the target
        FLAG_SMOOTH_TARGET_HEIGHT = 0x10 // with FLAG_SMOOTH_TARGET, ease the target height too
    };

    TCamera();
    virtual ~TCamera();
    void set_target(TObjPlayer *actor);
    void set_target_pos(Vec *pos);
    s32 predict_obstruction();
    // Called the first frame after a view reset (pass 0) and two frames later (pass 1).
    virtual void apply_camera_params(s32 pass);
    virtual void reset_state();
    // reset_cameras_to_actor: put the camera behind the actor.
    virtual void reset_to_actor(TObjPlayer *actor);
    virtual void reset_to_actor_offset(TObjPlayer *actor, Vec *offset);
    virtual void init_pose();
    virtual void post_update_view();
    virtual void run_task();
    u16 get_actor_id();
    // Copies this camera's pose into TCameraCtrl's view.
    void apply_camera_controller_pose();

    TObjPlayer *actor; // set_target; looked up again by actor_id
    u16 actor_id;      // get_entity_id(actor)
    s32 state;
    s32 pad_28;
    s32 pitch;
    s32 yaw;
    s32 roll;  // cleared with pitch and yaw; no camera reads it
    s32 flags; // FLAG_*
    Vec position;
    Vec target;
    s32 fov;               // copied to TCameraCtrl::fov
    f32 eye_rate;          // copied to TCameraCtrl::eye_rate
    f32 at_rate;           // copied to TCameraCtrl::at_rate
    Vec obstruction_point; // predict_obstruction: where the line to the actor is blocked
};

LAYOUT_ASSERT(TCamera_size, sizeof(TCamera) == 0x6C);

// The pose TCamZelda::init_pose gives the follow camera when there is no local
// player, per floor area (Pioneer 2 Ep1, Lobby, Pioneer 2 Ep2).
struct FollowCameraInitPose {
    Vec pos;
    Vec target;
    s32 fov;       // ANGLE_DEGREES(75) by default
    f32 near_clip; // set_clip_planes clamps both to [-65535, -1]
    f32 far_clip;
};

// Four identical rows of those poses; init_pose reads row 0.
extern FollowCameraInitPose *follow_camera_init_pose_table[4];

// Empty hooks: TCameraCtrl::reset and TCameraCtrl::reset_view_state call them.
void on_camera_reset();
void on_view_state_reset();

inline void TCamera::set_target_pos(Vec *pos) {
    target.x = pos->x;
    target.y = pos->y;
    target.z = pos->z;
}

#include "pso/player/TObjPlayer.h"

inline void TCamera::set_target(TObjPlayer *object) {
    actor = object;
    if (object != NULL) {
        actor_id = object->get_entity_id();
    }
}

#endif

#ifndef PSO_CAMERA_CREATION_CAMERA_H
#define PSO_CAMERA_CREATION_CAMERA_H

#include "types.h"
#include "pso/camera/TCameraController.h"
#include <stddef.h>

// What the character creation camera is doing (cam_chara_make_mode).
enum CamCharaMakeMode {
    // Frame the part of the character the selected menu entry edits.
    CAM_CHARA_MAKE_AUTO,
    // Start close to the finished character and ease back out over 120 frames.
    CAM_CHARA_MAKE_BEGIN_REVIEW,
    CAM_CHARA_MAKE_REVIEW,
    // Drift slowly around the character until a stick or button is used.
    CAM_CHARA_MAKE_IDLE,
    // Turned and zoomed by the player; returns to idle when left alone.
    CAM_CHARA_MAKE_MANUAL
};

// How TCamCharaMake::frame_menu_selection frames the character.
enum CamCharaMakeShot {
    // Close on the head.
    CAM_CHARA_MAKE_SHOT_FACE,
    // A fixed medium shot.
    CAM_CHARA_MAKE_SHOT_MEDIUM,
    // The whole character.
    CAM_CHARA_MAKE_SHOT_FULL_BODY
};

// Per class, the range (in tens of units) the review camera's look-at height
// is picked from by the character's height setting.
struct CamCharaMakeHeightBounds {
    f32 minimum;
    f32 maximum;
};

// The camera controller of the character creation screens: it circles the
// character at `distance`, looking at `target` from `pitch` and `yaw`.
class TCamCharaMake : public TCamera {
public:
    f32 distance;
    s32 pitch;
    s32 yaw;
    // The shot in use and how long the selected entry has asked for another one.
    CamCharaMakeShot shot;
    s32 shot_timer;
    f32 review_start_distance;
    s32 timer;
    f32 distance_speed;
    f32 height_speed;

    TCamCharaMake();
    virtual ~TCamCharaMake();
    virtual void run_task();

    void calc_spherical_camera_position();
    void approach_target(s32 pitch, s32 yaw, f32 distance, f32 height);
    void update_idle();
    void advance_review();
    void begin_review();
    void frame_menu_selection();
    void update_auto();
    void advance_manual();

    static TCamera *create();
};

LAYOUT_ASSERT(TCamCharaMake_size, sizeof(TCamCharaMake) == 0x90);
LAYOUT_ASSERT(TCamCharaMake_distance, offsetof(TCamCharaMake, distance) == 0x6C);

extern s32 cam_chara_make_mode;
// How far the creation view is shifted aside for an open panel (0 to 1).
extern f32 creation_view_shift;

void set_creation_projection_center(f32 shift);
void begin_creation_view();
void end_creation_view();

#endif

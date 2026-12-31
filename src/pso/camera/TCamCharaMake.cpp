#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/camera/TCamCharaMake.h"
#include "pso/camera/CameraViewParams.h"
#include <ginja/AngleLookup.h>
#include "pso/ui/charcreate/CreationInput.h"
#include "pso/ui/charcreate/CharacterAppearance.h"
#include "pso/ui/charcreate/TCharaMaking.h"
#include "pso/network/TLobby.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/ui/charcreate/TObjCMMainMenu.h"
#include "pso/ui/charcreate/TObjCMProportion.h"
#include "pso/render/render_util.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "AngleUnits.h"
#include "fused.h"
#include "pso/player/PlayerClassFlags.h"
#include "pso/system/ControllerInputState.h"

static char active_challenge_title[12];

char *get_active_challenge_title() {
    CharacterSaveRecord *record = get_character_save_record(0xFFFF);
    decode_obfuscated_string(active_challenge_title, record->challenge.rank_title,
                             sizeof(record->challenge.rank_title));
    return active_challenge_title;
}

u32 get_character_creation_selected_entry_id() {
    return creation_menu_selected_entry;
}

TCamCharaMake::TCamCharaMake() {
    flags = 0;
    target.x = 0.0f;
    target.y = 10.5f;
    target.z = 0.0f;
    distance = 30.0f;
    yaw = 0;
    pitch = 0;
    shot = CAM_CHARA_MAKE_SHOT_FULL_BODY;
    shot_timer = 0;
    distance_speed = 0.0f;
    height_speed = 0.0f;
    cam_chara_make_mode = CAM_CHARA_MAKE_AUTO;
    fov = ANGLE_DEGREES(95);
}

TCamCharaMake::~TCamCharaMake() {}

s32 cam_chara_make_mode;

void TCamCharaMake::run_task() {
    static void (TCamCharaMake::*modes[5])() = {
        &TCamCharaMake::update_auto, &TCamCharaMake::begin_review,   &TCamCharaMake::advance_review,
        &TCamCharaMake::update_idle, &TCamCharaMake::advance_manual,
    };
    (this->*modes[cam_chara_make_mode])();
    calc_spherical_camera_position();
}

static CamCharaMakeHeightBounds cam_chara_make_height_bounds_table[CHAR_CLASS_COUNT] = {
    { 1.05f, 1.58f }, { 1.18f, 1.53f }, { 1.5f, 1.88f },  { 1.23f, 1.63f }, { 1.3f, 1.65f }, { 1.13f, 1.58f },
    { 1.08f, 1.38f }, { 1.28f, 1.68f }, { 1.08f, 1.48f }, { 1.08f, 1.5f },  { 1.2f, 1.7f },  { 1.13f, 1.5f },
};

// The view with the character centred, and the one shifted right for a
// panel open on the left.
// clang-format off
static CameraViewParams creation_view_parameters[2] = {
    {{{1.0f, 1.0f, 320.0f, 240.0f, 1.0f, 1.0f, 500.0f, 1.0f, 1.0f, 1.0f}, 640.0f, 480.0f}, {0.0f, 0.0f, 20.0f, 15.0f}, {1.0f, 1.0f}},
    {{{1.0f, 1.0f, 640.0f * 0.72f, 240.0f, 1.0f, 1.0f, 500.0f, 1.0f, 1.0f, 1.0f}, 640.0f, 480.0f}, {0.0f, 0.0f, 20.0f, 15.0f}, {1.0f, 1.0f}},
};
// clang-format on

TCamera *TCamCharaMake::create() {
    return new TCamCharaMake;
}

void TCamCharaMake::advance_manual() {
    s32 stick_angle;
    f32 stick;
    f32 idle_stick;
    s32 min_pitch;

    if (creation_buttons_held(BUTTON_UP)) {
        if ((target.y += 0.6333333f) > 20.0f) {
            target.y = 20.0f;
        }
    } else if (creation_buttons_held(BUTTON_DOWN)) {
        if ((target.y -= 0.6333333f) < 1.0f) {
            target.y = 1.0f;
        }
    }

    get_creation_pad_stick(&stick_angle, &stick);
    if (stick != 0.0f) {
        yaw = __fmadds(1092.0f * stick, sin_table_lookup(stick_angle), yaw);
        pitch = __fmadds(1092.0f * stick, cos_table_lookup(stick_angle), pitch);
        // Classes that cannot be looked at from below.
        min_pitch = -0x2BBC;
        if (creation_player_character != NULL && (creation_player_character->char_class == CHAR_CLASS_FOMAR ||
                                                  (creation_player_character->class_flags & CLASS_FLAG_FEMALE))) {
            min_pitch = 0;
        }
        if (pitch > 0x2BBC) {
            pitch = 0x2BBC;
        } else if (pitch < min_pitch) {
            pitch = min_pitch;
        }
    } else if (creation_buttons_held(BUTTON_RIGHT)) {
        yaw += ANGLE_DEGREES(6);
    } else if (creation_buttons_held(BUTTON_LEFT)) {
        yaw -= ANGLE_DEGREES(6);
    }

    distance += TObjCMProportion::get_right_trigger_ratio();
    distance -= TObjCMProportion::get_ratio();
    if (distance > 80.0f) {
        distance = 80.0f;
    } else if (distance < 20.0f) {
        distance = 20.0f;
    }

    get_creation_pad_stick(NULL, &idle_stick);
    if (idle_stick > 0.0f ||
        creation_buttons_held(BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT | BUTTON_R | BUTTON_L)) {
        timer = 0;
        return;
    }
    if (++timer > 150) {
        cam_chara_make_mode = CAM_CHARA_MAKE_IDLE;
    }
}

void TCamCharaMake::update_auto() {
    frame_menu_selection();
}

void TCamCharaMake::frame_menu_selection() {
    CamCharaMakeShot wanted;
    switch (get_character_creation_selected_entry_id()) {
    case CM_MAIN_MENU_ENTRY_HEAD:
    case CM_MAIN_MENU_ENTRY_FACE:
    case CM_MAIN_MENU_ENTRY_HAIR:
    case CM_MAIN_MENU_ENTRY_SKIN:
        wanted = CAM_CHARA_MAKE_SHOT_FACE;
        break;
    case CM_MAIN_MENU_ENTRY_PROPORTION:
    case CM_MAIN_MENU_ENTRY_AUTO:
        wanted = CAM_CHARA_MAKE_SHOT_MEDIUM;
        break;
    default:
        wanted = CAM_CHARA_MAKE_SHOT_FULL_BODY;
        break;
    }
    if (shot == wanted) {
        shot_timer = 0;
    } else if (++shot_timer > 30) {
        shot = wanted;
        shot_timer = 0;
    }

    if (creation_player_character != NULL) {
        f32 height = calc_character_height(creation_player_character);
        switch (shot) {
        case CAM_CHARA_MAKE_SHOT_FACE:
            approach_target(0, 0, 0.5f * height, 0.91f * height);
            break;
        case CAM_CHARA_MAKE_SHOT_MEDIUM:
            approach_target(0, 0, 25.0f, 11.0f);
            break;
        case CAM_CHARA_MAKE_SHOT_FULL_BODY:
            approach_target(0, 0, 1.25f * height, 0.55f * height);
            break;
        }
    }
}

void TCamCharaMake::begin_review() {
    if (creation_player_character != NULL) {
        distance = 0.375f * calc_character_height(creation_player_character);
        review_start_distance = distance;
        f32 minimum = cam_chara_make_height_bounds_table[creation_player_character->char_class].minimum;
        target.y = 10.0f *
                   __fmadds(1.0f - creation_player_character->proportions.y,
                            cam_chara_make_height_bounds_table[creation_player_character->char_class].maximum - minimum,
                            minimum);
        yaw = 0;
        pitch = 0;
        cam_chara_make_mode = CAM_CHARA_MAKE_REVIEW;
        timer = 120;
    }
}

void TCamCharaMake::advance_review() {
    if (--timer <= 0) {
        timer = 0;
        cam_chara_make_mode = CAM_CHARA_MAKE_IDLE;
        return;
    }
    f32 weight = 0.5f * (1.0f + cos_table_lookup((timer << 15) / 120));
    f32 start = review_start_distance;
    distance = __fmadds(weight, 25.0f - start, start);
}

void TCamCharaMake::update_idle() {
    if (creation_buttons_pressed(BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT | BUTTON_Y | BUTTON_X)) {
        timer = 0;
        cam_chara_make_mode = CAM_CHARA_MAKE_MANUAL;
        return;
    }
    timer++;
    if (timer & 0x100) {
        // Level the camera out.
        if (pitch > -109 && pitch < 109) {
            pitch = 0;
        } else {
            s32 tilt = pitch;
            if (tilt < 0) {
                pitch = tilt + 109;
            } else {
                pitch = tilt - 109;
            }
        }
        switch ((timer >> 9) & 3) {
        case 0:
            yaw += 218;
            break;
        case 1:
            distance += -1.0f / 30.0f;
            break;
        case 2:
            yaw -= 218;
            break;
        case 3:
            distance += 1.0f / 30.0f;
            break;
        }
    }
}

void TCamCharaMake::calc_spherical_camera_position() {
    position.y = __fmadds(distance, sin_table_lookup(pitch), target.y);
    f32 ground = distance * cos_table_lookup(pitch);
    position.x = ground * sin_table_lookup(yaw);
    position.z = ground * cos_table_lookup(yaw);
}

// Moves the distance and height toward the wanted ones with a speed that
// grows while far off (up to 0.1 a frame) and stops inside a 1/150 band.
void TCamCharaMake::approach_target(s32 wanted_pitch, s32 wanted_yaw, f32 wanted_distance, f32 wanted_height) {
    f32 gap = wanted_distance - distance;
    if (gap > 0.1f) {
        if ((distance_speed += 0.003f) > 0.1f) {
            distance_speed = 0.1f;
        }
    } else if (gap > 1.0f / 150.0f) {
        if ((distance_speed -= 0.003f) < 1.0f / 150.0f) {
            distance_speed = 1.0f / 150.0f;
        }
    } else if (gap < -0.1f) {
        if ((distance_speed -= 0.003f) < -0.1f) {
            distance_speed = -0.1f;
        }
    } else if (gap < -1.0f / 150.0f) {
        if ((distance_speed += 0.003f) > -1.0f / 150.0f) {
            distance_speed = -1.0f / 150.0f;
        }
    } else {
        distance_speed = 0.0f;
    }
    distance += distance_speed;

    gap = wanted_height - target.y;
    if (gap > 0.1f) {
        if ((height_speed += 0.003f) > 0.1f) {
            height_speed = 0.1f;
        }
    } else if (gap > 1.0f / 150.0f) {
        if ((height_speed -= 0.003f) < 1.0f / 150.0f) {
            height_speed = 1.0f / 150.0f;
        }
    } else if (gap < -0.1f) {
        if ((height_speed -= 0.003f) < -0.1f) {
            height_speed = -0.1f;
        }
    } else if (gap < -1.0f / 150.0f) {
        if ((height_speed += 0.003f) > -1.0f / 150.0f) {
            height_speed = -1.0f / 150.0f;
        }
    } else {
        height_speed = 0.0f;
    }
    target.y += height_speed;

    yaw = approach_angle_limited(yaw, wanted_yaw, 0xC0);
    pitch = approach_angle_limited(pitch, wanted_pitch, 0xC0);
}

// The creation screens' own projection: the shifted parameters while a
// panel is open, the defaults again when they close.
void begin_creation_view() {
    creation_view_parameters[1].begin_override();
    set_creation_projection_center(1.0f);
}

void end_creation_view() {
    end_view_override();
    creation_view_shift = 0.0f;
}

f32 creation_view_shift = 1.0f;

// Slides the projection centre from the middle of the screen (shift 0) to
// 72% across (shift 1), keeping the character beside an open panel.
#pragma fp_contract on

void set_creation_projection_center(f32 shift) {
    CameraViewParams params = creation_view_parameters[0];
    params.screen.projection.center_x = 640.0f * FUSED_ADD_MUL(0.5f, (0.72f - 0.5f), shift);
    params.apply_if_overridden();
    creation_view_shift = shift;
}

#pragma fp_contract reset

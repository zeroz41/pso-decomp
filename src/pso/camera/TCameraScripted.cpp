#include "types.h"
#include "pso/camera/TCameraScripted.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/map/FloorArea.h"
#include <ginja/MatrixVector.h>
#include "pso/boss/galgryphon/TBoss5GryphonDemo.h"
#include <ginja/MatrixOps.h>
#include "pso/system/ResourceFile.h"
#include "pso/system/memory.h"
#include <ginja/DebugFont.h>
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include "AngleUnits.h"
#include "ArrayCount.h"
#include "pso/camera/CameraHelpers.h"
#include <ginja/GinjaView.h>
#include "pso/system/vector.h"

s32 scripted_camera_saved_fov;
s32 scripted_camera_fov;

void load_camera_banks() {
    u32 j;
    CameraBankList *list;
    u32 count;
    u32 k;
    s32 i;
    s32 size;
    for (i = 0; i < ARRAY_COUNT(camera_banks); i++) {
        camera_banks[i].buffer = NULL;
    }
    list = &camera_path_bank_table[get_current_floor_area()];
    if (list->files == NULL) {
        return;
    }
    count = list->count;
    if (count >= ARRAY_COUNT(camera_banks)) {
        return;
    }
    for (j = 0; j < count; j++) {
        size = get_resource_file_size(list->files[j].filename);
        if (size <= -1) {
            return;
        }
        camera_banks[j].buffer = xmalloc(size);
    }
    for (k = 0; k < count; k++) {
        camera_banks[k].directory =
            (CameraMotionDirectory *)load_relocatable_file(list->files[k].filename, camera_banks[k].buffer);
    }
}

void free_camera_banks() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(camera_banks); i++) {
        if (camera_banks[i].buffer != NULL) {
            xfree(camera_banks[i].buffer);
            camera_banks[i].buffer = NULL;
        }
    }
}

TCameraScripted::TCameraScripted() {
    flags = 0;
    scripted_camera_fov = 0;
    scripted_camera_saved_fov = 0;
    playback.index = 0;
    playback.bank = 0;
    playback.flags = 0;
    playback.frame = 0.0f;
    playback.frame_step = 0.0f;
    position_origin.x = 0.0f;
    position_origin.y = 0.0f;
    position_origin.z = 0.0f;
    target_origin.x = 0.0f;
    target_origin.y = 0.0f;
    target_origin.z = 0.0f;
    angles.x = 0;
    angles.y = 0;
    angles.z = 0;
    motion = NULL;
    bank_file = NULL;
}

TCameraScripted::~TCameraScripted() {}

void TCameraScripted::run_task() {
    CameraMotionSample sample;
    Vec forward;
    Vec offset;
    Vec direction;
    sample.channels.pos = &sample.position;
    sample.channels.vector = &sample.direction;
    sample.channels.roll = &sample.roll;
    sample.channels.angle = &sample.angle;
    sample_camera_motion(&sample.defaults, motion, &sample.channels, playback.frame);
    fov = scripted_camera_fov;
    set_camera_capture_overlay_alpha(0x8F);
    if (bank_file->flags & 4) {
        if (bank_file->flags & 0x80) {
            fov = ANGLE_DEGREES(77);
            forward.x = sample.direction.x;
            forward.y = 0.0f;
            forward.z = sample.direction.z;
            f32 length = vec_squared_length(&forward);
            if (length) {
                normalize_vector(&forward);
            }
            position.x = __fnmsubs(40.0f, forward.x, sample.position.x);
            position.y = sample.position.y;
            position.z = __fnmsubs(40.0f, forward.z, sample.position.z);
            target.x = sample.direction.x + sample.position.x;
            target.y = sample.direction.y + sample.position.y;
            target.z = sample.direction.z + sample.position.z;
        } else {
            position.x = sample.position.x;
            position.y = sample.position.y;
            position.z = sample.position.z;
            target.x = sample.direction.x + position.x;
            target.y = sample.direction.y + position.y;
            target.z = sample.direction.z + position.z;
        }
    } else {
        offset.x = sample.position.x;
        offset.y = sample.position.y;
        offset.z = sample.position.z;
        direction.x = sample.direction.x;
        direction.y = sample.direction.y;
        direction.z = sample.direction.z;
        if (vec_squared_length(&direction) != 0.0f) {
            normalize_vector(&direction);
        }
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, angles.y);
        matrix_mult_vec(0, &offset, &offset);
        matrix_mult_vec(0, &direction, &direction);
        pop_matrices(1);
        position.x = offset.x + position_origin.x;
        position.y = offset.y + position_origin.y;
        position.z = offset.z + position_origin.z;
        target.x = direction.x + position.x;
        target.y = direction.y + position.y;
        target.z = direction.z + position.z;
    }
    playback.frame += playback.frame_step;
    if (playback.frame > (motion->nbFrame - 1) || playback.frame >= 5000.0f) {
        if (bank_file->flags & 0x20) {
            playback.frame = 0.0f;
            return;
        }
        playback.frame = (motion->nbFrame - 1);
        playback.flags |= CameraPlayback::FLAG_DONE;
    }
}

TCameraController *TCameraScripted::create() {
    return new TCameraScripted();
}

CameraBank camera_banks[8];

CameraPlayback *get_scripted_camera_playback() {
    TCameraScripted *camera = (TCameraScripted *)camera_controller_registry[CAMERA_MODE_SCRIPTED];
    if (camera != NULL) {
        CameraPlayback *playback = &camera->playback;
        if (TCameraCtrl::get_active_controller() != CAMERA_MODE_SCRIPTED) {
            playback->flags |= CameraPlayback::FLAG_DONE;
        }
        return playback;
    }
    return NULL;
}

void configure_scripted_camera_playback(CameraPlayback *playback, s32 fov) {
    TCameraScripted *camera = (TCameraScripted *)camera_controller_registry[CAMERA_MODE_SCRIPTED];
    if (camera != NULL) {
        camera->playback.index = playback->index;
        camera->playback.bank = playback->bank;
        camera->playback.flags = playback->flags;
        camera->playback.frame = playback->frame;
        camera->playback.frame_step = playback->frame_step;
        camera->bank_file = &camera_path_bank_table[get_current_floor_area()].files[camera->playback.bank];
        camera->motion = camera_banks[playback->bank].directory->motions[camera->playback.index];
    }
}

void CameraPlayback::play(s32 fov) const {
    if (camera_ctrl_instance != NULL) {
        scripted_camera_saved_fov = camera_ctrl_instance->fov;
        scripted_camera_fov = fov;
    }
    configure_scripted_camera_playback((CameraPlayback *)this, fov);
}

void TCameraScripted::post_update_view() {
    Vec at;
    Vec dir;
    dir.x = target.x - position.x;
    dir.y = target.y - position.y;
    dir.z = target.z - position.z;
    direction_to_pitch_yaw(&dir, (s32 *)&camera_ctrl_instance->pitch, (s32 *)&camera_ctrl_instance->yaw);
    at.x = camera_ctrl_instance->tgt.x;
    at.y = camera_ctrl_instance->tgt.y;
    at.z = camera_ctrl_instance->tgt.z;
    Vec up = { 0.0f, 1.0f, 0.0f };
    set_camera_look_at(&camera_ctrl_instance->pos, &at, &up);
    ninja_camera.px = camera_ctrl_instance->pos.x;
    ninja_camera.py = camera_ctrl_instance->pos.y;
    ninja_camera.pz = camera_ctrl_instance->pos.z;
}

void set_scripted_camera_origin(const Vec *position, const Vec *target, const Angle3 *angles) {
    TCameraScripted *camera = (TCameraScripted *)camera_controller_registry[CAMERA_MODE_SCRIPTED];
    if (camera != NULL) {
        VecCopy(&camera->position_origin, position);
        VecCopy(&camera->target_origin, target);
        camera->angles.y = angles->y;
    }
}

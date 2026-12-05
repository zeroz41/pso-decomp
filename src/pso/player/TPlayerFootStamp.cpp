#include "pso/system/memory.h"
#include "pso/player/TPlayerFootStamp.h"
#include "types.h"
#include <stdlib.h>
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/map/CsnQuery.h"
#include "pso/map/FloorArea.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixVector.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/render/GinjaTexture.h"
#include "pso/render/render_util.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/system/task/TMainTask.h"
#include "pso/system/vector.h"
#include <ginja/QuaternionBlend.h>
#include <ginja/MatrixReflect.h>
#include "pso/system/NinjaTypes.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/render/model_render_state.h"
#include <ginja/TextureState.h>
#include <ginja/ParticleStrip.h>
#include "pso/object/base/TObjBase.h"
#include "AngleUnits.h"
#include "pso/player/PlayerClassFlags.h"

// Per player class, in character-select order (the order of the switch below, not class-id order): the footprint's
// length, width and offset along the facing, before the height scaling.
const Vec footstamp_class_sizes[CHAR_CLASS_COUNT] = {
    { 1.0f, 1.0f, 1.0f }, { 0.8f, 0.9f, 1.0f }, { 1.1f, 1.1f, 1.0f }, { 0.8f, 0.6f, 1.0f },
    { 1.0f, 1.0f, 1.0f }, { 0.8f, 0.9f, 1.0f }, { 1.7f, 1.7f, 1.0f }, { 0.9f, 0.6f, 1.0f },
    { 1.0f, 1.0f, 1.0f }, { 0.8f, 0.9f, 1.0f }, { 0.8f, 0.9f, 1.0f }, { 0.9f, 0.9f, 1.0f },
};

const FootStampHeightScale footstamp_class_height_scales[CHAR_CLASS_COUNT] = {
    { 17.5f, 0.04f }, { 16.0f, 0.05f },   { 19.75f, 0.057f }, { 15.5f, 0.04f },  { 18.0f, 0.05f },   { 16.25f, 0.049f },
    { 19.0f, 0.05f }, { 16.75f, 0.045f }, { 17.65f, 0.035f }, { 16.0f, 0.067f }, { 18.25f, 0.057f }, { 15.75f, 0.057f },
};

const char *TPlayerFootStamp::class_name = "TPlayerFootStamp";

NJS_TEXLIST *player_footstamp_texture_gvm_handle;

void TPlayerFootStamp::select_texture(s32 num) {
    if (num < 0 || num > 1) {
        texture = 0;
    } else {
        texture = num;
    }
}

void load_player_footstamp(void) {
    player_footstamp_texture_gvm_handle = LoadPvmFileTls("player_footstamp.GVM");
}

void TPlayerFootStamp::free_instance() {
    if (player_footstamp_texture_gvm_handle != NULL) {
        release_texture_list(player_footstamp_texture_gvm_handle);
        safe_free(player_footstamp_texture_gvm_handle);
        player_footstamp_texture_gvm_handle = NULL;
    }
}

TPlayerFootStamp *TPlayerFootStamp::create(TObjPlayer *player, s32 side) {
    return new TPlayerFootStamp(player, side);
}

TPlayerFootStamp::TPlayerFootStamp(TObjPlayer *player, s32 side) : TObject(tl_07) {
    f32 scale;
    f32 length;
    f32 width;
    f32 offset;
    Angle3 *rotation;
    CsnHit *ground;
    s16 angle;
    Vec dir[2];
    s32 yaw;
    s32 pitch;
    f32 fx, fy, fz;
    f32 ux, uy, uz;

    m_name = class_name;
    switch (get_current_floor_area()) {
    case AREA_SEASIDE:
        color = 0xFF402A20;
        break;
    case AREA_SEABED_UPPER:
        color = 0xFF001923;
        break;
    case AREA_SEABED_LOWER:
        color = 0xFF050300;
        break;
    default:
        color = 0xFF282828;
        break;
    }
    this->side = side;

    if (player->get_entity_id() < 4) {
        switch (static_cast<s8>(player->get_class_index())) {
        case CHAR_CLASS_HUNEWEARL:
            select_texture(0);
            scale = __fmadds(footstamp_class_height_scales[1].rate,
                             player->base_stats.proportions - footstamp_class_height_scales[1].base, 1.0f);
            length = footstamp_class_sizes[1].x * scale;
            width = footstamp_class_sizes[1].y * scale;
            offset = footstamp_class_sizes[1].z * scale;
            break;
        case CHAR_CLASS_HUCAST:
            select_texture(1);
            scale = __fmadds(footstamp_class_height_scales[2].rate,
                             player->base_stats.proportions - footstamp_class_height_scales[2].base, 1.0f);
            length = footstamp_class_sizes[2].x * scale;
            width = footstamp_class_sizes[2].y * scale;
            offset = footstamp_class_sizes[2].z * scale;
            break;
        case CHAR_CLASS_HUCASEAL:
            select_texture(1);
            scale = __fmadds(footstamp_class_height_scales[3].rate,
                             player->base_stats.proportions - footstamp_class_height_scales[3].base, 1.0f);
            length = footstamp_class_sizes[3].x * scale;
            width = footstamp_class_sizes[3].y * scale;
            offset = footstamp_class_sizes[3].z * scale;
            break;
        case CHAR_CLASS_RAMAR:
            select_texture(0);
            scale = __fmadds(footstamp_class_height_scales[4].rate,
                             player->base_stats.proportions - footstamp_class_height_scales[4].base, 1.0f);
            length = footstamp_class_sizes[4].x * scale;
            width = footstamp_class_sizes[4].y * scale;
            offset = footstamp_class_sizes[4].z * scale;
            break;
        case CHAR_CLASS_RAMARL:
            select_texture(0);
            scale = __fmadds(footstamp_class_height_scales[5].rate,
                             player->base_stats.proportions - footstamp_class_height_scales[5].base, 1.0f);
            length = footstamp_class_sizes[5].x * scale;
            width = footstamp_class_sizes[5].y * scale;
            offset = footstamp_class_sizes[5].z * scale;
            break;
        case CHAR_CLASS_RACAST:
            select_texture(1);
            scale = __fmadds(footstamp_class_height_scales[6].rate,
                             player->base_stats.proportions - footstamp_class_height_scales[6].base, 1.0f);
            length = footstamp_class_sizes[6].x * scale;
            width = footstamp_class_sizes[6].y * scale;
            offset = footstamp_class_sizes[6].z * scale;
            break;
        case CHAR_CLASS_RACASEAL:
            select_texture(1);
            scale = __fmadds(footstamp_class_height_scales[7].rate,
                             player->base_stats.proportions - footstamp_class_height_scales[7].base, 1.0f);
            length = footstamp_class_sizes[7].x * scale;
            width = footstamp_class_sizes[7].y * scale;
            offset = footstamp_class_sizes[7].z * scale;
            break;
        case CHAR_CLASS_FOMAR:
            select_texture(0);
            scale = __fmadds(footstamp_class_height_scales[8].rate,
                             player->base_stats.proportions - footstamp_class_height_scales[8].base, 1.0f);
            length = footstamp_class_sizes[8].x * scale;
            width = footstamp_class_sizes[8].y * scale;
            offset = footstamp_class_sizes[8].z * scale;
            break;
        case CHAR_CLASS_FOMARL:
            select_texture(0);
            scale = __fmadds(footstamp_class_height_scales[9].rate,
                             player->base_stats.proportions - footstamp_class_height_scales[9].base, 1.0f);
            length = footstamp_class_sizes[9].x * scale;
            width = footstamp_class_sizes[9].y * scale;
            offset = footstamp_class_sizes[9].z * scale;
            break;
        case CHAR_CLASS_FONEWM:
            select_texture(0);
            scale = __fmadds(footstamp_class_height_scales[10].rate,
                             player->base_stats.proportions - footstamp_class_height_scales[10].base, 1.0f);
            length = footstamp_class_sizes[10].x * scale;
            width = footstamp_class_sizes[10].y * scale;
            offset = footstamp_class_sizes[10].z * scale;
            break;
        case CHAR_CLASS_FONEWEARL:
            select_texture(0);
            scale = __fmadds(footstamp_class_height_scales[11].rate,
                             player->base_stats.proportions - footstamp_class_height_scales[11].base, 1.0f);
            length = footstamp_class_sizes[11].x * scale;
            width = footstamp_class_sizes[11].y * scale;
            offset = footstamp_class_sizes[11].z * scale;
            break;
        case CHAR_CLASS_HUMAR:
        default:
            select_texture(0);
            scale = __fmadds(footstamp_class_height_scales[0].rate,
                             player->base_stats.proportions - footstamp_class_height_scales[0].base, 1.0f);
            length = footstamp_class_sizes[0].x * scale;
            width = footstamp_class_sizes[0].y * scale;
            offset = footstamp_class_sizes[0].z * scale;
            break;
        }

        verts[0].u = 0.0f;
        verts[0].v = 0.0f;
        verts[0].color = color;
        verts[1].u = 0.0f;
        verts[1].v = 1.0f;
        verts[1].color = color;
        verts[2].u = 1.0f;
        verts[2].v = 0.0f;
        verts[2].color = color;
        verts[3].u = 1.0f;
        verts[3].v = 1.0f;
        verts[3].color = color;

        rotation = player->get_rotation();
        VecCopy(&position, player->get_position_ptr());
        position.y += 5.0f;
        ground = csnVecterUnder(&position, 0x16EF);
        if (ground == NULL) {
            queue_destruction();
            return;
        }
        angle = rotation->y;
        VecCopy(&position, &ground->contact->point);
        position.y += __fmadds(0.5f, (1.0f / 32768.0f) * rand(), 0.5f);
        if (this->side != 0) {
            if (this->side == 1) {
                angle += ANGLE_DEGREES(180);
            } else {
                queue_destruction();
                return;
            }
        }
        position.x = __fmadds(offset, cos_table_lookup(angle), position.x);
        position.z = __fnmsubs(offset, sin_table_lookup(angle), position.z);

        dir[0].x = 0.0f;
        dir[0].y = 0.0f;
        dir[0].z = 1.0f;
        dir[1].x = 0.0f;
        dir[1].y = 1.0f;
        dir[1].z = 0.0f;
        direction_to_rotation_yx(&ground->contact->normal, &yaw, &pitch);
        if (pitch < ANGLE_DEGREES(45) || pitch > ANGLE_DEGREES(135)) {
            queue_destruction();
            return;
        }
        push_matrix();
        set_matrix_identity(NULL);
        rotate_matrix_y(NULL, rotation->y);
        rotate_matrix_z(NULL, pitch);
        mult_vec_array_sr(0, dir, dir, 2);
        pop_matrix();

        width *= 2.0f;
        length *= 2.0f;
        fx = dir[0].x;
        fy = dir[0].y;
        fz = dir[0].z;
        ux = dir[1].x;
        uy = dir[1].y;
        uz = dir[1].z;
        corners[0].x = __fmadds(fx, length, ux * width);
        corners[0].y = uy * width + fy * length;
        corners[0].z = uz * width + fz * length;
        corners[1].x = ux * width - fx * length;
        corners[1].y = uy * width - fy * length;
        corners[1].z = uz * width - fz * length;
        corners[2].x = -ux * width + fx * length;
        corners[2].y = -uy * width + fy * length;
        corners[2].z = -uz * width + fz * length;
        corners[3].x = -ux * width - fx * length;
        corners[3].y = -uy * width - fy * length;
        corners[3].z = -uz * width - fz * length;
        timer = 150;
    } else {
        queue_destruction();
        return;
    }
}

TPlayerFootStamp::~TPlayerFootStamp() {}

void TPlayerFootStamp::run_task() {
    s32 i;
    ParticleStripVertex *v;
    timer = timer - 1;
    if (timer <= 0) {
        queue_destruction();
        return;
    }
    f32 bx = position.x;
    f32 by = position.y;
    f32 bz = position.z;
    v = verts;
    for (i = 0; i < 4; i++) {
        if (timer < 64) {
            v->color = color - ((64 - timer) << 26);
        }
        v->x = bx + corners[i].x;
        v->y = by + corners[i].y;
        v->z = bz + corners[i].z;
        v++;
    }
}

// Draws the footprint while it is within 150 units of the camera.
void TPlayerFootStamp::render() {
    if (horizontal_distance_squared(&position, (const Vec *)&camera_ctrl_instance->pos.x) < 22500.0f) {
        saved_model_render_flags = model_render_flags;
        set_default_alpha_blend();
        set_texture_list(player_footstamp_texture_gvm_handle);
        set_texture_num(texture);
        set_depth_buffer_settings_1();
        draw_particle_strip(verts, 4, 1);
        restore_saved_depth_alpha_state();
        model_render_flags = saved_model_render_flags;
    }
}

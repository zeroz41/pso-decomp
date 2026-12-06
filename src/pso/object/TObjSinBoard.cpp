#include "pso/system/memory.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/system/save/CardFileInfo.h"
#include <ginja/GinjaTextureInput.h>
#include "pso/system/save/CardSaveFile.h"
#include "pso/render/TriangleFan3D.h"
#include "types.h"
#include <string.h>
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/map/FloorArea.h"
#include <ginja/MatrixTransforms.h>
#include "pso/network/TLobby.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/object/TObjSinBoard.h"
#include "pso/object/lobby/LobbyGoGoBall.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PrsTextureLoad.h"
#include "pso/render/render_util.h"
#include <ginja/GinjaMaterialState.h>
#include "pso/render/GinjaTexture.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/save/CardFileChannel.h"
#include <ginja/MatrixReflect.h>
#include <ginja/TextureState.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include <ginja/MemoryMove.h>
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/ui/frontend/CardFileAccess.h"

// The lobby signboard: a textured quad showing the picture load_memcard_file reads from memory card file PSO______099.

const char *sin_board_class_name = "TObjSinBoard";

void *sin_board_texture_buffer;
NJS_TEXNAME sin_board_texture_name;
__declspec(section ".data") NJS_TEXLIST signboard_texture_list;
GinjaTextureInput sin_board_texture_surface;
s32 gogo_ball_team_scores[2];
GoGoBallConfig gogo_ball_configuration;
GoGoBallSyncState gogo_ball_sync_state;

TObjBase *TObjSinBoard::create(ObjectSetData *set_data) {
    return new TObjSinBoard(tl_05, set_data);
}

TObjSinBoard::TObjSinBoard(TObject *parent, ObjectSetData *set_data) : TObjBase(parent) {
    m_name = sin_board_class_name;
    apply_object_set_data(set_data);
}

TObjSinBoard::~TObjSinBoard() {}

void TObjSinBoard::run_task() {}

void TObjSinBoard::render() {
    if (TMainTask::get_render_pass() != 1 && sin_board_texture_buffer != 0) {
        Vec positions[4] = {
            -10.0f, -10.0f, 0.0f, 10.0f, -10.0f, 0.0f, 10.0f, 10.0f, 0.0f, -10.0f, 10.0f, 0.0f,
        };
        u32 colors[4] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF };
        NJS_POINT3COL fan;
        NJS_TEX uvs[4];
        uvs[0].u = 0;
        uvs[0].v = 0;
        uvs[1].u = 0;
        uvs[1].v = 0xFF;
        uvs[2].u = 0xFF;
        uvs[2].v = 0xFF;
        uvs[3].u = 0xFF;
        uvs[3].v = 0;
        fan.p = positions;
        fan.col = colors;
        fan.tex = uvs;
        fan.num = 4;
        set_default_alpha_blend();
        set_texture_list(&signboard_texture_list);
        set_texture_num(0);
        begin_effect_render();
        push_matrix();
        translate_matrix(0, position.x, position.y, position.z);
        rotate_matrix_z(0, rotation.z);
        rotate_matrix_x(0, rotation.x);
        rotate_matrix_y(0, rotation.y);
        scale_matrix(0, scale.x, scale.y, scale.z);
        draw_tri_fan_3d(&fan, 4, 0xE);
        pop_matrix();
        end_effect_render();
    }
}

void load_sin_board_image(const void *image, u32 size) {
    void *buffer = alloc(size);
    sin_board_texture_buffer = buffer;
    if (buffer != NULL) {
        move_data(buffer, image, size);
        signboard_texture_list.textures = &sin_board_texture_name;
        signboard_texture_list.nbTexture = 1;
        set_render_rect(&sin_board_texture_surface, sin_board_texture_buffer, 0, 0, 0);
        set_texture_name(&sin_board_texture_name, &sin_board_texture_surface, 0, NJD_TEXATTR_TYPE_MEMORY);
        load_texture_if_valid(&signboard_texture_list);
    }
}

void clear_signboard_texture_buffer_pointer(void) {
    sin_board_texture_buffer = 0;
}

void free_global_buffer() {
    if (sin_board_texture_buffer != 0) {
        safe_free(sin_board_texture_buffer);
        sin_board_texture_buffer = 0;
        if (signboard_texture_list.textures->texture != NULL) {
            release_texture_list(&signboard_texture_list);
        }
    }
}

void load_midi_stub(void) {}

void load_memcard_file(void) {
    CardFileInfo stat;
    CardSaveDescriptor hdr;
    s32 slot;
    void *buf;
    s32 r;
    if (get_current_floor_area() != AREA_PIONEER2_EP1 && get_current_floor_area() != AREA_PIONEER2_EP2) {
        return;
    }
    if (!is_signboard_texture_buffer_missing()) {
        return;
    }
    while (1) {
        slot = find_card_file_channel(memcard_file_099_name);
        if (slot != -2) {
            break;
        }
        run_frame();
    }
    if (slot == -1) {
        return;
    }
    do {
        r = TAdPlayerLoadGC::get_card_file_info(slot, memcard_file_099_name, &stat);
    } while ((u32)r == (u32)MEMCARD_RESULT_BUSY);
    if (r != MEMCARD_RESULT_OK) {
        return;
    }
    buf = alloc(stat.blocks << 13);
    if (buf == 0) {
        return;
    }
    memset(buf, 0, stat.blocks << 13);
    read_card_file(slot, memcard_file_099_name, buf);
    while (poll_memcard_result(slot) != 0) {
        run_frame();
    }
    if (verify_card_save_header(&hdr, buf) != MEMCARD_RESULT_OK) {
        safe_free(buf);
        return;
    }
    load_sin_board_image(hdr.data, hdr.size);
    safe_free(buf);
}

s32 is_signboard_texture_buffer_missing(void) {
    if (sin_board_texture_buffer == 0) {
        return 1;
    }
    return 0;
}

const char *memcard_file_099_name = "PSO______099";

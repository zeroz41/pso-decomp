#include "pso/system/memory.h"
#include <ginja/ProjectedColorDraw.h>
#include "pso/ui/window/TWindowBase.h"
#include "pso/render/GinjaTexture.h"
#include "pso/render/GinjaUvScroll.h"
#include <ginja/GvmTextureArchive.h>
#include <ginja/GinjaMaterialState.h>
#include "pso/system/ResourceFile.h"
#include "types.h"
#include "pso/ui/LoadingInfoIcon.h"
#include "pso/system/prs.h"
#include "pso/render/render_util.h"
#include <ginja/TextureState.h>
#include <ginja/ProjectedStripDraw.h>

#include "pso/network/TLobby.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/camera/TCameraCtrl.h"
#include <ginja/GinjaView.h>
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include <ginja/AngleLookup.h>
#include "pso/render/psoLoadTexture.h"
#include "pso/render/GinjaTexture.h"
#include "pso/ui/frontend/CardLoadSequenceState.h"
#include "AngleUnits.h"
#include "ArrayCount.h"
#include "fused.h"

s32 lobby_request_flags;
NJS_TEXLIST *info_icon_texture;
s32 lobby_pulse_color_phase;

NJS_TEXNAME loading_texture_names[3] = {
    { "f256_nowloading", 0, 0 },
    { "f256_nowloading_b", 0, 0 },
    { "f064_mahourot", 0, 0 },
};
__declspec(section ".data") NJS_TEXLIST loading_texture_list = { loading_texture_names, 3 };
ProjectedVertex title_pulse_color_table[4] = {
    { 528.0f, 289.0f, 0.5f, 0xB4000000 },
    { 592.0f, 289.0f, 0.5f, 0xB4000000 },
    { 528.0f, 353.0f, 0.5f, 0xB4000000 },
    { 592.0f, 353.0f, 0.5f, 0xB4000000 },
};
ProjectedStripVertex lobby_pulse_color_table[4] = {
    { 528.0f, 289.0f, 0.5f, 0.0f, 0.0f, 0xFFFFFFFF },
    { 592.0f, 289.0f, 0.5f, 1.0f, 0.0f, 0xFFFFFFFF },
    { 528.0f, 353.0f, 0.5f, 0.0f, 1.0f, 0xFFFFFFFF },
    { 592.0f, 353.0f, 0.5f, 1.0f, 1.0f, 0xFFFFFFFF },
};
ProjectedStripVertex hud_icon_strip[4] = {
    { 496.0f, 355.0f, 0.5f, 0.390625f, 0.0f, 0xFFFFFFFF },
    { 624.0f, 355.0f, 0.5f, 0.890625f, 0.0f, 0xFFFFFFFF },
    { 496.0f, 411.0f, 0.5f, 0.390625f, 0.21875f, 0xFFFFFFFF },
    { 624.0f, 411.0f, 0.5f, 0.890625f, 0.21875f, 0xFFFFFFFF },
};
ProjectedStripVertex loading_image_left[4] = {
    { 368.0f, 352.0f, 0.5f, 0.0f, 0.0f, 0xFFFFFFFF },
    { 368.0f, 480.0f, 0.5f, 0.0f, 1.0f, 0xFFFFFFFF },
    { 497.0f, 352.0f, 0.5f, 1.0f, 0.0f, 0xFFFFFFFF },
    { 497.0f, 480.0f, 0.5f, 1.0f, 1.0f, 0xFFFFFFFF },
};
ProjectedStripVertex loading_image_right[4] = {
    { 496.0f, 352.0f, 0.5f, 0.0f, 0.0f, 0xFFFFFFFF },
    { 496.0f, 480.0f, 0.5f, 0.0f, 1.0f, 0xFFFFFFFF },
    { 624.0f, 352.0f, 0.5f, 1.0f, 0.0f, 0xFFFFFFFF },
    { 624.0f, 480.0f, 0.5f, 1.0f, 1.0f, 0xFFFFFFFF },
};
NJS_TEXANIM loading_compass_texanim[3] = {
    { 64, 64, 32, 32, 0, 0, 256, 256, 2, 0 },
    { 64, 64, 32, 32, 0, 0, 256, 256, 2, 0 },
    { 64, 64, 32, 32, 0, 0, 256, 256, 2, 0 },
};
NJS_SPRITE loading_compass_sprite = {
    { 496.0f, 416.0f, 0.0f }, 1.0f, 1.0f, 0, &loading_texture_list, loading_compass_texanim,
};

void load_info_icon(void) {
    info_icon_texture = LoadPvmFileTls("InfoIcon.gvm");
}

void free_info_icon_texture(void) {
    free_if_valid(info_icon_texture);
}

void update_pulse_colors(s32 request) {
    f32 t = __fmadds(1.0f + cos_table_lookup(lobby_pulse_color_phase), 0.25f, 0.5f);
    u32 c0;
    u32 c1;
    s32 i;
    ProjectedVertex *b;
    ProjectedStripVertex *a;
    lobby_pulse_color_phase += ANGLE_DEGREES(18);
    c0 = ((u32)(255.0f * t) << 24) | 0xFFFFFF;
    c1 = (u32)(178.0f * t) << 24;
    a = lobby_pulse_color_table;
    b = title_pulse_color_table;
    for (i = 0; i < ARRAY_COUNT(title_pulse_color_table); i++) {
        a->color = c0;
        a++;
        b->color = c1;
        b++;
    }
    switch (request) {
    case 0:
        lobby_request_flags &= ~4;
        break;
    case 1:
        lobby_request_flags |= 4;
        break;
    }
}

void draw_loading_overlay(void) {
    TCameraCtrl::restore_full_screen_view();
    set_default_alpha_blend();
    begin_effect_render();
    setup_projected_color_draw(1);
    draw_projected_quads(title_pulse_color_table, 4);
    end_projected_color_draw();
    if (info_icon_texture != NULL) {
        set_texture_list(info_icon_texture);
        if (lobby_request_flags & 4) {
            set_texture_num(1);
        } else {
            set_texture_num(0);
        }
        set_additive_blend();
        begin_screen_textured_draw(1);
        draw_projected_textured_strip(lobby_pulse_color_table, 4);
        end_screen_textured_draw();
        set_default_alpha_blend();
        set_texture_list(hud_texlist);
        set_texture_num(5);
        begin_screen_textured_draw(1);
        draw_projected_textured_strip(hud_icon_strip, 4);
        end_screen_textured_draw();
    }
    set_default_alpha_blend();
    TCameraCtrl::restore_saved_view();
    end_effect_render();
}

void render_info_icon_overlay(void) {
    s32 instance = get_card_load_sequence_state();
    switch (instance) {
    case CARD_LOAD_SEQUENCE_START_CHARACTER_WRITE:
    case CARD_LOAD_SEQUENCE_WAIT_CHARACTER_WRITE:
    case CARD_LOAD_SEQUENCE_WAIT_CHARACTER_WRITE_UNUSED:
    case CARD_LOAD_SEQUENCE_WAIT_GUILD_CARD_WRITE:
    case CARD_LOAD_SEQUENCE_WAIT_SYSTEM_FILE_WRITE:
    case CARD_LOAD_SEQUENCE_WAIT_SLOT_A_CHARACTER_WRITE:
        update_pulse_colors(0);
        draw_loading_overlay();
        return;
    case CARD_LOAD_SEQUENCE_WAIT_SLOT_B_CHARACTER_WRITE:
        update_pulse_colors(1);
        draw_loading_overlay();
    default:
        return;
    }
}

// NowLoading.prs is read into a buffer of NOW_LOADING_PACKED_SIZE bytes and its texture archive unpacked into
// one of NOW_LOADING_ARCHIVE_SIZE bytes.
enum NowLoadingArchiveSize { NOW_LOADING_ARCHIVE_SIZE = 0x11000 };

enum NowLoadingPackedSize { NOW_LOADING_PACKED_SIZE = 0x2000 };

void load_now_loading_texture() {
    void *archive;
    void *packed;
    if (!(lobby_request_flags & 2)) {
        archive = alloc(NOW_LOADING_ARCHIVE_SIZE);
        packed = alloc(NOW_LOADING_PACKED_SIZE);
        read_disc_file_sectors("NowLoading.prs", packed);
        prs_decompress_buffer(packed, archive);
        load_gvm_texture_archive(archive, &loading_texture_list);
        safe_free(packed);
        safe_free(archive);
        lobby_request_flags |= 2;
    }
}

void handle_flag2_request() {
    if (lobby_request_flags & 2) {
        release_texture_list(&loading_texture_list);
        lobby_request_flags &= ~0x2;
    }
}

#pragma push
#pragma fp_contract on

void draw_loading_compass(void) {
    f32 alpha;

    if (lobby_request_flags & 2) {
        loading_compass_sprite.ang += ANGLE_DEGREES(2);
        alpha = FUSED_ADD_DIV(0.5f, 1.0f + cos_table_lookup(loading_compass_sprite.ang), 4.0f);
        set_perspective_projection_from_fov(ANGLE_DEGREES(75), 1.1333334f, 1.0f, 21000.0f);
        set_depth_buffer_settings_2();
        begin_effect_render();
        TCameraCtrl::restore_full_screen_view();
        set_default_alpha_blend();
        set_texture_list(&loading_texture_list);
        set_texture_num(0);
        begin_screen_textured_draw(0);
        draw_projected_textured_strip(loading_image_left, 4);
        end_screen_textured_draw();
        set_texture_num(1);
        begin_screen_textured_draw(0);
        draw_projected_textured_strip(loading_image_right, 4);
        end_screen_textured_draw();
        set_additive_blend();
        draw_compass_sprite(&loading_compass_sprite, 2, ((u32)(255.0f * alpha) << 24) | 0xFFFFFF, 0x21, 0.5f);
        set_default_alpha_blend();
        TCameraCtrl::restore_saved_view();
        end_effect_render();
        restore_saved_depth_alpha_state();
    }
}

#pragma pop

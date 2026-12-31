#include "types.h"
#include <cri/adx/AdxUiBridge.h>
#include <ginja/gjSystem.h>
#include <dolphin/os.h>
#include <dolphin/os/OSAlloc.h>
#include <dolphin/os/OSArena.h>
#include <dolphin/os/OSReset.h>
#include <dolphin/os/OSUtil.h>
#include <dolphin/dvd.h>
#include <dolphin/vi.h>
#include <dolphin/pad.h>
#include <dolphin/gx.h>
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/keyboard/SystemBootInitInternal.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/ui/keyboard/KeyboardKeyState.h"
#include "pso/system/PadRumble.h"
#include "pso/system/GbaDownloadRuntime.h"
#include "pso/system/GbaAramCache.h"
#include "pso/system/MainPhaseState.h"
#include "pso/system/MainPhase.h"
#include "pso/system/memory.h"
#include "pso/system/task/TMainTask.h"
#include "pso/render/render_util.h"
#include "pso/render/TFogCtrl.h"
#include "pso/render/BlobShadow.h"
#include "pso/effect/TEffect.h"
#include "pso/effect/particle/ParticleDefinition.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/render/DisplayCopyFilter.h"
#include "pso/item/TItemReverseTech.h"
#include "pso/map/TSetManager.h"
#include <ginja/MatrixVector.h>
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/player/PlayerLevelTable.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PrsTextureLoad.h"
#include "pso/system/GlobalNewDelete.h"
#include "pso/system/scene/OfflineGameScene.h"
#include "pso/system/scene/TEnding.h"
#include "pso/ui/TVMSave.h"
#include "pso/ui/TLogo.h"
#include "pso/ui/charcreate/TCharaMaking.h"
#include "pso/ui/frontend/TAdEndText.h"
#include "pso/ui/frontend/EndingSequence.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/ui/frontend/TAdTrialModemChkGC.h"
#include "pso/system/TJoyBootCache.h"
#include "pso/ui/window/TWindowSnapShot.h"
#include "pso/network/TLobby.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/player/LocalClientId.h"
#include "pso/network/NetworkConnect.h"
#include "pso/system/scene/OnlineLobbyScene.h"
#include "pso/audio/SoundRequests.h"
#include "pso/audio/SoundPlayback.h"
#include "pso/system/save/MemCardWorkArea.h"
#include "pso/ui/LoadingInfoIcon.h"
#include "pso/ui/font/TNECFontEORFunction.h"
#include "pso/ui/frontend/OpeningMovie.h"
#include <ginja/DebugFont.h>
#include "pso/render/GinjaTexture.h"
#include <ginja/ChunkMaterialState.h>
#include <ginja/ChunkModelDraw.h>
#include "pso/system/AsyncFileRead.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/GslArchiveStubs.h"
#include "pso/ui/window/TWindowKeyBoardBase.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/audio/MusicControl.h"
#include "pso/render/CameraCapture.h"
#include "pso/ui/charcreate/CharCreateScene.h"

GXLightObj gx_default_light_obj[4];
MainPhaseState main_phase_state;

GinjaTextureState *texture_state_buffer;
GinjaSurfaceState *texture_surface_buffer;
void *player_matrix_stack_buffer;
DebugTextRecord *keyboard_input_buffer;
u8 *resource_decompress_buffer;
s32 memcard_access_active;
s32 area_change_pending;
s32 floor_reload_pending;
s32 area_reload_pending;

// clang-format off
MainPhaseEntry main_phase_table[] = {
    { NULL, NULL, NULL },
    { TLogo::init_logo_scene, TLogo::run_frame, TLogo::exit_logo_scene },
    { TAdMultiChgGameModeGC::init_title_phase, run_game_mode_select_frame, release_scene_resources },
    { init_movie_phase, update_movie_phase, exit_movie_phase },
    { TAdMultiChgGameModeGC::init_dialing_select_phase, run_game_mode_select_frame, release_scene_resources },
    { init_char_create_scene, run_char_create_frame, exit_char_create_scene },
    { TAdMultiChgGameModeGC::init_story_select_phase, run_game_mode_select_frame, release_scene_resources },
    { TAdMultiChgGameModeGC::init_multi_save_phase, run_game_mode_select_frame, release_scene_resources },
    { start_ending_sequence, update_ending_sequence, exit_ending_sequence },
    { TAdMultiChgGameModeGC::init_time_set_phase, run_game_mode_select_frame, release_scene_resources },
    { TAdMultiChgGameModeGC::init_trial_agreement_phase, run_game_mode_select_frame, release_scene_resources },
    { TAdMultiChgGameModeGC::init_enter_password_phase, run_game_mode_select_frame, release_scene_resources },
    { TEnding::start_secret_ending_scene, run_game_frame, release_ending_scene },
    { TAdMultiChgGameModeGC::init_level_select_phase, run_game_mode_select_frame, release_scene_resources },
    { init_offline_game_scene, dispatch_offline_main_frame, teardown_scene },
    { run_online_lobby_scene, run_online_lobby_frame, cleanup_online_lobby_scene },
    { TEnding::start_ending_scene, run_game_frame, release_ending_scene },
    { NULL, NULL, NULL },
    { init_single_player_char_select_scene, run_single_player_char_select_frame, release_single_ply_chr_select_scene },
    { TAdTrialModemChkGC::init_modem_check_phase, TAdTrialModemChkGC::check_modem_result, TAdTrialModemChkGC::exit_modem_check_phase },
    { NULL, NULL, NULL },
    { TItemReverseTech::init_scene, TItemReverseTech::run_frame, TItemReverseTech::run_cleanup_callbacks },
};
// clang-format on

void main(void) {
    MainPhaseCallback fn;
    MainPhaseCallback update;

    init_game_systems();
    while (main_phase_state.cur != MAIN_PHASE_RESET) {
        main_phase_state.result = MAIN_PHASE_RESULT_RUNNING;
        fn = main_phase_table[main_phase_state.cur].init;
        if (fn != NULL) {
            fn();
        }
        update = main_phase_table[main_phase_state.cur].update;
        while (main_phase_state.result == MAIN_PHASE_RESULT_RUNNING && update != NULL) {
            update();
            actor_frame_tick++;
        }
        fn = main_phase_table[main_phase_state.cur].exit;
        if (fn != NULL) {
            fn();
        }
        switch (main_phase_state.result) {
        case MAIN_PHASE_RESULT_REQUESTED:
        case MAIN_PHASE_RESULT_QUEUED:
        case MAIN_PHASE_RESULT_FALLBACK:
            main_phase_state.prev = main_phase_state.cur;
            main_phase_state.cur = main_phase_state.next;
            break;
        }
    }
    shutdown_and_reset_system();
}

void init_game_systems(void) {
    VideoSystemConfig cfg;
    u8 *lo;
    u8 *hi;
    u32 size;
    u8 *start;

    PADSetSpec(5);
    OSInit();
    DVDInit();
    VIInit();
    PADInit();
    reset_projection_state();
    lo = (u8 *)OSGetArenaLo();
    hi = (u8 *)OSGetArenaHi();
    cfg.render_mode = NULL;
    cfg.render_mode = &GXNtsc480IntDf;
    cfg.present_interval = 2;
    size = calc_framebuffer_size_bytes(NULL);
    cfg.display_framebuffer = (u8 *)OSRoundUp32B(lo);
    cfg.fifo_size = 0x40000;
    cfg.draw_framebuffer = cfg.display_framebuffer + size;
    cfg.fifo_buffer = cfg.draw_framebuffer + size;
    cfg.heap = (u8 *)OSInitAlloc(cfg.fifo_buffer + 0x40000, hi, 2);
    cfg.heap_size = 0x518000;
    start = cfg.heap + 0x518000;
    init_system_heap_and_global_allocator(start, hi - start);
    init_video_and_gx(&cfg);
    OSSetArenaLo(hi);
    texture_state_buffer = (GinjaTextureState *)xmalloc(740 * sizeof(GinjaTextureState));
    texture_surface_buffer = (GinjaSurfaceState *)xmalloc(740 * sizeof(GinjaSurfaceState));
    init_texture_tables(texture_state_buffer, 740, texture_surface_buffer, 740);
    init_light_globals(0, 0);
    set_model_render_flags(0x100000);
    resource_decompress_buffer = (u8 *)xmalloc(RESOURCE_DECOMPRESS_BUFFER_SIZE);
    motion_blend_buffer = xmalloc(MOTION_BLEND_BUFFER_SIZE);
    anim_model_matrix_array = (Mtx34 *)xmalloc(110 * sizeof(Mtx34));
    init_chunk_draw((ChunkCachedVertex *)resource_decompress_buffer, 0x2000);
    set_frame_update_callback(poll_input_devices_frame);
    player_matrix_stack_buffer = xmalloc(32 * sizeof(Mtx34));
    init_matrix_stack(player_matrix_stack_buffer, 32);
    set_matrix_identity(0);
    init_pad_slots_and_read(0, 0, 0);
    enable_display_copy_filter();
    init_pad_rumble();
    init_pad_state();
    set_shape_vertex_buffer((u32 *)motion_blend_buffer);
    keyboard_input_buffer = (DebugTextRecord *)xmalloc(128 * sizeof(DebugTextRecord) + 2048);
    init_debug_text_buffer(keyboard_input_buffer, 128, 2048);
    set_debug_text_color(-1);
    set_debug_text_scale(12);
    init_gx_lighting_defaults();
    install_depth_alpha_state();
    alloc_buffer();
    reset_main_phase_state();
    hardware_keyboard_state.reset_input();
    init_buffers();
    main_task.init_main_task();
    init_quest_vm_stub();
    init_adx_audio_system();
    init_download_state();
    load_menu_font();
    load_now_loading_texture();
    chara_making_init_stub();
    TAdSinglePlyChrSelectGC::init_char_select_globals();
    reset_sound_request_state();
    wait_for_sound_init();
    load_info_icon();
    alloc_item_drop_memory_pool();
    alloc_player_motion_aram();
    TJoyBootCache::init_heap();
    load_ask_dictionary();
    request_chara_making_archives();
    load_effect_resources();
    init_particle_sprite_atlas();
    init_particle_buffer();
    GXSetPixelFmt(GX_PF_RGBA6_Z24, GX_ZC_LINEAR);
    init_disc_error_messages();
    init_network_settings();
    TAdPlayerLoadGC::load_banner_files();
    load_player_data();
    init_account_entries();
    load_ha_u032_kage();
    system_init_stub();
    reset_story_select();
    gba_init();
    load_ply_level_tbl();
    verify_game_file_integrity();
    handle_flag2_request();
}

void init_gx_lighting_defaults(void) {
    GXColor ambient = { 0x20, 0x20, 0x20, 0xFF };
    GXColor material = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXColor light = { 0xFF, 0xFF, 0xFF, 0xFF };
    GXColor clear = { 0x00, 0x00, 0x00, 0x00 };

    GXSetCopyClear(clear, 0xFFFFFF);
    GXInitLightPos(gx_default_light_obj, 0.0f, 10000.0f, 0.0f);
    GXInitLightColor(gx_default_light_obj, light);
    GXLoadLightObjImm(gx_default_light_obj, GX_LIGHT0);
    GXSetChanAmbColor(GX_COLOR0, ambient);
    GXSetChanAmbColor(GX_ALPHA0, light);
    GXSetChanMatColor(GX_COLOR0A0, material);
    GXCopyDisp(video_initial_display_framebuffer, GX_TRUE);
    GXCopyDisp(video_initial_draw_framebuffer, GX_TRUE);
    set_cull_none();
}

void reset_main_phase_state(void) {
    main_phase_state.cur = MAIN_PHASE_LOGO;
    main_phase_state.queued_main_phase = MAIN_PHASE_LOGO;
    main_phase_state.fallback = MAIN_PHASE_LOGO;
    main_phase_state.prev = MAIN_PHASE_LOGO;
}

void request_main_phase(main_phase_id phase) {
    main_phase_state.next = phase;
    main_phase_state.result = MAIN_PHASE_RESULT_REQUESTED;
}

main_phase_id request_queued_main_phase(void) {
    main_phase_state.result = MAIN_PHASE_RESULT_QUEUED;
    return main_phase_state.next = main_phase_state.queued_main_phase;
}

void clear_area_change_pending(void) {
    area_change_pending = 0;
}

void request_area_change(void) {
    area_change_pending = 1;
}

s32 is_area_change_pending() {
    return area_change_pending;
}

void clear_floor_reload_pending(void) {
    floor_reload_pending = 0;
}

void request_floor_reload(void) {
    floor_reload_pending = 1;
}

BOOL is_floor_reload_pending(void) {
    return floor_reload_pending ? TRUE : FALSE;
}

void clear_area_reload_pending(void) {
    area_reload_pending = 0;
}

void request_area_reload(void) {
    area_reload_pending = 1;
}

s32 is_area_reload_pending() {
    return area_reload_pending;
}

main_phase_id switch_to_fallback_main_phase(void) {
    main_phase_state.result = MAIN_PHASE_RESULT_FALLBACK;
    return main_phase_state.next = main_phase_state.fallback;
}

void set_queued_main_phase(main_phase_id phase) {
    main_phase_state.queued_main_phase = phase;
}

void set_fallback_main_phase(main_phase_id phase) {
    main_phase_state.fallback = phase;
}

main_phase_id get_main_phase(void) {
    return main_phase_state.cur;
}

main_phase_id get_previous_main_phase(void) {
    return main_phase_state.prev;
}

void shutdown_and_reset_system(void) {
    free_player_data_load_buffer();
    system_shutdown_stub();
    init_depth_alpha_state();
    release_blob_shadow_texture();
    free_banner_buffers();
    free_system();
    reset_emitter_table();
    free_effect_resources();
    free_menu_font();
    free_ply_level_tbl();
    free_item_drop_memory_pool();
    snapshot_shutdown_stub();
    reset_aram_state();
    destroy_game_heap();
    reset_sound_control_state();
    shutdown_buffers();
    TAdSinglePlyChrSelectGC::release_all();
    free_info_icon_texture();
    reset_display_copy_filter();
    network_shutdown_stub();
    xfree(texture_state_buffer);
    xfree(texture_surface_buffer);
    xfree(resource_decompress_buffer);
    xfree(motion_blend_buffer);
    xfree(anim_model_matrix_array);
    xfree(player_matrix_stack_buffer);
    VISetBlack(TRUE);
    VIFlush();
    VIWaitForRetrace();
    OSResetSystem(OS_RESET_HOTRESET, 0, TRUE);
}

video_standard get_video_standard() {
    return VIDEO_STANDARD_NTSC;
}

void TKeyBoardControl::update() {}

void run_end_of_render_tasks(void) {
    end_of_render_root.run_tasks();
}

void forward_clear_split_screen_fog(void) {
    TFogCtrl::clear_split_screen_fog();
}

void run_tasks() {
    clear_shadow_pass_request();
    update_global_sound_frame();
    if (sound_requests_enabled != 0) {
        update_music_sequencer();
    }
    keyboard_task_object.run_tasks();
}

void poll_input_devices_frame(void) {
    read_pads();
    hardware_keyboard_state.disable_disconnected_ports();
    flush_input();
    update_pad_rumble();
    reset_state_byte();
}

s32 is_game_scene_phase(MainPhaseState *state) {
    u8 result = 0;
    s32 phase = state->cur;
    if (phase == MAIN_PHASE_OFFLINE_GAME || phase == MAIN_PHASE_ONLINE) {
        result = 1;
    }
    return result;
}

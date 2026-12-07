#pragma defer_codegen off
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/system/memory.h"
#include "pso/system/AsyncFileRead.h"
#include "pso/system/save/CardSaveFile.h"
#include "pso/system/save/CardFileInfo.h"
#include "pso/system/TScreenFadeOut.h"
#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/TCharSaveSequence.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include <string.h>
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/map/area/AreaScene.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#pragma push

#include "types.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"
#include <ginja/gjSystem.h>
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/system/PadRumble.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/system/main_loop.h"
#include "pso/system/save/TCheckMemoryCard.h"
#include "pso/audio/MusicControl.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/network/TLobby.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/TextGroup.h"
#include "pso/system/save/CharacterFile.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/ui/frontend/TAdEnterSerialAccessGC.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/audio/SoundRequests.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/ui/frontend/CardLoadSequenceState.h"
#include "pso/ui/frontend/TTitleScene.h"
#include "pso/map/FloorResourceCallbacks.h"

// Window position and size setup passes to create_message_window_for_size
static const f32 char_save_message_window_pos[2] = { 80.0f, 146.0f };
static const f32 char_save_message_window_size[2] = { 479.0f, 267.0f };
// Window position init_warp and init_warps pass to create_window_menu_default
static const NJS_POINT2 char_save_menu_position = { 324.0f, 374.0f };
// Camera position and target of init_single_player_char_select_scene
static const Vec char_select_camera_position = { 0.0f, 0.0f, 0.0f };
static const Vec char_select_camera_target = { 0.0f, 0.0f, -100.0f };
// Camera position and target of run_frame
static const Vec char_save_frame_camera_position = { 0.0f, 0.0f, 0.0f };
static const Vec char_save_frame_camera_target = { 0.0f, 0.0f, -100.0f };

s32 chr_select_logo_state;
s32 lbl_805D6D84;
s32 lbl_805D6D88;
s32 single_ply_quest_download_server;
s32 char_save_message_flags;
extern FloorResourceCallbacks character_select_scene_resource_callbacks[6];

void TAdSinglePlyChrSelectGC::reset_quest_id() {
    single_ply_quest_download_server = 0xFFFF;
}

void TAdSinglePlyChrSelectGC::set_quest_download_server(int quest_download_server) {
    single_ply_quest_download_server = quest_download_server;
}

void init_logo_state(s32 state) {
    lbl_805D6D88 = 0;
    lbl_805D6D84 = 0;
    chr_select_logo_state = state;
    single_ply_quest_download_server = 0xFFFF;
}

void noop() {}

void TCharSaveSequence::free_buffer() {
    if (download_buffer != NULL) {
        safe_free(download_buffer);
        download_buffer = NULL;
        download_buffer_size = 0;
    }
}

void TCharSaveSequence::clear_buffer() {
    if (download_buffer != NULL) {
        memset(download_buffer, 0, download_buffer_size);
    }
}

void TCharSaveSequence::alloc_download_buffer() {
    if (download_buffer == NULL) {
        download_buffer_size = 0x16000;
        download_buffer = (void *)alloc(download_buffer_size);
    }
}

void TCharSaveSequence::report_missing_file() {
    state = CHAR_SAVE_RETRY_MISSING_FILE;
    char_save_message_flags &= 0xFFFFFFFE;
    set_char_slots(TEXT_GAME_MESSAGES_SAVE_FILE_MISSING_ONLINE, chr_select_state + TEXT_GAME_MESSAGES_SLOT_A);
    init_warps();
}

void TCharSaveSequence::queue_destruction() {
    TObject::queue_destruction();
}

void TCharSaveSequence::handle_retry_menu() {
    if (menu->is_decided()) {
        switch (menu->get_selected_value()) {
        case 0:
            state = CHAR_SAVE_START_CARD_CHECK;
            close_message_window();
            close_window();
            break;
        default:
            state = CHAR_SAVE_DESTROY;
            close_message_window();
            close_window();
            new TScreenFadeOut(tl_fade, on_chr_select_fade_out_done);
            break;
        }
    }
}

void TCharSaveSequence::handle_player_load() {
    if (TAdPlayerLoadGC::probe_card_slot(chr_select_state) == 0) {
        state = CHAR_SAVE_START_CARD_CHECK;
        close_message_window();
        return;
    }
    switch (get_card_load_sequence_state()) {
    case CARD_LOAD_SEQUENCE_IDLE:
        switch (poll_memcard_result(chr_select_state)) {
        case 0:
            switch (TAdPlayerLoadGC::get_load_result(chr_select_state)) {
            case MEMCARD_RESULT_OK:
                state = CHAR_SAVE_DESTROY;
                close_window();
                new TScreenFadeOut(tl_fade, on_chr_select_fade_out_done);
                break;
            default:
                state = CHAR_SAVE_RETRY_SAVE_FAILED;
                char_save_message_flags &= ~1;
                set_char_slots(TEXT_GAME_MESSAGES_SAVE_FAILED, -1);
                init_warps();
                break;
            }
            break;
        }
        break;
    }
}

void TCharSaveSequence::update_setup() {
    if (TAdSinglePlyChrSelectGC::setup(chr_select_state) == 0) {
        state = CHAR_SAVE_PLAYER_LOAD;
        TAdSinglePlyChrSelectGC::set_card_load_sequence_state(CARD_LOAD_SEQUENCE_WAIT_GUILD_CARD_WRITE);
        return;
    }
    state = CHAR_SAVE_START_CARD_CHECK;
    close_message_window();
}

void TCharSaveSequence::check_memcard_space() {
    switch (TAdPlayerLoadGC::get_card_file_info(chr_select_state, pso_guildcard_card_filename.filename, 0)) {
    case MEMCARD_RESULT_OK:
        state = CHAR_SAVE_SETUP;
        break;
    case MEMCARD_RESULT_BUSY:
        break;
    default:
        if (flag_count <= (s32)TAdPlayerLoadGC::query_memcard_capacity(chr_select_state, 0)) {
            state = CHAR_SAVE_SETUP;
        } else {
            state = CHAR_SAVE_RETRY_NO_SPACE;
            char_save_message_flags &= ~1;
            set_char_slots(TEXT_GAME_MESSAGES_SAVE_NO_SPACE, -1);
            init_warps();
        }
        break;
    }
}

void TCharSaveSequence::wait_character_file_write() {
    if (TAdPlayerLoadGC::probe_card_slot(chr_select_state) == 0) {
        state = CHAR_SAVE_START_CARD_CHECK;
        close_message_window();
        return;
    }
    switch (get_card_load_sequence_state()) {
    case CARD_LOAD_SEQUENCE_IDLE:
        switch (poll_memcard_result(chr_select_state)) {
        case 0:
            switch (TAdPlayerLoadGC::get_load_result(chr_select_state)) {
            case MEMCARD_RESULT_OK:
                state = CHAR_SAVE_CHECK_MEMCARD_SPACE;
                chr_select_state = (s8)TAdSinglePlyChrSelectGC::get_chr_select_state();
                flag_count = get_guild_card_file_block_count();
                TAdSinglePlyChrSelectGC::check_ready();
                break;
            default:
                state = CHAR_SAVE_RETRY_SAVE_FAILED;
                char_save_message_flags &= ~1;
                set_char_slots(TEXT_GAME_MESSAGES_SAVE_FAILED, -1);
                init_warps();
                break;
            }
            break;
        }
        break;
    }
}

void TCharSaveSequence::update_select_state() {
    if (start_character_file_write() == 0) {
        state = CHAR_SAVE_WAIT_CHARACTER_WRITE;
        TAdSinglePlyChrSelectGC::set_card_load_sequence_state(CARD_LOAD_SEQUENCE_WAIT_CHARACTER_WRITE);
        set_char_slots(TEXT_GAME_MESSAGES_SAVING, -1);
        return;
    }
    state = CHAR_SAVE_START_CARD_CHECK;
    close_message_window();
}

void TCharSaveSequence::handle_load_result() {
    s32 r;
    CharacterFile *obj;
    u8 *src;
    switch (poll_memcard_result(chr_select_state)) {
    case 0:
        seed_character_select_serial_rng(TAdEnterSerialAccessGC::get_serial_seed());
        src = (u8 *)download_buffer;
        obj = new CharacterFile;
        memcpy(obj, src + sizeof(CardSaveHeader), sizeof(CharacterFile));
        TAdSinglePlyChrSelectGC::decrypt_char_data(obj);
        if (TAdSinglePlyChrSelectGC::init_and_register(obj) == 0) {
            char_save_message_flags &= ~1;
            message_window->append_line(get_message_text(TEXT_GAME_MESSAGES_SAVE_FILES_CORRUPT), 1);
            state = CHAR_SAVE_RETRY_MISSING_FILE;
            init_warp();
            if (obj != NULL) {
                delete obj;
            }
        } else {
            r = TAdSinglePlyChrSelectGC::compare_save_headers(obj->get_selected_record(),
                                                              get_character_save_record(0xFFFF), obj,
                                                              TAdSinglePlyChrSelectGC::get_instance());
            if (r != CARD_SAVE_CHECK_OK) {
                state = CHAR_SAVE_RETRY_SAVE_MISMATCH;
                char_save_message_flags &= ~1;
                message_window->append_line(get_message_text(TEXT_GAME_MESSAGES_SAVE_FILE_MISSING_ONLINE), 1);
                if (r == CARD_SAVE_CHECK_FILE_SAVE_COUNT_MISMATCH) {
                    init_warp();
                } else {
                    init_warps();
                }
            } else {
                seed_character_select_serial_rng(TAdEnterSerialAccessGC::get_serial_seed());
                TAdSinglePlyChrSelectGC::encrypt_save_data(TAdSinglePlyChrSelectGC::get_instance());
                TAdSinglePlyChrSelectGC::save_character_file(1);
                state = CHAR_SAVE_START_CHARACTER_WRITE;
            }
            if (obj != NULL) {
                delete obj;
            }
        }
        break;
    }
}

void TCharSaveSequence::start_character_read() {
    switch (TAdPlayerLoadGC::get_card_file_info(chr_select_state, pso_character_card_filename.filename, 0)) {
    case MEMCARD_RESULT_OK:
        if (download_buffer != 0) {
            switch (start_memcard_read(chr_select_state, pso_character_card_filename.filename, download_buffer,
                                       flag_count)) {
            case MEMCARD_RESULT_OK:
                state = CHAR_SAVE_LOAD_RESULT;
                break;
            default:
                state = CHAR_SAVE_START_CARD_CHECK;
                close_message_window();
                break;
            }
        }
        break;
    case MEMCARD_RESULT_BUSY:
        break;
    case MEMCARD_RESULT_NO_FILE:
    case MEMCARD_RESULT_NO_CARD:
        report_missing_file();
        break;
    case -254:
    case -252:
    default:
        state = CHAR_SAVE_START_CARD_CHECK;
        close_message_window();
        break;
    }
}

void TCharSaveSequence::wait_card_check() {
    if (check_memory_card != NULL) {
        if (check_memory_card->is_card_ready() == 1) {
            check_memory_card->queue_destruction();
            check_memory_card = NULL;
            state = CHAR_SAVE_START_CHARACTER_READ;
            message_window = create_message_window_for_size((NJS_POINT2 *)char_save_message_window_pos,
                                                            (NJS_POINT2 *)char_save_message_window_size);
            char_save_message_flags |= 1;
            return;
        }
        if (check_memory_card->prompt_was_accepted() == 1) {
            check_memory_card->queue_destruction();
            check_memory_card = NULL;
            state = CHAR_SAVE_DESTROY;
            close_message_window();
            close_window();
            new TScreenFadeOut(tl_fade, on_chr_select_fade_out_done);
        }
    } else {
        state = CHAR_SAVE_START_CARD_CHECK;
    }
}

void TCharSaveSequence::start_check_memory_card() {
    TCheckMemoryCard *check;
    check_memory_card = TCheckMemoryCard::create(this, NULL, 0);
    check = check_memory_card;
    if (check != NULL) {
        check->enable_prompt();
    }
    state = CHAR_SAVE_WAIT_CARD_CHECK;
}

void TCharSaveSequence::set_char_slots(s32 message, s32 sub_message) {
    message_window->append_line(get_message_text(message), 1);
    if (sub_message != -1) {
        message_window->append_line(get_message_text(sub_message), 8);
    }
}

void on_chr_select_fade_out_done(TObject *) {
    request_queued_main_phase();
}

void release_single_ply_chr_select_scene(void) {
    main_task.delete_layer_children();
    stop_audio_streams();
    set_and_notify(0);
    call_funcs_reverse(character_select_scene_resource_callbacks, sizeof(character_select_scene_resource_callbacks));
    render_tick();
}

void run_single_player_char_select_frame() {
    begin_gx_frame();
    update_controller_input();
    update_keyboard_input_frame();
    Vec a = char_save_frame_camera_position;
    Vec b = char_save_frame_camera_target;
    activate_camera_mode(CAMERA_MODE_FIXED);
    set_active_camera_pose(&a, &b);
    main_task.begin_frame();
    main_task.run_task();
    main_task.render();
    main_task.render_screen_overlay();
    process_async_file_reads();
    update_sound_request_slots();
    TAdSinglePlyChrSelectGC::run_save_load_sequence();
    noop();
    if (!(char_save_message_flags & 1)) {
        if (static_cast<s8>(poll_reset_request()) != 0) {
            switch_to_fallback_main_phase();
        }
        if (::is_ready() != 0) {
            request_main_phase(MAIN_PHASE_RESET);
        }
    }
    render_tick();
}

#pragma pool_data off

void init_single_player_char_select_scene(void) {
    set_copy_clear_color_argb(0, 0, 0);
    reset_controller_input_state();
    run_load_callback_table(character_select_scene_resource_callbacks,
                            sizeof(character_select_scene_resource_callbacks));
    init_menu_scene_lights(&default_scene_light_config, 4);
    new TCameraCtrl(tl_camera);
    Vec a = char_select_camera_position;
    Vec b = char_select_camera_target;
    TCameraCtrl::select_active_controller(CAMERA_MODE_FIXED);
    set_active_camera_pose(&a, &b);
    new TWindowCtrlMain();
    new TCharSaveSequence();
    set_fallback_main_phase(MAIN_PHASE_TITLE);
    char_save_message_flags = 0;
    play_area_music("title.adx");
    set_and_notify(-900);
    lobby_rule_settings.reset_settings_to_default();
    render_tick();
}

#pragma pool_data reset

void TCharSaveSequence::close_window() {
    TWindowMenu *object = menu;
    if (object != NULL) {
        if (object->all_parents_unqueued_for_destruction()) {
            menu->close();
            menu = NULL;
        }
    }
}

void TCharSaveSequence::init_warp() {
    close_window();
    menu = create_window_menu_default(&char_save_menu_position, 2);
    menu->add_text_entry(get_message_text(TEXT_GAME_MESSAGES_EXIT_WITHOUT_SAVING), 6, 1);
    menu->update_layout_height(289.0f);
}

void TCharSaveSequence::init_warps() {
    close_window();
    menu = create_window_menu_default(&char_save_menu_position, 2);
    menu->add_text_entry(get_message_text(TEXT_GAME_MESSAGES_SAVE), 6, 0);
    menu->add_text_entry(get_message_text(TEXT_GAME_MESSAGES_EXIT_WITHOUT_SAVING), 6, 1);
    menu->update_layout_height(289.0f);
}

#pragma pop

typedef void (TCharSaveSequence::*Handler)();

FloorResourceCallbacks character_select_scene_resource_callbacks[6] = {
    { TCameraCtrl::reset_view_state, TCameraCtrl::reset },
    { TCameraCtrl::init_default_view, TCameraCtrl::reset_default_view },
    { register_texture_f256_ad_pic_2, free_global },
    { register_texture_f256_backtext, free_texture_f256_backtext },
    { TWindowCtrlMain::reset_windows, TWindowCtrlMain::free_all_windows },
    { update_keyboard_menu, free_keyboard_soft_resources },
};

void TCharSaveSequence::close_message_window() {
    TWindowMessage *object = message_window;
    if (object != NULL) {
        if (object->all_parents_unqueued_for_destruction()) {
            message_window->close();
            message_window = NULL;
        }
    }
}

void TCharSaveSequence::run_task() {
    static Handler table[CHAR_SAVE_STATE_COUNT] = {
        &TCharSaveSequence::start_check_memory_card, &TCharSaveSequence::wait_card_check,
        &TCharSaveSequence::start_character_read,    &TCharSaveSequence::handle_load_result,
        &TCharSaveSequence::update_select_state,     &TCharSaveSequence::wait_character_file_write,
        &TCharSaveSequence::check_memcard_space,     &TCharSaveSequence::update_setup,
        &TCharSaveSequence::handle_player_load,      &TCharSaveSequence::handle_retry_menu,
        &TCharSaveSequence::handle_retry_menu,       &TCharSaveSequence::handle_retry_menu,
        &TCharSaveSequence::handle_retry_menu,       &TCharSaveSequence::handle_retry_menu,
        &TCharSaveSequence::queue_destruction,
    };
    (this->*table[state])();
}

TCharSaveSequence::~TCharSaveSequence() {
    free_buffer();
}

TCharSaveSequence::TCharSaveSequence() : TObject(tl_01) {
    void *p;
    unk_30 = 0;
    unk_34 = 0;
    message_window = NULL;
    menu = NULL;
    check_memory_card = NULL;
    chr_select_state = (s8)TAdSinglePlyChrSelectGC::get_chr_select_state();
    flag_count = TAdSinglePlyChrSelectGC::get_flag_count();
    state = CHAR_SAVE_START_CARD_CHECK;
    download_buffer = NULL;
    download_buffer_size = 0;
    p = new TAdBackGC(this);
    p = new TAdBackTxtGC(this);
    alloc_download_buffer();
    clear_buffer();
    stop_pad_rumble();
}

void seed_character_select_serial_rng(s32 seed) {
    chr_select_serial_seeds[1] = seed;
    chr_select_serial_seeds[0] = seed;
}

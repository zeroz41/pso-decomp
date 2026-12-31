#include "types.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/charcreate/TObjCMMainMenu.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/main_loop.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/ui/charcreate/CharCreateScene.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/gjSystem.h>
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/network/TLobby.h"
#include "pso/audio/SoundRequests.h"
#include "pso/system/AsyncFileRead.h"
#include "pso/ui/charcreate/CreationResourceFree.h"
#include "pso/audio/MusicControl.h"
#include "pso/ui/TVMSave.h"
#include "pso/system/MallocLoadFilePrc.h"

u8 movie_reset_requested;

void clear_movie_reset_requested() {
    movie_reset_requested = 0;
}

void init_char_create_scene() {
    set_copy_clear_color_argb(0, 0, 0xFF);
    reset_controller_input_state();
    set_fallback_main_phase(MAIN_PHASE_TITLE);
    set_queued_main_phase(MAIN_PHASE_STORY_SELECT);
    if (movie_reset_requested != 0) {
        clear_movie_reset_requested();
        switch_to_fallback_main_phase();
        return;
    }
    init_creation_menu_scene();
    render_tick();
}

void run_char_create_frame(void) {
    s32 *task;
    begin_gx_frame();
    update_controller_input();
    update_keyboard_input_frame();
    task = (s32 *)&main_task;
    task = (s32 *)&main_task;
    main_task.begin_frame();
    task = (s32 *)&main_task;
    task = (s32 *)&main_task;
    main_task.run_task();
    task = (s32 *)&main_task;
    task = (s32 *)&main_task;
    main_task.render();
    task = (s32 *)&main_task;
    task = (s32 *)&main_task;
    main_task.render_screen_overlay();
    process_async_file_reads();
    update_sound_request_slots();
    TAdSinglePlyChrSelectGC::run_save_load_sequence();
    noop();
    if (static_cast<s8>(poll_reset_request()) != 0) {
        switch_to_fallback_main_phase();
    }
    if (is_ready() != 0) {
        task = NULL;
        request_main_phase(MAIN_PHASE_RESET);
    }
    render_tick();
}

void exit_char_create_scene(void) {
    s32 *task;
    stop_audio_streams();
    task = (s32 *)&main_task;
    task = (s32 *)&main_task;
    main_task.delete_layer_children();
    free_all_resources();
    render_tick();
}

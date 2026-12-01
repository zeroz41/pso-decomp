#include "pso/system/ControllerInput.h"
#include "pso/system/task/TMainTask.h"
#include "types.h"
#include "pso/render/gjSystem.h"
#include "pso/system/MainFrame.h"
#include "pso/system/main_loop.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/network/TLobby.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/audio/SoundRequests.h"
#include "pso/system/AsyncFileRead.h"
#include "pso/ui/charcreate/CreationResourceFree.h"
#include "pso/audio/MusicControl.h"
#include "pso/ui/TCharSaveSequence.h"
#include "pso/system/MallocLoadFilePrc.h"

void exit_char_create_scene(void) {
    s32 *task;
    stop_audio_streams();
    task = (s32 *)&main_task;
    task = (s32 *)&main_task;
    main_task.delete_layer_children();
    free_all_resources();
    render_tick();
}
extern "C" {
void run_main_frame(void) {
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
}

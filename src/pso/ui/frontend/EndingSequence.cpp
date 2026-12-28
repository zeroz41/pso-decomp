#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWpnBerilKnuckle.h"
#include "pso/system/movie/TEndingMovie.h"
#include "pso/item/TItem.h"
#include "pso/ui/frontend/EndingSequence.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/system/movie/TMovie.h"
#include "pso/system/main_loop.h"
#include "pso/ui/frontend/TAdEndText.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/AsyncFileRead.h"
#include <ginja/GinjaView.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/ui/window/SmallFontText.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/system/Difficulty.h"

s32 ending_sequence_active;
s32 ending_movie_active_flag;

void start_ending_sequence(void) {
    ending_sequence_active = 1;
    set_screen_size(1.0f, 0.85f);
    set_copy_clear_color_argb(0, 0, 0);
    reset_controller_input_state();
    set_queued_main_phase(MAIN_PHASE_TITLE);
    set_fallback_main_phase(MAIN_PHASE_TITLE);
    TAdEndText::load_ending_font();
    update_keyboard_menu();
    set_ending_callback();
    new TEndingMovie;
    render_tick();
}

void update_ending_sequence() {
    begin_gx_frame();
    update_controller_input();
    update_keyboard_input_frame();
    main_task.begin_frame();
    main_task.run_task();
    main_task.render();
    main_task.render_screen_overlay();
    process_async_file_reads();
    if (static_cast<s8>(poll_reset_request()) != 0) {
        switch_to_fallback_main_phase();
    }
    if (is_ready() != 0) {
        request_main_phase(MAIN_PHASE_RESET);
    }
    render_tick();
}

void exit_ending_sequence() {
    ending_sequence_active = 0;
    main_task.delete_layer_children();
    free_ending_callback();
    free_keyboard_soft_resources();
    TAdEndText::free_resources();
    render_tick();
}

TEndingMovie::TEndingMovie() : TObject(tl_04) {
    ending_movie_active_flag = 0;
    switch (game_difficulty_selection) {
    case DIFFICULTY_NORMAL:
    case DIFFICULTY_HARD:
    case DIFFICULTY_VERY_HARD:
        new TMovie(tl_00, "ending_normal.sfd", finish_movie, 0, 1, 0);
        break;
    case DIFFICULTY_ULTIMATE:
        new TMovie(tl_00, "ending_normal.sfd", finish_movie, 0, 0, 0);
        break;
    }
}

TEndingMovie::~TEndingMovie() {}

void TEndingMovie::run_task() {}

void TEndingMovie::finish_movie(TMovie *movie) {
    movie->queue_destruction();
    if (ending_movie_active_flag != 0) {
        request_main_phase(MAIN_PHASE_TITLE);
        return;
    }
    set_queued_main_phase(MAIN_PHASE_TITLE);
    request_main_phase(MAIN_PHASE_CHAR_SELECT);
}

void TEndingMovie::render() {}

NJS_TEXLIST *get_shared_capture_texture_list(void) {
    return &shared_capture_texture_list;
}

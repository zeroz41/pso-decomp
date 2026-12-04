#include "types.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/charcreate/TObjCMMainMenu.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/main_loop.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/ui/charcreate/CharCreateScene.h"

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

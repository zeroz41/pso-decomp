#include "types.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/window/HelpWindowToggle.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowSubTradeMain.h"
#include "pso/system/ControllerInput.h"
#include "pso/object/base/TObjAction.h"
#include "pso/ui/window/TWindowCtrl.h"

void call_if_split_screen(TWindowBase *window, s32 client_id) {
    if (is_split_screen() && (window != NULL)) {
        window->hide_window();
    }
}

void toggle_help_window_on_button(TWindowBase *window, s32 client_index) {
    if (!is_split_screen()) {
        return;
    }
    if (window == NULL) {
        return;
    }
    if (!test_pressed_buttons_packed(&controller_input_state.controllers[is_player_input_active(client_index)],
                                     BUTTON_X)) {
        return;
    }
    if (window->is_closed()) {
        window->request_show();
        return;
    }
    window->request_close();
}

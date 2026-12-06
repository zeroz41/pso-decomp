#include "types.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TObjResultWin.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/ui/city/TShopWindowBase.h"
#include "pso/ui/window/TObjNewFloorWin.h"
#include "pso/quest/TQuestListVM.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/frontend/TAdChrSelASlotGC.h"
#include "pso/system/task/TObject.h"
#include "pso/network/TLobby.h"
#include <stdio.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/window/WindowLayout.h"
extern "C" {
extern const char new_floor_window_class_name_string[16] = "TObjNewFloorWin";
}

const char *TObjNewFloorWin::class_name = new_floor_window_class_name_string;

void close_current_window(void) {
    TWindowCtrl::close_active_window();
}

u8 *TLobby::create_new_floor_windows() {
    TObjNewFloorWin *last;
    s32 i;
    if (!is_split_screen()) {
        return (u8 *)new TObjNewFloorWin(this, -1);
    }
    last = NULL;
    i = 0;
    do {
        if (get_player_by_client_id(i) != NULL) {
            last = new TObjNewFloorWin(this, i);
        }
        i++;
    } while (i < 4);
    return (u8 *)last;
}

TObjNewFloorWin::TObjNewFloorWin(TObject *object, s32 client_id) : TObject(object) {
    this->m_name = class_name;
    client = client_id;
    window = NULL;
    open_timer = 450;
    close_timer = 150;
    state = NEW_FLOOR_WIN_STATE_WAIT_OPEN;
}

TObjNewFloorWin::~TObjNewFloorWin() {}

void TObjNewFloorWin::open_window() {
    const NJS_POINT2 *pos;
    pos = get_window_layout_position(61);
    if (client < 0) {
        window = create_window_menu_default(pos, 1);
    } else {
        window = create_window_menu(pos, 1, client);
    }
    if (window != NULL) {
        sprintf(title, "%s %02d", get_message_text(TEXT_GAME_MESSAGES_AREA), get_current_lobby_id());
        window->add_text_entry(title, 0, 0);
        window->calc_window_size();
        window->disable_input();
        close_current_window();
        TWindowCtrl::close_active_window();
        TWindowCtrl::ensure_initialized();
    }
}

void TObjNewFloorWin::run_task() {
    switch (state) {
    case NEW_FLOOR_WIN_STATE_WAIT_OPEN:
        if (window == NULL) {
            if (!has_window_task_root()) {
                if (--open_timer <= 0) {
                    queue_destruction();
                    return;
                }
                return;
            } else {
                open_window();
                state = NEW_FLOOR_WIN_STATE_OPEN;
            }
        }
        break;
    case NEW_FLOOR_WIN_STATE_OPEN:
        if (--close_timer == 60) {
            if (window != NULL) {
                window->close();
                window = NULL;
            }
            state = NEW_FLOOR_WIN_STATE_CLOSED;
        }
        break;
    case NEW_FLOOR_WIN_STATE_CLOSED:
        if (--close_timer <= 0) {
            queue_destruction();
        }
        break;
    }
}

void TShopWindowBase::set_state(s32 v) {
    state = v;
}

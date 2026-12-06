#include "types.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include <stddef.h>
#include "pso/ui/window/TWindowStatusCategoryMenu.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/system/TextGroup.h"

TWindowStatusCategoryMenu::TWindowStatusCategoryMenu(TWindowMainMenu *parent, s32 client) : TObject(parent) {
    main_menu = parent;
    client_id = client;
    category_menu = create_status_category_menu();
    status_disp = new TWindowSubStatusDisp(client_id);
    if (TCameraCtrl::get_camera_view_count() > 2) {
        category_menu->set_position_xy(0.84f, 0.84f);
        status_disp->set_scale(0.84f, 0.84f);
    }
}

TWindowStatusCategoryMenu::~TWindowStatusCategoryMenu() {
    if (status_disp != NULL) {
        status_disp->close();
        status_disp = NULL;
    }
    if (category_menu != NULL) {
        category_menu->close();
        category_menu = NULL;
    }
}

// Cancel hands control back to the main menu; the page window follows the selected category.
void TWindowStatusCategoryMenu::run_task() {
    is_player_input_active(client_id);
    if (category_menu->is_cancelled()) {
        main_menu->on_submenu_closed();
    }
    status_disp->set_requested_page(category_menu->get_selected_value());
}

void TWindowStatusCategoryMenu::render() {}

// The category menu: "status" pages 266-268, titled by TEXT_MENU_SELECT_TITLE on the full-screen layouts.
TWindowMenu *TWindowStatusCategoryMenu::create_status_category_menu() {
    TWindowMenu *menu;
    if (TCameraCtrl::get_camera_view_count() > 2) {
        menu = create_window_menu(get_window_layout_position(24), 3, client_id);
    } else {
        menu = create_titled_window_menu(get_window_layout_position(24), 3,
                                         TWindowSubStatusDisp::get_message_10(TEXT_MENU_SELECT_TITLE), client_id);
    }
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_PLAYER_PARAMETER), 0x36,
                         TWindowSubStatusDisp::PAGE_PLAYER_PARAMETER);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ONLINE_SCORE), 0x36,
                         TWindowSubStatusDisp::PAGE_ONLINE_SCORE);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_OFFLINE_SCORE), 0x36,
                         TWindowSubStatusDisp::PAGE_OFFLINE_SCORE);
    (menu)->set_flag70_bit10();
    (menu)->update_layout_height(202.0f);
    menu->align_menu_entry_positions();
    return menu;
}

#include "pso/boss/dragon/TBoss1Dragon.h"
#include "types.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/ui/window/TWindowCtrlPlayer.h"
#include "pso/ui/window/TWindowMessageInfomation.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowActionPalette.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/TWindowMainMenu1P.h"
#include "pso/ui/window/TWindowMainMenu4P.h"
#include "pso/ui/window/TWindowLockOn.h"
#include "pso/map/FloorArea.h"
#include "pso/ui/window/TWindowShortListCtrl.h"
#include "pso/ui/window/TWindowStatus.h"

#include "pso/object/base/TObjAction.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/object/base/EntityId.h"
#include "pso/system/ControllerInputState.h"
#include "pso/system/KeyboardKey.h"
#include "pso/system/scene/OfflineGameScene.h"

const char *TWindowCtrlPlayer::class_name = "TWindowCtrlPlayer";

// width, height of the player message window (set_message_window_size stores it as the window size)
const NJS_POINT2 message_information_window_extent = { 255.0f, 120.0f };

s32 TWindowCtrlPlayer::is_main_menu_locked() {
    return (flags & FLAG_MAIN_MENU_LOCKED) != 0;
}

void TWindowMainMenu::close_main_menu() {}

void TWindowMainMenu::open_main_menu() {}

s32 TWindowMainMenu::is_open() {
    return menu_flags & 0x1;
}

s32 TWindowMainMenu::is_log_active() {
    return (menu_flags & 0x8) != 0;
}

void window_ctrl_close_stub(void) {}

void window_ctrl_shutdown_stub(void) {}

TWindowCtrlPlayer::TWindowCtrlPlayer(TObject *parent, s32 client_id) : TObject(parent) {
    m_name = class_name;
    flags = 0;
    open_timer = 0;
    countdown = 0;
    this->client_id = client_id;
    main_menu = NULL;
    message_information = NULL;
    simple_status = NULL;
    action_palette = NULL;
    lock_on_window = NULL;
    short_list = NULL;
    if (is_split_screen()) {
        main_menu = new TWindowMainMenu4P(this, this->client_id);
    } else {
        main_menu = new TWindowMainMenu1P(this, this->client_id);
    }
    message_information = create_message_information_window(get_window_layout_position(32),
                                                            &message_information_window_extent, this->client_id);
    simple_status = create_status_window(this->client_id);
    simple_status->suspend_update();
    action_palette = new TWindowActionPalette(this->client_id);
    action_palette->suspend_update();
}

TWindowCtrlPlayer::~TWindowCtrlPlayer() {
    if (short_list != NULL) {
        short_list->queue_destruction();
        short_list = NULL;
    }
    if (lock_on_window != NULL) {
        lock_on_window->close();
        lock_on_window = NULL;
    }
    if (action_palette != NULL) {
        action_palette->close();
        action_palette = NULL;
    }
    if (simple_status != NULL) {
        simple_status->close();
        simple_status = NULL;
    }
    if (message_information != NULL) {
        message_information->close();
        message_information = NULL;
    }
    if (main_menu != NULL) {
        main_menu->queue_destruction();
        main_menu = NULL;
    }
}

void TWindowCtrlPlayer::run_task() {
    update_open_sequence();
    run_all_updates();
}

void TWindowCtrlPlayer::render() {}

void TWindowCtrlPlayer::update_open_sequence() {
    switch (open_timer) {
    case 18:
        if (simple_status != NULL) {
            simple_status->clear_update_suspension();
        }
        break;
    case 38:
        if (is_current_area_item_enabled()) {
            if (action_palette != NULL) {
                action_palette->clear_update_suspension();
            }
        }
        break;
    }
    if (open_timer > 0x7530) {
        open_timer -= 0x2710;
    }
    open_timer++;
}

void TWindowCtrlPlayer::run_all_updates() {
    update_trade_window_visibility();
    update_child_window_visibility();
    update_target_info_window();
    update_main_menu_request();
    show_active_window();
    update_short_list_request();
    update_countdown();
}

void TWindowCtrlPlayer::update_trade_window_visibility() {
    if ((simple_status != NULL) && !simple_status->is_update_suspended()) {
        if ((get_player_by_client_id(client_id) == NULL) || is_suppressed() || is_status_window_hidden() ||
            (is_split_screen() && is_main_menu_open())) {
            simple_status->request_close();
            return;
        }
        simple_status->request_show();
    }
}

void TWindowCtrlPlayer::update_child_window_visibility() {
    TObjPlayer *player;
    if ((action_palette != NULL) && !action_palette->is_update_suspended()) {
        player = get_player_by_client_id(client_id);
        if (is_main_menu_open() || is_suppressed() || is_keyboard_held() || (player == NULL)) {
            action_palette->request_close();
            return;
        }
        action_palette->request_show();
    }
}

void TWindowCtrlPlayer::update_target_info_window() {
    if ((lock_on_window != NULL) &&
        (!lock_on_window->all_parents_unqueued_for_destruction() || !lock_on_window->is_open_and_unblocked())) {
        lock_on_window = NULL;
    }
    if (is_lock_on_window_hidden() || is_main_menu_open() || is_suppressed() || has_short_list() ||
        TWindowCtrl::is_chat_window_in_use()) {
        if (lock_on_window != NULL) {
            lock_on_window->close();
            lock_on_window = NULL;
        }
    } else {
        u16 id = TObjPlayer::get_battle_ctrl_id(client_id);
        if (id != NO_ENTITY_ID) {
            TWindowLockOn *w = lock_on_window;
            if (w == NULL) {
                lock_on_window = TWindowLockOn::create_for_target(client_id, id);
            } else {
                w->bind_target(id);
            }
        }
    }
}

void TWindowCtrlPlayer::update_main_menu_request() {
    TObjPlayer *player;
    s16 key;
    if (main_menu == NULL) {
        return;
    }
    player = get_player_by_client_id(client_id);
    if (player == NULL) {
        return;
    }
    if (!player->is_inactive()) {
        return;
    }
    if (is_suppressed() || is_main_menu_disabled()) {
        main_menu->close_main_menu();
        return;
    }
    {
        s32 idx = is_player_input_active(client_id);
        key = get_function_key_menu(this);
        if (!test_pressed_buttons_with_cstick(&controller_input_state.controllers[idx], BUTTON_START | BUTTON_Z) &&
            key == 0x1F) {
            return;
        }
    }
    if (is_main_menu_open()) {
        if (!is_main_menu_locked()) {
            main_menu->close_main_menu();
        }
        return;
    }
    if (short_list != NULL) {
        short_list->queue_destruction();
        short_list = NULL;
        return;
    }
    if (TWindowCtrl::is_chat_input_open() != 0) {
        TWindowCtrl::suspend_chat();
        return;
    }
    if (player->is_item_drop_pending() != 0) {
        return;
    }
    if (key == 0x1F) {
        main_menu->open_main_menu();
        return;
    }
    main_menu->try_open_battle_menu(key);
}

void TWindowCtrlPlayer::show_active_window() {
    if (message_information != NULL) {
        if (is_suppressed()) {
            message_information->request_close();
            return;
        }
        message_information->request_show();
        if (is_main_menu_open()) {
            message_information->set_position(get_window_layout_position(33));
            return;
        }
        message_information->set_position(get_window_layout_position(32));
    }
}

void TWindowCtrlPlayer::update_short_list_request() {
    s32 idx;
    u16 id;
    ControllerInputContext *btn;
    if (short_list != NULL && !short_list->all_parents_unqueued_for_destruction()) {
        short_list = NULL;
    }
    if (action_palette != NULL && !action_palette->is_update_suspended()) {
        if (get_player_by_client_id(client_id) == NULL) {
            if (short_list != NULL) {
                short_list->queue_destruction();
                short_list = NULL;
            }
        } else {
            idx = is_player_input_active(client_id);
            id = TObjPlayer::get_current_target_id();
            if (is_main_menu_open() || is_suppressed() || (id != NO_ENTITY_ID && id != client_id) ||
                is_main_menu_disabled() || TWindowCtrl::are_menus_blocked() != 0) {
                if (short_list != NULL) {
                    short_list->queue_destruction();
                    short_list = NULL;
                }
            } else if (short_list == NULL && !is_keyboard_held()) {
                if (test_held_buttons_with_cstick(btn = &controller_input_state.controllers[idx],
                                                  get_palette_button(client_id)) &&
                    test_pressed_buttons_with_cstick(btn, BUTTON_Y)) {
                    short_list = new TWindowShortListCtrl(this, client_id);
                }
            }
        }
    }
}

void TWindowCtrlPlayer::update_countdown() {
    if (countdown > 0) {
        countdown--;
    }
}

s16 get_function_key_menu(void *menu) {
    if (is_split_screen()) {
        return 31;
    }
    if (is_keyboard_control_held()) {
        return 31;
    }
    if (!is_keyboard_shift_held()) {
        return 31;
    }
    if (keyboard_is_key_down(KEYBOARD_KEY_F5)) {
        return 19;
    }
    if (keyboard_is_key_down(KEYBOARD_KEY_F6)) {
        return 21;
    }
    if (keyboard_is_key_down(KEYBOARD_KEY_F7)) {
        return 14;
    }
    if (keyboard_is_key_down(KEYBOARD_KEY_F8)) {
        return 26;
    }
    if (keyboard_is_key_down(KEYBOARD_KEY_F9)) {
        return 23;
    }
    if (keyboard_is_key_down(KEYBOARD_KEY_F10)) {
        return 12;
    }
    if (keyboard_is_key_down(KEYBOARD_KEY_F11)) {
        return 11;
    }
    if (keyboard_is_key_down(KEYBOARD_KEY_F12)) {
        return 0;
    }
    return 31;
}

s32 TWindowCtrlPlayer::is_main_menu_open() {
    TWindowMainMenu *menu = main_menu;
    if (menu == NULL) {
        return 0;
    }
    return menu->is_open();
}

s32 TWindowCtrlPlayer::is_log_active() {
    TWindowMainMenu *menu = main_menu;
    if (menu == NULL) {
        return 0;
    }
    return menu->is_log_active();
}

void TWindowCtrlPlayer::try_open_battle_menu(s16 key) {
    if (main_menu != NULL) {
        main_menu->try_open_battle_menu(key);
    }
}

void TWindowCtrlPlayer::replace_submenu(s16 id) {
    if (main_menu != NULL) {
        main_menu->replace_submenu(id);
    }
}

void TWindowCtrlPlayer::spawn_palette_slot_light(s32 kind) {
    if (action_palette != NULL) {
        action_palette->spawn_action_palette_slot_light(kind);
    }
}

void TWindowCtrlPlayer::append_message_line(const char *text, s32 mode) {
    if (message_information != NULL) {
        message_information->append_line(text, mode);
    }
}

s32 TWindowCtrlPlayer::is_countdown_done() {
    return this->countdown <= 0 ? 1 : 0;
}

void TWindowCtrlPlayer::start_countdown() {
    this->countdown = 60;
}

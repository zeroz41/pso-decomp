#include "types.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TSnapshotFileSetup.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/save/CharacterFile.h"
#include "pso/system/TLanguage.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/audio/MusicUnlockFlags.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowKeyBoardSoft.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/frontend/TAdEnterSerialAccessGC.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowSnapShot.h"
#include "pso/ui/window/TWindowSoundBalance.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/Language.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/boss/derolle/TObjBoss2Tunnel_Snapshot.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/audio/MusicControl.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowMessageYesNo.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/math/TMath.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/window/TWindowCheckBox.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/system/SoundEffect.h"
#include "pso/audio/SoundRequests.h"
#include "pso/system/TextGroup.h"
#include "pso/system/ControllerInputState.h"

// The class name opens .rodata, then the menu window positions in this order, ahead of the
// strings of the functions.
const char *TWindowOptionCtrl::class_name = "TWindowOptionCtrl";
const vec2f select_menu_window_size = { 470.0f, 124.0f };
const vec2f sound_mode_menu_window_size = { 470.0f, 80.0f };
const vec2f option_menu_window_size = { 470.0f, 80.0f };
const vec2f serial_info_window_size = { 470.0f, 80.0f };

int TWindowSoundBalance::is_cancelled() {
    return result_flags & 0x2;
}

s32 TWindowSoundBalance::get_music_gain() {
    return music_gain;
}

s32 TWindowSoundBalance::get_sound_effect_gain() {
    return sound_effect_gain;
}

int TWindowSoundBalance::is_active() {
    return this->result_flags & 0x1;
}

int TWindowSnapShot::is_done() {
    return result_flags & 0x1;
}

void TWindowMenu::clear_cancelled() {
    menu_flags &= ~4;
}

void TWindowMenu::set_flag70_bit100() {
    this->menu_flags |= 0x100;
}

void TWindowMenu::set_silent_cancel() {
    menu_flags |= 0x400;
}

const char *TWindowOptionCtrl::get_saved_password() {
    return TAdSinglePlyChrSelectGC::get_instance()->password;
}

TWindowOptionCtrl::TWindowOptionCtrl(TObject *parent) : TObject(parent) {
    m_name = class_name;
    main_menu = NULL;
    sub_menu = NULL;
    confirm_menu = NULL;
    option_menu = NULL;
    sound_balance_window = NULL;
    snap_shot_window = NULL;
    yes_no_window = NULL;
    serial_info_window = NULL;
    card_format_dialog = NULL;
    player_load = new TAdPlayerLoadGC(this, PLAYER_LOAD_MODE_OPTION_WINDOW);
    init_selection_indices();
    dial_selection = 4;
    flags = 0;
    state = OPTION_STATE_INIT;
}

TWindowOptionCtrl::~TWindowOptionCtrl() {
    apply_selection_change();
    if (serial_info_window != NULL) {
        serial_info_window->close();
        serial_info_window = NULL;
    }
    if (yes_no_window != NULL) {
        yes_no_window->close();
        yes_no_window = NULL;
    }
    if (snap_shot_window != NULL) {
        snap_shot_window->close();
        snap_shot_window = NULL;
    }
    if (sound_balance_window != NULL) {
        sound_balance_window->close();
        sound_balance_window = NULL;
    }
    if (option_menu != NULL) {
        option_menu->close();
        option_menu = NULL;
    }
    if (confirm_menu != NULL) {
        confirm_menu->close();
        confirm_menu = NULL;
    }
    if (sub_menu != NULL) {
        sub_menu->close();
        sub_menu = NULL;
    }
    if (main_menu != NULL) {
        main_menu->close();
        main_menu = NULL;
    }
}

void TWindowOptionCtrl::run_task() {
    switch (state) {
    case OPTION_STATE_INIT:
    case OPTION_STATE_OPEN_MAIN_MENU:
        if (serial_info_window != NULL) {
            serial_info_window->close();
            serial_info_window = NULL;
        }
        if (yes_no_window != NULL) {
            yes_no_window->close();
            yes_no_window = NULL;
        }
        if (snap_shot_window != NULL) {
            snap_shot_window->close();
            snap_shot_window = NULL;
        }
        if (sound_balance_window != NULL) {
            sound_balance_window->close();
            sound_balance_window = NULL;
        }
        if (option_menu != NULL) {
            option_menu->close();
            option_menu = NULL;
        }
        if (sub_menu != NULL) {
            sub_menu->close();
            sub_menu = NULL;
        }
        if (main_menu == NULL) {
            main_menu = create_menu();
        }
        main_menu->clear_transition_flag();
        main_menu->clear_flag_and_release();
        state = OPTION_STATE_MAIN_MENU;
    case OPTION_STATE_MAIN_MENU:
        if (main_menu->is_cancelled()) {
            state = OPTION_STATE_END;
        } else if (main_menu->is_decided()) {
            state = main_menu->get_selected_value();
        }
        break;
    case OPTION_STATE_OPEN_LANGUAGE:
        main_menu->open();
        if (option_menu == NULL) {
            option_menu = create_select_menu_window();
        }
        state = OPTION_STATE_LANGUAGE;
    case OPTION_STATE_LANGUAGE:
        if (option_menu->is_cancelled()) {
            state = OPTION_STATE_OPEN_MAIN_MENU;
        }
        if (handle_input(option_menu->update_selected_item()) != 0) {
            state = OPTION_STATE_OPEN_MAIN_MENU;
        }
        break;
    case OPTION_STATE_OPEN_BGM_TEST:
        start_music_crossfade(30);
        main_menu->open();
        if (sub_menu == NULL) {
            sub_menu = create_list_window();
        }
        state = OPTION_STATE_BGM_TEST;
    case OPTION_STATE_BGM_TEST:
        if (sub_menu->is_cancelled()) {
            if (flags & 2) {
                start_music_crossfade(30);
                flags &= ~2;
                sub_menu->clear_cancelled();
            } else {
                stop_audio_streams();
                close_option_window();
                play_area_music("advr.adx");
                state = OPTION_STATE_OPEN_MAIN_MENU;
                break;
            }
        }
        if (sub_menu->is_decided()) {
            apply_and_close(sub_menu->get_selected_value());
            sub_menu->clear_flag_and_release();
        }
        break;
    case OPTION_STATE_OPEN_SOUND:
        main_menu->open();
        if (option_menu == NULL) {
            option_menu = create_sound_mode_menu();
        }
        state = OPTION_STATE_SOUND;
    case OPTION_STATE_SOUND:
        sound_mode = option_menu->update_selected_item();
        if (option_menu->is_cancelled()) {
            state = OPTION_STATE_OPEN_MAIN_MENU;
        }
        break;
    case OPTION_STATE_OPEN_SOUND_BALANCE:
        main_menu->open();
        if (sound_balance_window == NULL) {
            sound_balance_window = create_sound_balance_window();
        }
        state = OPTION_STATE_SOUND_BALANCE;
    case OPTION_STATE_SOUND_BALANCE:
        if (sound_balance_window->is_cancelled()) {
            s16 b = sound_balance_window->get_sound_effect_gain();
            set_sound_balance(sound_balance_window->get_music_gain(), b);
            state = OPTION_STATE_OPEN_MAIN_MENU;
        } else if (sound_balance_window->is_active()) {
            s16 b = sound_balance_window->get_sound_effect_gain();
            set_sound_balance(sound_balance_window->get_music_gain(), b);
            state = OPTION_STATE_OPEN_MAIN_MENU;
        }
        break;
    case OPTION_STATE_CHECK_SNAPSHOT_FILE:
        if (TObjBoss2Tunnel::save_snapshot() != SNAPSHOT_FILE_CHECK_FOUND) {
            state = OPTION_STATE_OPEN_CARD_SETUP;
        } else {
            save_screen_snapshot();
            state = OPTION_STATE_READ_SNAPSHOT;
        }
        break;
    case OPTION_STATE_READ_SNAPSHOT:
        if (TObjBoss2Tunnel::load_snapshot() != 0) {
            main_menu->open();
            if (snap_shot_window == NULL) {
                snap_shot_window = create_snap_shot_window();
            }
            state = OPTION_STATE_SNAPSHOT_WINDOW;
        }
        break;
    case OPTION_STATE_SNAPSHOT_WINDOW:
        if (snap_shot_window->is_done()) {
            state = OPTION_STATE_OPEN_MAIN_MENU;
        }
        break;
    case OPTION_STATE_OPEN_CARD_SETUP:
        if (card_format_dialog == NULL) {
            card_format_dialog = new TSnapshotFileSetup(this);
        }
        main_menu->open();
        state = OPTION_STATE_CARD_SETUP;
    case OPTION_STATE_CARD_SETUP: {
        TSnapshotFileSetup_result r = card_format_dialog->get_result();
        if (r == SNAPSHOT_FILE_SETUP_FILE_READY || r == SNAPSHOT_FILE_SETUP_CANCELLED) {
            card_format_dialog->queue_destruction();
            card_format_dialog = NULL;
            if (r == SNAPSHOT_FILE_SETUP_FILE_READY) {
                state = OPTION_STATE_CHECK_SNAPSHOT_FILE;
            } else {
                state = OPTION_STATE_OPEN_MAIN_MENU;
            }
        } else if (r == SNAPSHOT_FILE_SETUP_MANAGE_MEMORY_CARD) {
            request_main_phase(MAIN_PHASE_RESET);
        }
        break;
    }
    case OPTION_STATE_OPEN_NETWORK_OPTION:
        if (yes_no_window != NULL) {
            yes_no_window->close();
            yes_no_window = NULL;
        }
        if (option_menu != NULL) {
            option_menu->close();
            option_menu = NULL;
        }
        if (confirm_menu != NULL) {
            confirm_menu->close();
            confirm_menu = NULL;
        }
        if (sub_menu == NULL) {
            sub_menu = create_sub_menu_window();
        }
        main_menu->open();
        sub_menu->clear_transition_flag();
        sub_menu->clear_flag_and_release();
        state = OPTION_STATE_NETWORK_OPTION;
    case OPTION_STATE_NETWORK_OPTION:
        if (sub_menu->is_cancelled()) {
            state = OPTION_STATE_OPEN_MAIN_MENU;
        } else if (sub_menu->is_decided()) {
            state = sub_menu->get_selected_value();
        }
        break;
    case OPTION_STATE_OPEN_UDP_OPTION:
        sub_menu->open();
        if (option_menu == NULL) {
            option_menu = create_udp_option_menu();
        }
        state = OPTION_STATE_UDP_OPTION;
    case OPTION_STATE_UDP_OPTION:
        set_udp_option(option_menu->update_selected_item());
        if (option_menu->is_cancelled()) {
            state = OPTION_STATE_OPEN_NETWORK_OPTION;
        }
        break;
    case OPTION_STATE_PROVIDER_OPTION:
    case OPTION_STATE_BUY_LICENSE:
        state = OPTION_STATE_OPEN_YES_NO;
        break;
    case OPTION_STATE_CONFIRM_MENU_UNUSED:
        if (confirm_menu->is_cancelled()) {
            state = OPTION_STATE_OPEN_NETWORK_OPTION;
        }
        if (confirm_menu->is_decided()) {
            state = OPTION_STATE_OPEN_YES_NO;
        }
        break;
    case OPTION_STATE_OPEN_YES_NO:
        if (yes_no_window == NULL) {
            switch (sub_menu->get_selected_value()) {
            case OPTION_STATE_PROVIDER_OPTION:
                yes_no_window = open_yes_no_window(TEXT_OPTIONS_NETWORK_SETUP_PROMPT, 208);
                break;
            case OPTION_STATE_BUY_LICENSE:
                yes_no_window = open_yes_no_window(TEXT_OPTIONS_LICENSE_PURCHASE_PROMPT, 208);
                break;
            }
        }
        sub_menu->open();
        state = OPTION_STATE_YES_NO;
    case OPTION_STATE_YES_NO:
        if (yes_no_window->is_cancelled()) {
            state = OPTION_STATE_OPEN_NETWORK_OPTION;
        } else if (yes_no_window->is_child_visible()) {
            if (yes_no_window->get_selected_value() == 0) {
                if (sub_menu->get_selected_value() == OPTION_STATE_PROVIDER_OPTION) {
                    dial_selection = 1;
                } else {
                    dial_selection = 3;
                }
                state = OPTION_STATE_END;
            } else {
                state = OPTION_STATE_OPEN_NETWORK_OPTION;
            }
        }
        break;
    case OPTION_STATE_OPEN_SERIAL_INFO:
        if (serial_info_window == NULL) {
            serial_info_window =
                TWindowOptionCtrl::create_serial_info_window(TWindowOptionCtrl::get_option_entry(207), 1);
        }
        main_menu->open();
        state = OPTION_STATE_SERIAL_INFO;
    case OPTION_STATE_SERIAL_INFO:
        if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B | BUTTON_A) ||
            test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B | BUTTON_A)) {
            play_sound_effect(0x52F16, 0, 0, 0);
            state = OPTION_STATE_OPEN_MAIN_MENU;
        }
        break;
    case OPTION_STATE_END:
        flags |= 1;
        break;
    }
}

void TWindowOptionCtrl::render() {}

TWindowMenu *TWindowOptionCtrl::create_menu() {
    TWindowMenu *menu;

    menu = create_window_menu_default(TWindowOptionCtrl::get_option_entry(206), 9);
    menu->add_text_entry(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_LANGUAGE), 6,
                         OPTION_STATE_OPEN_LANGUAGE);
    menu->add_text_entry(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_SOUND), 6, OPTION_STATE_OPEN_SOUND);
    menu->add_text_entry(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_BGM_TEST), 6,
                         OPTION_STATE_OPEN_BGM_TEST);
    menu->add_text_entry(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_SOUND_BALANCE), 6,
                         OPTION_STATE_OPEN_SOUND_BALANCE);
    menu->add_text_entry(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_SNAPSHOT), 6,
                         OPTION_STATE_CHECK_SNAPSHOT_FILE);
    menu->add_text_entry(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_NETWORK_OPTION), 6,
                         OPTION_STATE_OPEN_NETWORK_OPTION);
    menu->add_text_entry(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_SERIAL_NUMBER_ACCESS_KEY_PASSWORD),
                         6, OPTION_STATE_OPEN_SERIAL_INFO);
    menu->add_text_entry(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_END), 6, OPTION_STATE_END);
    menu->update_layout_height(470.0f);
    menu->align_menu_entry_positions();
    return menu;
}

TWindowCheckBox *TWindowOptionCtrl::create_select_menu_window() {
    TWindowCheckBox *check_box_window;
    check_box_window = create_check_box_window_for_local_client(
        (const NJS_POINT2 *)TWindowOptionCtrl::get_option_entry(207), &select_menu_window_size);
    check_box_window->add_menu_item(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_JAPANESE), 0);
    check_box_window->add_menu_item(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_ENGLISH), 1);
    check_box_window->add_menu_item(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_GERMAN), 2);
    check_box_window->add_menu_item(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_FRENCH), 3);
    check_box_window->add_menu_item(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_SPANISH), 4);
    check_box_window->set_selected_index((s16)((s16)current_language));
    return check_box_window;
}

TWindowMenu *TWindowOptionCtrl::create_list_window() {
    s32 idx;
    TWindowMenu *list;

    unlock_music_flag(MUSIC_ADVR);
    list = create_window_menu_default(TWindowOptionCtrl::get_option_entry(207), MUSIC_TRACK_COUNT);
    list->set_flag70_bit100();
    idx = 0;
    do {
        if (is_music_flag_unlocked_stub(idx)) {
            if (!check_flag_index_set(idx)) {
                add_gray_text_entry(list, (const char *)("?????"), 0x26, idx);
            } else {
                list->add_text_entry(get_option_table_entry(idx), 0x26, idx);
            }
        }
        idx += 1;
    } while (idx < MUSIC_TRACK_COUNT);
    list->set_silent_cancel();
    list->set_scroll_target(470.0f, 124.0f);
    list->align_menu_entry_positions();
    return list;
}

TWindowCheckBox *TWindowOptionCtrl::create_sound_mode_menu() {
    TWindowCheckBox *check_box_window;

    const NJS_POINT2 *option_position = TWindowOptionCtrl::get_option_entry(207);
    check_box_window = create_check_box_window_for_local_client(option_position, &sound_mode_menu_window_size);
    check_box_window->add_menu_item(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_STEREO),
                                    SOUND_MODE_OPTION_STEREO);
    check_box_window->add_menu_item(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_MONAURAL),
                                    SOUND_MODE_OPTION_MONO);
    check_box_window->add_menu_item(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_DOLBY_SURROUND),
                                    SOUND_MODE_OPTION_SURROUND);
    switch (sound_mode) {
    case SOUND_MODE_OPTION_STEREO:
        check_box_window->set_selected_index(0);
        break;
    case SOUND_MODE_OPTION_MONO:
        check_box_window->set_selected_index(1);
        break;
    case SOUND_MODE_OPTION_SURROUND:
        check_box_window->set_selected_index(2);
        break;
    }
    return check_box_window;
}

TWindowSoundBalance *TWindowOptionCtrl::create_sound_balance_window() {
    return new TWindowSoundBalance(get_option_entry(207));
}

TWindowSnapShot *TWindowOptionCtrl::create_snap_shot_window() {
    return new TWindowSnapShot(TWindowOptionCtrl::get_option_entry(207));
}

TWindowMenu *TWindowOptionCtrl::create_sub_menu_window() {
    TWindowMenu *menu;
    menu = create_window_menu_default(TWindowOptionCtrl::get_option_entry(207), 3);
    menu->add_text_entry(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_UDP_OPTION), 6,
                         OPTION_STATE_OPEN_UDP_OPTION);
    menu->add_text_entry(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_PROVIDER_OPTION), 6,
                         OPTION_STATE_PROVIDER_OPTION);
    menu->add_text_entry(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_BUY_HUNTERS_LICENSE), 6,
                         OPTION_STATE_BUY_LICENSE);
    menu->update_layout_height(470.0f);
    menu->align_menu_entry_positions();
    return menu;
}

TWindowCheckBox *TWindowOptionCtrl::create_udp_option_menu() {
    TWindowCheckBox *check_box_window;

    check_box_window = create_check_box_window_for_local_client(
        (const NJS_POINT2 *)TWindowOptionCtrl::get_option_entry(208), &option_menu_window_size);
    check_box_window->add_menu_item(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_UDP_AUTO), 0);
    check_box_window->add_menu_item(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_UDP_ON), 1);
    check_box_window->add_menu_item(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_UDP_OFF), 2);
    check_box_window->set_selected_index((s16)TWindowOptionCtrl::get_udp_option());
    return check_box_window;
}

TWindowMessageYesNo *TWindowOptionCtrl::open_yes_no_window(s32 message_id, s32 index) {
    TWindowMessageYesNo *window;
    window = TWindowMessageYesNo::create(this, 6, NULL, NULL);
    window->open_yes_no_prompt_with_text(get_localized_text_entry(TEXT_GROUP_OPTIONS, message_id),
                                         get_window_layout_position(index), 470.0f);
    window->set_menu_selected_index(1);
    return window;
}

TWindowMessage *TWindowOptionCtrl::create_serial_info_window(const NJS_POINT2 *pos, s32 kind) {
    TWindowMessage *w;
    w = TWindowMessage::create(pos, (const f32 *)(&serial_info_window_size), 3);
    switch (kind) {
    case 0:
        w->add_label_value_line(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_SERIAL_NUMBER),
                                TWindowOptionCtrl::text_or_default(format_entered_serial()), 0);
        w->add_label_value_line(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_ACCESS_KEY),
                                TWindowOptionCtrl::text_or_default(format_entered_access_key()), 0);
        w->add_label_value_line(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_PASSWORD),
                                TWindowOptionCtrl::text_or_default((const char *)get_password_input_buffer()), 0);
        break;
    case 1:
        w->add_label_value_line(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_SERIAL_NUMBER),
                                TWindowOptionCtrl::text_or_default(format_saved_serial()), 0);
        w->add_label_value_line(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_ACCESS_KEY),
                                TWindowOptionCtrl::text_or_default(TAdEnterSerialAccessGC::get_formatted_serial()), 0);
        w->add_label_value_line(get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_PASSWORD),
                                TWindowOptionCtrl::text_or_default(TWindowOptionCtrl::get_saved_password()), 0);
        break;
    }
    w->complete_reveal();
    return w;
}

const char *TWindowOptionCtrl::text_or_default(const char *text) {
    if ((text == NULL) || ((s8)*text == 0)) {
        return get_localized_text_entry(TEXT_GROUP_OPTIONS, TEXT_OPTIONS_NO_INFO);
    }
    return text;
}

s32 TWindowOptionCtrl::handle_input(s32 language) {
    if (TLanguage::set_language((s8)language) != 0) {
        unload_lobby_scene_resources();
        load_lobby_scene_resources();
        if (option_menu != NULL) {
            option_menu->queue_destruction();
            option_menu = NULL;
        }
        if (main_menu != NULL) {
            main_menu->queue_destruction();
            main_menu = NULL;
        }
        main_menu = create_menu();
        main_menu->request_refresh();
        return 1;
    }
    return 0;
}

void TWindowOptionCtrl::apply_and_close(s32 bgm_index) {
    stop_audio_streams();
    stop_audio_streams();
    close_option_window();
    play_area_music(get_bgm_filename(bgm_index));
    this->flags = (u8)(this->flags | 2);
}

void TWindowOptionCtrl::init_selection_indices() {
    s16 current_sound_mode;

    current_sound_mode = init_sound_mode();
    saved_sound_mode = current_sound_mode;
    sound_mode = current_sound_mode;
}

void TWindowOptionCtrl::apply_selection_change() {
    if (saved_sound_mode != sound_mode) {
        stop_audio_streams();
        set_sound_output_mode((sound_mode_option)sound_mode);
        init_layout_positions();
    }
}

void TWindowOptionCtrl::set_sound_balance(s16 music_gain, s16 sound_effect_gain) {
    SystemSaveData *save;

    save = TAdSinglePlyChrSelectGC::get_global_state();
    if (save != NULL) {
        save->music_stream_gain = music_gain;
        save->cue_stream_gain = sound_effect_gain;
    }
}

s32 TWindowOptionCtrl::get_udp_option() {
    return TAdSinglePlyChrSelectGC::get_global_state()->udp_option;
}

void TWindowOptionCtrl::set_udp_option(s32 option) {
    SystemSaveData *save = TAdSinglePlyChrSelectGC::get_global_state();
    save->udp_option = option;
}

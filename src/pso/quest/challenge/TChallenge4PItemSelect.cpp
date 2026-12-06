#include "pso/quest/challenge/TChallenge4PItemSelect.h"
#include "pso/quest/challenge/ChallengeModeState.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/item/MaterialStats.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowMenu.h"
#include "types.h"
#include "pso/system/task/TMainTask.h"
#include <stddef.h>
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/boss/volopt/TObjVoloptCage.h"
#include "pso/quest/challenge/TChallenge4PResult.h"
#include "pso/ui/frontend/TAdFloorLoadCamGC.h"
#include "pso/quest/challenge/TChallenge4P.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerSlots.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/window/TWindowMessagePage.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/map/FloorArea.h"
#include "pso/system/task/TObject.h"
#include "pso/item/TItemData.h"
#include "pso/system/ControllerInput.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/object/base/TObjBase.h"
#include "pso/ui/window/TWindowComCardFollower.h"
#include "pso/system/task/TMainTask.h"
#include "ArrayCount.h"
#include "pso/system/TextGroup.h"
#include "pso/system/ControllerInputState.h"

s32 challenge4p_item_select_text_ids[8] = { 0x120, 0x13D, 0x159, 0x11D, 0x12A, 0x147, 0x11F, 0x14E };
Challenge4PItemCode challenge4p_item_select_item_table[8] = {
    { 0, 0x2B, 0 }, { 0, 0x48, 0 }, { 0, 0x64, 0 }, { 0, 0x28, 0 },
    { 0, 0x35, 0 }, { 0, 0x52, 0 }, { 0, 0x2A, 0 }, { 0, 0x59, 0 },
};

TChallenge4PResult *challenge4p_result_slot_entries[4];

void resume_challenge_result_processing(TChallenge4PResult *result);
const char *challenge_4p_result_class_name = "TChallenge4PResult";

TChallenge4PResult::TChallenge4PResult(TObject *parent, u16 slot, s32 resultCode) : TObject(parent) {
    m_name = challenge_4p_result_class_name;
    slot_index = slot;
    result_code = resultCode;
    state_1c = CHALLENGE4P_RESULT_UPDATE_INPUT;
    message_window = 0;
    wait_frames = 90;
    pad_30 = 0;
    for (s32 i = 0; i < ARRAY_COUNT(reward_items); ++i) {
        (&reward_items[i])->init();
        reward_available[i] = 0;
    }
    challenge4p_result_slot_entries[slot_index] = this;
}

TChallenge4PResult::~TChallenge4PResult() {
    close_window();
    challenge4p_result_slot_entries[slot_index] = NULL;
}

void TChallenge4PResult::run_task() {
    if ((get_current_floor_area() != AREA_DARK_FALZ) || (TBoss4DarkFalz::has_instance() != 1)) {
        switch (state_1c) {
        case CHALLENGE4P_RESULT_UPDATE_INPUT:
            update_input();
            return;
        case CHALLENGE4P_RESULT_HANDLE_RESULT_CODE:
            handle_result_code();
            return;
        case CHALLENGE4P_RESULT_UPDATE_WAIT_INPUT:
            update_wait_input();
            return;
        case CHALLENGE4P_RESULT_QUEUE_DESTRUCTION:
            queue_destruction();
            return;
        case CHALLENGE4P_RESULT_WAIT_FOR_REWARD_MESSAGE:
            wait_for_reward_message();
            break;
        }
    }
}

void TChallenge4PResult::update_input() {
    s32 wait_frames;
    TWindowMessagePage *window;
    TObjPlayer *player;

    if (message_window == NULL) {
        show_message(get_localized_text_entry(TEXT_GROUP_CHALLENGE_PRIZE, TEXT_CHALLENGE_PRIZE_STAGE_CLEARED));
    }
    window = message_window;
    if ((window != NULL) && window->is_message_window_ready()) {
        wait_frames = this->wait_frames;
        if (wait_frames > 0) {
            this->wait_frames = (wait_frames - 1);
            return;
        }
        player = get_player_by_client_id(this->slot_index);
        if (player != NULL) {
            if (test_pressed_buttons_packed(&controller_input_state.controllers[player->get_controller_port()],
                                            BUTTON_A)) {
                this->state_1c = CHALLENGE4P_RESULT_HANDLE_RESULT_CODE;
            }
        } else {
            this->state_1c = CHALLENGE4P_RESULT_QUEUE_DESTRUCTION;
        }
    }
}

void TChallenge4PResult::handle_result_code() {
    switch (challenge_check_rank_time((this->result_code), (this->slot_index))) {
    case CHALLENGE_RANK_CHECK_RANK_S:
        handle_third_reward();
        return;
    case CHALLENGE_RANK_CHECK_RANK_A:
        handle_second_reward();
        return;
    case CHALLENGE_RANK_CHECK_RANK_B:
        handle_first_reward();
        return;
    case CHALLENGE_RANK_CHECK_NO_PRIZE:
        finish_result();
        return;
    case CHALLENGE_RANK_CHECK_PRIZE_ALREADY_RECEIVED:
        init();
        return;
    case CHALLENGE_RANK_CHECK_INVENTORY_FULL:
        init_result_state();
        return;
    case CHALLENGE_RANK_CHECK_ERROR:
        init_timer();
        return;
    case -10:
    default:
        this->state_1c = CHALLENGE4P_RESULT_UPDATE_WAIT_INPUT;
        return;
    }
}

void TChallenge4PResult::update_wait_input() {
    TObjPlayer *player;
    player = get_player_by_client_id(this->slot_index);
    if (player != NULL) {
        if (test_pressed_buttons_packed(&controller_input_state.controllers[player->get_controller_port()], BUTTON_A)) {
            this->state_1c = CHALLENGE4P_RESULT_QUEUE_DESTRUCTION;
        }
    } else {
        this->state_1c = CHALLENGE4P_RESULT_QUEUE_DESTRUCTION;
    }
}

void TChallenge4PResult::queue_destruction() {
    TObject::queue_destruction();
}

void TChallenge4PResult::wait_for_reward_message() {
    s32 wait_frames;
    wait_frames = this->wait_frames - 1;
    this->wait_frames = wait_frames;
    if (wait_frames < 0) {
        this->state_1c = CHALLENGE4P_RESULT_UPDATE_WAIT_INPUT;
    }
}

void TChallenge4PResult::handle_third_reward() {
    TChallenge4PItemSelect *selector;
    if (reward_available[2] != 0) {
        show_message(get_localized_text_entry(TEXT_GROUP_CHALLENGE_PRIZE, TEXT_CHALLENGE_PRIZE_RANK_S_CLEARED));
        challenge_create_reward_item(&reward_items[2], slot_index);
        wait_frames = 90;
        state_1c = CHALLENGE4P_RESULT_WAIT_FOR_REWARD_MESSAGE;
        return;
    }
    show_message(get_localized_text_entry(TEXT_GROUP_CHALLENGE_PRIZE, TEXT_CHALLENGE_PRIZE_SELECT_ITEM));
    selector = new TChallenge4PItemSelect(this, this);
    selector->onClosed = resume_challenge_result_processing;
    state_1c = CHALLENGE4P_RESULT_ITEM_SELECT;
}

void TChallenge4PResult::handle_second_reward() {
    show_message(get_localized_text_entry(TEXT_GROUP_CHALLENGE_PRIZE, TEXT_CHALLENGE_PRIZE_RANK_A_CLEARED));
    challenge_create_reward_item(&reward_items[1], slot_index);
    this->wait_frames = 90;
    this->state_1c = CHALLENGE4P_RESULT_WAIT_FOR_REWARD_MESSAGE;
}

void TChallenge4PResult::handle_first_reward() {
    show_message(get_localized_text_entry(TEXT_GROUP_CHALLENGE_PRIZE, TEXT_CHALLENGE_PRIZE_RANK_B_CLEARED));
    challenge_create_reward_item(&reward_items[0], slot_index);
    this->wait_frames = 90;
    this->state_1c = CHALLENGE4P_RESULT_WAIT_FOR_REWARD_MESSAGE;
}

void TChallenge4PResult::finish_result() {
    this->state_1c = CHALLENGE4P_RESULT_QUEUE_DESTRUCTION;
}

void TChallenge4PResult::init() {
    show_message(get_localized_text_entry(TEXT_GROUP_CHALLENGE_PRIZE, TEXT_CHALLENGE_PRIZE_PRIZE_ALREADY_RECEIVED));
    this->wait_frames = 90;
    this->state_1c = CHALLENGE4P_RESULT_WAIT_FOR_REWARD_MESSAGE;
}

void TChallenge4PResult::init_result_state() {
    show_message(get_localized_text_entry(TEXT_GROUP_CHALLENGE_PRIZE, TEXT_CHALLENGE_PRIZE_INVENTORY_FULL));
    this->wait_frames = 90;
    this->state_1c = CHALLENGE4P_RESULT_WAIT_FOR_REWARD_MESSAGE;
}

void TChallenge4PResult::init_timer() {
    show_message(get_localized_text_entry(TEXT_GROUP_CHALLENGE_PRIZE, TEXT_CHALLENGE_PRIZE_ERROR));
    this->wait_frames = 90;
    this->state_1c = CHALLENGE4P_RESULT_WAIT_FOR_REWARD_MESSAGE;
}

void TChallenge4PResult::show_message(const char *text_handle) {
    if (message_window == NULL) {
        NJS_POINT2 pos = { 332.0f, 80.0f };
        message_window =
            (TWindowMessagePage *)TWindowMessagePage::create(get_window_layout_position(64), &pos, 1, slot_index);
    }
    if (message_window != NULL) {
        message_window->set_message(text_handle, 0x81);
        if (TCameraCtrl::get_view_count() > 2) {
            message_window->set_position_xy(0.9f, 0.9f);
        }
    }
}

void TChallenge4PResult::close_window() {
    if (this->message_window != 0) {
        this->message_window->close();
        this->message_window = 0;
    }
}

void TChallenge4PResult::set_entry_item(TItemData *item, s32 slot) {
    reward_items[slot].copy_from(item);
    reward_available[slot] = 1;
}

void TChallenge4PResult::clear_slot_entries() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(challenge4p_result_slot_entries); i++) {
        challenge4p_result_slot_entries[i] = NULL;
    }
}

void TChallenge4PResult::create(u16 client, s32 result_code) {
    if (get_player_by_client_id(client) != NULL) {
        new TChallenge4PResult(tl_01, client, result_code);
    }
}

s32 update_challenge_result_player_locks() {
    s32 active = 0;
    for (s32 i = 0; i < ARRAY_COUNT(challenge4p_result_slot_entries); ++i) {
        if (challenge4p_result_slot_entries[i] != NULL)
            active = 1;
    }
    if (active) {
        for (s32 i = 0; i < 4; ++i) {
            TObjPlayer *player = get_player_by_client_id(i);
            if (player && !(player)->check_player_flag1()) {
                send_impose_hold(player, (int)(-1));
                obj_set_flag_20000(player);
                player->disable_palette_slot(ACTION_PALETTE_SLOT_TARGET);
                player->disable_palette_slot(ACTION_PALETTE_SLOT_A);
                player->disable_palette_slot(ACTION_PALETTE_SLOT_X);
                player->disable_palette_slot(ACTION_PALETTE_SLOT_B);
                if (!(player)->is_hold_flag_set())
                    set_player_hold_flag(player);
                TWindowCtrl::disable_client_main_menu(player->get_entity_id());
                request_active_window_close();
                TWindowCtrl::set_close_flag();
            }
        }
    } else {
        for (s32 i = 0; i < 4; ++i) {
            TObjPlayer *player = get_player_by_client_id(i);
            if (player && (player)->check_player_flag1()) {
                send_release_hold(player);
                obj_clear_flag30_20000(player);
                player->enable_all_palette_slots();
                if ((player)->is_hold_flag_set())
                    clear_player_hold_flag(player);
                TWindowCtrl::enable_client_main_menu(player->get_entity_id());
                TWindowCtrl::clear_flag();
                TWindowCtrl::clear_flag_2();
            }
        }
    }
    return active;
}

void TChallenge4PResult::update_entries(TItemData *item, s32 slot) {
    s32 i = 0;
    TChallenge4PResult **slot_entries = challenge4p_result_slot_entries;
    s32 index = 0;
    do {
        TChallenge4PResult *entry = slot_entries[index];
        if (entry != NULL) {
            entry->set_entry_item(item, slot);
        }
        i += 1;
        index += 1;
    } while (i < ARRAY_COUNT(challenge4p_result_slot_entries));
}

void resume_challenge_result_processing(TChallenge4PResult *result) {
    if (result != NULL) {
        result->state_1c = CHALLENGE4P_RESULT_HANDLE_RESULT_CODE;
    }
}

const char *challenge4p_item_select_name = "TChallenge4PItemSelect";

TChallenge4PItemSelect::TChallenge4PItemSelect(TObject *parent, TChallenge4PResult *resultOwner) : TObject(parent) {
    m_name = challenge4p_item_select_name;
    result = resultOwner;
    state = CHALLENGE4P_ITEM_SELECT_OPEN_MENU;
    onClosed = 0;
    menu_window = 0;
    waitFrames = 90;
    if (result == NULL) {
        queue_destruction();
    }
}

TChallenge4PItemSelect::~TChallenge4PItemSelect() {
    if (menu_window != nullptr) {
        menu_window->close();
        menu_window = nullptr;
    }
}

void TChallenge4PItemSelect::run_task() {
    switch (state) {
    case CHALLENGE4P_ITEM_SELECT_OPEN_MENU:
        open_menu();
        return;
    case CHALLENGE4P_ITEM_SELECT_SUBMIT_SELECTED_ITEM:
        submit_selected_item();
        return;
    case CHALLENGE4P_ITEM_SELECT_CLOSE_WITH_CALLBACK:
        close_with_callback();
        return;
    }
}

void TChallenge4PItemSelect::open_menu() {
    s32 frames_left;
    u16 client_id;
    s32 i;

    frames_left = waitFrames - 1;
    waitFrames = frames_left;
    if (frames_left <= 0) {
        client_id = result->get_slot_index();
        menu_window = create_window_menu(get_window_layout_position(66), 8, client_id);
        if (menu_window != NULL) {
            i = 0;
            do {
                menu_window->add_text_entry(get_text_collection(challenge4p_item_select_text_ids[i]), 6, i);
                i += 1;
            } while (i < ARRAY_COUNT(challenge4p_item_select_text_ids));
            menu_window->set_scroll_target(252.0f, 140.0f);
            menu_window->clamp_scroll_offset();
            menu_window->set_depth(39000.0f);
            if (TCameraCtrl::get_view_count() > 2) {
                menu_window->set_position_xy(0.9f, 0.9f);
            }
            state = CHALLENGE4P_ITEM_SELECT_SUBMIT_SELECTED_ITEM;
        }
    }
}

void TChallenge4PItemSelect::submit_selected_item() {
    TItemData item;
    TChallenge4PResult *owner;
    Challenge4PItemCode *code;
    TWindowMenu *menu;
    menu = menu_window;
    if ((menu != NULL) && menu->is_decided()) {
        code = &challenge4p_item_select_item_table[menu_window->get_selected_value()];
        item.init();
        item.data1.data_u8[0] = code->type;
        item.data1.data_u8[1] = code->group;
        item.data1.data_u8[2] = code->subtype;
        owner = result;
        if (owner != NULL) {
            owner->set_entry_item(&item, 2);
        }
        state = CHALLENGE4P_ITEM_SELECT_CLOSE_WITH_CALLBACK;
    }
}

void TChallenge4PItemSelect::close_with_callback() {
    void (*callback)(TChallenge4PResult *);

    callback = onClosed;
    if (callback != NULL) {
        callback(result);
    }
    queue_destruction();
}

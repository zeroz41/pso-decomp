#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/city/TShopEquipmentGearSequence.h"
#include "pso/ui/city/TShopWindowBase.h"
#include "pso/quest/TQuestListVM.h"
#include "pso/ui/city/TShopEquipmentSellWindow.h"
#include "pso/ui/city/TShopArmorListWindow.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/window/MesetaWindowCreate.h"
#include "pso/ui/window/TWindowMeseta.h"
#include "pso/ui/city/TShopSequence.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/city/TCheckRoomSequence.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjBase.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/CounterTextLookup.h"
#include "pso/player/TObjPlayer.h"
#include "ArrayCount.h"

s32 shop_gear_pending_message;
guards_shop_state_id shop_gear_pending_state;

extern "C" {
extern const char *shop_equipment_gear_sequence_class_name;
}

s32 TShopEquipmentGearSequence::window_slot_table[4];
TShopEquipmentGearSequence *shop_gear_sequence_instance;
const char *shop_equipment_gear_sequence_class_name = "TShopEquipmentGearSequence";

void TShopEquipmentGearSequence::clear_window_slot_table() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(TShopEquipmentGearSequence::window_slot_table); i++) {
        TShopEquipmentGearSequence::window_slot_table[i] = 0;
    }
}

void TShopEquipmentGearSequence::clear_window_slots() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(TShopEquipmentGearSequence::window_slot_table); i++) {
        TShopEquipmentGearSequence::window_slot_table[i] = 0;
    }
}

TShopEquipmentGearSequence::TShopEquipmentGearSequence(TObject *parent, TObjPlayer *player) : TShopSequence(parent) {
    m_name = shop_equipment_gear_sequence_class_name;
    state = GUARDS_SHOP_RESTORE_PLAYER_STATE;
    this->player = player;
    choice_menu = NULL;
    meseta_window = NULL;
    counter_camera = NULL;
    shop_gear_sequence_instance = this;
    shop_gear_pending_message = 0;
    shop_gear_pending_state = GUARDS_SHOP_RESTORE_PLAYER_STATE;
    TShopEquipmentGearSequence::window_slot_table[get_split_screen_slot()] = 1;
}

TShopEquipmentGearSequence::~TShopEquipmentGearSequence() {
    if (counter_camera != NULL) {
        ((TObject *)counter_camera)->queue_destruction();
        counter_camera = NULL;
    }
    if (choice_menu != NULL) {
        ((TWindowBase *)choice_menu)->close();
        choice_menu = NULL;
    }
    if (meseta_window != NULL) {
        meseta_window->close();
        meseta_window = NULL;
    }
    close_message_window();
    shop_gear_sequence_instance = NULL;
    TShopEquipmentGearSequence::window_slot_table[get_split_screen_slot()] = 0;
}

void TShopEquipmentGearSequence::update_state() {
    switch (state) {
    case GUARDS_SHOP_RESTORE_PLAYER_STATE:
        TShopSequence::restore_player_state();
        set_state(GUARDS_SHOP_OPEN_GREETING);
        return;
    case GUARDS_SHOP_OPEN_GREETING:
        open_greeting();
        return;
    case GUARDS_SHOP_BUY_SELL_CHOICE:
        update_buy_sell_choice();
        return;
    case GUARDS_SHOP_OPEN_BUY_WINDOW:
        open_armor_list_window();
        return;
    case GUARDS_SHOP_OPEN_SELL_WINDOW:
        open_sell_window();
        return;
    case GUARDS_SHOP_CLOSE:
        try_close();
        return;
    case GUARDS_SHOP_MESSAGE_ACK:
        handle_confirm();
    default:
        return;
    }
}

void TShopEquipmentGearSequence::open_greeting() {
    NJS_POINT2 pos;
    pos.x = 332.0f;
    pos.y = 80.0f;
    create_message_window(get_window_layout_position(44), &pos);
    display_shop_message(SHOP_TEXT_GUARDS_SHOP_WELCOME, 1);
    meseta_window = (TWindowBase *)create_meseta_window((s32)(unsigned short)get_player_entity_id());
    set_state(GUARDS_SHOP_BUY_SELL_CHOICE);
    counter_camera = set_service_counter_camera(this, 4);
}

void TShopEquipmentGearSequence::update_buy_sell_choice() {
    s32 id;
    s32 r;
    if (choice_menu == NULL) {
        id = player->get_entity_id();
        choice_menu = create_window_menu(get_window_layout_position(43), 2, id);
        choice_menu->add_text_entry(get_shop_text(SHOP_TEXT_BUY), 6, 0);
        choice_menu->add_text_entry(get_shop_text(SHOP_TEXT_SELL), 6, 1);
        choice_menu->calc_window_size();
        choice_menu->align_menu_entry_positions();
        choice_menu->set_ready_flag();
        choice_menu->set_position_xy(get_scale(), get_scale());
    }
    if (choice_menu != NULL && choice_menu->is_decided()) {
        r = choice_menu->get_selected_value();
        if (r == 0) {
            set_state(GUARDS_SHOP_OPEN_BUY_WINDOW);
            choice_menu->close();
            choice_menu = NULL;
            return;
        }
        if (r == 1) {
            set_state(GUARDS_SHOP_OPEN_SELL_WINDOW);
            choice_menu->close();
            choice_menu = NULL;
            return;
        }
    }
    if (choice_menu != NULL && choice_menu->is_cancelled()) {
        display_shop_message(SHOP_TEXT_THANK_YOU, 1);
        set_state(GUARDS_SHOP_CLOSE);
        choice_menu->close();
        choice_menu = NULL;
    }
}

void TShopEquipmentGearSequence::open_armor_list_window() {
    TShopArmorListWindow *o = new TShopArmorListWindow(tl_05, this, player);
    o->on_close = enter_quest_list;
    reset_controller_input_state();
    this->set_state(GUARDS_SHOP_WINDOW_OPEN);
}

void TShopEquipmentGearSequence::open_sell_window() {
    TShopEquipmentSellWindow *o = new TShopEquipmentSellWindow(tl_05, this, player, SHOP_TEXT_GUARDS_SHOP);
    o->on_close = enter_quest_list;
    o->on_empty = open_gear_shop;
    reset_controller_input_state();
    set_state(GUARDS_SHOP_WINDOW_OPEN);
}

void TShopEquipmentGearSequence::try_close() {
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        close_if_single_screen();
        TShopSequence::close_window();
        queue_destruction();
    }
}

void TShopEquipmentGearSequence::handle_confirm() {
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        display_shop_message(shop_gear_pending_message, 1);
        set_state(shop_gear_pending_state);
    }
}

void TShopEquipmentGearSequence::enter_quest_list(TShopWindowBase *sequence) {
    if (sequence != NULL) {
        sequence->display_shop_message(SHOP_TEXT_ANY_OTHER_HELP, 1);
        sequence->set_state(GUARDS_SHOP_BUY_SELL_CHOICE);
    }
}

void TShopEquipmentGearSequence::open_gear_shop(TShopWindowBase *sequence) {
    if (sequence != NULL) {
        sequence->display_shop_message(SHOP_TEXT_NO_ITEMS_TO_SELL, 1);
        sequence->set_state(GUARDS_SHOP_MESSAGE_ACK);
        shop_gear_pending_message = SHOP_TEXT_ANY_OTHER_HELP;
        shop_gear_pending_state = GUARDS_SHOP_BUY_SELL_CHOICE;
    }
}

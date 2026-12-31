#ifndef PSO_UI_CITY_TCHECKROOMSEQUENCE_H
#define PSO_UI_CITY_TCHECKROOMSEQUENCE_H

#include <stddef.h>
#include "types.h"
#include "pso/ui/city/TShopSequence.h"
#include "pso/item/TItemData.h"
#include "pso/ui/city/BankItemRecord.h"

class TWindowBase;
struct TWindowInputNumber;
struct TWindowDeposit;
struct TWindowMenu;

// TCheckRoomSequence::state, named after the handlers of update_state's table. 8 has no handler; 14 and 15 are
// no-ops nothing sets.
enum check_room_state_id {
    CHECK_ROOM_RESTORE_PLAYER_STATE = 0,
    CHECK_ROOM_OPEN_BANK = 1,
    CHECK_ROOM_ROOT_CHOICE = 2,
    CHECK_ROOM_DEPOSIT_CHOICE = 3,
    CHECK_ROOM_OPEN_DEPOSIT_ITEM_WINDOW = 4,
    CHECK_ROOM_ACCEPT_MESETA_DEPOSIT = 5,
    CHECK_ROOM_BEGIN_MESETA_DEPOSIT = 6,
    CHECK_ROOM_BEGIN_MESETA_WITHDRAWAL = 7,
    CHECK_ROOM_OPEN_GET_ITEM_WINDOW = 9,
    CHECK_ROOM_WITHDRAW_CHOICE = 10,
    CHECK_ROOM_CLOSE_UNUSED = 11, // close_window, like CHECK_ROOM_CLOSE
    CHECK_ROOM_ACCEPT_MESETA_WITHDRAWAL = 12,
    CHECK_ROOM_CLOSE = 13,
    CHECK_ROOM_ERROR_ACK = 16,
    CHECK_ROOM_ITEM_WINDOW_OPEN = 17, // wait_for_item_window, a no-op: the item window's callbacks set the next state
    CHECK_ROOM_DELETE_CHOSEN = 18,    // handle_delete_chosen goes on to the delete window
    CHECK_ROOM_OPEN_DELETE_ITEM_WINDOW = 19,
    CHECK_ROOM_STATE_COUNT = 20,
};

// TCheckRoomSequence::menu_step: where a choice state is with its menu.
enum check_room_menu_step_id {
    CHECK_ROOM_MENU_STEP_BUILD = 0, // builds the choice menu
    CHECK_ROOM_MENU_STEP_WAIT = 1,  // waits on it
};

struct TCheckRoomSequence : public TShopSequence {
    static TCheckRoomSequence *active_instance;
    static check_room_state_id error_return_state;
    static s32 error_return_text_id;
    static u32 slot_active_flags[4];
    TCheckRoomSequence(TObject *parent, TObjPlayer *player);
    virtual ~TCheckRoomSequence();
    virtual void update_state();
    virtual void hold_player_for_service();
    virtual void close_window();

    static int get_room_data(int slot);
    static int get_room_table_entry(int slot);
    static TShopSequence *create(TObjPlayer *player);
    static void reset_slot_state();
    static void reset_slots();
    // States of the update_state table, in table order.
    void open_bank();
    void handle_root_choice();
    void handle_deposit_choice();
    void open_deposit_item_window();
    void accept_meseta_deposit();
    void begin_meseta_deposit();
    void begin_meseta_withdrawal();
    void open_get_item_window();
    void handle_withdraw_choice();
    void accept_meseta_withdrawal();
    void noop_state_14();
    void noop_state_15();
    void handle_error_ack();
    void wait_for_item_window();
    void handle_delete_chosen();
    void open_delete_item_window();
    void close_extra_window();
    // Whether the bank menu offers deposits: always outside split screen.
    static s32 check_room_ready();
    // Callbacks the item windows run with this sequence when they close.
    static void finish_room_check(TShopWindowBase *sequence);
    static void init_check_params(TShopWindowBase *sequence);
    static void init_check(TShopWindowBase *sequence);
    static void notify_quest_list_vm(TShopWindowBase *sequence);
    // Allocate and free the bank records: four slots in split screen, else one.
    static void alloc_item_buffers();
    static void free_bank_item_records();
    static void init_item_entry(BankItemRecord *record);
    static void copy_data(BankItemRecord *record, TItemData *item);
    // Fills an empty bank row with one of the item.
    static void copy_item_to_bank_entry(BankItemRecord *entry, TItemData *item);
    // The bank keeps 200 item records per player slot.
    static void compact_items(int slot);
    static void remove_bank_item_amount(int index, int amount, int slot);
    static s32 copy_item_record(int index, TItemData *data, int slot);

    check_room_menu_step_id menu_step; // 0x2C
    void *scratch_buffer;              // 0x30: freed with safe_free
    TWindowInputNumber *number_input;  // 0x34: the meseta amount input
    TWindowBase *meseta_window;        // 0x38: create_meseta_window
    TWindowMenu *choice_menu;          // 0x3C: the room menu
    TWindowDeposit *deposit_window;    // 0x40: created by open_bank
    TWindowBase *extra_window;         // 0x44: closed by the dtor, never opened
    TObject *counter_camera;           // 0x48: set_service_counter_camera
};

s32 bank_has_free_row(s32 slot);
// The bank of each player slot: its item records, how many are used, and its meseta.
extern BankItemRecord *bank_item_records_by_slot[4];
extern s32 bank_item_count_by_slot[4];
extern s32 bank_meseta_by_slot[4];
void sort_bank_items(s32 slot);
s32 get_bank_deposit_capacity_for_item(TItemData *item, s32 slot);
s32 copy_bank_item_with_stack_limit(s32 index, TItemData *data, s32 *count, s32 slot);
s32 store_item_in_bank(TItemData *item, s32 amount, s32 slot);
void copy_bank_to_card_window(s32 slot);
s32 delete_bank_item(const TItemData *item, s32 slot);

LAYOUT_ASSERT(BankItemRecord_size, sizeof(BankItemRecord) == 0x18);
LAYOUT_ASSERT(TCheckRoomSequence_size, sizeof(TCheckRoomSequence) == 0x4C);
LAYOUT_ASSERT(TCheckRoomSequence_choice_menu_offset, offsetof(TCheckRoomSequence, choice_menu) == 0x3C);
#endif

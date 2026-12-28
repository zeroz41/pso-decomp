#ifndef PSO_NETWORK_TRADESESSION_H
#define PSO_NETWORK_TRADESESSION_H
#include "types.h"
#include "pso/network/TradeItemEntry.h"

struct game_subcommand;
struct G_ModifyTradeProposal_6xA6;
struct TTradeList;
struct TWindowSubTrade;
struct TWindowSubTradeMain;
class TWindowSubTradeMessage;

// [0] is the local player's side, [1] the trade partner's.
extern TradeSide trade_window_state[2];
// The trade session state (.sbss), defined in TradeItemList.cpp.
extern u16 trade_protocol_flags;
extern s8 trade_partner_client_id;

inline unsigned char get_trade_mode() {
    return trade_partner_client_id;
}

extern u8 trade_proposal_state;
extern s32 trade_proposal_delay;
extern TWindowSubTradeMain *trade_main_window;

// G_ModifyTradeProposal_6xA6::what, the proposal type. Named after the columns of
// trade_proposal_state_handlers and the senders: 0 asks to trade (send_6xA6_modify_trade_proposal),
// 1/2 come from TWindowSubTradeMain::draw_request/draw_offer, 6 from send_trade_busy_reply and 7 from
// cancel_trade_for_member_out_of_range.
enum trade_proposal_what {
    TRADE_PROPOSAL_REQUEST = 0,
    TRADE_PROPOSAL_ITEM_MOVE = 1,
    TRADE_PROPOSAL_ITEM_AMOUNT = 2,
    TRADE_PROPOSAL_OFFER_CONFIRMATION = 3,
    TRADE_PROPOSAL_FINAL_CONFIRMATION = 4,
    TRADE_PROPOSAL_CANCEL = 5,
    TRADE_PROPOSAL_BUSY = 6,
    TRADE_PROPOSAL_OUT_OF_RANGE = 7,
    TRADE_PROPOSAL_WHAT_COUNT = 8,
};

// G_ModifyTradeProposal_6xA6::result, what the sender did with the proposal type. Named after the senders:
// 0 goes out with every new request, item change and confirmation, 2 / 3 answer a trade request
// (send_trade_proposal_modify accepts, TWindowTradeRequest::reset_trade turns it down: text "has turned down the
// trade proposal") and 4 takes a confirmation back or cancels the trade (update_trade_proposal_state, cancel_trade).
// Nothing sends 1.
enum trade_proposal_result {
    TRADE_PROPOSAL_RESULT_PROPOSED = 0,
    TRADE_PROPOSAL_RESULT_ACCEPTED = 2,
    TRADE_PROPOSAL_RESULT_DECLINED = 3,
    TRADE_PROPOSAL_RESULT_WITHDRAWN = 4,
};

// trade_protocol_flags. The low four bits are the trade range bits, one per client id. The rest follow the
// trade window: the local player asks for a confirmation (set_local_trade_offer_confirmation,
// set_local_trade_final_confirmation), update_trade_proposal_state sends it 30 frames later, and the partner's
// confirmations arrive in handle_trade_offer_confirmation / handle_trade_final_confirmation.
enum trade_protocol_flag {
    TRADE_PROTOCOL_FLAG_LOCAL_OFFER_CONFIRM_REQUESTED = 0x10,
    TRADE_PROTOCOL_FLAG_LOCAL_OFFER_CONFIRMED = 0x20,
    TRADE_PROTOCOL_FLAG_PARTNER_OFFER_CONFIRMED = 0x40,
    TRADE_PROTOCOL_FLAG_LOCAL_FINAL_CONFIRM_REQUESTED = 0x80,
    TRADE_PROTOCOL_FLAG_LOCAL_FINAL_CONFIRMED = 0x100,
    TRADE_PROTOCOL_FLAG_PARTNER_FINAL_CONFIRMED = 0x200,
    // The trade list went to the server (send_trade_list); cancel_trade_list_send cancels it, clears the bit.
    TRADE_PROTOCOL_FLAG_LIST_SENT = 0x400,
    TRADE_PROTOCOL_FLAG_SESSION_MASK = 0x7F0,
};

// trade_proposal_state, the row of trade_proposal_state_handlers. Named after the code that enters each state:
// send_6xA6_modify_trade_proposal (request sent), handle_incoming_trade_request (request received), the accepted
// request (handle_trade_request_reply, send_trade_proposal_modify), update_trade_proposal_state (the local offer and
// final confirmations), update_trade_list_send (both sides confirmed: send the list), apply_trade_items (own items
// taken out, send_trade_ready) and handle_trade_received_items.
enum trade_proposal_state_id {
    TRADE_PROPOSAL_STATE_NONE = 0,
    TRADE_PROPOSAL_STATE_REQUEST_SENT = 1,
    TRADE_PROPOSAL_STATE_REQUEST_RECEIVED = 2,
    TRADE_PROPOSAL_STATE_EDITING_OFFER = 3,
    TRADE_PROPOSAL_STATE_OFFER_CONFIRMED = 4,
    TRADE_PROPOSAL_STATE_FINAL_CONFIRMED = 5,
    TRADE_PROPOSAL_STATE_SEND_LIST = 6,
    TRADE_PROPOSAL_STATE_LIST_SENT = 7,
    TRADE_PROPOSAL_STATE_ITEMS_GIVEN = 8,
    TRADE_PROPOSAL_STATE_ITEMS_RECEIVED = 9,
    TRADE_PROPOSAL_STATE_COUNT = 10,
};

// The flags of the D4 trade result command (handle_trade_result): texts "Fail to exchange item(s)." and
// "Item(s) exchanged.".
enum trade_result_id {
    TRADE_RESULT_FAILED = 0,
    TRADE_RESULT_EXCHANGED = 1,
};

// Handlers of a 6xA6 trade proposal, by trade state and proposal type (what).
typedef void (*TradeProposalHandler)(G_ModifyTradeProposal_6xA6 *proposal);
extern "C" TradeProposalHandler trade_proposal_state_handlers[TRADE_PROPOSAL_STATE_COUNT][TRADE_PROPOSAL_WHAT_COUNT];

TradeItemList *get_trade_list_items(void);
TradeItemList *get_trade_offer_items(void);
TradeItemList *get_trade_window_state(void);

// The open trade windows register here; each call returns 1 when it changed the slot.
s32 clear_trade_message_controller_if_owner(TWindowSubTradeMessage *window);
s32 set_trade_message_controller(TWindowSubTradeMessage *window);
s32 release_trade_main_window(TWindowSubTradeMain *window);
s32 claim_trade_main_window(TWindowSubTradeMain *window);
s32 release_trade_sub_window(TWindowSubTrade *window);
s32 claim_trade_sub_window(TWindowSubTrade *window);

void cancel_trade_for_member_out_of_range(s32 client_id);
const char *format_trade_out_of_range_message(s32 client_id);
void handle_6xA6_modify_trade_proposal(game_subcommand *subcommand);
void handle_6xA7(game_subcommand *subcommand);
void handle_incoming_trade_request(G_ModifyTradeProposal_6xA6 *proposal);
void handle_trade_final_confirmation(G_ModifyTradeProposal_6xA6 *proposal);
void handle_trade_item_amount(G_ModifyTradeProposal_6xA6 *proposal);
void handle_trade_item_move(G_ModifyTradeProposal_6xA6 *proposal);
void handle_received_request_out_of_range(G_ModifyTradeProposal_6xA6 *proposal);
void handle_received_request_cancel(G_ModifyTradeProposal_6xA6 *proposal);
void handle_trade_offer_confirmation(G_ModifyTradeProposal_6xA6 *proposal);
void handle_trade_partner_cancel(G_ModifyTradeProposal_6xA6 *proposal);
void handle_trade_request_reply(G_ModifyTradeProposal_6xA6 *proposal);
void handle_trade_state_cancel(G_ModifyTradeProposal_6xA6 *proposal);
void ignore_trade_proposal_event(G_ModifyTradeProposal_6xA6 *proposal);
void reset_trade_session(void);
// Resets the trade state and shows message in the trade message window.
void reset_trade_session(const char *message);
void send_trade_busy_reply(s32 client_id);
void handle_trade_partner_busy(G_ModifyTradeProposal_6xA6 *proposal);

const char *build_trade_partner_status_text(void);
void send_6xA6_modify_trade_proposal(s32 client_id);

void snapshot_trade_inventories(void);
// Buys the partner's traded items (the D3 list) once the own items are given (TRADE_PROPOSAL_STATE_ITEMS_GIVEN).
void handle_trade_received_items(TTradeList *trade_list);
s32 are_both_trade_offers_confirmed(void);
void clear_local_trade_final_confirmation(void);
void clear_local_trade_offer_confirmation(void);
s32 is_local_trade_offer_confirmation_requested(void);
void set_local_trade_final_confirmation(void);
void set_local_trade_offer_confirmation(void);

// One bit per client id: set while that player stands in the trade range.
s32 is_trade_range_bit_set(s32 client_id);
void clear_trade_range_bit(s32 client_id);
void set_trade_range_bit(s32 client_id);

// Per-frame steps of the trade session update_trade_session runs.
void update_trade_list_send();
void check_partner_trade_range();
void check_local_trade_range();
void update_trade_proposal_state();

// Trade window steps the lobby and the trade windows run.
void apply_trade_items(u8 state);
void cancel_trade();
void close_trade_request();
void reset_trade_state();
void check_flags_and_proceed();
void handle_trade_result(s32 result);
const char *get_trade_offer_error();
void send_trade_proposal_modify();
const char *get_offer_check_message(s32 client_id, s32 result, s32 item_id);

void cancel_trade_list_send();

void send_modify_trade_proposal(s8 what, s32 item_id, s32 amount);

void send_trade_proposal_result(s8 what, s8 result);

#endif

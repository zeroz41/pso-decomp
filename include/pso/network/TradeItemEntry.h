#ifndef PSO_NETWORK_TRADEITEMENTRY_H
#define PSO_NETWORK_TRADEITEMENTRY_H
#include "types.h"

// One slot of a trade offer: an inventory item id (0xFFFFFF01 for meseta) and how many.
struct TradeItemEntry {
    u32 id;
    s32 count;

    void copy_from(TradeItemEntry *src);
};

// What TradeItemList::add_trade_item and check_trade_offer_inventory find when one side's offer is added to the other
// side's inventory snapshot. get_offer_check_message has the text of each: "has too much Meseta", "...'s number is too
// large", "has a full inventory" and "Item exchange has not been selected".
enum trade_offer_check {
    TRADE_OFFER_CHECK_OK = 0,
    TRADE_OFFER_CHECK_TOO_MUCH_MESETA = 1,
    TRADE_OFFER_CHECK_STACK_TOO_LARGE = 2,
    TRADE_OFFER_CHECK_INVENTORY_FULL = 3,
    TRADE_OFFER_CHECK_NOTHING_OFFERED = 4,
};

// Thirty item slots and the meseta slot (entries[30]).
struct TradeItemList {
    TradeItemEntry entries[31];

    void clear_stale_entries();
    trade_offer_check add_trade_item(u32 id, s32 count);
    s32 get_item_count(u32 id);
    void remove_trade_entry(u32 id);
    TradeItemEntry *get_meseta_entry();
    TradeItemEntry *find_free_trade_slot();
    TradeItemEntry *find_trade_entry(u32 id);
    void clear();
};

// One trade participant: lists[0] is what they offer, lists[1] their inventory snapshot.
struct TradeSide {
    TradeItemList lists[2];

    void transfer_trade_item_amount(u32 id, s32 count);
    void move_trade_item_amount(u32 id, s32 count);
    void set_inventory_meseta(s32 meseta);
    void clear();
};

s32 check_trade_offer_inventory(TradeSide *side, s32 *failed_id); // trade_offer_check
void snapshot_player_trade_inventory(TradeSide *side, s32 client);

#endif

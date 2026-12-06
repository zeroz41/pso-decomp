#ifndef PSO_UI_WINDOW_TWINDOWGETCOMCARD_H
#define PSO_UI_WINDOW_TWINDOWGETCOMCARD_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"
#include "pso/player/GuildCardEntry.h"

struct TWindowMenu;
struct TWindowMessage;

// TWindowGetComCard::state, named after what run_task does in each.
enum TWindowGetComCard_state {
    GET_COM_CARD_STATE_START = 0,
    GET_COM_CARD_STATE_REVEAL_MESSAGE = 1,
    GET_COM_CARD_STATE_OPEN_CONFIRMATION = 2,
    GET_COM_CARD_STATE_CONFIRMATION = 3,
    GET_COM_CARD_STATE_LOAD_CARD = 4,      // waits for the card load sequence, then start_player_data_load
    GET_COM_CARD_STATE_INVENTORY_FULL = 5, // "your inventory was full" shown until timer runs out
    GET_COM_CARD_STATE_DONE = 6,
};

struct TWindowGetComCard : public TObject {
    static GuildCardEntry received_guild_card_tags[4];
    explicit TWindowGetComCard(TObject *parent);
    virtual ~TWindowGetComCard();
    virtual void run_task();
    TWindowMessage *message;
    TWindowMenu *confirmation;
    s32 state;
    s32 timer;
    virtual void render();

    static const char *class_name;
    static NJS_POINT2 window_rect; // where run_task opens the yes/no confirmation
};

LAYOUT_ASSERT(TWindowGetComCard_size, sizeof(TWindowGetComCard) == 0x2C);

// --- C functions defined in TWindowGetComCard.cpp ---
// --- end of C functions

void remove_guild_card_entry(s32 index, GuildCardEntry *entries, s32 count);

#endif

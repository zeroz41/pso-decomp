#ifndef PSO_UI_WINDOW_TWINDOWGETCOMCARD_H
#define PSO_UI_WINDOW_TWINDOWGETCOMCARD_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"
#include "pso/player/GuildCardEntry.h"

struct TWindowMenu;
struct TWindowMessage;

struct TWindowGetComCard : public TObject {
    // state, named after what run_task does in each.
    enum state_id {
        STATE_START = 0,
        STATE_REVEAL_MESSAGE = 1,
        STATE_OPEN_CONFIRMATION = 2,
        STATE_CONFIRMATION = 3,
        STATE_LOAD_CARD = 4,      // waits for the card load sequence, then start_player_data_load
        STATE_INVENTORY_FULL = 5, // "your inventory was full" shown until timer runs out
        STATE_DONE = 6,
    };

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

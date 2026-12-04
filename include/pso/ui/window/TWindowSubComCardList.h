#ifndef PSO_UI_WINDOW_TWINDOWSUBCOMCARDLIST_H
#define PSO_UI_WINDOW_TWINDOWSUBCOMCARDLIST_H

#include "types.h"
struct NJS_POINT2;
struct GuildCardEntry;
struct GuildCardSlot;
#include "pso/ui/window/TWindowMenu.h"

struct PageIndicator;

struct WindowDrawContext;

struct TWindowSubComCardList : public TWindowMenu {
    TWindowSubComCardList(const NJS_POINT2 *position);
    TWindowSubComCardList(const NJS_POINT2 *position, GuildCardEntry *cards, s32 card_count, s32 empty_message);
    virtual ~TWindowSubComCardList();
    static const char *class_name;
    void refresh_page();
    void draw_card_list_selection(WindowDrawContext *);

    virtual void render();
    PageIndicator *storage;
    GuildCardEntry *cards;
    GuildCardSlot *card_slots;
    u32 card_count;
    u8 empty_message;
    virtual void run_task();
    u8 pad_9D[0x3];
};

LAYOUT_ASSERT(TWindowSubComCardList_size, sizeof(TWindowSubComCardList) == 0xA0);
#endif

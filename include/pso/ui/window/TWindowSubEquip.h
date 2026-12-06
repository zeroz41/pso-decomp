#ifndef PSO_UI_WINDOW_TWINDOWSUBEQUIP_H
#define PSO_UI_WINDOW_TWINDOWSUBEQUIP_H

#include "types.h"
#include "pso/system/task/TObject.h"

struct TWindowHelpItem;
struct TWindowMainMenu;
class TWindowMenuIconLine;

// The states of run_task.
enum TWindowSubEquip_state {
    SUB_EQUIP_STATE_INIT = 0,
    SUB_EQUIP_STATE_OPEN_EQUIP_LIST = 1,
    SUB_EQUIP_STATE_EQUIP_LIST = 2,
    SUB_EQUIP_STATE_OPEN_EQUIP_KIND_LIST = 3,
    SUB_EQUIP_STATE_EQUIP_KIND_LIST = 4,
    SUB_EQUIP_STATE_APPLY_SLOT_SELECTION = 5,
    SUB_EQUIP_STATE_CLOSED = 6,
};

struct TWindowSubEquip : public TObject {
    TWindowSubEquip(TWindowMainMenu *parent, s32 client);
    virtual ~TWindowSubEquip();
    static const char *class_name;
    u8 state;
    u8 _pad1D[0x3];
    u32 shown_item_id;      // item id the help window shows for the equipment list cursor
    u32 shown_kind_item_id; // same for the equipment kind list cursor
    u32 client_id;
    TWindowMainMenu *parent;
    TWindowHelpItem *window_help_item;
    TWindowMenuIconLine *equip_list;
    TWindowMenuIconLine *equip_kind_list;
    void update_displayed_item();
    void update();
    TWindowMenuIconLine *open_equip_kind_list(u32 slot);
    virtual void render();
    virtual void run_task();
    void apply_slot_selection();
};

LAYOUT_ASSERT(TWindowSubEquip_size, sizeof(TWindowSubEquip) == 0x3C);
#endif

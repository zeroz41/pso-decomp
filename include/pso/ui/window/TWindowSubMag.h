#ifndef PSO_UI_WINDOW_TWINDOWSUBMAG_H
#define PSO_UI_WINDOW_TWINDOWSUBMAG_H

#include "types.h"
#include "pso/system/task/TObject.h"

struct TObjPlayer;
struct TWindowMainMenu;
struct TWindowMessage;
class TWindowMenuIconLine;
struct TWindowMenu;
struct TWindowSubEquipKind;
struct TWindowLoadItemTexture;
struct TWindowHelpItem;
struct TWindowSubMagPhoton;
struct TItemData;

// The entries of the mag action menu.
enum mag_menu_action {
    MAG_MENU_ACTION_PHOTON_BLAST = 0,
    MAG_MENU_ACTION_GIVE_ITEMS = 1,
};

// The states of run_task.
enum TWindowSubMag_state {
    SUB_MAG_STATE_INIT = 0,
    SUB_MAG_STATE_OPEN_MAG_LIST = 1,
    SUB_MAG_STATE_MAG_LIST = 2,
    SUB_MAG_STATE_OPEN_ACTION_MENU = 3,
    SUB_MAG_STATE_ACTION_MENU = 4,
    SUB_MAG_STATE_OPEN_FEED_LIST = 5,
    SUB_MAG_STATE_FEED_LIST = 6,
    SUB_MAG_STATE_FEED_MAG = 7,
    SUB_MAG_STATE_UPDATE_STATUS_GAUGES = 8,
    SUB_MAG_STATE_WAIT_STATUS_ENTRIES = 9,
    SUB_MAG_STATE_ADVANCE_MAG_LEVELS = 10,
    SUB_MAG_STATE_MAG_LEVEL_UP = 11,
    SUB_MAG_STATE_CHECK_LEARNED_BLAST = 12,
    SUB_MAG_STATE_LEARNED_BLAST_TOAST = 13,
    SUB_MAG_STATE_OPEN_PHOTON_BLAST = 14,
    SUB_MAG_STATE_PHOTON_BLAST = 15,
    SUB_MAG_STATE_WAIT_FOR_ACTION_UNUSED = 16,
    SUB_MAG_STATE_CLOSED = 17,
};

struct TWindowSubMag : public TObject {
    TWindowSubMag(TWindowMainMenu *parent, s32 client);
    virtual ~TWindowSubMag();
    virtual void run_task();
    virtual void render();
    u8 state;
    s8 help_blast; // photon blast whose help text is shown, -1 for none
    s8 slots;
    u8 pad_1f[0x1];
    s16 timer;
    u8 pad_22[0x2];
    u32 displayed_item;
    s32 client_id;
    TItemData *mag;
    TWindowMainMenu *parent;
    TWindowMenuIconLine *list;
    TWindowMenuIconLine *list2;
    TWindowMenu *card;
    TWindowHelpItem *help;
    TWindowLoadItemTexture *slotwin;
    TWindowSubMagPhoton *photon;
    TWindowMessage *message;

    static const char *class_name;
    void update_mag_help();
    void update_displayed_item();
    s32 count_slots();
    void set_mag_mode(mag_menu_action mag_mode);
    TWindowMessage *create_learned_blast_toast();
    TWindowMessage *create();
    void *create_action_menu(s32 id);
    TWindowSubEquipKind *create_list();
    TWindowSubEquipKind *setup_list();
    static void feed_mag(TObjPlayer *player, s32 mag_id, s32 fed_item_id);
};

LAYOUT_ASSERT(TWindowSubMag_size, sizeof(TWindowSubMag) == 0x50);
#endif

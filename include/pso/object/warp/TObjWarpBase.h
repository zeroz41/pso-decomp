#ifndef PSO_OBJECT_WARP_TOBJWARPBASE_H
#define PSO_OBJECT_WARP_TOBJWARPBASE_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

struct WarpPartyCheck;
struct TObjPlayer;
struct TWindowMenu;
class TTelepipeSelectField;

struct TObjWarpBase : public TObjCollidable {
    static const char *class_name;
    TObjWarpBase(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjWarpBase();
    virtual void close_menu();
    virtual void open_confirm_window(s32) = 0;
    virtual s32 is_warp_enabled();
    virtual s32 is_choice_confirmed();
    // Nonzero once the user confirmed (handle_area_selection tests the result per player).
    virtual s32 is_choice_confirmed_by(s32);
    static void free_globals();
    f32 warp_range;                       // how close a player must come (the range find_warp_player_in_range tests)
    TWindowMenu *menu_window;             // the menu window open for the user; close_menu closes it
    TTelepipeSelectField *field_collider; // the selectable field the constructor news
    u16 user_client_id;                   // client id of the player using the warp, NO_ENTITY_ID for none
    u8 pad_ba[2];
};

LAYOUT_ASSERT(TObjWarpBase_size, sizeof(TObjWarpBase) == 0xBC);

TObjPlayer *find_warp_player_in_range(TObjWarpBase *warp, u16 client_id, f32 range);

#endif

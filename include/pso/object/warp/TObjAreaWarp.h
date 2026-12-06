#ifndef PSO_OBJECT_WARP_TOBJAREAWARP_H
#define PSO_OBJECT_WARP_TOBJAREAWARP_H

#include "types.h"
#include "pso/object/warp/TObjWarpBase.h"

struct TObjAreaWarp : public TObjWarpBase {
    static const char *class_name;
    TObjAreaWarp(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjAreaWarp();
    void handle_area_selection();
    virtual void confirm_area_transfer(TObjPlayer *player); // player: who confirmed (find_warp_player_in_range)
    virtual void debug_print_area_num();
    virtual void open_confirm_window(s32 client_id);
    virtual s32 is_warp_enabled();
    s32 dest_floor;              // set data value, or the current floor + 1 while warp_dest_floor_overridden is set
    WarpPartyCheck *party_check; // split screen only: created by derived constructors, deleted by ~TObjAreaWarp
};

LAYOUT_ASSERT(TObjAreaWarp_size, sizeof(TObjAreaWarp) == 0xC4);

TObjPlayer *find_local_city_warp_player(TObjAreaWarp *warp, f32 range);

#endif

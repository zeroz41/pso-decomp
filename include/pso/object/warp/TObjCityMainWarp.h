#ifndef PSO_OBJECT_WARP_TOBJCITYMAINWARP_H
#define PSO_OBJECT_WARP_TOBJCITYMAINWARP_H

#include "types.h"
#include "pso/object/warp/TObjAreaWarp.h"
#include "pso/object/city/TObjCityCommon.h"

// The destination sets of the city main warp (TObjCityMainWarp::select_type), as debug_print_area_num prints them.
enum city_main_warp_select_type {
    CITY_MAIN_WARP_SELECT_NORMAL = 0,      // "SELECT TYPE NORMAL"
    CITY_MAIN_WARP_SELECT_VR = 1,          // "SELECT TYPE VR"
    CITY_MAIN_WARP_SELECT_CTRL_CENTER = 2, // "SELECT TYPE CTRL CENTER"
    CITY_MAIN_WARP_SELECT_TYPE_COUNT = 3,
};

// Entries of the city main warp menu: bit N of city_main_warp_enabled_destinations and
// city_main_warp_visible_destination_mask is floor N + 1 of the current episode (get_floor_warp_bit).
enum city_main_warp_entry {
    // Episode 1
    CITY_MAIN_WARP_ENTRY_FOREST1 = 0,
    CITY_MAIN_WARP_ENTRY_CAVE1 = 2,
    CITY_MAIN_WARP_ENTRY_MINE1 = 5,
    CITY_MAIN_WARP_ENTRY_RUINS1 = 7,
    CITY_MAIN_WARP_ENTRY_DRAGON = 10, // the first boss arena
    // Episode 2
    CITY_MAIN_WARP_ENTRY_VR_TEMPLE_ALPHA = 0,
    CITY_MAIN_WARP_ENTRY_VR_SPACESHIP_ALPHA = 2,
    CITY_MAIN_WARP_ENTRY_CENTRAL_CONTROL_AREA = 4,
    CITY_MAIN_WARP_ENTRY_SEABED_UPPER = 9,
    CITY_MAIN_WARP_ENTRY_GAL_GRYPHON = 11, // the first boss arena
    CITY_MAIN_WARP_ENTRY_SEASIDE_NIGHT = 15,
    CITY_MAIN_WARP_ENTRY_COUNT = 17,
};

struct TObjCityMainWarp : public TObjAreaWarp, public TObjCityCommon {
    static void unload();
    static const char *class_name;
    TObjCityMainWarp(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjCityMainWarp();
    virtual void close_menu();
    virtual void open_confirm_window(s32 client_id);
    virtual s32 is_warp_enabled();
    virtual s32 is_choice_confirmed();
    virtual s32 is_choice_confirmed_by(s32);
    virtual void debug_print_area_num();
    void run_task();
    static void update_unlock_flags();
    static void set_active_bit(s32 floor);
    static void reset();
    void render();
    static TObjBase *create(ObjectSetData *set_data);
    static void clear_active_bit(s32 floor);
    static void update_warp_flags_from_story();
    static void init_visible_mask();
    static s32 get_floor_warp_bit(s32 floor);
    f32 frame;
    // Destination index of each menu entry, built by open_confirm_window from the visible
    // destination mask and read back by is_choice_confirmed (inferred). Episode 1 and episode 2 menus
    // keep their own list.
    s32 episode1_menu_destinations[17];
    s32 episode2_menu_destinations[17];
    // set_params[1], a city_main_warp_select_type.
    s32 select_type;
};

LAYOUT_ASSERT(TObjCityMainWarp_size, sizeof(TObjCityMainWarp) == 0x154);

// The floor the city main warp sends the player to (TObjDoor::set_main_warp_id).
extern s32 city_main_warp_destination_id;

// The challenge-mode area title the warp windows show.
char *get_area_title();
void update_main_warp_visible_mask(s32 select_type);
// Nonzero when an online game has lost its connection to the lobby.
s32 is_online_connection_lost();
#endif

#ifndef PSO_OBJECT_WARP_TOBJCITYMAINWARPCHALLENGE_H
#define PSO_OBJECT_WARP_TOBJCITYMAINWARPCHALLENGE_H

#include "types.h"
#include "pso/object/warp/TObjAreaWarp.h"
#include "pso/object/city/TObjCityCommon.h"

struct NJS_MOTION;
struct NJS_OBJECT;
class TWindowCheckBox;
struct TWindowMessageYesNo;

struct TObjCityMainWarpChallenge : public TObjAreaWarp, public TObjCityCommon {
    static const char *class_name;
    TObjCityMainWarpChallenge(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjCityMainWarpChallenge();
    void update_warp_dialogs();
    void close_windows();
    virtual void debug_print_area_num();
    void count_players_in_warp_radius();
    void update_challenge_state();
    void update_warp_sequence();
    void trigger_warp_effect(s32);
    void send_6x6A_set_boss_warp_state(u16);
    void release_warp_effect(s32 client); // undoes trigger_warp_effect's hold on the player
    // BOSS_WARP_STATE_WAIT_FLOOR_SWITCH: waits for the key_id floor switch.
    void update_floor_switch_state();
    // BOSS_WARP_STATE_BATTLE_IN_NEXT_AREA: the menu window while a player stands on the warp.
    void update_warp_window();
    // BOSS_WARP_STATE_AREA_TRANSFER: sends the local player on to city_main_warp_destination_id.
    void update_area_transfer();
    s32 are_all_players_in_range();
    f32 frame; // motion frame: run_task steps it by 4 and wraps at the motion's frame count
    u8 pad_c8[0x8];
    NJS_OBJECT *model;  // city common model 0 (draw_ginja_model_with_motion)
    NJS_MOTION *motion; // city common motion 5
    u8 _padD8[0x4];
    s16 next_state;
    s16 state;
    s16 state_step;  // step inside state: boss_warp_step (LEAVE, ENTER, RUN) or the state's own boss_warp_*_step
    s16 state_flags; // boss_warp_flag bits
    char player_names[4][24];
    s32 player_in_range[4];
    s32 player_count;
    s32 players_in_range;
    s32 player_on_dest_floor;
    s32 warp_countdown; // 300 when the warp sequence starts; at 0 it warps without waiting for every player
    TWindowCheckBox *player_list_window;
    TWindowMessageYesNo *yes_no_window;
    s32 key_id; // set_params[1] if 0..0xFF, else -1 ("<- KEY ID : %d")
    void update_state();
    void render();
    void run_task();
    s32 warp_triggered;    // 1 once trigger_warp_effect ran for the local player in this state
    s32 warp_effect_timer; // 300 when trigger_warp_effect starts the player's warp effect
    u8 pad_178[0x4];
    s32 state_timer; // 150 when update_area_transfer starts; at 0 it moves on without a player
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjCityMainWarpChallenge_size, sizeof(TObjCityMainWarpChallenge) == 0x180);
LAYOUT_ASSERT(TObjCityMainWarpChallenge_model_offset, offsetof(TObjCityMainWarpChallenge, model) == 0xD0);
LAYOUT_ASSERT(TObjCityMainWarpChallenge_warp_effect_timer,
              offsetof(TObjCityMainWarpChallenge, warp_effect_timer) == 0x174);

TObjPlayer *find_local_city_warp_player(TObjAreaWarp *warp, f32 range);

#endif

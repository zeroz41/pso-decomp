#ifndef PSO_OBJECT_TOBJCHALLENGE4PRETRY_H
#define PSO_OBJECT_TOBJCHALLENGE4PRETRY_H

#include "pso/system/task/TObject.h"
#include "types.h"

struct TWindowMessage;
struct TWindowSubComCardList;

// The steps run_task goes through after a 4-player challenge is lost (TObjChallenge4PRetry::state). Nothing
// sets MENU_CLOSED here: the menu has no B to close it.
enum TObjChallenge4PRetry_state {
    CHALLENGE4P_RETRY_STATE_START = 0,       // waits on Pioneer 2 until no player has actor flag 0x02000000
    CHALLENGE4P_RETRY_STATE_MENU_CLOSED = 1, // A opens the menu again
    CHALLENGE4P_RETRY_STATE_MENU = 2,        // the designated client picks the retry option
    CHALLENGE4P_RETRY_STATE_WAIT_CHOICE = 3, // waits for the retry option (get_challenge4p_retry_choice)
    CHALLENGE4P_RETRY_STATE_COUNTDOWN = 4,   // 30 frames, then start_challenge_countdown
};

class TObjChallenge4PRetry : public TObject {
public:
    TObjChallenge4PRetry_state state;
    s32 is_designated;  // is_designated_client(), refreshed every frame
    s32 selection_sent; // set once the retry choice went out
    s32 countdown;
    TWindowSubComCardList *menu;
    TWindowMessage *message;

public:
    TObjChallenge4PRetry(TObject *parent);
    virtual ~TObjChallenge4PRetry();
    void update_giveup();
    void update_challenge_4p_retry();
    void handle_retry_menu_select();
    void countdown_and_destroy();
    void open_giveup_window();
    void close_window();
    void open_message_window();
    void close_message_window();
    void send_giveup_to_all_players();
    void close_giveup_window();
    void play_all_players_effect();
    void play_effect_all_players();
    s32 is_designated_client();
    void giveup_window_handle_select();
    virtual void run_task();

public:
    static void *create(TObject *parent);
};

s32 init_jungle_area(void);

s32 initialize_boss_scene(void);

void start_challenge_countdown();
void update_floor_state_deferred();
void update_scene_alt();

s32 is_multi_ready();

#endif

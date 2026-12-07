#ifndef PSO_OBJECT_TOBJCHALLENGERETRY_H
#define PSO_OBJECT_TOBJCHALLENGERETRY_H

#include "pso/system/task/TObject.h"
#include "types.h"

struct TWindowMessage;
struct TWindowSubComCardList;
struct G_SelectChallengeModeFailureOption_6x97;
struct G_SetChallengeTime_6x95;
struct G_ShowChallengeTimeRecordsWindow_6x8A;

// The steps run_task goes through after a challenge is lost (TObjChallengeRetry::state).
enum TObjChallengeRetry_state {
    CHALLENGE_RETRY_STATE_START = 0,       // waits on Pioneer 2 until no player has actor flag 0x02000000
    CHALLENGE_RETRY_STATE_MENU_CLOSED = 1, // the designated client closed the menu: A opens it again
    CHALLENGE_RETRY_STATE_MENU = 2,        // the designated client picks the retry option
    CHALLENGE_RETRY_STATE_WAIT_CHOICE = 3, // waits for the failure option (get_challenge_failure_choice)
    CHALLENGE_RETRY_STATE_COUNTDOWN = 4,   // 30 frames, then confirm_challenge_retry
};

class TObjChallengeRetry : public TObject {
public:
    TObjChallengeRetry_state state;
    s32 is_designated;  // is_designated_client(), refreshed every frame
    s32 selection_sent; // set once the retry choice went out
    s32 countdown;
    TWindowSubComCardList *menu;
    TWindowMessage *message;

public:
    TObjChallengeRetry(TObject *parent);
    virtual ~TObjChallengeRetry();
    static TObjChallengeRetry *create(TObject *parent);
    void update_state_0();
    void handle_challenge_retry_confirm();
    void update_challenge_retry();
    void handle_loss_sequence();
    void update_destroy_countdown();
    void open_loss_menu();
    void close_window_2c();
    void open_message();
    void close_message();
    // Hides the local player's window slot, then play_player_default_effect.
    void show_ctrl_and_play_effect();
    // Disables the local client's main menu, then play_player_default_effect.
    void play_default_effect();
    // Puts the local player on hold (send_impose_hold) unless it already is.
    void play_player_default_effect();
    s32 is_designated_client();
    void send_45_and_close_windows();
    virtual void run_task();
};

s32 is_ready_to_draw();
void bswap_client_id_packet(G_SelectChallengeModeFailureOption_6x97 *packet);
void send_and_handle_60_wrapper(G_SelectChallengeModeFailureOption_6x97 *packet);

void build_6x8A_packet(G_ShowChallengeTimeRecordsWindow_6x8A *packet);
void build_6x95_packet(G_SetChallengeTime_6x95 *packet);
struct G_SetChallengeDeadFlag_6x9D;
void build_6x97_packet(G_SelectChallengeModeFailureOption_6x97 *packet);
void build_6x9D_packet(G_SetChallengeDeadFlag_6x9D *packet);
void send_challenge_dead_flag_packet(G_SetChallengeDeadFlag_6x9D *packet);

#endif

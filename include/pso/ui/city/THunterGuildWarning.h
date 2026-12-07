#ifndef PSO_UI_CITY_THUNTERGUILDWARNING_H
#define PSO_UI_CITY_THUNTERGUILDWARNING_H

#include "pso/system/task/TObject.h"
#include "types.h"

struct TObjPlayer;

struct TWindowMessage;
struct TShopSequence;
class TObjPlayer;

// THunterGuildWarning::mode: which message the split-screen warning shows, and to whom.
enum hunter_guild_warning_mode_id {
    HUNTER_GUILD_WARNING_MEMBERS_NOT_READY = 0, // the local player: "All of the members are not ready."
    HUNTER_GUILD_WARNING_SYSTEM_MENU_OPEN = 1,  // the local player: "Another player has the System Menu open."
    // The other players: "Leader is now selecting a Challenge Stage." / "... a Battle rule."; stays until
    // the counter closes it.
    HUNTER_GUILD_WARNING_LEADER_SELECTING = 2,
};

// THunterGuildWarning::get_party_not_ready_reason
enum party_not_ready_reason_id {
    PARTY_READY = 0,
    PARTY_NOT_READY_NO_PLAYER = 1,       // the asking player does not exist
    PARTY_NOT_READY_MEMBERS = 2,         // another player is too far away or not idle
    PARTY_NOT_READY_CONTROLS_LOCKED = 3, // another player's controls are locked
};

class THunterGuildWarning : public TObject {
public:
    static THunterGuildWarning *instance;
    THunterGuildWarning(TObject *object, hunter_guild_warning_mode_id initial_mode);
    virtual ~THunterGuildWarning();
    virtual void run_task();

public:
    static void queue_destruction();
    static void create_instance(hunter_guild_warning_mode_id mode);
    static s32 is_active();
    static party_not_ready_reason_id get_party_not_ready_reason(u16 client_id);
    void close_windows();
    void open_warning_windows(s32 unused);

    hunter_guild_warning_mode_id mode; // 0x1C
    s32 timer;                         // 0x20: frames left before the task destroys itself
    TWindowMessage *windows[4];        // 0x24: one message window per player
};

void update_hunter_guild_phase();

void clear_windows(THunterGuildWarning *warning);
void clear_guild_warning_on_guild_exit(void);
void clear_guild_warning_on_quest_exit(void);

s32 get_guild_quest_list_stage(void);
int is_in_hunter_guild(int client_id);

TShopSequence *create_lobby_object_05(TObjPlayer *player);
TShopSequence *handle_main_phase(TObjPlayer *player);
int get_selected_quest_id();
void update_guild_or_quest_phase();

#endif

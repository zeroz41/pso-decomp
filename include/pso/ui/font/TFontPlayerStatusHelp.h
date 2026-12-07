#ifndef PSO_UI_FONT_TFONTPLAYERSTATUSHELP_H
#define PSO_UI_FONT_TFONTPLAYERSTATUSHELP_H
#include "types.h"
#include "pso/ui/font/TFontSmallHelp.h"

// What build_status_text writes for a player (get_player_status_text_mode: bits 13-15 of the character save record's
// card window flags; advance_player_status_text_mode steps through them).
enum player_status_text_mode {
    PLAYER_STATUS_TEXT_NAME = 0,
    PLAYER_STATUS_TEXT_NAME_AND_LEVEL = 1,
    PLAYER_STATUS_TEXT_BATTLE_RECORD = 2,   // "W:" first places and "D:" disconnects
    PLAYER_STATUS_TEXT_CHALLENGE_TITLE = 3, // the challenge rank title, in its own colour
    PLAYER_STATUS_TEXT_NONE = 4,
    PLAYER_STATUS_TEXT_COUNT = 5,
};

class TFontPlayerStatusHelp : public TFontSmallHelp {
public:
    TFontPlayerStatusHelp(u32 id);
    virtual ~TFontPlayerStatusHelp();
    virtual void run_task();
    s32 status_text_mode;
};

LAYOUT_ASSERT(TFontPlayerStatusHelp_size, sizeof(TFontPlayerStatusHelp) == 0x64);

#endif

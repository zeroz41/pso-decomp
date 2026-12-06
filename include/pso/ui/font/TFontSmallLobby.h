#ifndef PSO_UI_FONT_TFONTSMALLLOBBY_H
#define PSO_UI_FONT_TFONTSMALLLOBBY_H

#include "types.h"

class TFontPlayerStatusHelp;

// Class name of the lobby player label TObject (TObjPlayer checks its lobby_label object by it).
extern const char *TFontSmallLobby_class_name;

struct TFontSmallLobby {
    static TFontPlayerStatusHelp *create(s32 id);
    static s32 is_current_area_lobby();
};

void advance_player_status_text_mode(s32 local_client_id);

#endif

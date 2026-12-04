#include "pso/ui/frontend/TAdSelectCurGC.h"
#include "types.h"
#include "pso/quest/challenge/TChallenge4P.h"
#include "pso/ui/frontend/MultiSelRuleReset.h"
#include "pso/network/TPlyJoinLobbyEntry.h"
#include "pso/network/TLobby.h"

void reset_multi_sel_rule(void) {
    clear_challenge_and_split_screen_flags();
    TLobby::set_player_count(0);
}

void TAdSelectCurGC::set_selection_index(s32 index) {
    selected_index = index;
}

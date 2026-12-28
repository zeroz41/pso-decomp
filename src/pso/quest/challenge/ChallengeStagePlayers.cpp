#include "pso/npc/TNpcPlayer.h"
#include "pso/player/PlayerCharacterRecord.h"
#include "pso/player/PlayerClassFlags.h"
#include "pso/quest/challenge/ChallengeStageLoadouts.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/system/vector.h"

#include "types.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/TPlyCharData.h"
#include "pso/player/PlayerSlots.h"
#include "pso/boss/darkfalz/TBoss4DarkFalz.h"
#include "pso/network/TLobby.h"
#include "pso/quest/challenge/ChallengeModeState.h"
#include "pso/network/client_id.h"
#include "ArrayCount.h"
#include "pso/player/TPlyCharDataInlines.h"
#include "pso/ui/window/TObjCHTimeWin.h"

int TObjCHTimeWin::timer_value;

void set_challenge_time_window_timer(int a0) {
    TObjCHTimeWin::timer_value = a0;
}

void TObjPlayer::rebuild_players_for_stage(s32 stage) {
    Vec pos;
    disp_data_part2 chr;
    s32 i;
    TObjPlayer *p;
    ChallengeStageStart *t;
    ChallengeTechniqueLevel *e;
    if (stage < 0 || stage >= ARRAY_COUNT(hunter_stage_start_parameters)) {
        return;
    }
    {
        for (i = 0; i < 4; i++) {
            p = get_player_by_client_id(i);
            PlayerGuildCardTag hdr;
            if (p == NULL) {
                continue;
            }
            VecCopy(&pos, &p->position);
            chr = *(disp_data_part2 *)&p->appearance;
            hdr = p->guild_card_tag;
            delete p;
            switch (chr.v1_flags & CLASS_FLAG_TYPE_MASK) {
            case CLASS_FLAG_HUNTER:
                t = &hunter_stage_start_parameters[stage];
                break;
            case CLASS_FLAG_RANGER:
                t = &ranger_stage_start_parameters[stage];
                break;
            case CLASS_FLAG_FORCE:
                t = &force_stage_start_parameters[stage];
                break;
            default:
                t = &hunter_stage_start_parameters[stage];
                break;
            }
            {
                TPlyCharData cd;
                cd.m_disp_part2 = chr;
                begin_action_state(&cd);
                init_character_items_and_stats(chr.char_class, t->item_count, t->items, t->level, &cd);
                if (i == local_client_id) {
                    p = create_player_object(i, PLAYER_CONTROL_ROLE_LOCAL, &cd);
                } else {
                    p = create_player_object(i, PLAYER_CONTROL_ROLE_REMOTE, &cd);
                }
                if (p == NULL) {
                    return;
                }
            }
            p->guild_card_tag = hdr;
            p->set_position_from(&pos);
            p->save_previous_position();
            p->reset_motion_fields();
            p->technique_state.set_all_technique_levels(0xff);
            if (t->techniques != NULL) {
                for (e = t->techniques; e->level != 0xff; e++) {
                    set_technique_level_clamped(p, e->level, e->technique);
                }
            }
            p->base_stats.meseta = 0;
        }
    }
}

// Dead-stripped: all that is left of it is the order of the record functions after this file's code. TPlyCharData's
// destructor, TPlyDispConfig's constructor, the guild card tag copy and the visual record copy come ahead of
// TPlyCharData's and PlayerGuildCardTag's constructors there, so a function later in this file than
// rebuild_players_for_stage first needed those four, in the reverse of that order. Minimal body, our name.
void release_stage_player_record(TObjPlayer *player, TPlyCharData *record, disp_data_part2 *visual,
                                 PlayerGuildCardTag *tag) {
    *visual = record->m_disp_part2;
    *tag = player->guild_card_tag;
    TPlyDispConfig config;
    delete record;
}

s32 client_cleared_stages(s32 client, s32 slot) {
    s32 *list;
    s32 n;
    s32 i;
    ChallengeClientRecords *r;

    r = &challenge_mode_state.client_records[client];
    if (r->present == 0) {
        return 0;
    }
    list = challenge_set_stage_times(&r->records, slot);
    n = challenge_set_stage_count(slot);
    for (i = 0; i < n; i++) {
        if (list[i] == 0) {
            break;
        }
    }
    return i;
}

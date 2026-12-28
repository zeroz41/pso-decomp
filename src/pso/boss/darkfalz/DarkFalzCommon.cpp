#include "types.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerSlots.h"
#include "pso/boss/darkfalz/DarkFalzUtil.h"
#include "pso/map/FloorArea.h"
#include "pso/object/base/EntityId.h"

// Values and the arena test the Dark Falz files share.
extern const u32 alpha_blend_render_flags = 0x00008829;
extern const f32 alpha_blend_alpha_bias = -1.0f;
extern const f32 boss4_half_turn_scale = 32768.0f;

s32 is_player_in_boss_area(u16 id) {
    TObjPlayer *p;
    if (id != NO_ENTITY_ID) {
        p = get_player_by_client_id(id);
        if (p != 0 && !(p->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN)) && p->get_area() == AREA_DARK_FALZ) {
            return 1;
        }
    }
    return 0;
}

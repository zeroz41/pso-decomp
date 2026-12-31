#include "types.h"
#include "pso/boss/darkfalz/TBoss4Type2.h"
#include <stdlib.h>
#include <ginja/ChunkMaterialState.h>
#include "pso/render/model_render_state.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerCommands.h"
#include "pso/boss/darkfalz/DarkFalzUtil.h"
#include "pso/boss/darkfalz/TBoss4Type3.h"
#include <ginja/AngleLookup.h>
#include "pso/map/FloorArea.h"
#include "pso/object/base/EntityId.h"

f32 compute_wave_offset(f32 wave) {
    return 0.5f * (1.0f - cos_table_lookup((s32)(boss4_half_turn_scale * wave)));
}

f32 ease_out_pow6(f32 t) {
    f32 rest = 1.0f - t;
    return __fnmsubs(rest, rest * (rest * (rest * (rest * rest))), 1.0f);
}

// Takes up to `damage` HP from the player in Dark Falz's arena and returns what was taken
// (the arena twin of TBoss6PlotFalz::damage_player_hp).
u32 drain_player_hp(u16 client, u32 damage) {
    u32 drained = damage;
    TObjPlayer *p;
    s32 hp;
    if (client == NO_ENTITY_ID || (p = get_player_by_client_id(client)) == NULL || !is_player_in_boss_area(client)) {
        return 0;
    }
    hp = p->get_actor_hp();
    if (hp < drained) {
        drained = hp;
    }
    if (p->is_remotely_controlled()) {
        return drained;
    }
    hp -= drained;
    send_6x2F_change_player_hp(NO_ENTITY_ID, client, hp);
    p->gain_photon_blast_charge(p->calc_photon_blast_charge(drained));
    return drained;
}

// Draws what follows with the constant material faded to `alpha` (0..1);
// end_alpha_blend restores the render flags it saves.
void begin_alpha_blend(f32 alpha) {
    NJS_ARGB color;
    u32 flags = model_render_flags;
    model_render_flags = flags & ~0x10;
    saved_model_render_flags = flags;
    saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
    saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
    model_render_flags |= alpha_blend_render_flags;
    set_chunk_material_override_pair(NJD_FST_MASK, NJD_FST_UA);
    color.a = alpha_blend_alpha_bias + alpha;
    color.r = color.g = color.b = 0.0f;
    set_constant_material(&color);
}

void end_alpha_blend() {
    chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
    chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
    model_render_flags = saved_model_render_flags;
}

s32 pick_weighted_random(s32 n, f32 *w, s32 *values) {
    s32 i;
    f32 acc;
    f32 r = (1.0f / 32768.0f) * (f32)rand();
    acc = w[0];
    for (i = 0; i < n - 1; i++) {
        if (r < acc) {
            return values[i];
        }
        acc += w[i];
    }
    return values[n - 1];
}

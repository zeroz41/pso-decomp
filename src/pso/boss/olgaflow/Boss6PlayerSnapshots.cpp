#include "types.h"
#include "pso/boss/olgaflow/TBoss6PlotFalz.h"
#include "pso/boss/olgaflow/Boss6PlayerSnapshots.h"
#include "pso/boss/olgaflow/TBoss6Type2.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/TObjBase.h"
#include "pso/system/ArrayCount.h"


Boss6PlayerSnapshot boss6_type2_player_snapshot_table[4] = { 0 };

void restore_boss6_player_snapshot(TObjPlayer *player) {
    u16 client_id;
    Boss6PlayerSnapshot *snapshot;

    client_id = player->get_entity_id();
    if (client_id < 4U) {
        snapshot = &boss6_type2_player_snapshot_table[client_id];
        if (snapshot->active != 0) {
            snapshot->active = 0;
            if (TBoss6PlotFalz::is_in_olga_flow_area(player)) {
                copy_texlist(&player->body_textures.list, &snapshot->look.body_textures);
                copy_texlist(&player->head_textures.list, &snapshot->look.head_textures);
                copy_texlist(&player->attachment_textures.list, &snapshot->look.attachment_textures);
                player->model = (NJS_OBJECT *)snapshot->look.model;
                player->head_model = snapshot->look.head_model;
                player->hair_model = snapshot->look.hair_model;
                player->attachment_model = snapshot->look.attachment_model;
            }
        }
    }
}

void capture_boss6_player_snapshots() {
    s32 i;
    Boss6PlayerSnapshot *snapshot;
    TObjPlayer *player;
    for (i = 0; i < ARRAY_COUNT(boss6_type2_player_snapshot_table); i++) {
        snapshot = &boss6_type2_player_snapshot_table[i];
        snapshot->active = 0;
        player = get_player_by_client_id(i);
        if (player != NULL && TBoss6PlotFalz::is_in_olga_flow_area(player)) {
            copy_texlist(&snapshot->look.body_textures, &player->body_textures.list);
            copy_texlist(&snapshot->look.head_textures, &player->head_textures.list);
            copy_texlist(&snapshot->look.attachment_textures, &player->attachment_textures.list);
            snapshot->look.model = player->model;
            snapshot->look.head_model = player->head_model;
            snapshot->look.hair_model = player->hair_model;
            snapshot->look.attachment_model = player->attachment_model;
            snapshot->active = 1;
        }
    }
}

void clear_boss6_player_snapshots(void) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(boss6_type2_player_snapshot_table); i++) {
        boss6_type2_player_snapshot_table[i].active = 0;
    }
}

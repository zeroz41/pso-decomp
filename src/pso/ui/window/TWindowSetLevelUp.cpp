#define TOBJECT_OUT_OF_LINE_HELPERS
#include "types.h"
#include "pso/system/TextGroup.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/TWindowSetLevelUp.h"
#include "pso/ui/window/TWindowShop.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/player/PlayerSlots.h"

const char *TWindowSetLevelUp::class_name = "TWindowSetLevelUp";

void TWindowShop::set_capacity(s32 capacity) {
    this->capacity = capacity;
}

void PlayerLevelStats::copy_stat_block(const PlayerLevelStats *src) {
    __memcpy(this, src, sizeof(PlayerRequirementStats));
    hp_max = src->hp_max;
    tp_max = src->tp_max;
}

TWindowSetLevelUp::TWindowSetLevelUp(TObject *parent, const PlayerLevelStats *stats, s32 client) : TObject(parent) {
    m_name = class_name;
    stat_gains.copy_stat_block(stats);
    timer = 0;
    this->client = client;
    state = SET_LEVEL_UP_STATE_INIT;
}

TWindowSetLevelUp::~TWindowSetLevelUp() {}

void TWindowSetLevelUp::run_task() {
    if (timer-- <= 0) {
        update_stat_messages();
    }
}

void TWindowSetLevelUp::render() {}

void TWindowSetLevelUp::update_stat_messages() {
    TObjPlayer *player;

    text_builder_reset();
    text_builder_append((const char *)(TWindowSubStatusDisp::get_message_10(70)));
    switch (state) {
    case SET_LEVEL_UP_STATE_INIT:
    case SET_LEVEL_UP_STATE_LEVEL:
        player = get_player_by_client_id(client);
        if (player != NULL && player->get_stats() != 0) {
            text_builder_append("LEVEL ");
            text_builder_append_int(player->get_actor_level_index() + 1);
            TWindowCtrl::append_client_message(client, get_shared_text_buffer());
            state = SET_LEVEL_UP_STATE_HP;
        }
        break;
    case SET_LEVEL_UP_STATE_HP:
        if (stat_gains.hp_max > 0) {
            text_builder_append("HP +");
            text_builder_append_int(stat_gains.hp_max);
            TWindowCtrl::append_client_message(client, get_shared_text_buffer());
            state = SET_LEVEL_UP_STATE_TP;
            break;
        }
    case SET_LEVEL_UP_STATE_TP:
        if (stat_gains.tp_max > 0) {
            text_builder_append("TP +");
            text_builder_append_int(stat_gains.tp_max);
            TWindowCtrl::append_client_message(client, get_shared_text_buffer());
            state = SET_LEVEL_UP_STATE_ATP;
            break;
        }
    case SET_LEVEL_UP_STATE_ATP:
        if (stat_gains.atp > 0) {
            text_builder_append((const char *)(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ATP)));
            text_builder_append(" +");
            text_builder_append_int(stat_gains.atp);
            TWindowCtrl::append_client_message(client, get_shared_text_buffer());
            state = SET_LEVEL_UP_STATE_DFP;
            break;
        }
    case SET_LEVEL_UP_STATE_DFP:
        if (stat_gains.dfp > 0) {
            text_builder_append((const char *)(TWindowSubStatusDisp::get_message_10(TEXT_MENU_DFP)));
            text_builder_append(" +");
            text_builder_append_int(stat_gains.dfp);
            TWindowCtrl::append_client_message(client, get_shared_text_buffer());
            state = SET_LEVEL_UP_STATE_MST;
            break;
        }
    case SET_LEVEL_UP_STATE_MST:
        if (stat_gains.mst > 0) {
            text_builder_append((const char *)(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MST)));
            text_builder_append(" +");
            text_builder_append_int(stat_gains.mst);
            TWindowCtrl::append_client_message(client, get_shared_text_buffer());
            state = SET_LEVEL_UP_STATE_ATA;
            break;
        }
    case SET_LEVEL_UP_STATE_ATA:
        if (stat_gains.ata > 0) {
            text_builder_append((const char *)(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ATA)));
            text_builder_append(" +");
            text_builder_append_int(stat_gains.ata);
            TWindowCtrl::append_client_message(client, get_shared_text_buffer());
            state = SET_LEVEL_UP_STATE_EVP;
            break;
        }
    case SET_LEVEL_UP_STATE_EVP:
        if (stat_gains.evp > 0) {
            text_builder_append((const char *)(TWindowSubStatusDisp::get_message_10(TEXT_MENU_EVP)));
            text_builder_append(" +");
            text_builder_append_int(stat_gains.evp);
            TWindowCtrl::append_client_message(client, get_shared_text_buffer());
            state = SET_LEVEL_UP_STATE_DONE;
            break;
        }
    case SET_LEVEL_UP_STATE_DONE:
        queue_destruction();
        break;
    }
    timer = 22;
}

#include "types.h"
#include "pso/system/data/FlagWord.h"
#include "pso/player/TObjPlayer.h"
#include "pso/network/TLobby.h"
#include "pso/player/TPlyCharData.h"
#include "pso/player/PlayerCharDataEntry.h"
#include "ArrayCount.h"

extern "C" {

void TPlyDispConfig::init() {
    m_primary_palette.init();
    m_secondary_palette.init();
}

void TPlyCharData::clear_technique_levels() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(m_tech_levels); i++) {
        m_tech_levels[i] = get_item_count_max();
    }
}

void TPlyCharData::initialize_player_data() {
    m_inventory.m_language = 0;
    m_inventory.m_tp_materials_used = 0;
    m_inventory.m_hp_materials_used = 0;
    m_inventory.m_num_items = 0;
    init_inventory_items();
    m_stats.clear();
    m_disp_part2.clear();
    m_config.init();
    clear_technique_levels();
}

void PlayerCharDataEntry::copy_from_player(TObjPlayer *player) {
    flags.set(1);
    role = player->get_control_role();
    lobby_header.copy_from(&player->guild_card_tag);
    player->export_character_data(&char_data);
}

void PlayerCharDataEntry::clear() {
    role = 0;
    lobby_header.clear();
    flags.reset();
    char_data.initialize_player_data();
}
}

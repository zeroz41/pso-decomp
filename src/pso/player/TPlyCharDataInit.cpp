#include "types.h"
#include "pso/system/data/FlagWord.h"
#include "pso/player/TObjPlayer.h"
#include "pso/network/TLobby.h"
#include "pso/player/TPlyCharData.h"
#include "pso/player/PlayerCharDataEntry.h"
#include "ArrayCount.h"
#include "pso/item/TItem.h"
#include "pso/player/PlayerGuildCardTag.h"

s32 TObjPlayer::get_control_role() {
    return control_role;
}

void PlayerGuildCardTag::clear() {
    tag0 = 0;
    tag1 = 0;
    tag2 = 0;
    guildcard_number = 0;
}

void player_stats::clear() {
    stats.dfp = 0;
    stats.hp = 0;
    stats.evp = 0;
    stats.mst = 0;
    stats.atp = 0;
    esp = 0;
    stats.lck = 0;
    stats.ata = 0;
    proportions = 0.0f;
    knockback_resist = 0.0f;
    meseta = 0;
    exp = 0;
    level = 0;
}

void disp_data_part2::clear() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(name); i++) {
        name[i] = 0;
    }
    for (i = 0; i < ARRAY_COUNT(smth); i++) {
        smth[i] = 0;
    }
    extra_model = 0;
    name_colour = 0;
    for (i = 0; i < ARRAY_COUNT(padding); i++) {
        padding[i] = 0;
    }
    v1_flags = 0;
    version = 0;
    v2_flags = 0;
    char_class = 0;
    section_id = 0;
    name_colour_checksum = 0;
    for (i = 0; i < ARRAY_COUNT(appearance_data); i++) {
        appearance_data[i] = 0;
    }
    proportions.x = proportions.y = 0.0f;
}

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

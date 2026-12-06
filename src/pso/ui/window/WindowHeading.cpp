#include "types.h"
#include <ginja/GinjaMaterialState.h>
#include "pso/system/NinjaTypes.h"
#include "pso/system/TextGroup.h"
#include "pso/system/memory.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/network/GuildCardRecord.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowBase.h"
#include <string.h>
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/ui/window/WindowTextEntry.h"
#include "pso/ui/window/HeadingEntry.h"

const f32 heading_title_offset[2] = { 0.0f, -13.0f };

// The HUD palette texture names; load_hud_palette_textures loads the archive into this list.
NJS_TEXNAME f256_hyouji_texname[13] = {
    // the texture names of f256_hyouji_texlist
    { "f256_hyouji_a", 0, 0 },       { "f256_hyouji_b", 0, 0 },       { "f256_hyouji_c", 0, 0 },
    { "f256_actionpallet_a", 0, 0 }, { "f256_actionpallet_b", 0, 0 }, { "f256_actionpallet_c", 0, 0 },
    { "f256_duelcount", 0, 0 },      { "r256_symobj01", 0, 0 },       { "r256_symobj02", 0, 0 },
    { "r256_symobj03", 0, 0 },       { "r256_symparts", 0, 0 },       { "b256_mainmenu", 0, 0 },
    { "f256_carsol", 0, 0 },
};

NJS_TEXLIST f256_hyouji_texlist = { f256_hyouji_texname, 13 };

#pragma push
#pragma scheduling off

void WindowLayoutEntries::fill_card_text_entries(GuildCardRecord *record) {
    WindowTextEntry **parts;
    WindowTextEntry *entry_1;
    WindowTextEntry *entry_3;
    WindowTextEntry *entry_5;
    WindowTextEntry *entry_7;
    TWindowLayoutEntry *entry_6;
    WindowTextEntry *entry_8;
    parts = (WindowTextEntry **)items;
    entry_1 = parts[1];
    entry_3 = parts[3];
    entry_5 = parts[5];
    entry_7 = parts[7];
    entry_6 = parts[6];
    entry_8 = parts[8];
    text_builder_reset();
    text_builder_append(":");
    text_builder_append(record->get_sub_disp_ptr());
    set_text_entry_string(entry_1, (get_shared_text_buffer()), 0x60);
    text_builder_reset();
    text_builder_append(":");
    text_builder_append(record->get_ship_name());
    set_text_entry_string(entry_3, (get_shared_text_buffer()), 0x60);
    text_builder_reset();
    text_builder_append(":");
    text_builder_append(get_guild_card_block_name(record));
    set_text_entry_string(entry_5, (get_shared_text_buffer()), 0x60);
    if ((s8) * (u8 *)record->get_team_name() != 0) {
        text_builder_reset();
        text_builder_append(":");
        text_builder_append(record->get_team_name());
        set_text_entry_string(entry_7, (get_shared_text_buffer()), 0x60);
        entry_6->show();
        entry_7->show();
    } else {
        entry_6->hide();
        entry_7->hide();
    }
    if (strcmp((const char *)(record->get_sub_obj()), (const char *)(record->get_sub_disp_ptr())) != 0) {
        text_builder_reset();
        text_builder_append(record->get_sub_obj());
        text_builder_append((const char *)(TWindowSubStatusDisp::get_message_10(TEXT_MENU_PLAYER_CHANGED_NAME)));
        set_text_entry_string(entry_8, (get_shared_text_buffer()), 0x60);
        entry_8->show();
        return;
    }
    entry_8->hide();
}

#pragma pop

WindowHeading::WindowHeading(const char *title, s32 client_id)
    : HeadingEntry((f32 *)heading_title_offset, title, HEADING_STATE_ACTIVE, client_id) {}

WindowHeading::~WindowHeading() {}

void WindowHeading::update() {
    advance_reveal();
}

void WindowHeading::render(WindowDrawContext *context) {
    draw(context);
}

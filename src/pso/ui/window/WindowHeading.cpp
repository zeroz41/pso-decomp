#include "types.h"
#include <ginja/GinjaMaterialState.h>
#include "pso/system/NinjaTypes.h"
#include "pso/system/memory.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/network/GuildCardRecord.h"
#include "pso/ui/window/TWindowBase.h"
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

WindowHeading::WindowHeading(const char *title, s32 client_id)
    : HeadingEntry((f32 *)heading_title_offset, title, HEADING_STATE_ACTIVE, client_id) {}

WindowHeading::~WindowHeading() {}

void WindowHeading::update() {
    advance_reveal();
}

void WindowHeading::render(WindowDrawContext *context) {
    draw(context);
}

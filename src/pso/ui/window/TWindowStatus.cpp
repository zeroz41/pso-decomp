#include "types.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/WindowDrawContext.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/ui/window/TWindowStatus.h"
#include "pso/ui/window/TWindowSimpleStatus.h"
#include "pso/ui/window/TWindowBase.h"

#include "pso/item/mag/TItemMag.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerCommands.h"
#include "pso/item/armor/TItemProShield.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/TextureState.h>
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/object/base/TObjAction.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/window/TWindowItemString.h"
#include "pso/ui/window/TWindowItemNumber.h"
#include "fused.h"
#include "pso/system/scene/OfflineGameScene.h"

const char *TWindowStatus::class_name = "TWindowStatus";

StatusWindowLayout status_window_layout_entries = {
    15,
    1,
    { LAYOUT_RECORD_SPRITE_PART,
      { 27.0f, 16.0f },
      { 34.0f, 29.0f },
      112.0f,
      84.0f,
      0.5f,
      0xFFFFFFFF,
      &hud_texlist,
      0,
      4 },
    { LAYOUT_RECORD_TEXT, { 124.0f, 67.0f }, 0.5f, 0xFFFFFFFF, 4, NULL },
    { LAYOUT_RECORD_NUMBER, { 82.0f, 59.0f }, 0.5f, 0xFFFFFFFF, 4, 1 },
    { { LAYOUT_RECORD_STATUS_GAUGE_FEEDBACK, { 90.0f, 24.0f }, 0.5f, 0xFF00FF15, 0x20, 120.0f, 0, 0 },
      0xFF00CA9E,
      0xFFFF2924 },
    { { LAYOUT_RECORD_STATUS_GAUGE_FEEDBACK, { 90.0f, 48.0f }, 0.5f, 0xFF008CFC, 0x20, 120.0f, 0, 0 },
      0xFF008DEE,
      0xFFFF2924 },
    { LAYOUT_RECORD_TEXT, { 30.0f, 59.0f }, 0.5f, 0xFFFFFFFF, 4, "Lv" },
    { LAYOUT_RECORD_TEXT, { 90.0f, 9.0f }, 0.5f, 0xFFFFFFFF, 4, "HP" },
    { LAYOUT_RECORD_NUMBER, { 210.0f, 9.0f }, 0.5f, 0xFFFFFFFF, 4, 0 },
    { LAYOUT_RECORD_TEXT, { 210.0f, 9.0f }, 0.5f, 0xFFFFFFFF, 4, "/" },
    { LAYOUT_RECORD_NUMBER, { 210.0f, 9.0f }, 0.5f, 0xFFFFFFFF, 4, 0 },
    { LAYOUT_RECORD_TEXT, { 90.0f, 33.0f }, 0.5f, 0xFFFFFFFF, 4, "TP" },
    { LAYOUT_RECORD_NUMBER, { 210.0f, 33.0f }, 0.5f, 0xFFFFFFFF, 4, 0 },
    { LAYOUT_RECORD_TEXT, { 210.0f, 33.0f }, 0.5f, 0xFFFFFFFF, 4, "/" },
    { LAYOUT_RECORD_NUMBER, { 210.0f, 33.0f }, 0.5f, 0xFFFFFFFF, 4, 0 },
    { LAYOUT_RECORD_COUNTING_NUMBER, { 68.0f, 13.0f }, 0.5f, 0xFFFFFFFF, 4, 0 },
};

WindowDescriptor status_window_settings = {
    { 228.0f, 76.0f },
    70050.0f,
    &status_window_layout_entries,
    0xB28,
};

TWindowSimpleStatus *create_status_window(s32 client) {
    const NJS_POINT2 *position = get_window_layout_position(28);
    if (is_split_screen()) {
        return TWindowSimpleStatus::create(position, client);
    }
    return new TWindowStatus(position, client, &status_window_settings);
}

TWindowStatus::TWindowStatus(const NJS_POINT2 *position, s32 client, WindowDescriptor *descriptor)
    : TWindowSimpleStatus(position, client, descriptor) {
    m_name = class_name;
}

TWindowStatus::~TWindowStatus() {}

void TWindowStatus::run_task() {
    update_hp_tp_values();
    update_lockon_window();
    update_status_help_item();
    update_status_icons(get_window_layout_position(29));
    update_window();
    update_fade();
    update_window_entry_list(&entry_list);
}

#pragma push
#pragma fp_contract on

void TWindowStatus::render() {
    TWindowItemNumber *entry = static_cast<TWindowItemNumber *>(get_array_entry(14));
    WindowDrawContext *ctx;
    entry->calc_size();
    entry->x = FUSED_MUL_ADD(0.5f, entry->width, 68.0f);
    ctx = draw_default_entry();
    draw_background(ctx);
    draw_visible_window_entries(this, &entry_list, ctx);
}

#pragma pop

void TWindowStatus::draw_background(WindowDrawContext *context) {
    static const NJS_POINT2 pos = { 44.0f, 30.5f };
    TexturedQuad q;
    f32 w;
    f32 s;

    {
        TWindowItemNumber *charge = static_cast<TWindowItemNumber *>(get_array_entry(14));
        draw_photon_blast_gauge_ring(context, &pos, charge->value, 26.0f);
    }
    begin_screen_draw(1);
    set_texture_list(hud_texlist);
    set_draw_texture_and_color(11, context->color);
    {
        f32 r = get_transition_progress();
        s = -1.0f / (0.0598f + this->draw_depth);
        q.x0 = -(69.0f * (w = 1.0f - r));
    }
    q.y0 = -(80.0f * w);
    q.x1 = 69.0f + q.x0;
    q.y1 = 80.0f + q.y0;
    q.u0 = 0.4609375f;
    q.v0 = 0.3125f;
    q.u1 = 0.73046875f;
    q.v1 = 0.625f;
    draw_textured_quad_at_depth(&q.x0, s);
    q.x0 = context->x;
    q.y0 = context->y;
    q.x1 = 228.0f + q.x0;
    q.y1 = 76.0f + q.y0;
    q.u0 = 0.0f;
    q.v0 = 0.0f;
    q.u1 = 0.890625f;
    q.v1 = 0.296875f;
    context->transform_quad(&q);
    draw_textured_quad_at_depth(&q.x0, s);
    end_screen_draw();
    if (scanline_crosses_window(context, &context->inner_position.x, &context->inner_w)) {
        begin_window_sweep_draw(11);
        draw_window_sweep_strip(&q, context);
        end_window_sweep_draw(11);
    }
}

void TWindowStatus::update_hp_tp_values() {
    TObjPlayer *player = get_player_by_client_id(get_width());
    TWindowItemNumberAdjust *charge;
    TWindowItemNumber *current;
    TWindowItemNumber *maximum;
    TWindowItemString *label;
    TWindowItemString *slash;
    s32 color;
    if (player != NULL) {
        current = static_cast<TWindowItemNumber *>(get_array_entry(7));
        maximum = static_cast<TWindowItemNumber *>(get_array_entry(9));
        label = static_cast<TWindowItemString *>(get_array_entry(6));
        slash = static_cast<TWindowItemString *>(get_array_entry(8));
        maximum->value = player->get_hpmax();
        current->value = player->hp;
        color = update_hp_entry();
        current->color = color;
        label->color = color;
        maximum->color = color;
        slash->color = color;
        maximum->calc_size();
        current->calc_size();
        current->x = maximum->x - maximum->width - 12.0f;
        slash->x = current->x;
        current = static_cast<TWindowItemNumber *>(get_array_entry(11));
        maximum = static_cast<TWindowItemNumber *>(get_array_entry(13));
        label = static_cast<TWindowItemString *>(get_array_entry(10));
        slash = static_cast<TWindowItemString *>(get_array_entry(12));
        maximum->value = player->get_tpmax();
        current->value = player->tp;
        color = update_hp_gauge();
        current->color = color;
        label->color = color;
        maximum->color = color;
        slash->color = color;
        maximum->calc_size();
        current->calc_size();
        current->x = maximum->x - maximum->width - 12.0f;
        slash->x = current->x;
        update_status_entry();
        charge = static_cast<TWindowItemNumberAdjust *>(get_array_entry(14));
        charge->set_status_entry_target(player->get_photon_blast_charge());
    }
}

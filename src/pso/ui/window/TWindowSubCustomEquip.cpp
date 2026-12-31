#include "pso/system/TextGroup.h"
#include "pso/ui/window/TWindowItemTexture.h"
#include "types.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/window/TWindowSubCustomEquip.h"
#include "pso/ui/window/TWindowSubCustomSelect.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/render/render_util.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/system/ControllerInput.h"
#include <ginja/AngleLookup.h>
#include "pso/ui/window/TWindowHelpItem.h"
#include "pso/system/vector.h"
#include "pso/ui/window/TWindowActionPalette.h"
#include "pso/ui/window/TWindowItemNumber.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/boss/dragon/TBoss1Dragon.h"
#include "pso/player/PlayerSlots.h"
#include "pso/system/SoundEffect.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/window/HeadingEntry.h"
#include "AngleUnits.h"
#include "ArrayCount.h"
#include "fused.h"

const char *TWindowSubCustomEquip::class_name = "TWindowSubCustomEquip";

// Window entries of the palette icon and of its count label, per cursor cell (column + row * 3).
static const u8 custom_equip_slot_icon_entries[6] = { 12, 10, 11, 3, 1, 2 };
static const u8 custom_equip_slot_number_entries[6] = { 15, 13, 14, 6, 4, 5 };

static const NJS_POINT2 custom_equip_entry_offset_table[3] = {
    { 50.0f, 32.0f },
    { 6.0f, 58.0f },
    { 94.0f, 6.0f },
};

// Texel origin of each cursor animation frame (4 x 4 grid of 64 x 64 cells).
static const NJS_POINT2 custom_equip_cursor_frame_uv_table[16] = {
    { 0.0f, 0.0f },   { 64.0f, 0.0f },   { 128.0f, 0.0f },   { 192.0f, 0.0f },
    { 0.0f, 64.0f },  { 64.0f, 64.0f },  { 128.0f, 64.0f },  { 192.0f, 64.0f },
    { 0.0f, 128.0f }, { 64.0f, 128.0f }, { 128.0f, 128.0f }, { 192.0f, 128.0f },
    { 0.0f, 192.0f }, { 64.0f, 192.0f }, { 128.0f, 192.0f }, { 192.0f, 192.0f },
};

CustomEquipLayout custom_equip_layout_entries = {
    18,
    1,
    { LAYOUT_RECORD_SPRITE_PART,
      { 51.0f, 59.0f },
      { 150.0f, 107.0f },
      0.0f,
      0.0f,
      0.1f,
      0xFFFFFFFF,
      &hud_texlist,
      2,
      4 },
    { LAYOUT_RECORD_SPRITE_PART,
      { 0.0f, 0.0f },
      { 50.0f, 43.0f },
      150.0f,
      86.0f,
      0.2f,
      0xFFFFFFFF,
      &hud_texlist,
      4,
      4 },
    { LAYOUT_RECORD_SPRITE_PART,
      { 0.0f, 0.0f },
      { 50.0f, 43.0f },
      150.0f,
      86.0f,
      0.2f,
      0xFFFFFFFF,
      &hud_texlist,
      4,
      4 },
    { LAYOUT_RECORD_SPRITE_PART,
      { 0.0f, 0.0f },
      { 50.0f, 43.0f },
      150.0f,
      86.0f,
      0.2f,
      0xFFFFFFFF,
      &hud_texlist,
      4,
      4 },
    { LAYOUT_RECORD_NUMBER, { 79.0f, 85.0f }, 0.5f, 0xFFFFFFFF, 4, 0 },
    { LAYOUT_RECORD_NUMBER, { 79.0f, 85.0f }, 0.5f, 0xFFFFFFFF, 4, 0 },
    { LAYOUT_RECORD_NUMBER, { 79.0f, 85.0f }, 0.5f, 0xFFFFFFFF, 4, 0 },
    { LAYOUT_RECORD_SPRITE_PART,
      { 96.0f, 112.0f },
      { 91.0f, 54.0f },
      92.0f,
      0.0f,
      0.6f,
      0xFF666666,
      &hud_texlist,
      0,
      6 },
    { LAYOUT_RECORD_SPRITE_PART,
      { 96.0f, 112.0f },
      { 91.0f, 54.0f },
      93.0f,
      108.0f,
      0.6f,
      0xFFFFFFFF,
      &hud_texlist,
      2,
      6 },
    { LAYOUT_RECORD_SPRITE_PART, { 3.0f, 9.0f }, { 150.0f, 107.0f }, 0.0f, 0.0f, 0.6f, 0xFFFFFFFF, &hud_texlist, 2, 4 },
    { LAYOUT_RECORD_SPRITE_PART,
      { 0.0f, 0.0f },
      { 50.0f, 43.0f },
      150.0f,
      86.0f,
      0.7f,
      0xFFFFFFFF,
      &hud_texlist,
      4,
      4 },
    { LAYOUT_RECORD_SPRITE_PART,
      { 0.0f, 0.0f },
      { 50.0f, 43.0f },
      150.0f,
      86.0f,
      0.7f,
      0xFFFFFFFF,
      &hud_texlist,
      4,
      4 },
    { LAYOUT_RECORD_SPRITE_PART,
      { 0.0f, 0.0f },
      { 50.0f, 43.0f },
      150.0f,
      86.0f,
      0.7f,
      0xFFFFFFFF,
      &hud_texlist,
      4,
      4 },
    { LAYOUT_RECORD_NUMBER, { 79.0f, 85.0f }, 0.5f, 0xFFFFFFFF, 4, 0 },
    { LAYOUT_RECORD_NUMBER, { 79.0f, 85.0f }, 0.5f, 0xFFFFFFFF, 4, 0 },
    { LAYOUT_RECORD_NUMBER, { 79.0f, 85.0f }, 0.5f, 0xFFFFFFFF, 4, 0 },
    { LAYOUT_RECORD_SPRITE_PART,
      { 48.0f, 62.0f },
      { 91.0f, 54.0f },
      92.0f,
      0.0f,
      0.6f,
      0xFF666666,
      &hud_texlist,
      0,
      6 },
    { LAYOUT_RECORD_SPRITE_PART,
      { 48.0f, 62.0f },
      { 91.0f, 54.0f },
      93.0f,
      108.0f,
      0.6f,
      0xFFFFFFFF,
      &hud_texlist,
      2,
      6 },
};

WindowDescriptor custom_equip_window_descriptor = {
    { 212.0f, 188.0f },
    50050.0f,
    &custom_equip_layout_entries,
    3,
};

f32 TWindowSubCustomEquip::ring_scale;
u8 TWindowSubCustomEquip::bank_ring_init_done;
f32 ring_y_scale;
u8 ring_y_scale_init_done;

TWindowSubCustomEquip::TWindowSubCustomEquip(s32 client)
    : TWindowBase(&custom_equip_window_descriptor, client, get_window_layout_position(15)) {
    WindowHeading *heading;
    this->m_name = class_name;
    this->client_index = client;
    this->state_flags = 0;
    this->cursor_pos = 1;
    this->bank = 0;
    this->bank_swap_timer = 0;
    this->front_bank = 0;
    this->back_bank = 1;
    this->cursor_frame = 0;
    this->angle = 0xB200;
    heading = new WindowHeading(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ACTION_MENU_TITLE), this->client_index);
    status_disp = heading;
    this->refresh_palette_slots();
}

TWindowSubCustomEquip::~TWindowSubCustomEquip() {
    delete status_disp;
}

void TWindowSubCustomEquip::run_task() {
    s32 controller_index = is_player_input_active((s32)this->client_index);
    ControllerInputContext *context;
    if (!this->is_selected()) {
        this->handle_cursor_input();
        context = &controller_input_state.controllers[controller_index];
        if (test_pressed_buttons_with_cstick(context, BUTTON_A) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_A)) {
            handle_decide();
        }
        if (test_pressed_buttons_with_cstick(context, BUTTON_B) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_B)) {
            handle_cancel();
        }
    }
    update_rotate_anim();
    reset_selection();
    refresh_palette_slots();
    if ((f32)open_tick >= 7.5f) {
        status_disp->update();
    }
    update_window();
    this->update_window_entry_list(&this->entry_list);
    this->cursor_frame = (this->cursor_frame + 1);
}

void TWindowSubCustomEquip::render() {
    WindowDrawContext *context = draw_default_entry();
    draw_window_frame(context);
    draw_visible_window_entries(this, &entry_list, context);
    draw_cursor(context);
    status_disp->render(context);
}

void TWindowSubCustomEquip::handle_cursor_input() {
    s32 controller_index = is_player_input_active(this->client_index);
    u8 cursor_now;
    u8 cursor_wrapped;
    u8 timer;
    TWindowItemTexture *entry_16 = static_cast<TWindowItemTexture *>(get_array_entry(16));
    ControllerInputContext *window_choice_setting;
    TWindowItemTexture *array_entry = static_cast<TWindowItemTexture *>(get_array_entry(7));
    timer = this->bank_swap_timer;
    if ((s8)timer > 0) {
        this->bank_swap_timer = (timer - 1);
        entry_16->color = -1;
        array_entry->color = -1;
    } else {
        entry_16->color = 0xFF666666;
        array_entry->color = 0xFF666666;
    }
    window_choice_setting = &controller_input_state.controllers[controller_index];
    if (test_buttons_press_or_repeat_with_cstick(window_choice_setting,
                                                 BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT, 6, 1) ||
        test_pressed_buttons_with_cstick(window_choice_setting, get_palette_button((int)this->client_index)) ||
        test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard,
                                                 BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT, 6, 1)) {
        play_sound_effect(0x54100, 0, 0, 0);
        if (test_pressed_buttons_with_cstick(window_choice_setting, get_palette_button((int)this->client_index))) {
            this->bank = 1 - this->bank;
            this->bank_swap_timer = 3U;
        }
        if (test_buttons_press_or_repeat_with_cstick(window_choice_setting, BUTTON_UP, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_UP, 6, 1)) {
            this->cursor_pos = (this->cursor_pos - 1);
        }
        if (test_buttons_press_or_repeat_with_cstick(window_choice_setting, BUTTON_DOWN, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_DOWN, 6, 1)) {
            this->cursor_pos = (this->cursor_pos + 1);
        }
        if (test_buttons_press_or_repeat_with_cstick(window_choice_setting, BUTTON_RIGHT, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_RIGHT, 6, 1)) {
            this->cursor_pos = (this->cursor_pos - 1);
        }
        if (test_buttons_press_or_repeat_with_cstick(window_choice_setting, BUTTON_LEFT, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_LEFT, 6, 1)) {
            this->cursor_pos = (this->cursor_pos + 1);
        }
        cursor_now = this->cursor_pos;
        if ((s8)cursor_now < 0) {
            this->cursor_pos = (cursor_now + 3);
        }
        cursor_wrapped = this->cursor_pos;
        if ((s8)cursor_wrapped >= 3) {
            this->cursor_pos = (cursor_wrapped - 3);
        }
    }
}

void TWindowSubCustomEquip::handle_decide() {
    play_sound_effect(0x52D01, 0, 0, 0);
    this->state_flags |= 1;
    status_disp->set_state(HEADING_STATE_DECIDED);
}

void TWindowSubCustomEquip::handle_cancel() {
    if (!is_selected()) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->state_flags |= 2;
    }
}

void TWindowSubCustomEquip::update_rotate_anim() {
    s32 angle;
    s32 target_angle;

    target_angle = 0xB200;
    if ((s8)this->bank > 0) {
        target_angle = 0x13200;
    }
    angle = this->angle;
    if (target_angle != angle) {
        if (((target_angle - angle) & 0xFFFF) < 0xC00) {
            this->angle = target_angle;
        } else {
            this->angle = (angle + 0xC00);
        }
    }
    if (this->angle & 0x8000) {
        this->front_bank = 0;
        this->back_bank = 1;
        place_bank_slot_on_ring(this->angle, 9);
        place_bank_slot_on_ring(this->angle + ANGLE_DEGREES(180), 0);
        return;
    }
    this->front_bank = 1;
    this->back_bank = 0;
    place_bank_slot_on_ring(this->angle + ANGLE_DEGREES(180), 9);
    place_bank_slot_on_ring(this->angle, 0);
}

#pragma push
#pragma fp_contract on

void TWindowSubCustomEquip::place_bank_slot_on_ring(s32 angle, s32 index) {
    f32 shade;
    f32 sin_value;
    f32 cos_value;
    s32 brightness;
    TWindowItemTexture *part;
    if ((s8)bank_ring_init_done == 0) {
        bank_ring_init_done = 1;
        ring_scale = 75.0f;
    }
    if ((s8)ring_y_scale_init_done == 0) {
        ring_y_scale_init_done = 1;
        ring_y_scale = 25.0f;
    }
    sin_value = sin_table_lookup(angle);
    cos_value = cos_table_lookup(angle);
    part = static_cast<TWindowItemTexture *>(this->get_array_entry(index));
    part->pos.x = __fmadds(ring_scale, cos_value, 27.0f);
    part->pos.y = __fmadds(ring_y_scale, sin_value, 34.0f);
    if ((angle - 0x7200) & 0x8000) {
        shade = FUSED_MUL_ADD(0.5f, cos_table_lookup(angle + 0xFFFF4E00), 1.0f);
        part->depth = 0.1f;
        brightness = (s32)(255.0f * shade);
        part->color =
            (s32)((u8)brightness | (((brightness << 16) & 0xFF0000) | 0xFF000000 | ((brightness << 8) & 0xFF00)));
        return;
    }
    part->depth = 0.6f;
    part->color = -1;
}

#pragma pop

void TWindowSubCustomEquip::refresh_palette_slots() {
    TObjPlayer *player = get_player_by_client_id(this->client_index);
    ActionPalette *palette;
    if (player == NULL || (palette = player->select_action_palette(0)) == NULL) {
        return;
    }
    update_palette_slot(0, palette->get_tag_mode(this->front_bank, ACTION_PALETTE_SLOT_X),
                        palette->get_tag_slot(this->front_bank, ACTION_PALETTE_SLOT_X));
    update_palette_slot(1, palette->get_tag_mode(this->front_bank, ACTION_PALETTE_SLOT_A),
                        palette->get_tag_slot(this->front_bank, ACTION_PALETTE_SLOT_A));
    update_palette_slot(2, palette->get_tag_mode(this->front_bank, ACTION_PALETTE_SLOT_B),
                        palette->get_tag_slot(this->front_bank, ACTION_PALETTE_SLOT_B));
    update_palette_slot(3, palette->get_tag_mode(this->back_bank, ACTION_PALETTE_SLOT_X),
                        palette->get_tag_slot(this->back_bank, ACTION_PALETTE_SLOT_X));
    update_palette_slot(4, palette->get_tag_mode(this->back_bank, ACTION_PALETTE_SLOT_A),
                        palette->get_tag_slot(this->back_bank, ACTION_PALETTE_SLOT_A));
    update_palette_slot(5, palette->get_tag_mode(this->back_bank, ACTION_PALETTE_SLOT_B),
                        palette->get_tag_slot(this->back_bank, ACTION_PALETTE_SLOT_B));
}

void TWindowSubCustomEquip::reset_selection() {
    layout_entry_group(9);
    layout_entry_group(0);
    layout_selection_parts(9);
}

void TWindowSubCustomEquip::layout_entry_group(s32 index) {
    TWindowItemTexture *base = static_cast<TWindowItemTexture *>(get_array_entry(index));
    TWindowItemTexture *e1;
    TWindowItemNumber *e2;
    u32 i;
    s32 idx;
    s32 v;
    for (i = 0; i < ARRAY_COUNT(custom_equip_entry_offset_table); i++) {
        idx = index + i;
        e1 = static_cast<TWindowItemTexture *>(get_array_entry(idx + 1));
        e2 = static_cast<TWindowItemNumber *>(get_array_entry(idx + 4));
        e1->pos.x = base->pos.x + custom_equip_entry_offset_table[i].x;
        e1->pos.y = base->pos.y + custom_equip_entry_offset_table[i].y;
        e1->depth = 0.1f + base->depth;
        e2->depth = 0.2f + base->depth;
        e2->color = base->color;
        v = 0.003921569f * (((unsigned char)(((u32)base->color) & 0xFF)) * (((u32)e1->color) & 0xFF));
        e1->color = (v & 0xFF) | ((((v & 0xFF) << 16) | 0xFF000000) | ((v & 0xFF) << 8));
    }
}

void TWindowSubCustomEquip::layout_selection_parts(s32 selection) {
    NJS_POINT2 pos;
    TWindowItemTexture *p;
    TWindowItemTexture *a;
    TWindowItemTexture *b;
    TWindowItemTexture *c;
    TWindowItemTexture *d;
    if (this->front_bank == 0) {
        a = static_cast<TWindowItemTexture *>(get_array_entry(17));
        b = static_cast<TWindowItemTexture *>(get_array_entry(16));
        c = static_cast<TWindowItemTexture *>(get_array_entry(8));
        d = static_cast<TWindowItemTexture *>(get_array_entry(7));
        p = static_cast<TWindowItemTexture *>(get_array_entry(9));
    } else {
        a = static_cast<TWindowItemTexture *>(get_array_entry(8));
        b = static_cast<TWindowItemTexture *>(get_array_entry(7));
        c = static_cast<TWindowItemTexture *>(get_array_entry(17));
        d = static_cast<TWindowItemTexture *>(get_array_entry(16));
        p = static_cast<TWindowItemTexture *>(get_array_entry(0));
    }
    pos.x = 45.0f + p->pos.x;
    pos.y = 53.0f + p->pos.y;
    set_help_icon_uv(b, this->client_index);
    a->pos = pos;
    b->pos = pos;
    a->depth = p->depth;
    b->depth = p->depth;
    a->color = p->color;
    a->flags &= ~2;
    b->flags &= ~2;
    c->flags |= 2;
    d->flags |= 2;
}

void set_relative_pos(NJS_POINT2 *position, TWindowItemTexture *entry) {
    position->x = entry->pos.x - 11.0f;
    position->y = entry->pos.y - 15.0f;
}

void TWindowSubCustomEquip::toggle_action_binding(PaletteAction *tag) {
    TObjPlayer *player;
    ActionPalette *palette;
    s32 row;
    s32 action_slot;
    if ((player = get_player_by_client_id(this->client_index)) == NULL ||
        (palette = player->select_action_palette(0)) == NULL) {
        return;
    }
    row = get_bank_row(this->bank);
    action_slot = get_action_slot_for_cursor(this->cursor_pos);
    if (tag->mode == palette->get_tag_mode(row, action_slot) && tag->slot == palette->get_tag_slot(row, action_slot)) {
        player->set_selected_palette_tag(0, row, action_slot, ACTION_PALETTE_MODE_NONE, 0);
        return;
    }
    remove_duplicate_bindings(tag);
    player->set_selected_palette_tag(0, row, action_slot, (action_palette_mode)tag->mode, tag->slot);
}

void TWindowSubCustomEquip::remove_duplicate_bindings(const PaletteAction *tag) {
    TObjPlayer *player;
    ActionPalette *palette;
    if ((player = get_player_by_client_id(this->client_index)) == NULL ||
        (palette = player->select_action_palette(0)) == NULL) {
        return;
    }
    if (tag->mode == palette->get_tag_mode(0, ACTION_PALETTE_SLOT_A) &&
        tag->slot == palette->get_tag_slot(0, ACTION_PALETTE_SLOT_A)) {
        player->set_selected_palette_tag(0, 0, ACTION_PALETTE_SLOT_A, ACTION_PALETTE_MODE_NONE, 0);
    }
    if (tag->mode == palette->get_tag_mode(0, ACTION_PALETTE_SLOT_B) &&
        tag->slot == palette->get_tag_slot(0, ACTION_PALETTE_SLOT_B)) {
        player->set_selected_palette_tag(0, 0, ACTION_PALETTE_SLOT_B, ACTION_PALETTE_MODE_NONE, 0);
    }
    if (tag->mode == palette->get_tag_mode(0, ACTION_PALETTE_SLOT_X) &&
        tag->slot == palette->get_tag_slot(0, ACTION_PALETTE_SLOT_X)) {
        player->set_selected_palette_tag(0, 0, ACTION_PALETTE_SLOT_X, ACTION_PALETTE_MODE_NONE, 0);
    }
    if (tag->mode == palette->get_tag_mode(1, ACTION_PALETTE_SLOT_A) &&
        tag->slot == palette->get_tag_slot(1, ACTION_PALETTE_SLOT_A)) {
        player->set_selected_palette_tag(0, 1, ACTION_PALETTE_SLOT_A, ACTION_PALETTE_MODE_NONE, 0);
    }
    if (tag->mode == palette->get_tag_mode(1, ACTION_PALETTE_SLOT_B) &&
        tag->slot == palette->get_tag_slot(1, ACTION_PALETTE_SLOT_B)) {
        player->set_selected_palette_tag(0, 1, ACTION_PALETTE_SLOT_B, ACTION_PALETTE_MODE_NONE, 0);
    }
    if (tag->mode == palette->get_tag_mode(1, ACTION_PALETTE_SLOT_X) &&
        tag->slot == palette->get_tag_slot(1, ACTION_PALETTE_SLOT_X)) {
        player->set_selected_palette_tag(0, 1, ACTION_PALETTE_SLOT_X, ACTION_PALETTE_MODE_NONE, 0);
    }
}

// The palette action bound to the slot under the cursor.
void TWindowSubCustomEquip::get_cursor_slot_action(PaletteAction *tag) {
    s32 i;
    TObjPlayer *player;
    s32 action_slot;
    ActionPalette *palette;

    if ((player = get_player_by_client_id(this->client_index)) == NULL ||
        (palette = player->select_action_palette(0)) == NULL) {
        tag->mode = ACTION_PALETTE_MODE_NONE;
        tag->slot = 0;
        return;
    }
    i = get_bank_row(this->bank);
    action_slot = get_action_slot_for_cursor(this->cursor_pos);
    tag->mode = palette->get_tag_mode(i, action_slot);
    tag->slot = (s16)palette->get_tag_slot(i, action_slot);
}

s32 TWindowSubCustomEquip::get_action_slot_for_cursor(u8 cursor) {
    switch ((s8)cursor) {
    case 0:
        return ACTION_PALETTE_SLOT_X;
    case 1:
        return ACTION_PALETTE_SLOT_A;
    case 2:
        break;
    }
    return ACTION_PALETTE_SLOT_B;
}

s32 TWindowSubCustomEquip::get_bank_row(u8 unused_bank) {
    switch ((s8)this->bank) {
    case 0:
        return 0;
    default:
    case 1:
        return 1;
    }
}

void TWindowSubCustomEquip::update_palette_slot(s32 slot, u16 mode, u16 tag_slot) {
    TObjPlayer *pl = get_player_by_client_id(this->client_index);
    TWindowItemTexture *icon;
    TWindowItemNumber *label;
    if (pl != NULL) {
        icon = static_cast<TWindowItemTexture *>(get_array_entry(custom_equip_slot_icon_entries[slot]));
        label = static_cast<TWindowItemNumber *>(get_array_entry(custom_equip_slot_number_entries[slot]));
        if (pl->can_use_palette_action(mode, tag_slot) != 0) {
            icon->color = -1;
        } else {
            icon->color = 0xFF404040;
        }
        draw_action_palette_icon(icon, mode, tag_slot);
        update_palette_item_count_label(label, icon, mode, tag_slot, this->client_index);
    }
}

void TWindowSubCustomEquip::draw_cursor(WindowDrawContext *context) {
    NJS_POINT2 position;
    get_cursor_origin(&position);
    draw_cursor_sprite(0.8f, context, &position, cursor_frame);
}

void TWindowSubCustomEquip::get_cursor_origin(NJS_POINT2 *position) {
    s8 idx;
    if (front_bank == 0) {
        idx = cursor_pos + bank * 3;
    } else {
        idx = cursor_pos + (1 - bank) * 3;
    }
    TWindowItemTexture *entry = static_cast<TWindowItemTexture *>(get_array_entry(custom_equip_slot_icon_entries[idx]));
    set_relative_pos(position, entry);
}

void TWindowSubCustomEquip::draw_cursor_sprite(f32 depth_scale, WindowDrawContext *context, NJS_POINT2 *position,
                                               s32 frame) {
    TexturedQuad r;
    const NJS_POINT2 *t;
    f32 scale;
    if (context->open_tick < 0) {
        return;
    }
    t = &custom_equip_cursor_frame_uv_table[frame & 0xF];
    scale = -1.0f / __fmadds(0.299f, depth_scale, context->depth);
    set_additive_blend();
    begin_screen_draw(1);
    set_texture_list(hud_texlist);
    set_draw_texture_and_color(12, -1);
    r.x0 = position->x + context->inner_position.x;
    r.y0 = position->y + context->inner_position.y;
    r.x1 = 72.32f + r.x0;
    r.y1 = 72.32f + r.y0;
    r.u0 = t->x / 256.0f;
    r.v0 = t->y / 256.0f;
    r.u1 = (64.0f + t->x) / 256.0f;
    r.v1 = (64.0f + t->y) / 256.0f;
    if (context->clip_and_transform_quad(&r) != 0) {
        draw_textured_quad_at_depth(&r.x0, scale);
    }
    end_screen_draw();
    set_default_alpha_blend();
}

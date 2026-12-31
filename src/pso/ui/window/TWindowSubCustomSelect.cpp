#include "types.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/WindowScrollBar.h"
#include "pso/ui/window/TWindowSubCustomEquip.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowActionPalette.h"
#include "pso/ui/window/TWindowItemTexture.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowSubCustomSelect.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerAttackKind.h"
#include "pso/ui/charcreate/CharacterAppearance.h"
#include "pso/system/SoundEffect.h"
#include "pso/ui/window/HeadingEntry.h"
#include "pso/ui/window/TWindowItemNumber.h"
#include "fused.h"
#include "pso/player/PlayerClassFlags.h"
#include "pso/technique/TechniqueId.h"

SubCustomSelectWindowLayout window_sub_custom_select_layout_entries = {
    3,
    1,
    { LAYOUT_RECORD_SPRITE_PART, { 3.0f, 9.0f }, { 56.0f, 47.0f }, 196.0f, 0.0f, 0.2f, 0xFFFFFFFF, &hud_texlist, 1, 4 },
    { LAYOUT_RECORD_SPRITE_PART, { 6.0f, 11.0f }, { 50.0f, 43.0f }, 0.0f, 0.0f, 0.3f, 0xFFFFFFFF, &hud_texlist, 3, 4 },
    { LAYOUT_RECORD_NUMBER, { 0.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 4, 0 },
};
WindowDescriptor TWindowSubCustomSelect::window_settings = {
    { 204.0f, 188.0f },
    50050.0f,
    &window_sub_custom_select_layout_entries,
    0x43,
};

const char *TWindowSubCustomSelect::class_name = "TWindowSubCustomSelect";

PaletteAction *TWindowSubCustomSelect::get_selected_action() {
    return const_cast<PaletteAction *>(&action_table[static_cast<s8>(column) + static_cast<s8>(row) * 3]);
}

void TWindowSubCustomSelect::handle_cancel() {
    if (!is_active()) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->state_flags |= 2;
    }
}

void TWindowSubCustomSelect::handle_decide() {
    play_sound_effect(0x52D01, 0, 0, 0);
    this->state_flags |= 1;
    this->status_display->set_state(HEADING_STATE_DECIDED);
}

#pragma fp_contract on

void TWindowSubCustomSelect::update_list_scroll() {
    NJS_POINT2 range;
    f32 *scroll_y;
    f32 target_y;
    float row_y = FUSED_MUL_ADD(51.0f, (f32)(s8)this->row, 6.0f);
    target_y = 27.0f + row_y;
    target_y -= 81.0f;
    scroll_y = &this->scroll_offset[1];
    *scroll_y = (*scroll_y) + (target_y - (this->scroll_offset[1]));
    range.x = 0.0f;
    range.y = ((this->frame_size.y) - 10.0f) - 16.0f;
    scroll_bar->clamp_offset(scroll_offset, &range);
}

#pragma fp_contract reset

void TWindowSubCustomSelect::handle_grid_navigation() {
    u8 column_now;
    u8 column_wrapped;
    u8 row_now;
    u8 row_wrapped;
    u8 rows;
    ControllerInputContext *window_choice_setting =
        &controller_input_state.controllers[is_player_input_active((s32)this->client_index)];
    if (test_buttons_press_or_repeat_with_cstick(window_choice_setting,
                                                 BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT, 6, 1) ||
        test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard,
                                                 BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT, 6, 1)) {
        play_sound_effect(0x54100, 0, 0, 0);
        if (test_buttons_press_or_repeat_with_cstick(window_choice_setting, BUTTON_UP, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_UP, 6, 1)) {
            this->row = (this->row - 1);
        }
        if (test_buttons_press_or_repeat_with_cstick(window_choice_setting, BUTTON_DOWN, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_DOWN, 6, 1)) {
            this->row = (this->row + 1);
        }
        if (test_buttons_press_or_repeat_with_cstick(window_choice_setting, BUTTON_RIGHT, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_RIGHT, 6, 1)) {
            this->column = (this->column + 1);
        }
        if (test_buttons_press_or_repeat_with_cstick(window_choice_setting, BUTTON_LEFT, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_LEFT, 6, 1)) {
            this->column = (this->column - 1);
        }
        column_now = this->column;
        if ((s8)column_now < 0) {
            this->column = (column_now + 3);
        }
        column_wrapped = this->column;
        if ((s8)column_wrapped >= 3) {
            this->column = (column_wrapped - 3);
        }
        row_now = this->row;
        if ((s8)row_now < 0) {
            this->row = row_now + this->row_count;
        }
        row_wrapped = this->row;
        rows = this->row_count;
        if ((s8)row_wrapped >= (s8)rows) {
            this->row = row_wrapped - rows;
        }
    }
}

#pragma fp_contract on

void TWindowSubCustomSelect::draw_cursor(WindowDrawContext *context) {
    NJS_POINT2 position;
    position.x = FUSED_MUL_ADD(58.0f, (f32)(s8)this->column, 1.0f);
    position.y = __fmadds(51.0f, (f32)(s8)this->row, -5.0f);
    TWindowSubCustomEquip::draw_cursor_sprite(0.4f, context, &position, cursor_frame);
}

#pragma fp_contract reset

void TWindowSubCustomSelect::draw_palette_cells(WindowDrawContext *ctx) {
    u32 i;
    TObjPlayer *p = get_player_by_client_id(this->client_index);
    const PaletteAction *e;
    s16 id;
    s16 sub;
    TWindowItemTexture *icon;
    TWindowItemTexture *background;
    TWindowItemNumber *label;
    f32 y;
    f32 fx;
    f32 fy;
    if (p == NULL) {
        return;
    }
    e = action_table;
    for (i = 0; e->mode != ACTION_PALETTE_MODE_TABLE_END; i++, e++) {
        if (e->mode == ACTION_PALETTE_MODE_NONE) {
            continue;
        }
        fx = 58.0f * (f32)(i % 3);
        fy = 51.0f * (f32)(i / 3);
        y = ctx->inner_position.y + fy;
        if (47.0f + (8.0f + y) < ctx->clip_y0 || 8.0f + y > ctx->clip_y1) {
            continue;
        }
        icon = static_cast<TWindowItemTexture *>(get_array_entry(1));
        background = static_cast<TWindowItemTexture *>(get_array_entry(0));
        label = static_cast<TWindowItemNumber *>(get_array_entry(2));
        icon->pos.x = 12.0f + fx;
        icon->pos.y = 10.0f + fy;
        background->pos.x = 9.0f + fx;
        background->pos.y = 8.0f + fy;
        id = e->mode;
        sub = e->slot;
        if (p->can_use_palette_action(id, sub) != 0) {
            icon->color = -1;
        } else {
            icon->color = 0xFF404040;
        }
        draw_action_palette_icon(icon, id, sub);
        update_palette_item_count_label(label, icon, id, sub, client_index);
        draw_visible_window_entries(this, &entry_list, ctx);
    }
}

void TWindowSubCustomSelect::render() {
    TWindowSubCustomSelect *window_sub_custom_select = this;
    WindowDrawContext *draw_context = window_sub_custom_select->get_draw_context();
    window_sub_custom_select->draw_window_frame(draw_context);
    window_sub_custom_select->draw_palette_cells(draw_context);
    window_sub_custom_select->draw_cursor(draw_context);
    window_sub_custom_select->status_display->render(draw_context);
    draw_window_scrollbar(window_sub_custom_select->scroll_bar, draw_context, window_sub_custom_select->scroll_offset);
}

void TWindowSubCustomSelect::run_task() {
    s32 controller_index = is_player_input_active((s32)this->client_index);
    ControllerInputContext *context;
    if (!(this->window_flags & 2)) {
        this->open_tick = 0x01000000;
    }
    if (!this->is_active()) {
        handle_grid_navigation();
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
    update_list_scroll();
    if ((f32)this->open_tick >= 7.5f) {
        this->status_display->update();
        scroll_bar->increment_counter();
    }
    update_window();
    this->update_window_entry_list(&this->entry_list);
    this->cursor_frame += 1;
}

TWindowSubCustomSelect::~TWindowSubCustomSelect() {
    delete scroll_bar;
    delete status_display;
}

// The palette actions offered per row of 3 cells; ACTION_PALETTE_MODE_TABLE_END ends the list.
// clang-format off
const PaletteAction custom_select_organic_action_table[40] = {
    { ACTION_PALETTE_MODE_ATTACK, PLAYER_ATTACK_KIND_NORMAL }, { ACTION_PALETTE_MODE_ATTACK, PLAYER_ATTACK_KIND_HEAVY }, { ACTION_PALETTE_MODE_ATTACK, PLAYER_ATTACK_KIND_SPECIAL },
    { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_FOIE }, { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_ZONDE }, { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_BARTA },
    { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_GIFOIE }, { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_GIZONDE }, { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_GIBARTA },
    { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_RAFOIE }, { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_RAZONDE }, { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_RABARTA },
    { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_GRANTS }, { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_MEGID }, { ACTION_PALETTE_MODE_NONE, 0 },
    { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_RESTA }, { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_ANTI }, { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_REVERSER },
    { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_SHIFTA }, { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_DEBAND }, { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_JELLEN },
    { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_ZALURE }, { ACTION_PALETTE_MODE_TECHNIQUE, TECHNIQUE_RYUKER }, { ACTION_PALETTE_MODE_NONE, 0 },
    { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_MONOMATE }, { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_DIMATE }, { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_TRIMATE },
    { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_MONOFLUID }, { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_DIFLUID }, { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_TRIFLUID },
    { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_ANTIDOTE }, { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_ANTIPARALYSIS }, { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_SOL_ATOMIZER },
    { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_MOON_ATOMIZER }, { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_STAR_ATOMIZER }, { ACTION_PALETTE_MODE_NONE, 0 },
    { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_TELEPIPE }, { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_TRAP_VISION }, { ACTION_PALETTE_MODE_NONE, 0 },
    { ACTION_PALETTE_MODE_TABLE_END, 0 },
};
const PaletteAction custom_select_android_action_table[19] = {
    { ACTION_PALETTE_MODE_ATTACK, PLAYER_ATTACK_KIND_NORMAL }, { ACTION_PALETTE_MODE_ATTACK, PLAYER_ATTACK_KIND_HEAVY }, { ACTION_PALETTE_MODE_ATTACK, PLAYER_ATTACK_KIND_SPECIAL },
    { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_MONOMATE }, { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_DIMATE }, { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_TRIMATE },
    { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_MOON_ATOMIZER }, { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_STAR_ATOMIZER }, { ACTION_PALETTE_MODE_NONE, 0 },
    { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_TELEPIPE }, { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_SOL_ATOMIZER }, { ACTION_PALETTE_MODE_NONE, 0 },
    { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_FIRE_TRAP }, { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_FREEZE_TRAP }, { ACTION_PALETTE_MODE_NONE, 0 },
    { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_SLOW_TRAP }, { ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_CONFUSE_TRAP }, { ACTION_PALETTE_MODE_NONE, 0 },
    { ACTION_PALETTE_MODE_TABLE_END, 0 },
};
// clang-format on

TWindowSubCustomSelect::TWindowSubCustomSelect(s32 client)
    : TWindowAddition(&TWindowSubCustomSelect::window_settings, static_cast<s16>(client),
                      get_window_layout_position(16)) {
    NJS_POINT2 pos;
    TObjPlayer *player;
    disp_data_part2 *q;
    const PaletteAction *e;
    WindowHeading *o;
    m_name = class_name;
    client_index = client;
    player = get_player_by_client_id(client_index);
    if (player == NULL) {
        return;
    }
    q = &player->appearance;
    if (q == NULL) {
        return;
    }
    if (q->class_flags & CLASS_FLAG_ANDROID) {
        action_table = custom_select_android_action_table;
    } else {
        action_table = custom_select_organic_action_table;
    }
    this->state_flags = 0;
    this->column = 0;
    this->row = 0;
    this->cursor_frame = 0;
    e = action_table;
    this->row_count = 0;
    while (e->mode != ACTION_PALETTE_MODE_TABLE_END) {
        e += 3;
        (this->row_count)++;
    }
    o = new WindowHeading(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ACTION_LIST_TITLE), client_index);
    status_display = o;
    pos.x = 196.0f;
    pos.y = __fmadds(51.0f, (f32)(s8)row_count, 18.0f);
    scroll_bar = new WindowScrollBar(&pos);
}

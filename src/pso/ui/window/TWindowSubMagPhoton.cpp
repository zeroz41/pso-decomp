#include "pso/system/SoundEffect.h"
#include "pso/ui/window/TWindowItemTexture.h"
#include "pso/item/MagStats.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "types.h"
#include "pso/ui/window/TWindowSubMagPhoton.h"
#include "pso/item/TItemData.h"
#include "pso/item/mag/TItemMag.h"
#include "pso/ui/window/TWindowSubCustomEquip.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/system/PadRumble.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowCheckBox.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowActionPalette.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowSubShortCutList.h"
#include "pso/ui/window/TWindowSubOption.h"
#include "pso/boss/darkfalz/TBoss4Type3.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowKeyBoardHard.h"
#include "pso/ui/window/TWindowShortListCtrl.h"
#include "pso/ui/window/TWindowSubQuestBoard.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/vector.h"
#include "pso/system/SoundEffect.h"

extern const s8 photon_blast_slot_order[4] = { 1, 2, 0, 0 };
extern const u8 photon_blast_entry_indices[4] = { 3, 1, 2, 0 };

const char *TWindowSubMagPhoton::class_name = "TWindowSubMagPhoton";

SubMagPhotonWindowLayout window_sub_mag_photon_layout_entries = {
    4,
    1,
    {
        { LAYOUT_RECORD_SPRITE_PART,
          { 14.0f, 19.0f },
          { 150.0f, 107.0f },
          0.0f,
          0.0f,
          0.2f,
          0xFFFFFFFF,
          &hud_texlist,
          2,
          4 },
        { LAYOUT_RECORD_SPRITE_PART,
          { 64.0f, 51.0f },
          { 50.0f, 43.0f },
          0.0f,
          0.0f,
          0.7f,
          0xFFFFFFFF,
          &hud_texlist,
          3,
          4 },
        { LAYOUT_RECORD_SPRITE_PART,
          { 108.0f, 25.0f },
          { 50.0f, 43.0f },
          0.0f,
          0.0f,
          0.7f,
          0xFFFFFFFF,
          &hud_texlist,
          3,
          4 },
        { LAYOUT_RECORD_SPRITE_PART,
          { 20.0f, 77.0f },
          { 50.0f, 43.0f },
          0.0f,
          0.0f,
          0.7f,
          0xFFFFFFFF,
          &hud_texlist,
          3,
          4 },
    },
};
WindowDescriptor TWindowSubMagPhoton::layout_descriptor = {
    { 186.0f, 160.0f },
    50050.0f,
    &window_sub_mag_photon_layout_entries,
    3,
};

TWindowSubMagPhoton::TWindowSubMagPhoton(const NJS_POINT2 *position, TItemData *mag_state, s32 client)
    : TWindowBase(&TWindowSubMagPhoton::layout_descriptor, client, position) {
    m_name = class_name;
    target_position = *position;
    save_position();
    client_index = client;
    mag_item = mag_state;
    result_flags = 0;
    selected_blast_index = 1;
    cursor_frame++;
    init_photon_blast_entries();
}

TWindowSubMagPhoton::~TWindowSubMagPhoton() {}

void TWindowSubMagPhoton::run_task() {
    s32 controller_index = is_player_input_active((s32)this->client_index);
    ControllerInputContext *context;
    if (this->get_active_flag() == 0) {
        update_selection_input();
        context = &controller_input_state.controllers[controller_index];
        if (test_pressed_buttons_with_cstick(context, BUTTON_A) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_A)) {
            play_open_sound();
        }
        if (test_pressed_buttons_with_cstick(context, BUTTON_B) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_B)) {
            handle_cancel();
        }
    }
    update_window();
    this->update_window_entry_list(&this->entry_list);
    this->cursor_frame = (this->cursor_frame + 1);
}

void TWindowSubMagPhoton::render() {
    WindowDrawContext *ctx = draw_default_entry();
    draw_window_frame(ctx);
    draw_visible_window_entries(this, &this->entry_list, ctx);
    draw_cursor(ctx);
}

void TWindowSubMagPhoton::draw_cursor(WindowDrawContext *context) {
    NJS_POINT2 position;
    get_cursor_origin(&position);
    TWindowSubCustomEquip::draw_cursor_sprite(0.8f, context, &position, cursor_frame);
}

void TWindowSubMagPhoton::update_selection_input() {
    u8 index;
    u8 index_after;
    ControllerInputContext *window_choice_setting =
        &controller_input_state.controllers[is_player_input_active((s32)this->client_index)];
    if (test_buttons_press_or_repeat_with_cstick(window_choice_setting,
                                                 BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT, 6, 1) ||
        test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard,
                                                 BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT, 6, 1)) {
        play_sound_effect(0x54100, NULL, 0, 0);
        if (test_buttons_press_or_repeat_with_cstick(window_choice_setting, BUTTON_UP, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_UP, 6, 1)) {
            this->selected_blast_index = (this->selected_blast_index + 1);
        }
        if (test_buttons_press_or_repeat_with_cstick(window_choice_setting, BUTTON_DOWN, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_DOWN, 6, 1)) {
            this->selected_blast_index = (this->selected_blast_index - 1);
        }
        if (test_buttons_press_or_repeat_with_cstick(window_choice_setting, BUTTON_RIGHT, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_RIGHT, 6, 1)) {
            this->selected_blast_index = (this->selected_blast_index + 1);
        }
        if (test_buttons_press_or_repeat_with_cstick(window_choice_setting, BUTTON_LEFT, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_LEFT, 6, 1)) {
            this->selected_blast_index = (this->selected_blast_index - 1);
        }
        index = this->selected_blast_index;
        if ((s8)index < 0) {
            this->selected_blast_index = (index + 3);
        }
        index_after = this->selected_blast_index;
        if ((s8)index_after >= 3) {
            this->selected_blast_index = (index_after - 3);
        }
    }
}

void TWindowSubMagPhoton::play_open_sound() {
    play_sound_effect(0x52D01, 0, 0, 0);
    this->result_flags |= 1;
}

void TWindowSubMagPhoton::handle_cancel() {
    if (get_active_flag() == 0) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->result_flags |= 2;
    }
}

void TWindowSubMagPhoton::init_photon_blast_entries() {
    MagStats stats;
    s32 i;
    stats.init();
    mag_item->deserialize_mag(&stats);
    for (i = 0; i < 3; i++) {
        s32 blast = stats.get_photon_blast(i);
        photon_blasts[photon_blast_slot_order[i]] = blast;
        TWindowItemTexture *e = static_cast<TWindowItemTexture *>(this->get_array_entry(i + 1));
        if (blast != -1) {
            draw_action_palette_icon(e, ACTION_PALETTE_MODE_PHOTON_BLAST, blast);
        } else {
            draw_action_palette_icon(e, ACTION_PALETTE_MODE_NONE, 0);
        }
    }
}

void TWindowSubMagPhoton::get_cursor_origin(NJS_POINT2 *position) {
    TWindowItemTexture *entry = static_cast<TWindowItemTexture *>(
        get_array_entry(photon_blast_entry_indices[static_cast<s8>(selected_blast_index)]));
    set_relative_pos(position, entry);
}

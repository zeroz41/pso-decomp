#include "pso/system/SoundEffect.h"
#include "types.h"
#include <ginja/ChunkMaterialState.h>
#include <ginja/ScreenQuadDraw.h>
#include <ginja/ModelDrawContext.h>
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/TextureState.h>
#include "pso/ui/frontend/TAdPlyPltAnimCtrlGC.h"
#include "pso/ui/frontend/TAdChrSelPlyPlateGC.h"
#include "pso/ui/frontend/TAdSelectCurGC.h"
#include "pso/ui/frontend/TAdTitleTexGC.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/vector.h"
#include "ArrayCount.h"
#include "fused.h"
#include "pso/system/ControllerInputState.h"

extern s32 multi_ply_chr_select_slot_table[][5];
NJS_TEXLIST *chr_sel_plate_texlist;
NJS_TEXLIST *chr_sel_plate_cursor_texture_list;

s32 multi_ply_chr_select_player_slot[4] = {
    0,
    0,
    0,
    0,
};
s32 TAdMultiPlyChrSelectGC::selected_slot_order[4] = {
    0,
    0,
    0,
    0,
};
s32 multi_ply_chr_select_slot_table[6][5] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
s32 multi_ply_chr_select_tag_shown[4] = {
    0,
    0,
    0,
    0,
};
f32 multi_ply_chr_select_tag_alpha[4] = {
    0,
    0,
    0,
    0,
};
s32 multiplayer_controller_device_codes[4] = {
    0,
    6,
    12,
    18,
};

const s32 multi_ply_chr_select_default_slot_table[6][5] = {
    { 0, 0, 0, 0, 0 }, { 0, 1, 1, 0, 0 }, { 0, 1, 1, 0, 0 }, { 0, 1, 1, 0, 0 }, { 0, 1, -1, 0, 0 }, { 0, 0, 0, 0, 0 },
};
const CursorJump multi_chr_select_cursor_jump_table[6][5] = {
    { { 0, 0, 0, 0 }, { 4, 0, 0, 0 }, { 3, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 2, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, -2 }, { 0, 0, 0, 0 } },
    { { 0, 0, 2, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, -2 }, { 0, 0, 0, 0 } },
    { { 0, 0, 2, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, -2 }, { 0, 0, 0, 0 } },
    { { 0, 0, 2, 0 }, { 0, 0, 0, 0 }, { 0, -3, 0, -1 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
    { { 0, 0, 0, 0 }, { 0, -4, 0, 0 }, { 0, -4, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
};
const f32 multi_ply_chr_select_tag_size[2] = { 180.0f, 38.0f };

const char *TAdChrSelPlyPlateGC::name = "TAdChrSelPlyPlateGC";

#define CAPTURED_ACTIVE_PLAYER_CONTROLLER                                                                              \
    (&controller_physical_port_bank.controllers[TAdMultiPlyChrSelectGC::captured_active_player])
#define ACTIVE_PLAYER_CONTROLLER (&controller_physical_port_bank.controllers[multi_ply_chr_select_active_player])

int multi_ply_chr_select_active_player;
s32 TAdMultiPlyChrSelectGC::select_mode;
s32 TAdMultiPlyChrSelectGC::captured_active_player;
TAdChrSelPlyPlateGC *ad_chr_sel_ply_plate_instance;

NJS_TEXLIST *get_player_tex_texture_list(void) {
    return player_tex_texture_list_ptr;
}

NJS_TEXLIST *TAdChrSelPlyPlateGC::get_cursor_texture_list() {
    return menu_selection_cursor_texture_list;
}

TAdPlyPltAnimCtrlGC *TAdMultiPlyChrSelectGC::get_plate_anim_ctrl() {
    return plyplt_anim_ctrl_instance;
}

TAdMultiPlyChrSelectGC *TAdMultiPlyChrSelectGC::get_instance() {
    return instance;
}

TAdMultiPlyChrSelectGC::state_id TAdMultiPlyChrSelectGC::get_current_state() {
    return state;
}

TAdChrSelPlyPlateGC *TAdChrSelPlyPlateGC::create_singleton(TObject *parent, vec2f *pos) {
    if (ad_chr_sel_ply_plate_instance != NULL) {
        return NULL;
    }
    ad_chr_sel_ply_plate_instance = new TAdChrSelPlyPlateGC(parent, pos);
    return ad_chr_sel_ply_plate_instance;
}

TAdChrSelPlyPlateGC::TAdChrSelPlyPlateGC(TObject *parent, vec2f *pos) : TObject(parent) {
    u32 i;
    u32 j;
    m_name = name;
    chr_sel_plate_texlist = get_player_tex_texture_list();
    chr_sel_plate_cursor_texture_list = get_cursor_texture_list();
    TAdMultiPlyChrSelectGC::select_mode = TAdMultiPlyChrSelectGC::SELECT_MODE_PLATES;
    copy_vec2(&this->pos, pos);
    frame_counter = -1;
    captured_card_index = 0;
    TAdMultiPlyChrSelectGC::captured_active_player = 0;
    multi_ply_chr_select_active_player = 0;
    cursor_col = 0;
    unk_4f0 = 0;
    unk_4f4 = 0;
    selection = 0;
    ready = 0;
    ready_count = multi_ply_chr_select_active_player;
    accepting_input = 1;
    update_cell_uvs();
    for (i = 0; i < ARRAY_COUNT(cursor_color); i++) {
        for (j = 0; j < ARRAY_COUNT(slot_count); j++) {
            cursor_color[i][j] = 0;
            cursor_alpha[i][j] = 0;
            slot_active[i][j] = 0;
            sel[i][j] = 0;
            slot_count[j] = 0;
        }
        multi_ply_chr_select_tag_shown[i] = 0;
        multi_ply_chr_select_tag_alpha[i] = 0.0f;
    }
    TAdMultiPlyChrSelectGC::reset_slot_selection_table();
    TAdPlyPltAnimCtrlGC::get_instance(tl_clipout);
}

TAdChrSelPlyPlateGC::~TAdChrSelPlyPlateGC() {
    if (ad_chr_sel_ply_plate_instance != NULL) {
        ad_chr_sel_ply_plate_instance = NULL;
    }
}

void TAdChrSelPlyPlateGC::run_task() {
    u32 i;
    u32 j;
    u32 k;
    if (!TAdMultiPlyChrSelectGC::is_controller_connected(TAdMultiPlyChrSelectGC::get_clamped_cursor()) &&
        ready_count < TAdMultiPlyChrSelectGC::count_ready()) {
        multi_ply_chr_select_active_player = find_active_slot();
        switch (TAdMultiPlyChrSelectGC::select_mode) {
        case TAdMultiPlyChrSelectGC::SELECT_MODE_SLOT_B:
            break;
        case TAdMultiPlyChrSelectGC::SELECT_MODE_PLATES: {
            u32 buf[2];
            find_first_open_cell(buf);
            cursor_col = buf[1] - 1;
            sel[multi_ply_chr_select_active_player][cursor_col] = buf[0] - 1;
            break;
        }
        }
    }
    if (!TAdMultiPlyChrSelectGC::is_controller_connected(0) || TAdMultiPlyChrSelectGC::count_ready() < 2) {
        accepting_input = 0;
    } else {
        accepting_input = 1;
    }
    if (accepting_input != 0) {
        switch (TAdMultiPlyChrSelectGC::select_mode) {
        case TAdMultiPlyChrSelectGC::SELECT_MODE_PLATES:
            handle_dpad_input();
            if (TAdMultiPlyChrSelectGC::get_clamped_cursor() == 3 && is_multiplayer_character_slot_selected(3)) {
                s32 n = TAdMultiPlyChrSelectGC::count_ready();
                if (TAdMultiPlyChrSelectGC::count_selected_slots() < n) {
                    multi_ply_chr_select_active_player = find_active_slot();
                }
            }
            break;
        case TAdMultiPlyChrSelectGC::SELECT_MODE_SLOT_B:
            update_option_cursor();
            break;
        }
    }
    confirm_pressed = 0;
    if (accepting_input != 0) {
        for (i = 0; i < ARRAY_COUNT(controller_physical_port_bank.controllers); i++) {
            if (test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[i], BUTTON_START) &&
                TAdMultiPlyChrSelectGC::count_selected_slots() > 0) {
                confirm_pressed = 1;
            }
        }
    }
    for (k = 0; k < ARRAY_COUNT(cursor_alpha); k++) {
        for (j = 0; j < ARRAY_COUNT(cursor_alpha[0]); j++) {
            cursor_alpha[k][j] -= 0x16;
            if (cursor_alpha[k][j] < 0) {
                cursor_alpha[k][j] = 0;
            }
        }
    }
    cursor_alpha[sel[multi_ply_chr_select_active_player][cursor_col]][cursor_col] = 0xFF;
    for (i = 0; i < ARRAY_COUNT(cursor_color); i++) {
        for (j = 0; j < ARRAY_COUNT(cursor_color[0]); j++) {
            cursor_color[i][j] = (cursor_alpha[i][j] << 24) | 0xFFFFFF;
        }
    }
    if (ready != 0) {
        selection = 0;
        ready = 0;
    }
    ready_count = TAdMultiPlyChrSelectGC::count_ready();
}

s32 TAdChrSelPlyPlateGC::find_active_slot() {
    s32 slot;
    for (slot = 0; slot < 4; slot++) {
        if (TAdMultiPlyChrSelectGC::is_controller_connected(slot) && !is_multiplayer_character_slot_selected(slot)) {
            return slot;
        }
    }
    return 3;
}

void TAdMultiPlyChrSelectGC::reset_slot_selections() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(multi_ply_chr_select_player_slot); i++) {
        multi_ply_chr_select_player_slot[i] = -1;
        selected_slot_order[i] = -1;
    }
    reset_slot_selection_table();
    multi_ply_chr_select_active_player = 0;
}

s32 TAdMultiPlyChrSelectGC::get_clamped_cursor() {
    if ((multi_ply_chr_select_active_player < 0) || (multi_ply_chr_select_active_player > 3)) {
        multi_ply_chr_select_active_player = 0;
    }
    return multi_ply_chr_select_active_player;
}

void add_selected_slot() {
    s32 i;
    if (multi_ply_chr_select_active_player < 0 || (u32)multi_ply_chr_select_active_player >= 4) {
        multi_ply_chr_select_active_player = 0;
    }
    for (i = 0; i < ARRAY_COUNT(TAdMultiPlyChrSelectGC::selected_slot_order); i++) {
        if (TAdMultiPlyChrSelectGC::selected_slot_order[i] == -1) {
            TAdMultiPlyChrSelectGC::selected_slot_order[i] = multi_ply_chr_select_active_player;
            return;
        }
    }
    TAdMultiPlyChrSelectGC::selected_slot_order[3] = multi_ply_chr_select_active_player;
}

s32 TAdMultiPlyChrSelectGC::get_last_selected_player(void) {
    s32 i;
    s32 slot;
    if (multi_ply_chr_select_active_player < 0 || (u32)multi_ply_chr_select_active_player >= 4) {
        multi_ply_chr_select_active_player = 0;
    }
    for (i = ARRAY_COUNT(selected_slot_order) - 1; i >= 0; i--) {
        slot = selected_slot_order[i];
        if (slot != -1) {
            s32 result = slot;
            if (result < 0 || (u32)result > 4) {
                result = 0;
            }
            return result;
        }
    }
    return 0;
}

void TAdMultiPlyChrSelectGC::remove_selected_slot(s32 slot) {
    u32 i;
    u32 j;
    for (i = 0; i < ARRAY_COUNT(selected_slot_order); i++) {
        if (slot == selected_slot_order[i]) {
            for (j = i; j < ARRAY_COUNT(selected_slot_order); j++) {
                if (j < ARRAY_COUNT(selected_slot_order) - 1) {
                    selected_slot_order[j] = selected_slot_order[j + 1];
                }
            }
            selected_slot_order[ARRAY_COUNT(selected_slot_order) - 1] = -1;
            return;
        }
    }
}

s32 TAdMultiPlyChrSelectGC::is_controller_connected(s32 port) {
    if ((port < 0) || (port > ARRAY_COUNT(multiplayer_controller_device_codes) - 1)) {
        return 0;
    }
    return *(s32 *)((s8 *)(*(s32 **)((s8 *)get_pad_slot(multiplayer_controller_device_codes[port]) + 0x30)) + 0) & 1;
}

void TAdChrSelPlyPlateGC::show_selected_slot_tags() {
    s32 i;
    s32 c;
    s32 r;
    u32 cell[2];
    f32 top;
    f32 bottom;
    for (i = 0; i < sizeof(multi_ply_chr_select_tag_shown) / sizeof(multi_ply_chr_select_tag_shown[0]); i++) {
        if (is_multiplayer_character_slot_selected(i)) {
            multi_ply_chr_select_tag_shown[i] = 1;
            TAdMultiPlyChrSelectGC::split_slot_index(i, &c, &r);
            quad[i + 4][0].x = quad[r][c].x;
            quad[i + 4][0].z = quad[r][c].z;
            quad[i + 4][0].y = quad[r][c].y;
            quad[i + 4][0].w = quad[r][c].w;
            quad[i + 4][0].u0 = 0.0f;
            top = i * multi_ply_chr_select_tag_size[1];
            quad[i + 4][0].v0 = top / 256.0f;
            quad[i + 4][0].u1 = multi_ply_chr_select_tag_size[0] / 256.0f;
            bottom = __fmadds(i, multi_ply_chr_select_tag_size[1], multi_ply_chr_select_tag_size[1]);
            quad[i + 4][0].v1 = bottom / 256.0f;
            s32 row = r + 1;
            s32 col = c + 1;
            multi_ply_chr_select_slot_table[row][col] = -1;
        }
    }
    multi_ply_chr_select_active_player = find_active_slot();
    find_first_open_cell(cell);
    cursor_col = cell[1] - 1;
    sel[multi_ply_chr_select_active_player][cursor_col] = cell[0] - 1;
}

void TAdMultiPlyChrSelectGC::deselect_slot(s32 slot) {
    s32 c;
    s32 r;
    multi_ply_chr_select_tag_shown[slot] = 0;
    multi_ply_chr_select_tag_alpha[slot] = 0.0f;
    split_slot_index(slot, &c, &r);
    s32 ri = r + 1;
    s32 ci = c + 1;
    multi_ply_chr_select_slot_table[ri][ci] = multi_ply_chr_select_default_slot_table[ri][ci];
    multi_ply_chr_select_player_slot[slot] = -1;
    remove_selected_slot(slot);
}

s32 TAdMultiPlyChrSelectGC::get_multiplayer_character_slot(s32 slot) {
    s32 value;
    s32 clamped;
    clamped = slot;
    if ((clamped > ARRAY_COUNT(multi_ply_chr_select_player_slot) - 1) || (clamped < 0)) {
        clamped = ARRAY_COUNT(multi_ply_chr_select_player_slot) - 1;
    }
    value = multi_ply_chr_select_player_slot[clamped];
    if (value == -1) {
        return 0;
    }
    return value;
}

s32 TAdMultiPlyChrSelectGC::count_selected_slots(void) {
    s32 n = 0;
    s32 i;
    for (i = 0; i < ARRAY_COUNT(multi_ply_chr_select_player_slot); i++) {
        if (multi_ply_chr_select_player_slot[i] != -1)
            n++;
    }
    return n;
}

s32 TAdMultiPlyChrSelectGC::count_ready() {
    s32 count;
    s32 i;
    count = 0;
    i = 0;
    do {
        if (is_controller_connected(i)) {
            count += 1;
        }
        i += 1;
    } while (i < 4);
    return count;
}

s32 is_multiplayer_character_slot_selected(s32 slot) {
    if ((slot < 0) || ((u32)slot > 3U)) {
        return 0;
    }
    if (multi_ply_chr_select_player_slot[slot] == -1) {
        return 0;
    }
    return 1;
}

s32 is_selection_confirmed() {
    if (is_multi_chr_select_slot_chosen()) {
        if (TAdMultiPlyChrSelectGC::count_selected_slots() > 0) {
            return TAdMultiPlyChrSelectGC::get_last_selected_player();
        }
        return 0;
    }
    return 0;
}

s32 get_status_window_port() {
    s32 active_player = multi_ply_chr_select_active_player;
    if (active_player == 0) {
        return 0;
    }
    switch ((s32)TAdMultiPlyChrSelectGC::select_mode) {
    case TAdMultiPlyChrSelectGC::SELECT_MODE_PLATES:
        return active_player;
    case TAdMultiPlyChrSelectGC::SELECT_MODE_SLOT_B:
        return (s32)TAdMultiPlyChrSelectGC::captured_active_player;
    default:
        return 0;
    }
}

void TAdMultiPlyChrSelectGC::init() {
    multi_ply_chr_select_active_player = get_last_selected_player();
    deselect_slot(get_last_selected_player());
}

void TAdChrSelPlyPlateGC::handle_dpad_input() {
    s32 n;
    s32 m;
    frame_counter++;
    update_cell_uvs();
    n = TAdMultiPlyChrSelectGC::count_ready();
    m = TAdMultiPlyChrSelectGC::count_selected_slots();
    if (m != n && slot_count[cursor_col] != 0 && selection == 0) {
        if (test_buttons_press_or_repeat_with_sticks(ACTIVE_PLAYER_CONTROLLER, BUTTON_UP, 6, 1)) {
            move_cursor(cursor_col, sel[multi_ply_chr_select_active_player][cursor_col], 0, -1, slot_count[cursor_col]);
        }
        if (test_buttons_press_or_repeat_with_sticks(ACTIVE_PLAYER_CONTROLLER, BUTTON_DOWN, 6, 1)) {
            move_cursor(cursor_col, sel[multi_ply_chr_select_active_player][cursor_col], 0, 1, slot_count[cursor_col]);
        }
        if (test_buttons_press_or_repeat_with_sticks(ACTIVE_PLAYER_CONTROLLER, BUTTON_RIGHT, 6, 1)) {
            move_cursor(cursor_col, sel[multi_ply_chr_select_active_player][cursor_col], 1, 0, 2);
        }
        if (test_buttons_press_or_repeat_with_sticks(ACTIVE_PLAYER_CONTROLLER, BUTTON_LEFT, 6, 1)) {
            move_cursor(cursor_col, sel[multi_ply_chr_select_active_player][cursor_col], -1, 0, 2);
        }
    }
    if (test_pressed_buttons_with_cstick(ACTIVE_PLAYER_CONTROLLER, BUTTON_A) && selection == 0) {
        selection = 1;
    }
}

void TAdChrSelPlyPlateGC::update_option_cursor() {
    frame_counter++;
    update_cell_uvs();
    if (slot_count[cursor_col] != 0 && selection == 0) {
        if (test_buttons_press_or_repeat_with_sticks(CAPTURED_ACTIVE_PLAYER_CONTROLLER, BUTTON_UP, 6, 1)) {
            play_sound_effect(0x54100, 0, 0, 0);
            sel[multi_ply_chr_select_active_player][cursor_col]--;
        }
        if (test_buttons_press_or_repeat_with_sticks(CAPTURED_ACTIVE_PLAYER_CONTROLLER, BUTTON_DOWN, 6, 1)) {
            play_sound_effect(0x54100, 0, 0, 0);
            sel[multi_ply_chr_select_active_player][cursor_col]++;
        }
        if (sel[multi_ply_chr_select_active_player][cursor_col] > slot_count[cursor_col] - 1) {
            sel[multi_ply_chr_select_active_player][cursor_col] = 0;
        }
        if (sel[multi_ply_chr_select_active_player][cursor_col] < 0) {
            sel[multi_ply_chr_select_active_player][cursor_col] = slot_count[cursor_col] - 1;
        }
    }
    if (test_pressed_buttons_with_cstick(CAPTURED_ACTIVE_PLAYER_CONTROLLER, BUTTON_A) && selection == 0) {
        selection = 1;
    }
}

void TAdChrSelPlyPlateGC::update_cell_uvs() {
    u32 i;
    u32 j;
    s32 cnt;
    s32 idx;
    f32 uu;
    f32 a;
    f32 b;

    /* Per-player 4x3 grid of selection quads: cell texture coords scale the shared
       (u,v) page, with the active-slot column clamped to 3. */
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            cnt = multi_ply_chr_select_active_player;
            uu = 0.0f;
            idx = 3;
            if (cnt < 4) {
                idx = cnt;
            }
            /* The identity
               i++/i-- pair between the v0 and u1 stores is load-bearing: it
               re-ties the allocator onto orig's row-pointer/clamp numbering. */
            quad[i][j].u0 = uu;
            a = 38.0f * (f32)idx;
            b = 38.0f + a;
            quad[i][j].v0 = a / 256.0f;
            i++;
            i--;
            quad[i][j].u1 = 0.703125f;
            quad[i][j].v1 = b / 256.0f;
        }
    }

    /* Fixed home slots for the trailing (unpaired) columns. */
    cursor[0][4] = 0.0625f;
    cursor[0][5] = 0.875f;
    cursor[0][6] = 0.125f;
    cursor[0][7] = 0.9453125f;
    cursor[1][4] = 0.0f;
    cursor[1][5] = 0.875f;
    cursor[1][6] = 0.0625f;
    cursor[1][7] = 0.9453125f;
    cursor[2][4] = 0.125f;
    cursor[2][5] = 0.875f;
    cursor[2][6] = 0.1875f;
    cursor[2][7] = 0.9453125f;
}

void TAdChrSelPlyPlateGC::move_cursor(s32 x_, s32 y_, s32 dx, s32 dy, s32 depth) {
    s32 x = x_;
    s32 y = y_;
    s32 dir;
    s32 nx;
    s32 ny;
    s32 cnt;
    s32 k;
    x++;
    y++;
    if (dy == -1)
        dir = CHR_SEL_PLATE_CURSOR_UP;
    if (dy == 1)
        dir = CHR_SEL_PLATE_CURSOR_DOWN;
    if (dx == -1)
        dir = CHR_SEL_PLATE_CURSOR_LEFT;
    if (dx == 1)
        dir = CHR_SEL_PLATE_CURSOR_RIGHT;
    ny = y + dy;
    nx = x + dx;
    if (multi_ply_chr_select_slot_table[ny][nx] == 1) {
        x += dx;
        y += dy;
        play_sound_effect(0x54100, NULL, 0, 0);
        cursor_col = x - 1;
        sel[multi_ply_chr_select_active_player][cursor_col] = y - 1;
        return;
    }
    if (multi_ply_chr_select_slot_table[ny][nx] == 0) {
        CursorJump j = multi_chr_select_cursor_jump_table[ny][nx];
        switch (dir) {
        case CHR_SEL_PLATE_CURSOR_UP:
        case CHR_SEL_PLATE_CURSOR_DOWN:
            ny += j.v[dir];
            break;
        case CHR_SEL_PLATE_CURSOR_LEFT:
        case CHR_SEL_PLATE_CURSOR_RIGHT:
            nx += j.v[dir];
            break;
        }
        ny -= dy;
        nx -= dx;
        move_cursor(nx - 1, ny - 1, dx, dy, depth - 1);
        return;
    }
    if (multi_ply_chr_select_slot_table[ny][nx] == -1) {
        if (dy != 0) {
            cnt = 0;
            for (k = 0; k < 4; k++) {
                if (multi_ply_chr_select_slot_table[k + 1][cursor_col + 1] == -1) {
                    cnt++;
                }
            }
            if (cnt == 4) {
                nx = 3 - x;
                move_cursor(nx - 1, y - 1, dx, dy, 4);
            } else {
                move_cursor(nx - 1, ny - 1, dx, dy, 4);
            }
            return;
        }
        cnt = 0;
        for (k = 0; k < 4; k++) {
            if (multi_ply_chr_select_slot_table[k + 1][nx] == -1) {
                cnt++;
            }
        }
        if (cnt == 4) {
            return;
        }
        switch (x) {
        case 0:
            nx = 1;
            break;
        case 3:
            nx = 2;
            break;
        default:
            nx = 3 - x;
            break;
        }
        if (y < 3) {
            ny = 0;
            dx = 0;
            dy = 1;
        } else {
            ny = 5;
            dx = 0;
            dy = -1;
        }
        move_cursor(nx - 1, ny - 1, dx, dy, 4);
    }
}

void TAdChrSelPlyPlateGC::find_first_open_cell(u32 *cell) {
    u32 p;
    s32 q;
    for (p = 1; p < 3; p++) {
        for (q = 1; q < 5; q++) {
            if (multi_ply_chr_select_slot_table[q][p] == 1) {
                cell[0] = q;
                cell[1] = p;
                return;
            }
        }
    }
}

void TAdMultiPlyChrSelectGC::split_slot_index(s32 slot_index, s32 *out_cursor_column, s32 *out_card_slot) {
    s32 slot;
    slot = get_multiplayer_character_slot(slot_index);
    *out_cursor_column = slot > 3;
    if (slot > 3) {
        slot -= 4;
    }
    *out_card_slot = slot;
}

void TAdMultiPlyChrSelectGC::reset_slot_selection_table() {
    u32 i;
    s32 j;
    for (i = 0; i < ARRAY_COUNT(multi_ply_chr_select_slot_table); i++) {
        for (j = 0; j < ARRAY_COUNT(multi_ply_chr_select_slot_table[0]); j++) {
            multi_ply_chr_select_slot_table[i][j] = multi_ply_chr_select_default_slot_table[i][j];
        }
    }
}

void TAdChrSelPlyPlateGC::add_slot_position(const NJS_POINT2 *src, s32 col) {
    if ((u32)slot_count[col] < 4) {
        copy_vec2(&home[slot_count[col]][col], const_cast<NJS_POINT2 *>(src));
        quad[slot_count[col]][col].x = home[slot_count[col]][col].x;
        quad[slot_count[col]][col].y = home[slot_count[col]][col].y;
        quad[slot_count[col]][col].z = home[slot_count[col]][col].x + pos.x;
        quad[slot_count[col]][col].w = home[slot_count[col]][col].y + pos.y;
        cursor_alpha[slot_count[col]][col] = 0;
        slot_active[slot_count[col]][col] = 1;
        slot_count[col]++;
    }
}

void TAdChrSelPlyPlateGC::clear_slot_entries(s32 column) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(cursor_alpha); i++) {
        cursor_alpha[i][column] = 0;
        multi_ply_chr_select_tag_alpha[i] = 0.0f;
        slot_active[i][column] = 0;
    }
    slot_count[column] = 0;
}

void TAdChrSelPlyPlateGC::init_slot_position(const NJS_POINT2 *position, s32 row, s32 column) {
    copy_vec2(&home[row][column], const_cast<NJS_POINT2 *>(position));
    quad[row][column].x = home[row][column].x;
    quad[row][column].y = home[row][column].y;
    quad[row][column].x = home[row][column].x + pos.x;
    quad[row][column].y = home[row][column].y + pos.y;
    cursor_alpha[row][column] = 0;
}

void TAdChrSelPlyPlateGC::select_slot_at_cursor() {
    u32 cell[2];
    f32 top;
    f32 bottom;
    s32 row = sel[multi_ply_chr_select_active_player][cursor_col] + 1;
    s32 col = cursor_col + 1;
    if (multi_ply_chr_select_slot_table[row][col] == -1) {
        play_sound_effect(0x53F06, 0, 0, 0);
        return;
    }
    multi_ply_chr_select_tag_shown[multi_ply_chr_select_active_player] = 1;
    multi_ply_chr_select_slot_table[row][col] = -1;
    multi_ply_chr_select_player_slot[multi_ply_chr_select_active_player] =
        sel[multi_ply_chr_select_active_player][cursor_col] + cursor_col * 4;
    quad[multi_ply_chr_select_active_player + 4][0].x =
        quad[sel[multi_ply_chr_select_active_player][cursor_col]][cursor_col].x;
    quad[multi_ply_chr_select_active_player + 4][0].z =
        quad[sel[multi_ply_chr_select_active_player][cursor_col]][cursor_col].z;
    quad[multi_ply_chr_select_active_player + 4][0].y =
        quad[sel[multi_ply_chr_select_active_player][cursor_col]][cursor_col].y;
    quad[multi_ply_chr_select_active_player + 4][0].w =
        quad[sel[multi_ply_chr_select_active_player][cursor_col]][cursor_col].w;
    quad[multi_ply_chr_select_active_player + 4][0].u0 = 0.0f;
    top = multi_ply_chr_select_active_player * multi_ply_chr_select_tag_size[1];
    quad[multi_ply_chr_select_active_player + 4][0].v0 = top / 256.0f;
    quad[multi_ply_chr_select_active_player + 4][0].u1 = multi_ply_chr_select_tag_size[0] / 256.0f;
    bottom = __fmadds(multi_ply_chr_select_active_player, multi_ply_chr_select_tag_size[1],
                      multi_ply_chr_select_tag_size[1]);
    quad[multi_ply_chr_select_active_player + 4][0].v1 = bottom / 256.0f;
    cursor_alpha[sel[multi_ply_chr_select_active_player][cursor_col]][cursor_col] = 0;
    add_selected_slot();
    multi_ply_chr_select_active_player = find_active_slot();
    find_first_open_cell(cell);
    cursor_col = cell[1] - 1;
    sel[multi_ply_chr_select_active_player][cursor_col] = cell[0] - 1;
}

void TAdChrSelPlyPlateGC::start_selected_slot_anim() {
    NJS_POINT2 pos;
    TAdPlyPltAnimCtrlGC *anim;
    pos.x = quad[sel[multi_ply_chr_select_active_player][cursor_col]][cursor_col].x;
    pos.y = quad[sel[multi_ply_chr_select_active_player][cursor_col]][cursor_col].y;
    anim = TAdMultiPlyChrSelectGC::get_plate_anim_ctrl();
    if (anim != NULL) {
        anim->init(&pos);
    }
}

void TAdChrSelPlyPlateGC::reset_cursor_state() {
    u32 i;
    s32 j;
    for (i = 0; i < ARRAY_COUNT(multi_ply_chr_select_tag_shown); i++) {
        multi_ply_chr_select_tag_shown[i] = 0;
        multi_ply_chr_select_tag_alpha[i] = 0.0f;
        for (j = 0; j < ARRAY_COUNT(slot_count); j++) {
            slot_active[i][j] = 0;
            slot_count[j] = 0;
        }
    }
    multi_ply_chr_select_active_player = 0;
    confirm_pressed = 0;
}

u32 get_multiplayer_controller_active_index(int index) {
    int missing;
    int i;
    int connected;
    missing = 0;
    for (i = 0; i < index + 1; i = i + 1) {
        connected = TAdMultiPlyChrSelectGC::is_controller_connected(i);
        if (connected == 0) {
            missing += 1;
        }
    }
    return index - missing & ~(index - missing >> 31);
}

void TAdChrSelPlyPlateGC::render() {
    if (TMainTask::get_render_pass() != 1) {
        draw_selection_cursors();
        switch ((s32)TAdMultiPlyChrSelectGC::select_mode) {
        case TAdMultiPlyChrSelectGC::SELECT_MODE_PLATES:
            draw_slot_tags();
            return;
        case TAdMultiPlyChrSelectGC::SELECT_MODE_SLOT_B:
            draw_slot_tags_shifted();
            break;
        }
    }
}

void TAdChrSelPlyPlateGC::draw_selection_cursors() {
    u32 i;
    u32 j;
    s32 n;
    s32 m;
    if (TAdMultiPlyChrSelectGC::select_mode == TAdMultiPlyChrSelectGC::SELECT_MODE_PLATES) {
        n = TAdMultiPlyChrSelectGC::count_ready();
        m = TAdMultiPlyChrSelectGC::count_selected_slots();
        if (m == n) {
            return;
        }
    }
    if (TAdMultiPlyChrSelectGC::select_mode == TAdMultiPlyChrSelectGC::SELECT_MODE_SLOT_B) {
        TAdMultiPlyChrSelectGC::get_instance();
        if (TAdMultiPlyChrSelectGC::get_instance()->get_current_state() <
            TAdMultiPlyChrSelectGC::STATE_ADD_SLOT_B_POSITIONS) {
            return;
        }
    }
    for (i = 0; i < ARRAY_COUNT(slot_active); i++) {
        for (j = 0; j < ARRAY_COUNT(slot_active[0]); j++) {
            if (slot_active[i][j] != 0) {
                cursor[0][0] = 16.0f + quad[i][j].x;
                cursor[0][2] = quad[i][j].z - 16.0f;
                cursor[0][1] = quad[i][j].y;
                cursor[0][3] = quad[i][j].w;
                cursor[1][0] = quad[i][j].x;
                cursor[1][2] = 16.0f + cursor[1][0];
                cursor[1][1] = quad[i][j].y;
                cursor[1][3] = quad[i][j].w;
                cursor[2][0] = quad[i][j].z - 16.0f;
                cursor[2][2] = 16.0f + cursor[2][0];
                cursor[2][1] = quad[i][j].y;
                cursor[2][3] = quad[i][j].w;
                set_color_blending_mode(0, 8);
                set_color_blending_mode(1, 10);
                begin_screen_draw(1);
                set_texture_list(chr_sel_plate_cursor_texture_list);
                set_draw_texture_and_color(0, cursor_color[i][j]);
                draw_textured_quad_at_depth(cursor[0], 0.53f);
                draw_textured_quad_at_depth(cursor[1], 0.53f);
                draw_textured_quad_at_depth(cursor[2], 0.53f);
                end_screen_draw();
                set_color_blending_mode(0, 8);
                set_color_blending_mode(1, 6);
            }
        }
    }
}

void TAdChrSelPlyPlateGC::draw_slot_tags() {
    u32 i;
    for (i = 0; i < ARRAY_COUNT(multi_ply_chr_select_tag_shown); i++) {
        if (multi_ply_chr_select_tag_shown[i] == 1) {
            s32 alpha = (s32)__fmadds(255.0f, multi_ply_chr_select_tag_alpha[i], 0.5f);
            begin_screen_draw(1);
            set_texture_list(chr_sel_plate_texlist);
            set_draw_texture_and_color(0, (alpha << 24) | 0xFFFFFF);
            draw_textured_quad_at_depth(&quad[i + 4][0].x, 0.54f);
            end_screen_draw();
            multi_ply_chr_select_tag_alpha[i] += 0.16666667f;
            multi_ply_chr_select_tag_alpha[i] =
                multi_ply_chr_select_tag_alpha[i] >= 1.0f ? 1.0f : multi_ply_chr_select_tag_alpha[i];
        }
    }
}

#pragma fp_contract on

void TAdChrSelPlyPlateGC::draw_slot_tags_shifted() {
    u32 i;
    CharacterSelectionQuad q;
    for (i = 0; i < ARRAY_COUNT(multi_ply_chr_select_tag_shown); i++) {
        if (multi_ply_chr_select_tag_shown[i] == 1) {
            begin_screen_draw(1);
            set_texture_list(chr_sel_plate_texlist);
            set_draw_texture_and_color(0, ((s32)FUSED_MUL_ADD(255.0f, multi_ply_chr_select_tag_alpha[i], 0.5f) << 24) |
                                              0xFFFFFF);
            q.u0 = quad[i + 4][0].u0;
            q.u1 = quad[i + 4][0].u1;
            q.v0 = quad[i + 4][0].v0;
            q.v1 = quad[i + 4][0].v1;
            q.x = -206.0f + quad[i + 4][0].x;
            q.z = -206.0f + quad[i + 4][0].z;
            q.y = quad[i + 4][0].y;
            q.w = quad[i + 4][0].w;
            if (q.x > 0.0f) {
                draw_textured_quad_at_depth(&q.x, 0.54f);
            }
            multi_ply_chr_select_tag_alpha[i] += 0.16666667f;
            multi_ply_chr_select_tag_alpha[i] =
                multi_ply_chr_select_tag_alpha[i] >= 1.0f ? 1.0f : multi_ply_chr_select_tag_alpha[i];
            end_screen_draw();
        }
    }
}

#pragma fp_contract reset

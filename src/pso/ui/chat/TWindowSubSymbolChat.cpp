#include "pso/ui/window/WindowDrawContext.h"
#include "pso/ui/chat/SymbolChatPreset.h"
#include "types.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/chat/TWindowSubSymbolChat.h"
#include "pso/ui/chat/TWindowSubSymbolChatHelp.h"
#include "pso/ui/chat/TWindowSubSymbolChatFaceType.h"
#include "pso/ui/chat/TWindowSubSymbolChatParts.h"
#include "ArrayCount.h"
#include "pso/system/TextGroup.h"

s32 TWindowSubSymbolChatFaceType::get_face_index() {
    return (s8)cursor_col + (s8)cursor_row * 2;
}

s32 TWindowSubSymbolChatFaceType::is_cancelled() {
    return result_flags & 2;
}

s32 TWindowSubSymbolChatFaceType::is_open() {
    return this->result_flags & 1;
}

s32 TWindowSubSymbolChatParts::is_cancelled() {
    return result_flags & 2;
}

s32 TWindowSubSymbolChatParts::is_confirmed() {
    return this->result_flags & 1;
}

void TWindowSubSymbolChatHelp::set_flag60_bit2() {
    feature_flags = (u8)(feature_flags | 2);
}

void TWindowSubSymbolChatHelp::set_flag60_bit1() {
    feature_flags = (u8)(feature_flags | 1);
}

void TWindowSubSymbolChatHelp::clear_help_feature_flag1() {
    feature_flags &= ~1;
}

void TWindowSubSymbolChatHelp::set_pos_and_flag(s32 *first, s32 *second) {
    flip_u = first;
    flip_v = second;
    feature_flags = (u8)(feature_flags | 4);
}

void TWindowSubSymbolChatHelp::clear_flag60_bit4() {
    feature_flags = (u8)(feature_flags & ~4);
}

void TWindowSubSymbolChatHelp::clear_flag60_bit2() {
    feature_flags = (u8)(feature_flags & ~2);
}

s32 TWindowSubSymbolChatPartsSet::is_cancelled() {
    return result_flags & 2;
}

s32 TWindowSubSymbolChatPartsSet::is_active() {
    return this->result_flags & 1;
}

s32 TWindowSubSymbolChatPartsSet::get_cursor_x() {
    return cursor_x;
}

s32 TWindowSubSymbolChatPartsSet::get_cursor_pos() {
    return cursor_y;
}

void SymbolChatPreset::clear_flag_bit2() {
    flags &= 0xFFFFFFFD;
}

void SymbolChatPreset::set_flag_bit2() {
    flags |= 2;
}

#include "pso/ui/chat/SymbolChatPreset.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/chat/TWindowChatSymbol.h"
#include "types.h"
#include "pso/ui/frontend/TAdEnterSerialAccessGC.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowCallBack.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowSubShortCutList.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/chat/TWindowSubSymbolChat.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/TWindowMakeTeam.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowShortListCtrl.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/chat/TWindowSubShortMail.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include <ginja/TextureState.h>
#include "pso/ui/chat/TWindowSubSymbolChatParts.h"
#include "pso/ui/chat/TWindowSubSymbolChatHelp.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowMessageYesNo.h"
#include "pso/ui/chat/TWindowSubSymbolChatFaceType.h"
#include "pso/network/TLobby.h"
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"
#include "pso/ui/window/TWindowCheckBox.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/network/client_id.h"
#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

const char *TWindowSubSymbolChat::class_name = "TWindowSubSymbolChat";
static const NJS_POINT2 symbol_chat_window_size = { 203.0f, 78.0f };
__declspec(section ".data") f32 symbol_chat_check_box_size[2] = { 193.0f, 128.0f };

#pragma pop
#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off
void *TWindowSubSymbolChat::instance;
s8 symbol_chat_color;
s32 symbol_chat_flip_u;
s32 symbol_chat_flip_v;
s32 symbol_chat_mirror_mode;
extern "C" {
void draw_second_window_arrow(TWindowSubSymbolChat *window);
}
#pragma pop

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

TWindowSubSymbolChat *TWindowSubSymbolChat::commit(s32 *src) {
    *(SymbolChatPresetCopy *)this = *(const SymbolChatPresetCopy *)src;
    return this;
}

void TWindowSubSymbolChat::set_flag_bit1(s32 *flags) {
    *flags |= 1;
}

unsigned char TWindowSubSymbolChat::get_pending_symbol_chat_count() {
    return pending_symbol_chat_count;
}

char *SymbolChatPreset::get_name() {
    return name;
}

s32 TWindowSubSymbolChat::calc_remaining_slots() {
    return 12 - TWindowSubSymbolChat::count_instance_empty_slots();
}

s32 TWindowSubSymbolChat::compute_total_height() {
    s32 remaining;

    s32 layout;
    remaining = TWindowSubSymbolChat::calc_remaining_slots();
    layout = TWindowSubSymbolChat::update_layout();
    return layout + remaining;
}

SymbolChatPreset *get_symbol_chat_receive_buffer(void) {
    return &symbol_chat_receive_buffer;
}

TWindowSubSymbolChat::TWindowSubSymbolChat(TObject *parent, s32 client) : TObject(parent) {
    m_name = class_name;
    parent_menu = static_cast<TWindowMainMenu *>(parent);
    client_id = client;
    symbol_window = NULL;
    second_symbol_window = NULL;
    symbol_list = NULL;
    main_menu = NULL;
    face_type_window = NULL;
    parts = NULL;
    parts_set = NULL;
    help_window = NULL;
    confirm_window = NULL;
    option_window = NULL;
    keyboard = NULL;
    selected_preset = NULL;
    symbol_chat_color = 0;
    symbol_chat_flip_u = 0;
    symbol_chat_flip_v = 0;
    selected_list_index = 0;
    TWindowSubSymbolChat::instance = this;
    close_callback = create_callback_at_zero_vec2(close_child);
    selected_value = SYMBOL_CHAT_INIT;
}

TWindowSubSymbolChat::~TWindowSubSymbolChat() {
    if (keyboard != 0U) {
        keyboard->queue_destruction();
        keyboard = NULL;
    }
    if (option_window != 0U) {
        if (has_window_task_root() && (selected_value == SYMBOL_CHAT_CAPTURE_OPTION)) {
            selected_preset->set_flag_bit9(option_window->update_selected_item());
        }
        option_window->close();
        option_window = NULL;
    }
    if (confirm_window != 0U) {
        confirm_window->close();
        confirm_window = NULL;
    }
    if (help_window != 0U) {
        help_window->close();
        help_window = NULL;
    }
    if (face_type_window != 0U) {
        face_type_window->close();
        face_type_window = NULL;
    }
    if (parts_set != 0U) {
        parts_set->close();
        parts_set = NULL;
    }
    if (parts != 0U) {
        parts->close();
        parts = NULL;
    }
    if (main_menu != 0U) {
        main_menu->close();
        main_menu = NULL;
    }
    if (symbol_list != 0U) {
        symbol_list->close();
        symbol_list = NULL;
    }
    if (second_symbol_window != 0U) {
        second_symbol_window->close();
        second_symbol_window = NULL;
    }
    if (symbol_window != 0U) {
        symbol_window->close();
        symbol_window = NULL;
    }
    if (selected_preset != 0U) {
        selected_preset->clear_flag_bit2();
        selected_preset = NULL;
    }
    if (close_callback != NULL) {
        close_callback->close();
        close_callback = NULL;
    }
    TWindowSubSymbolChat::instance = 0;
}

void TWindowSubSymbolChat::run_task() {
    char *entry_name;
    u8 *window;
    switch (this->selected_value) {
    case SYMBOL_CHAT_INIT:
    case SYMBOL_CHAT_OPEN_PRESET_LIST:
        if (this->selected_preset != NULL) {
            selected_preset->clear_flag_bit2();
            this->selected_preset = NULL;
        }
        if (this->confirm_window != NULL) {
            this->confirm_window->close();
            this->confirm_window = NULL;
        }
        if (this->main_menu != NULL) {
            this->main_menu->close();
            this->main_menu = NULL;
        }
        if ((void *)this->symbol_window == NULL) {
            this->symbol_window = this->create_chat_symbol_window(0);
        }
        this->symbol_window->update_visibility();
        this->symbol_list = create_symbol_list_card();
        this->selected_value = SYMBOL_CHAT_PRESET_LIST;
    case SYMBOL_CHAT_PRESET_LIST:
        symbol_window->set_from_key((int)(this->symbol_list->get_selected_value()));
        if (this->symbol_list->is_cancelled()) {
            parent_menu->on_submenu_closed();
            this->selected_value = SYMBOL_CHAT_CLOSED;
            return;
        }
        if (this->symbol_list->is_decided()) {
            this->selected_list_index = this->symbol_list->get_selected_value();
            TWindowSubSymbolChat::update_symbol_chat_result(this->selected_list_index);
            this->selected_preset = TWindowSubSymbolChat::get_instance();
            this->selected_preset->update_selected_symbol();
            selected_preset->set_flag_bit2();
            this->symbol_window->update_visibility();
            this->selected_value = SYMBOL_CHAT_PRESET_SELECTED;
            return;
        }
        break;
    case SYMBOL_CHAT_PRESET_SELECTED:
        if (this->main_menu != NULL) {
            this->main_menu->close();
            this->main_menu = NULL;
        }
    case SYMBOL_CHAT_OPEN_MAIN_MENU:
        if (this->keyboard != NULL) {
            this->keyboard->queue_destruction();
            this->keyboard = NULL;
        }
        if (this->option_window != NULL) {
            this->option_window->close();
            this->option_window = NULL;
        }
        if (this->confirm_window != NULL) {
            this->confirm_window->close();
            this->confirm_window = NULL;
        }
        if (this->help_window != NULL) {
            this->help_window->close();
            this->help_window = NULL;
        }
        if (this->parts != NULL) {
            this->parts->close();
            this->parts = NULL;
        }
        if (this->face_type_window != NULL) {
            this->face_type_window->close();
            this->face_type_window = NULL;
        }
        if ((void *)this->second_symbol_window != NULL) {
            this->second_symbol_window->close();
            this->second_symbol_window = NULL;
        }
        if (this->symbol_list != NULL) {
            this->symbol_list->close();
            this->symbol_list = NULL;
        }
        if ((void *)this->symbol_window == NULL) {
            this->symbol_window = this->create_chat_symbol_window(0);
            this->symbol_window->set_selection(selected_preset);
        }
        window = (u8 *)this->symbol_window;
        copy_vec2(this->symbol_window->target_position, ((void *)(get_window_layout_position(123))));
        this->symbol_window->tween_ticks = 6;
        if (this->main_menu == NULL) {
            this->main_menu = open_main_menu();
        }
        this->main_menu->clear_flag_and_release();
        this->main_menu->clear_transition_flag();
        this->selected_value = SYMBOL_CHAT_MAIN_MENU;
    case SYMBOL_CHAT_MAIN_MENU:
        if (this->main_menu->is_cancelled()) {
            this->selected_value = SYMBOL_CHAT_OPEN_PRESET_LIST;
            return;
        }
        if (this->main_menu->is_decided()) {
            this->selected_value = this->main_menu->get_selected_value();
            return;
        }
        break;
    case SYMBOL_CHAT_OPEN_FACE_TYPE_MENU:
        this->main_menu->open();
        if (this->help_window != NULL) {
            this->help_window->close();
            this->help_window = NULL;
        }
        if (this->face_type_window != NULL) {
            this->face_type_window->close();
            this->face_type_window = NULL;
        }
        if (this->symbol_list == NULL) {
            this->symbol_list = open_edit_menu();
        }
        this->symbol_list->clear_flag_and_release();
        this->selected_value = SYMBOL_CHAT_FACE_TYPE_MENU;
    case SYMBOL_CHAT_FACE_TYPE_MENU:
        this->update_sub_window();
        if (this->symbol_list->is_cancelled()) {
            this->selected_value = SYMBOL_CHAT_OPEN_MAIN_MENU;
            return;
        }
        if (this->symbol_list->is_decided()) {
            this->selected_value = this->symbol_list->get_selected_value();
            return;
        }
        break;
    case SYMBOL_CHAT_OPEN_FACE_TYPE_CHANGE:
        if (this->face_type_window == NULL) {
            this->face_type_window =
                new TWindowSubSymbolChatFaceType(get_window_layout_position(125), &symbol_chat_color);
        }
        if (this->help_window == NULL) {
            this->help_window = new TWindowSubSymbolChatHelp(&symbol_chat_color, &symbol_chat_mirror_mode);
        }
        help_window->set_flag60_bit2();
        this->selected_value = SYMBOL_CHAT_FACE_TYPE_CHANGE;
    case SYMBOL_CHAT_FACE_TYPE_CHANGE:
        if (this->face_type_window->is_cancelled()) {
            this->selected_value = SYMBOL_CHAT_OPEN_FACE_TYPE_MENU;
            return;
        }
        if (this->face_type_window->is_open()) {
            this->selected_preset->set_symbol_flags((int)(this->face_type_window->get_face_index()),
                                                    (int)symbol_chat_color);
            this->symbol_window->update_visibility();
            this->selected_value = SYMBOL_CHAT_OPEN_MAIN_MENU;
            return;
        }
        break;
    case SYMBOL_CHAT_OPEN_NEW_PARTS_MENU:
        if (this->parts_set != NULL) {
            this->parts_set->close();
            this->parts_set = NULL;
        }
        if (this->help_window != NULL) {
            this->help_window->close();
            this->help_window = NULL;
        }
        if (this->parts != NULL) {
            this->parts->close();
            this->parts = NULL;
        }
        this->main_menu->open();
        if (this->symbol_list == NULL) {
            this->symbol_list = create_new_parts_menu();
        }
        this->symbol_list->clear_flag_and_release();
        this->selected_value = SYMBOL_CHAT_NEW_PARTS_MENU;
    case SYMBOL_CHAT_NEW_PARTS_MENU:
        if (this->symbol_list->is_cancelled()) {
            this->selected_value = SYMBOL_CHAT_OPEN_MAIN_MENU;
            return;
        }
        if (this->symbol_list->is_decided()) {
            this->symbol_index = 0;
            this->selected_value = this->symbol_list->get_selected_value();
            return;
        }
        break;
    case SYMBOL_CHAT_OPEN_FACE_PARTS_LIST:
        symbol_chat_mirror_mode = 0;
        if (this->parts_set != NULL) {
            this->parts_set->close();
            this->parts_set = NULL;
        }
        if (this->parts == NULL) {
            this->parts = this->create_parts();
            this->parts->init_help(&symbol_chat_mirror_mode);
        }
        this->parts->select_index_and_scroll(this->symbol_index);
        if (this->help_window == NULL) {
            this->help_window = new TWindowSubSymbolChatHelp(&symbol_chat_color, &symbol_chat_mirror_mode);
        }
        if (TWindowSubSymbolChat::count_instance_empty_slots() > 1) {
            help_window->set_flag60_bit1();
        } else {
            help_window->clear_help_feature_flag1();
        }
        help_window->set_pos_and_flag(&symbol_chat_flip_u, &symbol_chat_flip_v);
        this->selected_value = SYMBOL_CHAT_FACE_PARTS_LIST;
    case SYMBOL_CHAT_FACE_PARTS_LIST:
        if (this->parts->is_cancelled()) {
            this->selected_value = SYMBOL_CHAT_OPEN_NEW_PARTS_MENU;
            return;
        }
        if (this->parts->is_confirmed()) {
            this->selected_value = SYMBOL_CHAT_OPEN_FACE_PARTS_PLACE;
            return;
        }
        break;
    case SYMBOL_CHAT_OPEN_FACE_PARTS_PLACE:
        if (this->parts != NULL) {
            this->symbol_index = this->parts->calc_symbol_index();
            this->parts->close();
            this->parts = NULL;
        }
        if (this->parts_set == NULL) {
            this->parts_set = this->create_parts_set();
            parts_set->init_symbol_layout(&symbol_chat_mirror_mode);
        }
        this->selected_value = SYMBOL_CHAT_FACE_PARTS_PLACE;
    case SYMBOL_CHAT_FACE_PARTS_PLACE:
        if (this->parts_set->is_cancelled()) {
            this->selected_value = SYMBOL_CHAT_OPEN_FACE_PARTS_LIST;
            return;
        }
        if (this->parts_set->is_active()) {
            this->add_part_at_cursor();
            this->symbol_window->update_visibility();
            if (TWindowSubSymbolChat::count_instance_empty_slots() > 0) {
                this->selected_value = SYMBOL_CHAT_OPEN_FACE_PARTS_LIST;
                return;
            }
            this->open_menu(this->symbol_list);
            this->selected_value = SYMBOL_CHAT_OPEN_NEW_PARTS_MENU;
            return;
        }
        break;
    case SYMBOL_CHAT_OPEN_OBJECT_PARTS_LIST:
        symbol_chat_mirror_mode = 0;
        if (this->parts_set != NULL) {
            this->parts_set->close();
            this->parts_set = NULL;
        }
        if (this->parts == NULL) {
            this->parts = this->create_parts();
            this->parts->open(&symbol_chat_color);
        }
        this->parts->select_index_and_scroll(this->symbol_index);
        if (this->help_window == NULL) {
            this->help_window = new TWindowSubSymbolChatHelp(&symbol_chat_color, &symbol_chat_mirror_mode);
        }
        help_window->set_flag60_bit2();
        help_window->set_pos_and_flag(&symbol_chat_flip_u, &symbol_chat_flip_v);
        this->selected_value = SYMBOL_CHAT_OBJECT_PARTS_LIST;
    case SYMBOL_CHAT_OBJECT_PARTS_LIST:
        if (this->parts->is_cancelled()) {
            this->selected_value = SYMBOL_CHAT_OPEN_NEW_PARTS_MENU;
            return;
        }
        if (this->parts->is_confirmed()) {
            this->selected_value = SYMBOL_CHAT_OPEN_OBJECT_PARTS_PLACE;
            return;
        }
        break;
    case SYMBOL_CHAT_OPEN_OBJECT_PARTS_PLACE:
        if (this->parts != NULL) {
            this->symbol_index = this->parts->calc_symbol_index();
            this->parts->close();
            this->parts = NULL;
        }
        if (this->parts_set == NULL) {
            this->parts_set = this->create_parts_set();
            parts_set->set_selection_and_refresh(&symbol_chat_color);
        }
        this->selected_value = SYMBOL_CHAT_OBJECT_PARTS_PLACE;
    case SYMBOL_CHAT_OBJECT_PARTS_PLACE:
        if (this->parts_set->is_cancelled()) {
            this->selected_value = SYMBOL_CHAT_OPEN_OBJECT_PARTS_LIST;
            return;
        }
        if (this->parts_set->is_active()) {
            this->set_face_part_from_cursor();
            this->symbol_window->update_visibility();
            this->selected_value = SYMBOL_CHAT_OPEN_OBJECT_PARTS_LIST;
            return;
        }
        break;
    case SYMBOL_CHAT_OPEN_PARTS_EDIT_MENU:
        if (this->help_window != NULL) {
            this->help_window->close();
            this->help_window = NULL;
        }
        if (this->parts != NULL) {
            this->parts->close();
            this->parts = NULL;
        }
        this->main_menu->open();
        if (this->symbol_list == NULL) {
            this->symbol_list = TWindowSubSymbolChat::create_menu(this);
        }
        this->symbol_list->clear_flag_and_release();
        this->selected_value = SYMBOL_CHAT_PARTS_EDIT_MENU;
    case SYMBOL_CHAT_PARTS_EDIT_MENU:
        if (this->symbol_list->is_cancelled()) {
            this->selected_value = SYMBOL_CHAT_OPEN_MAIN_MENU;
            return;
        }
        if (this->symbol_list->is_decided()) {
            this->symbol_index = 0;
            this->selected_value = this->symbol_list->get_selected_value();
            return;
        }
        break;
    case SYMBOL_CHAT_OPEN_MOVE_PARTS_LIST:
    case SYMBOL_CHAT_OPEN_DELETE_PARTS_LIST:
        symbol_chat_mirror_mode = 0;
        if (this->parts_set != NULL) {
            this->parts_set->close();
            this->parts_set = NULL;
        }
        if (this->parts == NULL) {
            this->parts = this->create_parts();
            this->parts->update_height();
        }
        this->parts->select_index_and_scroll(this->symbol_index);
        if (this->help_window == NULL) {
            this->help_window = new TWindowSubSymbolChatHelp(&symbol_chat_color, &symbol_chat_mirror_mode);
        }
        help_window->clear_flag60_bit4();
        help_window->clear_flag60_bit2();
        help_window->clear_help_feature_flag1();
        this->selected_value = SYMBOL_CHAT_PARTS_EDIT_LIST;
    case SYMBOL_CHAT_PARTS_EDIT_LIST:
    case SYMBOL_CHAT_DELETE_PARTS_LIST_UNUSED:
        if (this->parts->is_cancelled()) {
            this->selected_value = SYMBOL_CHAT_OPEN_PARTS_EDIT_MENU;
            return;
        }
        if (this->parts->is_confirmed()) {
            this->update_state();
            return;
        }
        break;
    case SYMBOL_CHAT_OPEN_MOVE_PARTS_PLACE:
        if (this->parts != NULL) {
            this->symbol_index = this->parts->calc_symbol_index();
            this->parts->close();
            this->parts = NULL;
        }
        if (this->parts_set == NULL) {
            this->parts_set = this->create_parts_set();
        }
        if (parts_set->select_symbol_chat_record(&symbol_chat_color, &symbol_chat_mirror_mode) != 0) {
            help_window->set_flag60_bit2();
        } else if (TWindowSubSymbolChat::count_instance_empty_slots() > 0) {
            help_window->set_flag60_bit1();
        }
        help_window->set_pos_and_flag(&symbol_chat_flip_u, &symbol_chat_flip_v);
        this->selected_value = SYMBOL_CHAT_MOVE_PARTS_PLACE;
    case SYMBOL_CHAT_MOVE_PARTS_PLACE:
        if (this->parts_set->is_cancelled()) {
            this->selected_value = SYMBOL_CHAT_OPEN_MOVE_PARTS_LIST;
            return;
        }
        if (this->parts_set->is_active()) {
            this->draw_selected_entry();
            this->symbol_window->update_visibility();
            this->selected_value = SYMBOL_CHAT_OPEN_MOVE_PARTS_LIST;
            return;
        }
        break;
    case SYMBOL_CHAT_DELETE_ALL_PARTS:
        this->selected_value = SYMBOL_CHAT_DELETE_ALL_PARTS_APPLY;
    case SYMBOL_CHAT_DELETE_ALL_PARTS_APPLY:
        this->selected_preset->clear_entries();
        selected_preset->set_flag_bit2();
        this->symbol_window->update_visibility();
        this->selected_value = SYMBOL_CHAT_OPEN_MAIN_MENU;
        return;
    case SYMBOL_CHAT_OPEN_COPY_LIST:
        if (this->symbol_list != NULL) {
            this->symbol_list->close();
            this->symbol_list = NULL;
        }
        if (this->main_menu != NULL) {
            this->main_menu->close();
            this->main_menu = NULL;
        }
        if ((void *)this->second_symbol_window == NULL) {
            this->second_symbol_window = this->create_chat_symbol_window(1);
        }
        this->second_symbol_window->always_visible = 1;
        this->symbol_list = create_symbol_list_card();
        apply_symbol();
        this->selected_value = SYMBOL_CHAT_COPY_LIST;
    case SYMBOL_CHAT_COPY_LIST:
        second_symbol_window->set_from_key((int)(this->symbol_list->get_selected_value()));
        if (this->symbol_list->is_cancelled()) {
            this->selected_value = SYMBOL_CHAT_OPEN_MAIN_MENU;
            return;
        }
        if (this->symbol_list->is_decided()) {
            ((TWindowSubSymbolChat *)get_symbol_chat_preset(this->symbol_list->get_selected_value()))
                ->commit((s32 *)this->selected_preset);
            this->selected_value = SYMBOL_CHAT_OPEN_MAIN_MENU;
            return;
        }
        break;
    case SYMBOL_CHAT_USE_CAPTURE:
        this->selected_value = SYMBOL_CHAT_USE_CAPTURE_APPLY;
    case SYMBOL_CHAT_USE_CAPTURE_APPLY:
        ((TWindowSubSymbolChat *)(this->selected_preset))->commit((s32 *)get_symbol_chat_receive_buffer());
        TWindowSubSymbolChat::set_flag_bit1((s32 *)this->selected_preset);
        selected_preset->set_flag_bit2();
        this->selected_preset->set_entry_name(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CAPTURED_SYMBOL_NAME));
        this->symbol_window->update_visibility();
        this->selected_value = SYMBOL_CHAT_OPEN_MAIN_MENU;
        return;
    case SYMBOL_CHAT_OPEN_SE_MENU:
        this->main_menu->open();
        if (this->confirm_window != NULL) {
            this->confirm_window->close();
            this->confirm_window = NULL;
        }
        if (this->symbol_list == NULL) {
            this->symbol_list = this->create_menu();
        }
        this->symbol_list->clear_flag_and_release();
        this->selected_value = SYMBOL_CHAT_SE_MENU;
    case SYMBOL_CHAT_SE_MENU:
        if (this->symbol_list->is_cancelled()) {
            this->selected_value = SYMBOL_CHAT_OPEN_MAIN_MENU;
            return;
        }
        if (this->symbol_list->is_decided()) {
            TWindowSubSymbolChat::play_symbol_sound((s32)this->symbol_list->get_selected_value());
            this->selected_value = SYMBOL_CHAT_OPEN_SE_CONFIRM;
            return;
        }
        break;
    case SYMBOL_CHAT_OPEN_SE_CONFIRM:
        this->confirm_window = this->open_confirm_prompt();
        this->selected_value = SYMBOL_CHAT_SE_CONFIRM;
    case SYMBOL_CHAT_SE_CONFIRM:
        if (this->confirm_window->is_cancelled()) {
            this->selected_value = SYMBOL_CHAT_OPEN_SE_MENU;
            return;
        }
        if (this->confirm_window->is_child_visible()) {
            if (this->confirm_window->get_selected_value() == 0) {
                this->selected_preset->set_symbol_index((int)(this->symbol_list->get_selected_value()));
                this->selected_value = SYMBOL_CHAT_OPEN_MAIN_MENU;
                return;
            }
            this->selected_value = SYMBOL_CHAT_OPEN_SE_MENU;
            return;
        }
        break;
    case SYMBOL_CHAT_OPEN_CAPTURE_OPTION:
        this->main_menu->open();
        if (this->option_window == NULL) {
            this->option_window = this->create_confirm_window();
        }
        this->selected_value = SYMBOL_CHAT_CAPTURE_OPTION;
    case SYMBOL_CHAT_CAPTURE_OPTION:
        if (this->option_window->is_cancelled()) {
            this->selected_preset->set_flag_bit9((int)(this->option_window->update_selected_item()));
            this->selected_value = SYMBOL_CHAT_OPEN_MAIN_MENU;
            return;
        }
        break;
    case SYMBOL_CHAT_OPEN_NAME_KEYBOARD:
        if (this->main_menu != NULL) {
            this->main_menu->close();
            this->main_menu = NULL;
        }
        if ((void *)this->symbol_window != NULL) {
            this->symbol_window->close();
            this->symbol_window = NULL;
        }
        this->keyboard = this->create_keyboard_control();
        this->selected_value = SYMBOL_CHAT_NAME_KEYBOARD;
    case SYMBOL_CHAT_NAME_KEYBOARD:
        if (this->keyboard->is_cancelled()) {
            this->selected_value = SYMBOL_CHAT_OPEN_MAIN_MENU;
            return;
        }
        if (this->keyboard->is_confirmed()) {
            entry_name = this->keyboard->realloc_buffer();
            this->selected_preset->set_entry_name(entry_name);
            delete[] entry_name;
            this->selected_value = SYMBOL_CHAT_OPEN_MAIN_MENU;
        }
        break;
    case SYMBOL_CHAT_CLOSED:
        break;
    }
}

void TWindowSubSymbolChat::render() {}

TWindowChatSymbol *TWindowSubSymbolChat::create_chat_symbol_window(s32 index) {
    TWindowChatSymbol *window_chat_symbol;
    window_chat_symbol = new TWindowChatSymbol(((get_window_layout_position(index + 123))), &symbol_chat_window_size);
    return window_chat_symbol;
}

TWindowMenu *TWindowSubSymbolChat::create_symbol_list_card() {
    s32 i;
    SymbolChatPreset *sym;
    TWindowSubComCardList *card;
    const char *data;
    card = (TWindowSubComCardList *)create_titled_window_menu_default(
        get_window_layout_position(119), 12, TWindowSubStatusDisp::get_message_10(TEXT_MENU_REGISTERED_SYMBOLS_TITLE));
    for (i = 0; i < 12; i++) {
        sym = get_symbol_chat_preset(i);
        data = (const char *)sym->get_symbol_chat_data();
        if (is_symbol_chat_preset_in_use(sym)) {
            card->add_text_entry(data, 0x66, i);
        } else {
            card->add_text_entry(data, 0x46, i);
        }
    }
    card->set_flag70_bit10();
    card->set_scroll_target(220.0f, 188.0f);
    card->align_menu_entry_positions();
    card->set_selected_index(selected_list_index);
    return card;
}

void TWindowSubSymbolChat::apply_symbol() {
    this->symbol_list->disable_row((s16)this->selected_list_index);
}

TWindowMenu *TWindowSubSymbolChat::open_main_menu() {
    TWindowMenu *menu;

    menu = create_titled_window_menu_default(get_window_layout_position(120), 6,
                                             TWindowSubStatusDisp::get_message_10(TEXT_MENU_SELECT_TITLE));
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_FACE_TYPE), 6, SYMBOL_CHAT_OPEN_FACE_TYPE_MENU);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_NEW_PARTS), 6, SYMBOL_CHAT_OPEN_NEW_PARTS_MENU);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_PARTS_EDIT), 6,
                         SYMBOL_CHAT_OPEN_PARTS_EDIT_MENU);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CHANGE_SE), 6, SYMBOL_CHAT_OPEN_SE_MENU);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CAPTURE), 6, SYMBOL_CHAT_OPEN_CAPTURE_OPTION);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_REGISTER_SYMBOLS), 6,
                         SYMBOL_CHAT_OPEN_NAME_KEYBOARD);
    menu->set_flag70_bit10();
    menu->update_layout_height(193.0f);
    menu->align_menu_entry_positions();
    return menu;
}

TWindowMenu *TWindowSubSymbolChat::open_edit_menu() {
    TWindowMenu *list;

    list = create_titled_window_menu_default(get_window_layout_position(121), 3,
                                             TWindowSubStatusDisp::get_message_10(TEXT_MENU_FACE_TYPE));
    list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CHANGE), 6, SYMBOL_CHAT_OPEN_FACE_TYPE_CHANGE);
    if (selected_preset->is_initialized()) {
        list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_COPY), 6, SYMBOL_CHAT_OPEN_COPY_LIST);
    } else {
        add_gray_text_entry(list, TWindowSubStatusDisp::get_message_10(TEXT_MENU_COPY), 6, SYMBOL_CHAT_OPEN_COPY_LIST);
    }
    if ((s8)TWindowSubSymbolChat::get_pending_symbol_chat_count() > 0) {
        list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CAPTURED_SYMBOL_NAME), 6,
                             SYMBOL_CHAT_USE_CAPTURE);
    } else {
        add_gray_text_entry(list, TWindowSubStatusDisp::get_message_10(TEXT_MENU_CAPTURED_SYMBOL_NAME), 6,
                            SYMBOL_CHAT_USE_CAPTURE);
    }
    list->set_flag70_bit10();
    list->set_scroll_target(193.0f, 128.0f);
    list->align_menu_entry_positions();
    return list;
}

#pragma pop
#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

TWindowMenu *TWindowSubSymbolChat::create_new_parts_menu() {
    TWindowMenu *r = create_titled_window_menu_default(get_window_layout_position(121), 6,
                                                       TWindowSubStatusDisp::get_message_10(TEXT_MENU_NEW_PARTS));
    open_menu(r);
    return r;
}

void TWindowSubSymbolChat::open_menu(TWindowMenu *menu) {
    TWindowSubComCardList *list = (TWindowSubComCardList *)menu;
    list->reset_entries();
    if (TWindowSubSymbolChat::count_instance_empty_slots() > 0) {
        list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_FACE_PARTS), 6,
                             SYMBOL_CHAT_OPEN_FACE_PARTS_LIST);
    } else {
        add_gray_text_entry(list, TWindowSubStatusDisp::get_message_10(TEXT_MENU_FACE_PARTS), 6,
                            SYMBOL_CHAT_OPEN_FACE_PARTS_LIST);
    }
    list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_OBJECT_PARTS), 6,
                         SYMBOL_CHAT_OPEN_OBJECT_PARTS_LIST);
    list->set_flag70_bit10();
    list->set_scroll_target(193.0f, 127.0f);
    list->align_menu_entry_positions();
}

TWindowSubSymbolChatParts *TWindowSubSymbolChat::create_parts() {
    return new TWindowSubSymbolChatParts(get_window_layout_position(125), &symbol_chat_flip_u, &symbol_chat_flip_v);
}

TWindowSubSymbolChatPartsSet *TWindowSubSymbolChat::create_parts_set() {
    return new TWindowSubSymbolChatPartsSet(get_window_layout_position(125), symbol_index, &symbol_chat_flip_u,
                                            &symbol_chat_flip_v);
}

TWindowMenu *TWindowSubSymbolChat::create_menu(TWindowSubSymbolChat *window_sub_symbol_chat) {
    TWindowMenu *list;

    list = create_titled_window_menu_default(get_window_layout_position(121), 3,
                                             TWindowSubStatusDisp::get_message_10(TEXT_MENU_PARTS_EDIT));
    if (TWindowSubSymbolChat::compute_total_height() <= 0) {
        add_gray_text_entry(list, TWindowSubStatusDisp::get_message_10(TEXT_MENU_MOVE_PARTS), 6,
                            SYMBOL_CHAT_OPEN_MOVE_PARTS_LIST);
        add_gray_text_entry(list, TWindowSubStatusDisp::get_message_10(TEXT_MENU_DELETE_PARTS), 6,
                            SYMBOL_CHAT_OPEN_DELETE_PARTS_LIST);
    } else {
        list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MOVE_PARTS), 6,
                             SYMBOL_CHAT_OPEN_MOVE_PARTS_LIST);
        list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_DELETE_PARTS), 6,
                             SYMBOL_CHAT_OPEN_DELETE_PARTS_LIST);
    }
    if (reinterpret_cast<SymbolChatPreset *>(window_sub_symbol_chat->selected_preset)->is_initialized()) {
        list->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_DELETE_ALL), 6,
                             SYMBOL_CHAT_DELETE_ALL_PARTS);
    } else {
        add_gray_text_entry(list, TWindowSubStatusDisp::get_message_10(TEXT_MENU_DELETE_ALL), 6,
                            SYMBOL_CHAT_DELETE_ALL_PARTS);
    }
    list->set_flag70_bit10();
    list->set_scroll_target(193.0f, 128.0f);
    list->align_menu_entry_positions();
    return list;
}

TWindowMenu *TWindowSubSymbolChat::create_menu() {
    TWindowMenu *menu;

    menu = create_titled_window_menu_default(get_window_layout_position(121), 9,
                                             TWindowSubStatusDisp::get_message_10(TEXT_MENU_CHANGE_SE));
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SE_USUAL), 0x26, 0);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SE_PLEASURE), 0x26, 1);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SE_ANGRY), 0x26, 2);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SE_SADNESS), 0x26, 3);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SE_UNEASINESS), 0x26, 4);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SE_SURPRISE), 0x26, 5);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SE_DOUBT), 0x26, 6);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SE_HELP), 0x26, 7);
    menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_SE_WHISTLE), 0x26, 8);
    menu->set_flag70_bit10();
    menu->set_scroll_target(193.0f, 128.0f);
    menu->align_menu_entry_positions();
    return menu;
}

TWindowMessageYesNo *TWindowSubSymbolChat::open_confirm_prompt() {
    TWindowMessageYesNo *r = (TWindowMessageYesNo *)TWindowMessageYesNo::create((this), this->client_id, 0, 0);
    open_yes_no_prompt(r, TWindowSubStatusDisp::get_message_10(TEXT_MENU_CONFIRM_TITLE),
                       TWindowSubStatusDisp::get_message_10(TEXT_MENU_SOUND_EFFECT_OK_PROMPT),
                       get_window_layout_position(122), 178.0f);
    r->set_choice_menu_flag70_bit10();
    return r;
}

TWindowCheckBox *TWindowSubSymbolChat::create_confirm_window() {
    TWindowCheckBox *check_box_window;

    check_box_window =
        create_check_box_window_for_local_client(get_window_layout_position(121), symbol_chat_check_box_size);
    check_box_window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CAPTURE));
    check_box_window->add_menu_item(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CAPTURE_TRUE), 1);
    check_box_window->add_menu_item(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CAPTURE_FALSE), 0);
    if (is_preset_flag_bit9_set(selected_preset)) {
        check_box_window->set_selected_index(0);
    } else {
        check_box_window->set_selected_index(1);
    }
    check_box_window->set_flag70_bit10();
    return check_box_window;
}

TKeyBoardControl *TWindowSubSymbolChat::create_keyboard_control() {
    TKeyBoardControl *keyboard;

    keyboard = new TKeyBoardControl(this, 144, 1, 4, local_client_id);
    keyboard->set_composer_flag62_bit4();
    keyboard->set_text(this->selected_preset->get_name());
    keyboard->set_sub_position((u8 *)(get_window_layout_position(187)));
    keyboard->set_flag62_bit2();
    keyboard->set_soft_flag60_bit1();
    return keyboard;
}

void TWindowSubSymbolChat::add_part_at_cursor() {
    s16 cursor_x;
    s16 cursor_pos;
    int pos_y;
    cursor_x = parts_set->get_cursor_x();
    cursor_pos = parts_set->get_cursor_pos();
    selected_preset->add(symbol_index, cursor_x, cursor_pos, symbol_chat_flip_u, symbol_chat_flip_v);
    pos_y = cursor_pos;
    if (symbol_chat_mirror_mode != 0) {
        selected_preset->add(symbol_index, 64 - cursor_x, pos_y, (u8)(symbol_chat_flip_u == 0), symbol_chat_flip_v);
    }
}

void TWindowSubSymbolChat::set_face_part_from_cursor() {
    s16 x;
    s16 y;
    x = parts_set->get_cursor_x();
    y = parts_set->get_cursor_pos();
    this->selected_preset->set_entry_bits(this->symbol_index, symbol_chat_color, x + y * 2, symbol_chat_flip_u,
                                          symbol_chat_flip_v);
}

void TWindowSubSymbolChat::draw_selected_entry() {
    SymbolChatPayload *data;
    u8 v;
    s16 y;
    s16 x;
    s32 i;
    s32 n;
    s32 pos;
    SymbolChatPreset *inst;
    s32 rem;
    x = parts_set->get_cursor_x();
    y = parts_set->get_cursor_pos();
    inst = TWindowSubSymbolChat::get_instance();
    data = inst->get_data_ptr();
    rem = TWindowSubSymbolChat::calc_remaining_slots();
    if (rem > this->symbol_index) {
        this->selected_preset->set_entry(this->symbol_index, data->parts[this->symbol_index].id, x, y,
                                         symbol_chat_flip_u, symbol_chat_flip_v);
        if (symbol_chat_mirror_mode != 0) {
            this->selected_preset->add(data->parts[this->symbol_index].id, 0x40 - x, y, (u8)(symbol_chat_flip_u == 0),
                                       symbol_chat_flip_v);
        }
    } else {
        n = this->symbol_index - rem;
        pos = x + y * 2;
        for (i = 0; i < ARRAY_COUNT(data->facial_parts); i++) {
            if (is_facial_part_set(inst, i) && n-- <= 0) {
                v = data->facial_parts[i];
                clear_facial_part(this->selected_preset, i);
                this->selected_preset->set_entry_bits(v, symbol_chat_color, pos, symbol_chat_flip_u,
                                                      symbol_chat_flip_v);
                return;
            }
        }
    }
}

void TWindowSubSymbolChat::update_state() {
    s32 selected_menu_value;

    selected_menu_value = this->symbol_list->get_selected_value();
    switch (selected_menu_value) {
    case SYMBOL_CHAT_OPEN_MOVE_PARTS_LIST:
        this->selected_value = SYMBOL_CHAT_OPEN_MOVE_PARTS_PLACE;
        return;
    case SYMBOL_CHAT_OPEN_DELETE_PARTS_LIST:
        select_symbol_chat_slot((TWindowSubSymbolChatParts *)this->parts);
        this->symbol_window->update_visibility();
        if (TWindowSubSymbolChat::compute_total_height() <= 0) {
            this->selected_value = SYMBOL_CHAT_OPEN_MAIN_MENU;
            return;
        }
        this->selected_value = SYMBOL_CHAT_OPEN_PARTS_EDIT_MENU;
        return;
    }
}

void TWindowSubSymbolChat::update_sub_window() {
    TWindowChatSymbol *window_base;
    if (!is_card_confirmed()) {
        window_base = this->second_symbol_window;
        if (window_base != NULL) {
            window_base->close();
            this->second_symbol_window = NULL;
            copy_vec2(this->symbol_window->target_position, ((void *)(get_window_layout_position(123))));
            this->symbol_window->tween_ticks = 6;
        }
    } else {
        if (this->second_symbol_window == NULL) {
            this->second_symbol_window = this->create_chat_symbol_window(0);
            this->second_symbol_window->set_selection(get_symbol_chat_receive_buffer());
            this->second_symbol_window->always_visible = 1;
            copy_vec2(this->symbol_window->target_position, ((void *)(get_window_layout_position(124))));
            this->symbol_window->tween_ticks = 6;
        }
        this->second_symbol_window->update_visibility();
    }
}

s32 TWindowSubSymbolChat::is_card_confirmed() {
    if (this->symbol_list->get_selected_value() != SYMBOL_CHAT_USE_CAPTURE) {
        return 0;
    }
    s16 row = this->symbol_list->get_cursor_pos();
    return this->symbol_list->is_row_enabled(row) ? 1 : 0;
}

void draw_second_window_arrow(TWindowSubSymbolChat *window) {
    TexturedQuad q;
    u32 color;
    f32 scale;
    TWindowChatSymbol *sub;
    sub = window->second_symbol_window;
    if (sub != NULL) {
        if (sub->open_tick < 6) {
            color = ((s32)(0.16666667f * (f32)(sub->open_tick * 0xFF)) << 24) | 0xFFFFFF;
        } else {
            color = 0xFFFFFFFF;
        }
        scale = -1.0f / TWindowCtrlMain::get_scale(window->client_id);
        begin_screen_draw(1);
        set_texture_list(hud_texlist);
        set_draw_texture_and_color(0, color);
        q.x0 = 482.0f;
        q.y0 = 344.0f;
        q.x1 = 14.0f + q.x0;
        q.y1 = 12.0f + q.y0;
        q.u0 = 0.875f;
        q.v0 = 0.33984375f;
        q.u1 = 0.9296875f;
        q.v1 = 0.38671875f;
        draw_textured_quad_at_depth((f32 *)&q, scale);
        end_screen_draw();
    }
}

void TWindowSubSymbolChat::close_child(void *, void *) {
    TWindowSubSymbolChat *chat;
    chat = (TWindowSubSymbolChat *)TWindowSubSymbolChat::instance;
    if (chat != NULL) {
        draw_second_window_arrow(chat);
    }
}

#pragma pop

#include "types.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/font/MenuFontGlyphs.h"
#include <string.h>
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowItemBar.h"
#include "pso/ui/window/TWindowItemCursor.h"
#include "pso/system/memory.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/technique/TTecRaFoie.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include <ginja/TextureState.h>
#include "pso/ui/frontend/TAdChrMoveEffectGC.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/item/TItemData.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/map/FloorArea.h"
#include "pso/render/render_util.h"
#include "pso/ui/window/TWindowItemIconLine.h"
#include "pso/ui/window/WindowTextDraw.h"
#include "pso/item/item_create.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/player/PlayerSlots.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/item/ItemType.h"

// HUD sprite-sheet pixel origin (u, v) of each item icon, indexed by get_entry_ptr.
extern const NJS_POINT2 status_disp_item_icon_coord_table[51] = {
    { 161.0f, 98.0f },  { 179.0f, 98.0f },  { 197.0f, 98.0f },  { 215.0f, 98.0f },  { 233.0f, 98.0f },
    { 161.0f, 116.0f }, { 179.0f, 116.0f }, { 197.0f, 116.0f }, { 215.0f, 116.0f }, { 233.0f, 116.0f },
    { 161.0f, 134.0f }, { 179.0f, 134.0f }, { 197.0f, 134.0f }, { 215.0f, 134.0f }, { 233.0f, 134.0f },
    { 161.0f, 152.0f }, { 179.0f, 152.0f }, { 197.0f, 152.0f }, { 215.0f, 152.0f }, { 233.0f, 152.0f },
    { 161.0f, 170.0f }, { 179.0f, 170.0f }, { 197.0f, 170.0f }, { 215.0f, 170.0f }, { 233.0f, 170.0f },
    { 233.0f, 224.0f }, { 197.0f, 224.0f }, { 215.0f, 224.0f }, { 72.0f, 238.0f },  { 90.0f, 238.0f },
    { 108.0f, 238.0f }, { 126.0f, 238.0f }, { 161.0f, 188.0f }, { 179.0f, 188.0f }, { 197.0f, 188.0f },
    { 215.0f, 188.0f }, { 233.0f, 188.0f }, { 161.0f, 206.0f }, { 179.0f, 206.0f }, { 197.0f, 206.0f },
    { 215.0f, 206.0f }, { 233.0f, 206.0f }, { 161.0f, 224.0f }, { 179.0f, 224.0f }, { 54.0f, 238.0f },
    { 197.0f, 80.0f },  { 215.0f, 80.0f },  { 233.0f, 80.0f },  { 197.0f, 62.0f },  { 215.0f, 62.0f },
    { 233.0f, 62.0f },
};

typedef struct ItemListPosition ItemListPosition;

TWindowItemIconLine::TWindowItemIconLine(TypeLayoutRecord *rec, s32 client) : TWindowItemCursor(client) {
    this->height = 18.0f;
    this->status_icon = ITEM_LIST_ICON_NONE;
    this->category_icon = ITEM_LIST_ICON_NONE;
    this->label = 0;
    this->suffix = 0;
    this->status_style = -1;
    this->category_style = -1;
    this->style = -1;
    this->suffix_style = -1;
    this->item = 0;
}

TWindowItemIconLine::~TWindowItemIconLine() {
    u16 flags;

    if (this->suffix != 0) {
        flags = this->flags;
        if (flags & 0x10) {
            this->flags = flags & ~0x10;
            delete[] this->suffix;
        }
    }
    if (this->label != 0) {
        flags = this->flags;
        if (flags & 8) {
            this->flags = flags & ~8;
            delete[] this->label;
        }
    }
}

void TWindowItemIconLine::update() {
    if (has_content())
        return;
}

void TWindowItemIconLine::render(WindowDrawContext *context) {
    WindowDrawContext *win = context;
    ItemListPosition pos;
    f32 y;
    f32 depth;
    s32 style;
    if (has_content()) {
        y = win->inner_position.y + this->y;
        if (((!((this->height + y) < win->clip_y0)) && (!((win->inner_position.y + this->y) > win->clip_y1))) &&
            (win->open_tick >= 0)) {
            pos.x = win->inner_position.x + this->x;
            pos.y = win->inner_position.y + this->y;
            depth = -1.0f / (0.14949999749660492f + win->depth);
            if (this->flags & 0x200) {
                draw_item_list_icon(win, &pos, this->status_icon, -1, depth);
                pos.x += 18.0f;
                draw_item_list_icon(win, &pos, this->category_icon, -1, depth);
                pos.x += 18.0f;
                draw_item_list_icon(win, &pos, (u8)this->status_style, -1, depth);
                pos.x += 18.0f;
            } else {
                set_additive_blend();
                if (this->flags & 0x100) {
                    pos.x += 18.0f;
                    draw_item_list_icon(win, &pos, this->status_icon, this->status_style, depth);
                } else {
                    draw_item_list_icon(win, &pos, this->status_icon, this->status_style, depth);
                    pos.x += 18.0f;
                }
                set_default_alpha_blend();
                draw_item_list_icon(win, &pos, this->category_icon, this->category_style, depth);
                pos.x += 18.0f;
            }
            if (this->flags & 0x1000) {
                set_text_draw_params(win, 1, 0, depth, win->clip_x1);
            } else {
                set_text_draw_params(win, 1, 1, depth, 100000.0f);
            }
            if (this->flags & 0x400) {
                pos.x = __fmadds(0.5f, win->inner_w, win->inner_position.x);
                pos.x = __fnmsubs(0.5f, (f32)calc_text_width(this->label), pos.x);
            }
            if (this->flags & 0x800) {
                style = TWindowCtrl::get_pulse_color();
            } else {
                style = this->style;
            }
            if (this->flags & 0x1000) {
                draw_window_text((f32 *)&pos, this->label, style, 0, 100000.0f);
            } else {
                draw_window_text((f32 *)&pos, this->label, style, 1, 100000.0f);
            }
            f32 width = (f32)calc_text_width(this->suffix);
            pos.x = (win->inner_position.x + win->inner_w) - width;
            draw_window_text((f32 *)&pos, this->suffix, this->suffix_style, 1, 100000.0f);
        }
    }
}

void draw_item_list_icon(WindowDrawContext *win, ItemListPosition *pos, s32 icon, s32 style, f32 depth) {
    TexturedQuad q;
    ItemListPosition *p;
    const NJS_POINT2 *entry;
    f32 scale;
    f32 offset;
    f32 edge;

    if ((u8)icon != ITEM_LIST_ICON_NONE) {
        p = pos;
        begin_screen_draw(1);
        set_texture_list(hud_texlist);
        set_draw_texture_and_color(1, style);
        entry = get_entry_ptr(icon);
        offset = 18.0f;
        scale = 0.00390625f;
        q.x0 = p->x;
        q.y0 = p->y;
        q.x1 = offset + p->x;
        q.y1 = offset + p->y;
        q.u0 = entry->x * scale;
        q.v0 = entry->y * scale;
        edge = offset + entry->x;
        q.u1 = edge * scale;
        edge = offset + entry->y;
        q.v1 = edge * scale;
        if (win->clip_and_transform_quad(&q) != 0) {
            draw_textured_quad_at_depth(&q.x0, depth);
        }
        end_screen_draw();
    }
}

const NJS_POINT2 *get_entry_ptr(int index) {
    return &status_disp_item_icon_coord_table[(u8)index];
}

void TWindowItemIconLine::calc_row_width() {
    this->width = 0.0f;
    if (this->has_content()) {
        if (this->status_icon != ITEM_LIST_ICON_NONE) {
            this->width += 36.0f;
        } else if (this->category_icon != ITEM_LIST_ICON_NONE) {
            this->width += 18.0f;
        }
        if (this->label != 0) {
            this->width += (f32)calc_text_width(this->label);
        }
        if (this->suffix != 0) {
            this->width += 9.0f;
            this->width += (f32)calc_text_width(this->suffix);
        }
    }
}

char *TWindowItemIconLine::replace_owned_string(const char *src, char *buf, s32 mask, s32 copy) {
    s32 n;
    if (buf != NULL && (this->flags & mask)) {
        this->flags &= ~mask;
        delete[] buf;
    }
    if (src != NULL && copy != 0) {
        n = measure_string_len(src);
        buf = new char[n + 1U];
        strncpy(buf, src, n + 1);
        this->flags |= mask;
    } else {
        buf = (char *)src;
    }
    return buf;
}

void TWindowItemIconLine::init_display(const char *src, s32 item) {
    this->x = -36.0f;
    this->status_icon = ITEM_LIST_ICON_NONE;
    this->category_icon = ITEM_LIST_ICON_NONE;
    this->label = replace_owned_string(src, this->label, 8, 1);
    this->style = -1;
    this->item = item;
    this->flags |= 0x45;
}

void TWindowItemIconLine::set_ground_item(TItemData *item, s32 index) {
    s32 item_data;

    this->x = 0.0f;
    this->status_icon = ITEM_LIST_ICON_NONE;
    item_data = get_item_data(item);
    select_item_icon(item_data, item->data1.data_u8[0], item->data1.data_u8[1], item->is_wrapped());
    forward_message(get_shared_text_buffer(), item);
    this->label = replace_owned_string(get_shared_text_buffer(), this->label, 8, 1);
    if (TCameraCtrl::get_camera_view_count() <= 2) {
        text_builder_reset();
        text_builder_append_int(item->data2.data_u32);
        this->suffix = replace_owned_string(get_shared_text_buffer(), this->suffix, 0x10, 1);
    }
    update_item_colors(item);
    this->item = index;
    this->flags |= 0x45;
}

void TWindowItemIconLine::set_item_info(TItemData *item, s32 index, s32 count) {
    s32 item_data;

    this->x = 0.0f;
    this->status_icon = ITEM_LIST_ICON_NONE;
    item_data = get_item_data(item);
    select_item_icon(item_data, item->data1.data_u8[0], item->data1.data_u8[1], item->is_wrapped());
    forward_message(get_shared_text_buffer(), item);
    this->label = replace_owned_string(get_shared_text_buffer(), this->label, 8, 1);
    update_stat_line_if_positive(count);
    update_item_colors(item);
    this->suffix_style = this->style;
    this->item = index;
    this->flags = (this->flags | 0x45);
}

void TWindowItemIconLine::init_item_row(TItem *item, s32 index) {
    s32 item_data;
    this->x = 0.0f;
    item_data = item->get_icon_index();
    select_item_icon(item_data, item->get_item_type(), item->get_item_group(), item->is_wrapped());
    this->label = replace_owned_string(item->get_name(), this->label, 8, 1);
    if (item->is_stackable()) {
        s32 v = item->get_amount();
        update_stat_line_if_positive(v);
    }
    update_item_icon_colors(item);
    this->suffix_style = this->style;
    this->item = index;
    this->flags |= 0x45;
}

void TWindowItemIconLine::update_from_player(TItem *item, s32 price, s32 index) {
    s32 item_data;

    this->x = 0.0f;
    item_data = item->get_icon_index();
    select_item_icon(item_data, item->get_item_type(), item->get_item_group(), item->is_wrapped());
    this->label = replace_owned_string(item->get_name(), this->label, 8, 1);
    if (TCameraCtrl::get_camera_view_count() <= 2) {
        text_builder_reset();
        text_builder_append_int(price);
        this->suffix = replace_owned_string(get_shared_text_buffer(), this->suffix, 0x10, 1);
    }
    update_item_icon_colors(item);
    this->item = index;
    this->flags |= 0x45;
}

void TWindowItemIconLine::set_inventory_item(TItem *item, s32 count, s32 sid) {
    s32 item_data;

    this->x = 0.0f;
    item_data = item->get_icon_index();
    select_item_icon(item_data, item->get_item_type(), item->get_item_group(), item->is_wrapped());
    this->label = replace_owned_string(item->get_name(), this->label, 8, 1);
    if (item->is_stackable()) {
        update_stat_line_if_positive(count);
    }
    update_item_icon_colors(item);
    this->suffix_style = this->style;
    this->item = sid;
    this->flags |= 0x45;
}

void TWindowItemIconLine::init_status_entry(u8 category_icon, const char *src, s32 item) {
    this->x = -18.0f;
    this->status_icon = ITEM_LIST_ICON_NONE;
    this->category_icon = category_icon;
    this->status_style = -1;
    this->category_style = -1;
    this->label = replace_owned_string(src, this->label, 8, 1);
    this->style = -1;
    this->suffix_style = -1;
    this->item = item;
    this->flags |= 0x45;
}

void TWindowItemIconLine::init_list_entry(u8 icon, const char *src, s32 item) {
    u8 status_icon_value;

    status_icon_value = icon;
    this->x = -18.0f;
    if (icon == 24) {
        status_icon_value = 22;
    }
    this->status_icon = status_icon_value;
    this->category_icon = ITEM_LIST_ICON_NONE;
    this->status_style = -1;
    this->category_style = -1;
    this->label = replace_owned_string(src, this->label, 8, 1);
    this->style = -1;
    this->suffix_style = -1;
    this->item = item;
    this->flags |= 0x145;
    if (icon == 24) {
        this->flags |= 0x80;
        this->style = 0xFF909090;
    }
}

void TWindowItemIconLine::init_status_entry_by_flag(s32 flag, const char *src, s32 item) {
    u8 category_icon;
    if (flag) {
        category_icon = 20;
    } else {
        category_icon = 21;
    }
    init_status_entry(category_icon, src, item);
    this->x = -18.0f;
}

void TWindowItemIconLine::setup_stat_line(const char *src, s32 stat, s32 item) {
    this->x = 0.0f;
    this->status_icon = ITEM_LIST_ICON_NONE;
    this->category_icon = 45;
    this->label = replace_owned_string(src, this->label, 8, 1);
    update_stat_line(stat);
    this->item = item;
    if (stat <= 0) {
        this->style = 0xFF909090;
        this->category_style = 0xFFAAAAAA;
        this->flags |= 0xC5;
    } else if (!is_current_area_item_enabled() || is_boss_area()) {
        this->style = 0xFF909090;
        this->category_style = 0xFFAAAAAA;
        this->flags |= 0x45;
    } else {
        this->style = -1;
        this->category_style = -1;
        this->flags |= 0x45;
    }
    this->suffix_style = this->style;
}

void TWindowItemIconLine::init_meseta(s32 meseta, s32 item) {
    this->x = 0.0f;
    this->status_icon = ITEM_LIST_ICON_NONE;
    this->category_icon = 9;
    text_builder_reset();
    text_builder_append_int(meseta);
    text_builder_append(TWindowSubStatusDisp::get_meseta_unit());
    this->suffix = replace_owned_string(get_shared_text_buffer(), this->suffix, 0x10, 1);
    this->suffix_style = -1;
    this->item = item;
    this->flags |= 0x45;
}

void TWindowItemIconLine::init_entry(u8 status_icon, u8 category_icon, u8 kind_icon, const char *src, s32 item) {
    this->x = 0.0f;
    this->status_icon = status_icon;
    this->category_icon = category_icon;
    this->status_style = (s32)kind_icon;
    this->category_style = -1;
    this->label = replace_owned_string(src, this->label, 8, 1);
    this->style = -1;
    this->item = item;
    this->flags |= 0x245;
}

void TWindowItemIconLine::init_no_item_entry(s32 item) {
    this->x = 0.0f;
    this->status_icon = ITEM_LIST_ICON_NONE;
    this->category_icon = ITEM_LIST_ICON_NONE;
    this->label = replace_owned_string(TWindowSubStatusDisp::get_message_10(TEXT_MENU_NO_ITEM), this->label, 8, 1);
    this->style = 0xFF909090;
    this->item = item;
    this->flags |= 0xC5;
}

void TWindowItemIconLine::setup_entry_msg_d0(s32 item) {
    this->x = 0.0f;
    this->status_icon = ITEM_LIST_ICON_NONE;
    this->category_icon = ITEM_LIST_ICON_NONE;
    this->label = replace_owned_string(TWindowSubStatusDisp::get_message_10(TEXT_MENU_NO_TRAP), this->label, 8, 1);
    this->style = 0xFF909090;
    this->item = item;
    this->flags |= 0xC5;
}

void TWindowItemIconLine::setup_entry_msg_d1(s32 item) {
    this->x = -18.0f;
    this->status_icon = ITEM_LIST_ICON_NONE;
    this->category_icon = ITEM_LIST_ICON_NONE;
    this->label = replace_owned_string(TWindowSubStatusDisp::get_message_10(TEXT_MENU_NO_MAIL), this->label, 8, 1);
    this->style = 0xFF909090;
    this->item = item;
    this->flags |= 0xC5;
}

void TWindowItemIconLine::select_item_icon(s32 item_data, u8 item_type, u8 item_group, s32 wrapped) {
    if (wrapped != 0) {
        this->category_icon = 8;
        return;
    }
    switch (item_data) {
    case 1:
        this->category_icon = 0;
        return;
    case 3:
        this->category_icon = 1;
        return;
    case 2:
        this->category_icon = 2;
        return;
    default:
        switch ((s32)item_type) {
        case ITEM_TYPE_ARMOR:
            if (item_group == ARMOR_GROUP_UNIT) {
                this->category_icon = 4;
                return;
            }
            if (item_group == ARMOR_GROUP_SHIELD) {
                this->category_icon = 10;
                return;
            }
            this->category_icon = 11;
            return;
        case ITEM_TYPE_MAG:
            this->category_icon = 3;
            return;
        case ITEM_TYPE_TOOL:
            if (item_group == TOOL_GROUP_MATE) {
                this->category_icon = 5;
                return;
            }
            if (item_group == TOOL_GROUP_FLUID) {
                this->category_icon = 7;
                return;
            }
            if (item_group == TOOL_GROUP_TECHNIQUE_DISK) {
                this->category_icon = 6;
                return;
            }
            this->category_icon = 8;
            return;
        case ITEM_TYPE_MESETA:
            this->category_icon = 9;
            return;
        case ITEM_TYPE_WEAPON:
        default:
            this->category_icon = ITEM_LIST_ICON_NONE;
            return;
        }
        break;
    }
}

void TWindowItemIconLine::update_item_colors(TItemData *item) {
    s32 requirement;
    s32 equip_requirements;
    s32 item_flags;
    TObjPlayer *player;

    if (item->is_wrapped()) {
        this->style = -1;
        return;
    }
    player = get_player_by_client_id(this->client);
    if (player != NULL) {
        equip_requirements = check_equip_requirements(player, item, &requirement);
        item_flags = item->check_item_flags();
        if (this->status_icon == ITEM_LIST_ICON_NONE) {
            if ((item_flags == 0) && item->is_rare_item()) {
                this->status_icon = 25U;
            } else if (requirement & 1) {
                this->status_icon = 19U;
            }
            this->status_style = -1;
        }
        if (item_flags == 0) {
            this->category_style = -1;
            this->style = 0xFF00FFFC;
            return;
        }
        if (equip_requirements != 0) {
            this->category_style = -1;
            if (item->is_custom_name_srank()) {
                this->style = 0xFFFE3C28;
                return;
            }
            if (item->get_name_style() == 2) {
                this->flags |= 0x800;
                return;
            }
            if ((u8)item->calc_display_grade() >= 9U) {
                this->style = -0x1600;
                return;
            }
            if (item->has_bonus_stats()) {
                this->style = 0xFF61E853;
                return;
            }
            if (item->calc_action_flags(0x10000, player) != 0) {
                this->style = 0xFF909090;
                return;
            }
            this->style = -1;
            return;
        }
        if (requirement & 1) {
            this->style = 0xFF909090;
            this->category_style = 0xFFAAAAAA;
            return;
        }
        this->style = 0xFF909090;
        this->category_style = 0xFFAAAAAA;
    }
}

void TWindowItemIconLine::update_item_icon_colors(TItem *item) {
    s16 requirement;
    s32 item_flags;
    s32 equip_requirements;
    s32 usable_action_flags;
    s32 identified;
    TObjPlayer *player;

    if (item->is_wrapped()) {
        this->style = -1;
        return;
    }
    player = get_player_by_client_id(this->client);
    if (player != 0) {
        item_flags = item->test_item_flags(ITEM_FLAG_EQUIPPED);
        usable_action_flags = item->get_usable_action_flags(0x10, player);
        equip_requirements = item->check_equip_requirements(player, &requirement);
        identified = item->is_identified();
        if (usable_action_flags != 0) {
            if (item_flags != 0) {
                this->status_icon = 48;
            } else {
                this->status_icon = 47;
            }
        } else if (item_flags != 0) {
            this->status_icon = 12;
        } else {
            if ((identified == 0) && item->is_rare_item()) {
                this->status_icon = 25;
            } else if (requirement & 1) {
                this->status_icon = 19;
            } else {
                this->status_icon = ITEM_LIST_ICON_NONE;
            }
            this->status_style = -1;
        }
        if (identified == 0) {
            this->category_style = -1;
            this->style = 0xFF00FFFC;
            return;
        }
        if (equip_requirements != 0) {
            this->category_style = -1;
            if (item->is_custom_name_srank()) {
                this->style = 0xFFFE3C28;
                return;
            }
            if (item->get_name_style() == 2) {
                this->flags |= 0x800;
                return;
            }
            if ((u8)item->calc_display_grade() >= 9U) {
                this->style = -0x1600;
                return;
            }
            if (item->has_bonus_stats()) {
                this->style = 0xFF61E853;
                return;
            }
            if (item->get_usable_action_flags(0x10000, player) != 0) {
                this->style = 0xFF909090;
                return;
            }
            this->style = -1;
            return;
        }
        if (requirement & 1) {
            this->style = 0xFF909090;
            this->category_style = 0xFFAAAAAA;
            return;
        }
        this->style = 0xFF909090;
        this->category_style = 0xFFAAAAAA;
    }
}

void TWindowItemIconLine::update_stat_line_if_positive(s32 count) {
    if (count > 0) {
        update_stat_line(count);
    }
}

void TWindowItemIconLine::update_stat_line(s32 value) {
    text_builder_reset();
    text_builder_append("\xD7");
    text_builder_append_int(value);
    this->suffix = replace_owned_string(get_shared_text_buffer(), this->suffix, 0x10, 1);
}

void TWindowItemIconLine::reset() {
    this->status_icon = ITEM_LIST_ICON_NONE;
    this->category_icon = ITEM_LIST_ICON_NONE;
    this->status_style = -1;
    this->category_style = -1;
    this->style = -1;
    this->suffix_style = -1;
    this->item = 0;
    if (this->suffix != NULL && (this->flags & 0x10)) {
        delete[] this->suffix;
    }
    this->suffix = NULL;
    if (this->label != NULL && (this->flags & 8)) {
        delete[] this->label;
    }
    this->label = NULL;
    this->flags &= ~0x1BFD;
}

void TWindowItemIconLine::finalize_state() {
    if (this->category_icon == 21) {
        this->category_icon = 20U;
    }
}

void TWindowItemIconLine::advance_state() {
    if (this->category_icon == 20) {
        this->category_icon = 21U;
    }
}

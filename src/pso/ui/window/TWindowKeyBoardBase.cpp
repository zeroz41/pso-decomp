#include <dolphin/ar.h>
#include "pso/ui/font/TNECFontEORFunction.h"
#include "pso/player/LocalClientId.h"
#include <ask/AskAramFile.h>
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/render/ScreenSpriteDraw.h"
#include "pso/system/ResourceFile.h"
#include "pso/system/TGStream.h"
#include "types.h"
#include "pso/ui/font/MenuFontGlyphs.h"
#include "pso/render/Draw2D.h"
#include "pso/ui/window/TWindowKeyBoardBase.h"
#include <stddef.h>
#include "pso/ui/window/TWindowKeyBoardSoft.h"
#include "pso/ui/window/TWindowKeyBoardHard.h"
#include <ask/AskRequests.h>
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/charcreate/TObjCMHairMenu.h"
#include <ask/AskDicFile.h>
#include "pso/ui/window/TWindowBase.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/Language.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/system/memory.h"
#include "pso/system/AramPool.h"
#include <string.h>
#include "pso/ui/window/WindowLayout.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/ui/chat/ChatShortcuts.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/ui/chat/TWindowChat.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/system/StringHelpers.h"
#include "pso/network/TPacket.h"

const char *TWindowKeyBoardBase::class_name = "TWindowKeyBoardBase";

WindowDescriptor TWindowKeyBoardBase::window_descriptor = {
    { 0.0f, 0.0f },
    50026.0f,
    NULL,
    0x23,
};
u32 keyboard_key_colors[3] = { 0x00000000, 0xC03040C0, 0x1030A0C0 };
// Shift-JIS characters, zero-terminated, scanned by TWindowKeyBoardBase::add_conversion_candidate.
u16 soft_keyboard_conversion_exclusions[20] = {
    0x8141, 0x8142, 0x8145, 0x8158, 0x815B, 0x815F, 0x8175, 0x8176, 0x8177, 0x8178,
    0x818F, 0x8191, 0x8192, 0x81CA, 0x8396, 0x8199, 0x8163, 0x81F4, 0x0000, 0x0000,
};

int test_keyboard_japanese_input_flag(s32 client) {
    return test_saved_option(client, SAVED_OPTION_KEYBOARD_JAPANESE_INPUT);
}

int test_keyboard_full_width_alnum_flag(s32 client) {
    return test_saved_option(client, SAVED_OPTION_KEYBOARD_FULL_WIDTH_ALNUM);
}

int test_keyboard_romaji_flag(s32 client) {
    return test_saved_option(client, SAVED_OPTION_KEYBOARD_ROMAJI);
}

int test_keyboard_katakana_flag(s32 client) {
    return test_saved_option(client, SAVED_OPTION_KEYBOARD_KATAKANA);
}

int TWindowKeyBoardBase::is_state_flag_8_set() {
    return (this->state_flags & 0x8) != 0;
}

void load_ask_dictionary() {
    u8 *data;
    s32 size = TGStream::get_resource_file_size("Ask_n.dic");
    s32 aligned = (size + 0x1F) & ~0x1F;
    s32 aram = ARAlloc(aligned);
    data = load_disc_file("Ask_n.dic");
    aram_transfer_sync(3, data, aram, aligned);
    safe_free(data);
    aram_dma_setup(aram, size, 3, 1, 0x2710);
    start_askdic();
}

TWindowKeyBoardBase::TWindowKeyBoardBase()
    : TWindowBase(&TWindowKeyBoardBase::window_descriptor, 4, get_window_layout_position(183)) {
    s32 language;

    this->m_name = class_name;
    language = current_language;
    this->init_keyboard_text_field(0, 0);
    m_text2.init(0, 0);
    active_text = &m_text;
    composition_flags = 0;
    request_flags = 0;
    active_chat_shortcut = -1;
    candidate_buffer = 0;
    current_candidate = 0;
    last_candidate = 0;
    candidate_index = 0;
    candidate_count = 0;
    if (language == LANGUAGE_JAPANESE) {
        m_text2.init(36, 0);
        candidate_buffer = new u8[404];
        candidate_bytes_remaining = 148;
    }
}

TWindowKeyBoardBase::~TWindowKeyBoardBase() {
    delete[] candidate_buffer;
}

void TWindowKeyBoardBase::run_task() {
    update_window();
    update_fade();
}

void TWindowKeyBoardBase::render() {
    if (!is_state_flag_8_set() && (has_text() || (this->request_flags & REQUEST_FLAG_WINDOW_FRAME))) {
        WindowDrawContext *context = draw_default_entry();
        if (this->request_flags & REQUEST_FLAG_WINDOW_FRAME) {
            draw_window_frame(context);
        }
        draw_input_text(context);
    }
}

void TWindowKeyBoardBase::draw_input_text(WindowDrawContext *ctx) {
    NJS_POINT2 cursor;
    NJS_POINT2 caret;
    s32 composing_cursor;
    s32 text_cursor;
    s32 composing_remaining;
    s32 text_remaining;
    s32 draw_caret = 1;
    u16 flags;
    u16 flags_again;
    if (!(this->request_flags & REQUEST_FLAG_WINDOW_FRAME) || (ctx->open_tick >= 0)) {
        cursor.x = ctx->inner_position.x;
        cursor.y = ctx->inner_position.y;
        layout_wrapped_glyphs(ctx, &cursor, this->m_text.buffer, this->m_text.cursor, 0);
        flags = this->state_flags;
        if (flags & STATE_FLAG_COMPOSING) {
            if (flags & STATE_FLAG_CONVERTING) {
                this->draw_text_glyphs(ctx, &cursor);
                draw_caret = 0;
            } else {
                draw_composition_background(ctx, &cursor, this->m_text2.buffer, this->m_text2.length);
            }
        }
        reset_gauge(0);
        cursor.x = ctx->inner_position.x;
        cursor.y = ctx->inner_position.y;
        layout_wrapped_glyphs(ctx, &cursor, this->m_text.buffer, this->m_text.cursor, 1);
        flags_again = this->state_flags;
        if (flags_again & STATE_FLAG_COMPOSING) {
            if (flags_again & STATE_FLAG_CONVERTING) {
                this->draw_wrapped_text(ctx, &cursor);
            } else {
                layout_wrapped_glyphs(ctx, &cursor, this->m_text2.buffer, this->m_text2.cursor, 1);
                caret.x = cursor.x;
                caret.y = cursor.y;
                composing_cursor = this->m_text2.cursor;
                composing_remaining = this->m_text2.length - composing_cursor;
                if (composing_remaining != 0) {
                    layout_wrapped_glyphs(ctx, &cursor, this->m_text2.buffer + composing_cursor, composing_remaining,
                                          1);
                }
            }
        } else {
            caret.x = cursor.x;
            caret.y = cursor.y;
        }
        text_cursor = this->m_text.cursor;
        text_remaining = this->m_text.length - text_cursor;
        if (text_remaining != 0) {
            layout_wrapped_glyphs(ctx, &cursor, this->m_text.buffer + text_cursor, text_remaining, 1);
        }
        end_render_forward();
        if ((draw_caret != 0) && !(this->window_flags & 2)) {
            draw_text_cursor(ctx, &caret);
        }
    }
}

void TWindowKeyBoardBase::layout_wrapped_glyphs(WindowDrawContext *box, NJS_POINT2 *cursor, u16 *text, u32 count,
                                                s32 scaled) {
    TexturedQuad q;
    f32 depth;
    u16 code;
    u16 ch;
    u8 adv;

    depth = -1.0f / (0.0897f + box->depth);
    while ((s32)*text != 0 && count-- != 0) {
        ch = *text++;
        code = map_char_to_font_code(ch);
        if (scaled != 0) {
            adv = bind_menu_font_glyph(code, &q, -1);
        } else {
            adv = get_font_char_advance(code);
        }
        if (cursor->x + (f32)adv > box->inner_position.x + box->inner_w) {
            cursor->x = box->inner_position.x;
            cursor->y += 20.0f;
        }
        if ((s32)ch == ' ') {
            cursor->x += (f32)(s32)adv;
        } else {
            if (scaled != 0) {
                q.x0 = cursor->x;
                q.y0 = cursor->y;
                set_glyph_quad_extents(adv, &q);
                box->transform_quad(&q);
                draw_textured_quad_at_depth(&q.x0, depth);
            }
            cursor->x += (f32)adv;
        }
    }
}

void TWindowKeyBoardBase::draw_wrapped_text(WindowDrawContext *context, NJS_POINT2 *cursor) {
    TexturedQuad q;
    f32 scale;
    u8 n;
    char *p;
    u16 ch;
    u8 adv;

    p = reinterpret_cast<char *>(candidate_buffer);
    if (p == NULL) {
        return;
    }
    scale = -1.0f / (0.0897f + context->depth);
    while (*p != 0) {
        n = p[1];
        p += 3;
        while (n-- != 0) {
            ch = *p++;
            if ((ch & 0xE0) == 0x80 || (ch & 0xE0) == 0xE0) {
                ch <<= 8;
                n--;
                ch |= *p++ & 0xFF;
            }
            adv = bind_menu_font_glyph(map_char_to_font_code(ch), &q, -1);
            if (cursor->x + (f32)adv > context->inner_position.x + context->inner_w) {
                cursor->x = context->inner_position.x;
                cursor->y += 20.0f;
            }
            if ((s32)ch == ' ') {
                cursor->x += (f32)(s32)adv;
            } else {
                q.x0 = cursor->x;
                q.y0 = cursor->y;
                set_glyph_quad_extents(adv, &q);
                context->transform_quad(&q);
                draw_textured_quad_at_depth(&q.x0, scale);
                cursor->x += (f32)(s32)adv;
            }
        }
    }
}

void TWindowKeyBoardBase::draw_composition_background(WindowDrawContext *box, NJS_POINT2 *cursor, u16 *text,
                                                      u32 count) {
    TexturedQuad q;
    NJS_POINT2 pos[4];
    NJS_POINT2COL d;
    NJS_COLOR col[4];
    f32 depth;
    u16 ch;
    u8 adv;

    depth = 0.0598f + box->depth;
    d.p = pos;
    d.col = col;
    d.tex = NULL;
    d.num = 4;
    d.col[0].color = keyboard_key_colors[2];
    d.col[1].color = d.col[0].color;
    d.col[2].color = d.col[0].color;
    d.col[3].color = d.col[0].color;
    while ((s32)*text != 0 && count-- != 0) {
        ch = *text++;
        adv = get_font_char_advance(map_char_to_font_code(ch));
        if (cursor->x + (f32)adv > box->inner_position.x + box->inner_w) {
            cursor->x = box->inner_position.x;
            cursor->y += 20.0f;
        }
        if ((s32)ch == ' ') {
            cursor->x += (f32)(s32)adv;
        } else {
            q.x0 = cursor->x;
            q.y0 = cursor->y;
            set_glyph_quad_extents(adv, &q);
            box->transform_quad(&q);
            pos[0].x = q.x0;
            pos[0].y = q.y0;
            pos[1].x = q.x1;
            pos[1].y = q.y0;
            pos[2].x = q.x1;
            pos[2].y = q.y1;
            pos[3].x = q.x0;
            pos[3].y = q.y1;
            draw_polygon_2d(&d, 4, 6, depth);
            cursor->x += (f32)adv;
        }
    }
}

void TWindowKeyBoardBase::draw_text_glyphs(WindowDrawContext *context, NJS_POINT2 *cursor) {
    TexturedQuad q;
    NJS_POINT2 pos[4];
    NJS_POINT2COL d;
    NJS_COLOR col[4];
    f32 depth;
    u8 adv;
    u8 n;
    u16 ch;
    char *p = reinterpret_cast<char *>(candidate_buffer);
    s32 ci;
    if (p == NULL) {
        return;
    }
    depth = 0.0598f + context->depth;
    d.p = pos;
    d.col = col;
    d.tex = NULL;
    d.num = 4;
    while (*p != 0) {
        ci = (p == reinterpret_cast<char *>(current_candidate)) ? 1 : 2;
        n = p[1];
        p += 3;
        while (n-- != 0) {
            ch = *p++;
            if ((ch & 0xE0) == 0x80 || (ch & 0xE0) == 0xE0) {
                ch <<= 8;
                n--;
                ch |= *p++ & 0xFF;
            }
            adv = get_font_char_advance(map_char_to_font_code(ch));
            if (cursor->x + (f32)adv > context->inner_position.x + context->inner_w) {
                cursor->x = context->inner_position.x;
                cursor->y += 20.0f;
            }
            if ((s32)ch == ' ') {
                cursor->x += (f32)(s32)adv;
            } else {
                q.x0 = cursor->x;
                q.y0 = cursor->y;
                set_glyph_quad_extents(adv, &q);
                context->transform_quad(&q);
                d.col[0].color = keyboard_key_colors[ci];
                d.col[1].color = d.col[0].color;
                d.col[2].color = d.col[0].color;
                d.col[3].color = d.col[0].color;
                pos[0].x = q.x0;
                pos[0].y = q.y0;
                pos[1].x = q.x1;
                pos[1].y = q.y0;
                pos[2].x = q.x1;
                pos[2].y = q.y1;
                pos[3].x = q.x0;
                pos[3].y = q.y1;
                draw_polygon_2d(&d, 4, 6, depth);
                cursor->x += (f32)(s32)adv;
            }
        }
    }
}

void draw_text_cursor(WindowDrawContext *context, NJS_POINT2 *cursor) {
    NJS_POINT2 pos[4];
    NJS_POINT2COL d;
    NJS_COLOR col[4];
    f32 bottom;
    f32 depth;

    if (actor_frame_tick & 0x10) {
        return;
    }
    depth = 0.1794f + context->depth;
    d.p = pos;
    d.col = col;
    d.tex = NULL;
    d.num = 4;
    d.col[0].color = 0xFF0080;
    d.col[1].color = 0xFF0080;
    d.col[2].color = 0xFF0080;
    d.col[3].color = 0xFF0080;
    pos[0].x = cursor->x;
    pos[0].y = cursor->y;
    pos[1].x = 5.0f + pos[0].x;
    pos[1].y = pos[0].y;
    pos[2].x = 5.0f + pos[0].x;
    bottom = 18.0f + pos[0].y;
    pos[2].y = bottom;
    pos[3].x = pos[0].x;
    pos[3].y = bottom;
    draw_polygon_2d(&d, 4, 6, depth);
}

void TWindowKeyBoardBase::convert_trailing_romaji(s32 finalize) {
    u16 *p;
    s32 lim;
    u32 n;
    s32 j;
    s32 rb;
    s32 ret;
    char c;
    char *q;
    u32 cnt;
    char out[5];
    char scratch[8];
    cnt = m_text2.cursor;
    if (cnt == 0)
        return;
    p = m_text2.buffer + cnt - 1;
    lim = cnt;
    n = 0;
    if ((s32)cnt > 4)
        lim = 4;
    while (is_alpha_char(*p)) {
        lim--;
        p--;
        n++;
        if (lim <= 0)
            break;
    }
    p++;
    j = 0;
    while (j < n) {
        out[j] = (u8)*p;
        j++;
        p++;
    }
    out[j] = 0;
    q = out;
    for (;;) {
        rb = n * 2;
        if (n == 0)
            break;
        if (finalize == 0 && n == 1) {
            c = *q;
            if (c == 'n' || c == 'N')
                return;
        }
        if (composition_flags & COMPOSITION_FLAG_KATAKANA) {
            ret = ime_request_romaji_to_katakana(q, scratch);
        } else {
            ret = ime_request_romaji_to_hiragana(q, scratch);
        }
        if (ret != 0 && n > 1 && q[0] == q[1]) {
            if (composition_flags & COMPOSITION_FLAG_KATAKANA) {
                *(u16 *)((s8 *)m_text2.buffer + m_text2.cursor * 2 - rb) = 0x8362;
            } else {
                *(u16 *)((s8 *)m_text2.buffer + m_text2.cursor * 2 - rb) = 0x82C1;
            }
        }
        q++;
        n--;
        rb -= 2;
        if (ret != 0)
            continue;
        s32 bytes = 0;
        char *w = scratch;
        u16 *dst = (u16 *)((char *)m_text2.buffer + m_text2.cursor * 2 - ((n + 1) * 2));
        u16 v;
        while (*w != 0) {
            v = *w++;
            bytes++;
            v <<= 8;
            v |= *w & 0xFF;
            w++;
            *dst = v;
            dst++;
        }
        s32 m = (n + 1) - bytes;
        m_text2.delete_chars(m_text2.cursor - m, m);
        m_text2.cursor = m_text2.cursor - m;
        break;
    }
}

void TWindowKeyBoardBase::convert_input_text() {
    char text[256];
    char name[256];
    u16 *src;
    int code;
    u8 *dst;

    if (!(state_flags & 0x80)) {
        convert_trailing_romaji(1);
    }
    src = this->m_text2.buffer;
    dst = candidate_buffer;
    while ((code = *src) != 0) {
        *dst = (u8)(code >> 8);
        if ((s8)*dst != 0) {
            dst += 1;
        }
        code = *src;
        src++;
        *dst = (u8)code;
        dst += 1;
    }
    *dst = 0;
    current_candidate = candidate_buffer;
    if (has_unconvertible_char(candidate_buffer)) {
        state_flags = (u16)(state_flags | STATE_FLAG_CONVERSION_FIXED);
        candidate_count = 1;
        candidate_index = 1;
        strncpy(name, (const char *)candidate_buffer, sizeof(name));
        text[0] = 0;
    } else {
        state_flags &= ~STATE_FLAG_CONVERSION_FIXED;
        candidate_count = ime_request_convert(candidate_buffer, name, text);
        candidate_index = 1;
        add_conversion_candidate(name);
    }
    candidate_bytes_remaining = 148;
    if (candidate_fits(name, text) != 0) {
        write_name_and_text(name, text);
        state_flags = (u16)(state_flags | STATE_FLAG_CONVERTING);
    }
}

void TWindowKeyBoardBase::select_previous() {
    char text[256];
    char name[256];

    if (!(state_flags & STATE_FLAG_CONVERSION_FIXED)) {
        do {
            ime_request_prev_candidate(name, text);
            candidate_index = (s32)(candidate_index - 1);
            if ((s32)candidate_index <= 0) {
                candidate_index = (s32)candidate_count;
            }
        } while (!can_fit_candidate(name));
        update_input(name);
    }
}

void TWindowKeyBoardBase::select_next() {
    char text[256];
    char name[256];

    if (!(state_flags & STATE_FLAG_CONVERSION_FIXED)) {
        do {
            ime_request_next_candidate(name, text);
            candidate_index = (s32)(candidate_index + 1);
            if ((s32)candidate_index > (s32)candidate_count) {
                candidate_index = 1;
            }
        } while (!can_fit_candidate(name));
        update_input(name);
    }
}

void TWindowKeyBoardBase::extend_segment() {
    char text[256];
    char name[256];
    s32 n;
    s32 i;
    if (state_flags & STATE_FLAG_CONVERSION_FIXED) {
        return;
    }
    n = ime_request_extend_segment(name, text);
    if (n == 0) {
        return;
    }
    i = 1;
    add_conversion_candidate(name);
    while (candidate_fits(name, text) == 0) {
        ime_request_next_candidate(name, text);
        i++;
        if (i > n) {
            ime_request_shrink_segment(name, text);
            skip_ime_candidates(candidate_index);
            append_text_entry(text);
            return;
        }
    }
    candidate_index = i;
    candidate_count = n;
    write_name_and_text(name, text);
}

void TWindowKeyBoardBase::shrink_segment() {
    char text[256];
    char name[256];
    s32 n;
    s32 i;
    if (state_flags & STATE_FLAG_CONVERSION_FIXED) {
        return;
    }
    n = ime_request_shrink_segment(name, text);
    if (n == 0) {
        return;
    }
    i = 1;
    add_conversion_candidate(name);
    while (candidate_fits(name, text) == 0) {
        ime_request_next_candidate(name, text);
        i++;
        if (i > n) {
            ime_request_extend_segment(name, text);
            skip_ime_candidates(candidate_index);
            append_text_entry(text);
            return;
        }
    }
    candidate_index = i;
    candidate_count = n;
    write_name_and_text(name, text);
}

void TWindowKeyBoardBase::process_input() {
    char text[256];
    char name[256];
    s32 count;
    u8 *cand;

    if (!(state_flags & STATE_FLAG_CONVERSION_FIXED)) {
        count = ime_request_prev_segment(name, text);
        if (count != 0) {
            candidate_count = count;
            current_candidate[2] = (u8)candidate_index;
            cand = current_candidate;
            current_candidate = cand - (static_cast<s8>(cand[0]) + 3);
            candidate_index = (s32)current_candidate[2];
            this->skip_ime_candidates(candidate_index);
        }
    }
}

void TWindowKeyBoardBase::select_next_segment() {
    char text[256];
    char name[256];
    s32 count;
    u8 *rec;
    s32 i;
    u8 kind;

    if (state_flags & STATE_FLAG_CONVERSION_FIXED) {
        return;
    }
    count = ime_request_next_segment(name, text);
    if (count == 0) {
        return;
    }
    rec = current_candidate;
    current_candidate += ((CandidateRecord *)rec)->len + 3;
    if (current_candidate > last_candidate) {
        i = 1;
        add_conversion_candidate(name);
        while (candidate_fits(name, text) == 0) {
            ime_request_next_candidate(name, text);
            i++;
            if (i > count) {
                current_candidate = rec;
                ime_request_prev_segment(name, text);
                skip_ime_candidates(candidate_index);
                return;
            }
        }
        rec[2] = candidate_index;
        candidate_index = i;
        write_name_and_text(name, text);
    } else {
        kind = current_candidate[2];
        rec[2] = candidate_index;
        candidate_index = kind;
        skip_ime_candidates(kind);
    }
    candidate_count = count;
}

void TWindowKeyBoardBase::set_kana_mode() {
    char buffers[2][256];

    if (!(state_flags & STATE_FLAG_CONVERSION_FIXED)) {
        ime_request_convert_to_katakana(buffers[0], buffers[1]);
        candidate_index = 241;
        update_input(buffers[0]);
    }
}

void TWindowKeyBoardBase::set_kanji_mode() {
    char buffers[2][256];

    if (!(state_flags & STATE_FLAG_CONVERSION_FIXED)) {
        ime_request_convert_to_hiragana(buffers[0], buffers[1]);
        candidate_index = 240;
        update_input(buffers[0]);
    }
}

s32 TWindowKeyBoardBase::candidate_fits(char *name, char *text) {
    s32 name_len = bounded_strlen(name, 256);
    s32 text_len = bounded_strlen(text, 256);
    s32 room = 148 - (current_candidate - candidate_buffer);

    room -= 3;
    room -= name_len;
    room -= 3;
    room -= text_len;
    room -= 1;
    if (room < 0) {
        return 0;
    }
    return 1;
}

void TWindowKeyBoardBase::write_name_and_text(char *name, char *text) {
    u8 *p = current_candidate;
    s32 n1 = bounded_strlen(name, 256);
    s32 n2;
    p[1] = n1;
    p[2] = candidate_index;
    p += 3;
    strncpy((char *)p, name, n1);
    p += n1;
    n1 = (s8)n1;
    n2 = bounded_strlen(text, 256);
    p[0] = n1;
    p[1] = n2;
    p[2] = 1;
    p += 3;
    strncpy((char *)p, text, n2);
    p += n2;
    *p++ = 0;
    candidate_bytes_remaining = 148 - (p - candidate_buffer);
    last_candidate = current_candidate;
}

void TWindowKeyBoardBase::append_text_entry(const char *text) {
    CandidateRecord *rec = reinterpret_cast<CandidateRecord *>(current_candidate);
    s32 idx = rec->len;
    s32 n;
    u8 *p = (u8 *)(idx + (saddr)rec);
    n = bounded_strlen(text, 256);
    p[3] = idx;
    p[4] = n;
    p[5] = 1;
    p += 6;
    strncpy((char *)p, text, n);
    p += n;
    *p++ = 0;
    candidate_bytes_remaining = 148 - (p - candidate_buffer);
    if (candidate_bytes_remaining < 0) {
        state_flags |= STATE_FLAG_CONVERSION_FIXED;
    }
    last_candidate = current_candidate;
}

s32 TWindowKeyBoardBase::can_fit_candidate(const char *text) {
    s32 len = ((CandidateRecord *)current_candidate)->len;
    s32 need = measure_string_len(text);

    if (candidate_bytes_remaining < need - len) {
        return 0;
    }
    return 1;
}

void TWindowKeyBoardBase::update_input(char *text) {
    remove_candidate(current_candidate);
    insert_string(text);
}

void TWindowKeyBoardBase::insert_string(char *src) {
    s32 n;
    u8 *p = current_candidate;
    s8 len = measure_string_len(src);
    CandidateRecord *rec;
    u8 *dst;
    s8 total;
    s8 *q;
    u8 saved = p[0];
    total = 0;
    p[0] = len;
    while ((s8)p[0] != 0) {
        s8 step = p[1] + 3;
        p += step;
        total += step;
    }
    n = len + 3;
    dst = p + n;
    do {
        *dst-- = *p--;
    } while (total-- != 0);
    q = (s8 *)current_candidate;
    *q++ = saved;
    *q++ = len;
    *q++ = candidate_index;
    strncpy((char *)q, src, len);
    candidate_bytes_remaining -= n;
    if (last_candidate > current_candidate) {
        last_candidate += n;
    }
}

void TWindowKeyBoardBase::remove_candidate(u8 *record) {
    s8 *src = (s8 *)record;
    s8 *dst = src;
    s32 len = src[1];
    s8 n;

    src += len + 3;
    *src = *dst;
    while (*src != 0) {
        CandidateRecord *from = (CandidateRecord *)src;
        CandidateRecord *to = (CandidateRecord *)dst;
        to->prev_len = from->prev_len;
        to->len = n = from->len;
        to->candidate_index = from->candidate_index;
        src += 3;
        dst += 3;
        while (n-- != 0) {
            *dst++ = *src++;
        }
    }
    *dst = *src;
    candidate_bytes_remaining += len + 3;
    if (last_candidate > current_candidate) {
        last_candidate -= len + 3;
    }
}

void TWindowKeyBoardBase::add_conversion_candidate(char *text) {
    char out[256];
    char tmp[256];
    char *p;
    u16 ch;
    s32 c;
    s32 c2;
    u16 *t;

    p = text;
    while (*p != 0) {
        ch = *p++;
        if ((ch & 0xE0) == 0x80 || (ch & 0xE0) == 0xE0) {
            ch <<= 8;
            ch |= *p++ & 0xFF;
        }
        if (ch == '\\') {
            return;
        }
        if (ch >= 0xA0 && ch <= 0xFF) {
            return;
        }
    }
    ime_request_convert_to_katakana(out, tmp);
    if (strcmp(text, out) != 0) {
        candidate_index++;
        candidate_count++;
        ime_request_next_candidate(out, tmp);
        return;
    }
    ime_request_convert_to_hiragana(out, tmp);
    if (strcmp(text, out) != 0) {
        candidate_index++;
        candidate_count++;
        ime_request_next_candidate(out, tmp);
        return;
    }
    ime_request_convert_to_fullwidth(out, tmp);
    if (strcmp(text, out) != 0) {
        candidate_index++;
        candidate_count++;
        ime_request_next_candidate(out, tmp);
        return;
    }
    p = text;
    while (*p != 0) {
        ch = *p++;
        if ((ch & 0xE0) == 0x80 && (ch & 0xE0) == 0x80) {
            ch <<= 8;
            ch |= *p++ & 0xFF;
            for (t = soft_keyboard_conversion_exclusions; *t != 0; t++) {
                if (ch == *t) {
                    return;
                }
            }
        }
    }
    ime_request_convert_to_halfwidth_kana(out, tmp);
    if (strcmp(text, out) != 0) {
        candidate_index++;
        candidate_count++;
        ime_request_next_candidate(out, tmp);
    }
}

void TWindowKeyBoardBase::skip_ime_candidates(int count) {
    char tmp[256];
    char out[256];
    u32 i;

    if (count != 241 && count != 240) {
        for (i = 1; i < count; i++) {
            ime_request_next_candidate(out, tmp);
        }
    }
}

s32 TWindowKeyBoardBase::has_unconvertible_char(u8 *text) {
    char *p = (char *)text;
    u16 ch;

    while (*p != 0) {
        ch = *p++;
        if ((ch & 0xE0) == 0x80 || (ch & 0xE0) == 0xE0) {
            ch <<= 8;
            ch |= *p++ & 0xFF;
        }
        if (ch == 0x814A) {
            return 1;
        }
        if (ch == 0x814B) {
            return 1;
        }
        if (ch == 0x819B) {
            return 1;
        }
        if (ch == 0x817E) {
            return 1;
        }
        if (ch == 0x81A8) {
            return 1;
        }
        if (ch == 0x81A9) {
            return 1;
        }
        if (ch == 0x81AA) {
            return 1;
        }
        if (ch == 0x81AB) {
            return 1;
        }
        if (ch == 0x8163) {
            return 1;
        }
        if (ch == 0x81A2) {
            return 1;
        }
        if (ch == 0x81A4) {
            return 1;
        }
        if (ch == 0x81F4) {
            return 1;
        }
        if (ch == 0x8199) {
            return 1;
        }
        if (ch >= 0xE000) {
            return 1;
        }
        if (ch >= 0xE0 && ch <= 0xFF) {
            return 1;
        }
    }
    return 0;
}

void TWindowKeyBoardBase::init_keyboard_text_field(u32 width, u32 lines) {
    if (lines == 0) {
        this->target_size.x = 100000.0f;
        this->target_size.y = 38.0f;
    } else {
        this->target_size.x = (f32)(0.1f + (8.0f + (f32)width));
        this->target_size.y = (f32)(20.0f + (f32)(lines * 20));
    }
    this->frame_size.x = (f32)this->target_size.x;
    this->frame_size.y = (f32)this->target_size.y;
    m_text.init(width, lines);
    active_text = &m_text;
    this->state_flags = 0;
}

void TWindowKeyBoardBase::set_default_input_mode() {
    switch (current_language) {
    case LANGUAGE_JAPANESE:
        composition_flags = COMPOSITION_FLAG_JAPANESE_INPUT | COMPOSITION_FLAG_ROMAJI;
        break;
    case LANGUAGE_ENGLISH:
    case LANGUAGE_GERMAN:
    case LANGUAGE_FRENCH:
    case LANGUAGE_SPANISH:
        composition_flags = COMPOSITION_FLAG_FULL_WIDTH_ALNUM | COMPOSITION_FLAG_ROMAJI;
        break;
    }
}

void TWindowKeyBoardBase::load_input_mode_options() {
    switch (current_language) {
    case LANGUAGE_JAPANESE:
        composition_flags = 0;
        if (test_keyboard_japanese_input_flag(client_index)) {
            composition_flags |= COMPOSITION_FLAG_JAPANESE_INPUT;
        }
        if (test_keyboard_full_width_alnum_flag(client_index)) {
            composition_flags |= COMPOSITION_FLAG_FULL_WIDTH_ALNUM;
        }
        if (test_keyboard_romaji_flag(client_index)) {
            composition_flags |= COMPOSITION_FLAG_ROMAJI;
        }
        if (test_keyboard_katakana_flag(client_index)) {
            composition_flags |= COMPOSITION_FLAG_KATAKANA;
        }
        break;
    case LANGUAGE_ENGLISH:
    case LANGUAGE_GERMAN:
    case LANGUAGE_FRENCH:
    case LANGUAGE_SPANISH:
        composition_flags = COMPOSITION_FLAG_FULL_WIDTH_ALNUM | COMPOSITION_FLAG_ROMAJI;
        break;
    }
}

void TWindowKeyBoardBase::set_ascii_only() {
    composition_flags = COMPOSITION_FLAG_FULL_WIDTH_ALNUM | COMPOSITION_FLAG_ASCII_ONLY;
}

void TWindowKeyBoardBase::set_uppercase_only() {
    set_ascii_only();
    composition_flags |= COMPOSITION_FLAG_UPPERCASE_ONLY;
}

void TWindowKeyBoardBase::set_alnum_only() {
    set_ascii_only();
    composition_flags |= COMPOSITION_FLAG_ALNUM_ONLY;
}

void TWindowKeyBoardBase::set_digits_only() {
    composition_flags = COMPOSITION_FLAG_FULL_WIDTH_ALNUM | COMPOSITION_FLAG_ASCII_ONLY | COMPOSITION_FLAG_DIGITS_ONLY;
}

void TWindowKeyBoardBase::reset_input() {
    m_text.reset_state();
    m_text2.reset_state();
    active_text = &m_text;
    state_flags = 0;
    current_candidate = NULL;
    last_candidate = NULL;
}

void TWindowKeyBoardBase::flush_if_flagged() {
    if (has_chosen_chat_shortcut() != 0) {
        reset_input();
    }
}

s32 TWindowKeyBoardBase::has_text() {
    if (this->m_text.length != 0) {
        return 1;
    }
    return this->m_text2.length != 0 ? 1 : 0;
}

int TWindowKeyBoardBase::is_converting() {
    return (state_flags & STATE_FLAG_CONVERTING) != 0;
}

s32 TWindowKeyBoardBase::measure_text_overflow() {
    u32 a = 0;
    u32 b = 0;
    u32 c = 0;
    u16 ch;
    u16 *p = m_text.buffer;
    while ((s32)*p != 0) {
        ch = *p++;
        if (m_text.measure_char_overflow(ch, &a, &b, &c) != 0) {
            break;
        }
    }
    c += 1;
    if (!(composition_flags & COMPOSITION_FLAG_ASCII_ONLY)) {
        c += 2;
    }
    return c;
}

void TWindowKeyBoardBase::export_text(char *out) {
    u32 a = 0;
    u32 b = 0;
    u32 c = 0;
    u16 code;
    u16 *in = m_text.buffer;
    if (!(composition_flags & COMPOSITION_FLAG_ASCII_ONLY) && (s32)*in != 0) {
        out[0] = '\t';
        if (current_language == LANGUAGE_JAPANESE) {
            out[1] = 'J';
            out += 2;
        } else {
            out[1] = 'E';
            out += 2;
        }
    }
    while ((s32)*in != 0) {
        code = *in++;
        get_font_char_advance(map_char_to_font_code(code));
        if (m_text.measure_char_overflow(code, &a, &b, &c)) {
            *out = 0;
            return;
        }
        if (code & 0xFF00) {
            *out++ = (code >> 8) & 0xFF;
        }
        *out++ = code;
    }
    *out = 0;
}

void TWindowKeyBoardBase::commit_composition_text() {
    s32 n;
    s32 nx;
    s8 *src;
    u16 *dst;
    u16 c;
    u32 cnt;
    u32 i;
    u16 *s;
    u16 *d;
    if (state_flags & STATE_FLAG_CONVERTING) {
        convert_trailing_romaji(1);
        src = reinterpret_cast<s8 *>(candidate_buffer);
        i = 0;
        dst = m_text2.buffer;
        while (*src != 0) {
            cnt = src[1];
            src += 3;
            while (cnt-- != 0 && i < m_text2.capacity) {
                c = *src++;
                if ((c & 0xE0) == 0x80 || (c & 0xE0) == 0xE0) {
                    c = (u8)c << 8;
                    c |= *src & 0xFF;
                    cnt--;
                    src++;
                }
                *dst++ = c;
                i++;
            }
        }
        *dst = 0;
        m_text2.length = i;
        state_flags &= ~STATE_FLAG_CONVERTING;
    }
    m_text.check_text_overflow(m_text2.buffer);
    s = m_text2.buffer;
    n = 0;
    while ((s32)*s != 0) {
        s++;
        n++;
    }
    if (n > 0) {
        m_text.make_room_in_buffer(m_text.cursor, n);
        s = m_text2.buffer;
        d = m_text.buffer + m_text.cursor;
        while ((s32)*s != 0) {
            *d++ = *s++;
        }
        m_text.cursor += n;
    }
    init();
}

void TWindowKeyBoardBase::init() {
    m_text2.reset_state();
    active_text = &m_text;
    state_flags &= ~0x86;
}

void TWindowKeyBoardBase::insert_character(u16 code) {
    s32 f;
    if (current_language == LANGUAGE_JAPANESE && code >= 0x80U && code < 0x100U) {
        return;
    }
    if (!(state_flags & 0x80) && m_input_mode >= 1U) {
        convert_trailing_romaji(1);
        if (m_input_mode == 2) {
            state_flags |= 0x80;
        }
        if (m_input_mode == 3 && (state_flags & STATE_FLAG_COMPOSING)) {
            commit_composition_text();
        }
    }
    if ((state_flags & STATE_FLAG_CONVERTING) || (composition_flags & COMPOSITION_FLAG_COMMITS_EACH_CHARACTER)) {
        commit_composition_text();
    }
    f = composition_flags;
    if ((f & COMPOSITION_FLAG_ASCII_ONLY) && code >= 0x80U) {
        return;
    }
    if ((f & COMPOSITION_FLAG_UPPERCASE_ONLY) && !((s32)code >= 'A' && (s32)code <= 'Z')) {
        return;
    }
    if ((f & COMPOSITION_FLAG_ALNUM_ONLY) && !is_alnum(code)) {
        return;
    }
    f = composition_flags;
    if ((f & COMPOSITION_FLAG_DIGITS_ONLY) && !((s32)code >= '0' && (s32)code <= '9')) {
        return;
    }
    if (!(f & COMPOSITION_FLAG_JAPANESE_INPUT)) {
        active_text->insert_char(code);
        return;
    }
    if (!(state_flags & STATE_FLAG_COMPOSING)) {
        active_text = &m_text2;
        state_flags |= STATE_FLAG_COMPOSING;
    }
    active_text->insert_char(code);
    if (m_input_mode == 0 && !(state_flags & 0x80)) {
        convert_trailing_romaji(0);
    }
}

void TWindowKeyBoardBase::set_text(const char *s) {
    m_text.set_text_from_string(s);
}

void TWindowKeyBoardBase::insert_party_member_name(s32 slot) {
    const char *name;
    u16 flags = state_flags;
    u32 cursor;
    if (flags & STATE_FLAG_COMPOSING) {
        if (flags & STATE_FLAG_CONVERTING) {
            convert_trailing_romaji(1);
        }
        commit_composition_text();
    }
    name = get_party_member_name(slot);
    if (name != NULL) {
        text_builder_reset();
        cursor = m_text.cursor;
        if (cursor != 0) {
            if (cursor == m_text.length) {
                text_builder_append(" > ");
                text_builder_append(name);
            } else {
                text_builder_append(" ");
                text_builder_append(name);
                text_builder_append(" ");
            }
        } else {
            text_builder_append(name);
            if (m_text.length != 0) {
                text_builder_append(" ");
            }
        }
        m_text.append_text((u8 *)get_shared_text_buffer());
    }
}

void TWindowKeyBoardBase::key_enter() {
    if (!(state_flags & STATE_FLAG_COMPOSING)) {
        if (!(request_flags & REQUEST_FLAG_REJECT_BLANK_TEXT) || !this->m_text.is_buffer_blank()) {
            state_flags = (u16)(state_flags | STATE_FLAG_CONFIRMED);
        }
    } else {
        commit_composition_text();
    }
}

void TWindowKeyBoardBase::key_space() {
    s32 mode_flags;
    u16 flags = state_flags;
    if (flags & STATE_FLAG_CONVERTING) {
        if ((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD) {
            select_previous();
            return;
        }
        select_next();
        return;
    }
    if (flags & STATE_FLAG_COMPOSING) {
        convert_input_text();
        return;
    }
    mode_flags = (s32)composition_flags;
    if (mode_flags & COMPOSITION_FLAG_UPPERCASE_ONLY) {
        return;
    }
    if (mode_flags & COMPOSITION_FLAG_ALNUM_ONLY) {
        return;
    }
    if (mode_flags & COMPOSITION_FLAG_DIGITS_ONLY) {
        return;
    }
    active_text->insert_char(' ');
}

void TWindowKeyBoardBase::key_convert() {
    u16 flags;

    flags = state_flags;
    if (flags & STATE_FLAG_CONVERTING) {
        if ((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD) {
            select_previous();
            return;
        }
        select_next();
        return;
    }
    if (flags & STATE_FLAG_COMPOSING) {
        convert_input_text();
    }
}

void TWindowKeyBoardBase::key_escape() {
    u16 flags = state_flags;
    if (flags & STATE_FLAG_CONVERTING) {
        state_flags = flags & ~STATE_FLAG_CONVERTING;
        return;
    }
    if (flags & STATE_FLAG_COMPOSING) {
        init();
        return;
    }
    if (m_text.length != 0) {
        this->m_text.reset_state();
        return;
    }
    state_flags = flags | STATE_FLAG_CANCELLED;
}

void TWindowKeyBoardBase::key_backspace() {
    u16 flags = state_flags;
    if (flags & STATE_FLAG_CONVERTING) {
        if (request_flags & 1) {
            select_previous();
            return;
        }
        state_flags = flags & ~STATE_FLAG_CONVERTING;
        return;
    }
    if (active_text->cursor != 0) {
        active_text->cursor--;
        active_text->delete_char();
        if ((state_flags & STATE_FLAG_COMPOSING) && active_text->length == 0) {
            init();
        }
    }
}

void TWindowKeyBoardBase::handle_backspace() {
    u16 flags = state_flags;
    if (flags & STATE_FLAG_CONVERTING) {
        if (request_flags & 1) {
            this->select_previous();
            return;
        }
        state_flags = flags & ~STATE_FLAG_CONVERTING;
        return;
    }
    if (active_text->cursor == 0) {
        state_flags = flags | STATE_FLAG_CANCELLED;
        return;
    }
    active_text->cursor--;
    active_text->delete_char();
    if ((state_flags & STATE_FLAG_COMPOSING) && active_text->length == 0) {
        init();
    }
}

void TWindowKeyBoardBase::key_delete() {
    u16 flags = state_flags;
    if (flags & STATE_FLAG_CONVERTING) {
        state_flags = flags & ~STATE_FLAG_CONVERTING;
        return;
    }
    active_text->delete_char();
    if ((state_flags & STATE_FLAG_COMPOSING) && active_text->length == 0) {
        init();
    }
}

void TWindowKeyBoardBase::key_right() {
    if (state_flags & STATE_FLAG_CONVERTING) {
        if ((request_flags & 1) && !((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD)) {
            select_next_segment();
            return;
        }
        extend_segment();
        return;
    }
    if (active_text->cursor < active_text->length) {
        active_text->cursor++;
    }
}

void TWindowKeyBoardBase::key_left() {
    if (state_flags & STATE_FLAG_CONVERTING) {
        if ((request_flags & 1) && !(composition_flags & COMPOSITION_FLAG_SHIFT_HELD)) {
            process_input();
            return;
        }
        shrink_segment();
        return;
    }
    if (active_text->cursor != 0) {
        active_text->cursor--;
    }
}

void TWindowKeyBoardBase::key_down() {
    if (state_flags & STATE_FLAG_CONVERTING) {
        if (request_flags & 1) {
            select_next();
            return;
        }
        select_next_segment();
    }
}

void TWindowKeyBoardBase::key_up() {
    if (state_flags & STATE_FLAG_CONVERTING) {
        if (request_flags & 1) {
            select_previous();
            return;
        }
        process_input();
    }
}

void TWindowKeyBoardBase::key_f1() {
    if (!(request_flags & REQUEST_FLAG_NO_CHAT_SHORTCUTS)) {
        if ((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD) {
            insert_party_member_name(0);
            return;
        }
        if (!(state_flags & STATE_FLAG_COMPOSING) && is_chat_shortcut_set(CHAT_SHORTCUT_F1)) {
            active_chat_shortcut = CHAT_SHORTCUT_F1;
            state_flags = (u16)(state_flags | STATE_FLAG_CONFIRMED | STATE_FLAG_SHORTCUT_CHOSEN);
        }
    }
}

void TWindowKeyBoardBase::key_f2() {
    if (!(request_flags & REQUEST_FLAG_NO_CHAT_SHORTCUTS)) {
        if ((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD) {
            insert_party_member_name(1);
            return;
        }
        if (!(state_flags & STATE_FLAG_COMPOSING) && is_chat_shortcut_set(CHAT_SHORTCUT_F2)) {
            active_chat_shortcut = CHAT_SHORTCUT_F2;
            state_flags = (u16)(state_flags | STATE_FLAG_CONFIRMED | STATE_FLAG_SHORTCUT_CHOSEN);
        }
    }
}

void TWindowKeyBoardBase::key_f3() {
    if (!(request_flags & REQUEST_FLAG_NO_CHAT_SHORTCUTS)) {
        if ((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD) {
            insert_party_member_name(2);
            return;
        }
        if (!(state_flags & STATE_FLAG_COMPOSING) && is_chat_shortcut_set(CHAT_SHORTCUT_F3)) {
            active_chat_shortcut = CHAT_SHORTCUT_F3;
            state_flags = (u16)(state_flags | STATE_FLAG_CONFIRMED | STATE_FLAG_SHORTCUT_CHOSEN);
        }
    }
}

void TWindowKeyBoardBase::key_f4() {
    if (request_flags & REQUEST_FLAG_NO_CHAT_SHORTCUTS) {
        return;
    }
    if ((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD) {
        return;
    }
    if (state_flags & STATE_FLAG_COMPOSING) {
        return;
    }
    if (!is_chat_shortcut_set(CHAT_SHORTCUT_F4)) {
        return;
    }
    active_chat_shortcut = CHAT_SHORTCUT_F4;
    state_flags = (u16)(state_flags | STATE_FLAG_CONFIRMED | STATE_FLAG_SHORTCUT_CHOSEN);
}

void TWindowKeyBoardBase::key_f5() {
    if (request_flags & REQUEST_FLAG_NO_CHAT_SHORTCUTS) {
        return;
    }
    if ((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD) {
        return;
    }
    if (state_flags & STATE_FLAG_COMPOSING) {
        return;
    }
    if (!is_chat_shortcut_set(CHAT_SHORTCUT_F5)) {
        return;
    }
    active_chat_shortcut = CHAT_SHORTCUT_F5;
    state_flags = (u16)(state_flags | STATE_FLAG_CONFIRMED | STATE_FLAG_SHORTCUT_CHOSEN);
}

void TWindowKeyBoardBase::key_f6() {
    char text[256];
    char name[256];
    s32 count;
    u16 flags;
    if (!((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD)) {
        flags = state_flags;
        if (flags & STATE_FLAG_COMPOSING) {
            if (!(flags & STATE_FLAG_CONVERTING)) {
                convert_input_text();
                count = this->candidate_count;
                if (state_flags & STATE_FLAG_CONVERSION_FIXED) {
                    return;
                }
                do {
                    this->candidate_count = count;
                    count = ime_request_extend_segment(name, text);
                } while (count != 0);
                add_conversion_candidate(name);
                name[0] = 0;
                write_name_and_text(name, name);
            }
            set_kanji_mode();
        } else if (!(request_flags & REQUEST_FLAG_NO_CHAT_SHORTCUTS) && is_chat_shortcut_set(CHAT_SHORTCUT_F6)) {
            active_chat_shortcut = CHAT_SHORTCUT_F6;
            state_flags = (u16)(state_flags | STATE_FLAG_CONFIRMED | STATE_FLAG_SHORTCUT_CHOSEN);
        }
    }
}

void TWindowKeyBoardBase::key_f7() {
    char text[256];
    char name[256];
    s32 count;
    u16 flags;
    if (!((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD)) {
        flags = state_flags;
        if (flags & STATE_FLAG_COMPOSING) {
            if (!(flags & STATE_FLAG_CONVERTING)) {
                convert_input_text();
                count = this->candidate_count;
                if (state_flags & STATE_FLAG_CONVERSION_FIXED) {
                    return;
                }
                do {
                    this->candidate_count = count;
                    count = ime_request_extend_segment(name, text);
                } while (count != 0);
                add_conversion_candidate(name);
                name[0] = 0;
                write_name_and_text(name, name);
            }
            set_kana_mode();
        } else if (!(request_flags & REQUEST_FLAG_NO_CHAT_SHORTCUTS) && is_chat_shortcut_set(CHAT_SHORTCUT_F7)) {
            active_chat_shortcut = CHAT_SHORTCUT_F7;
            state_flags = (u16)(state_flags | STATE_FLAG_CONFIRMED | STATE_FLAG_SHORTCUT_CHOSEN);
        }
    }
}

void TWindowKeyBoardBase::key_f8() {
    if (request_flags & REQUEST_FLAG_NO_CHAT_SHORTCUTS) {
        return;
    }
    if ((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD) {
        return;
    }
    if (state_flags & STATE_FLAG_COMPOSING) {
        return;
    }
    if (!is_chat_shortcut_set(CHAT_SHORTCUT_F8)) {
        return;
    }
    active_chat_shortcut = CHAT_SHORTCUT_F8;
    state_flags = (u16)(state_flags | STATE_FLAG_CONFIRMED | STATE_FLAG_SHORTCUT_CHOSEN);
}

void TWindowKeyBoardBase::key_f9() {
    if (request_flags & REQUEST_FLAG_NO_CHAT_SHORTCUTS) {
        return;
    }
    if ((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD) {
        return;
    }
    if (state_flags & STATE_FLAG_COMPOSING) {
        return;
    }
    if (!is_chat_shortcut_set(CHAT_SHORTCUT_F9)) {
        return;
    }
    active_chat_shortcut = CHAT_SHORTCUT_F9;
    state_flags = (u16)(state_flags | STATE_FLAG_CONFIRMED | STATE_FLAG_SHORTCUT_CHOSEN);
}

void TWindowKeyBoardBase::key_f10() {
    if (request_flags & REQUEST_FLAG_NO_CHAT_SHORTCUTS) {
        return;
    }
    if ((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD) {
        return;
    }
    if (state_flags & STATE_FLAG_COMPOSING) {
        return;
    }
    if (!is_chat_shortcut_set(CHAT_SHORTCUT_F10)) {
        return;
    }
    active_chat_shortcut = CHAT_SHORTCUT_F10;
    state_flags = (u16)(state_flags | STATE_FLAG_CONFIRMED | STATE_FLAG_SHORTCUT_CHOSEN);
}

void TWindowKeyBoardBase::key_f11() {
    if (request_flags & REQUEST_FLAG_NO_CHAT_SHORTCUTS) {
        return;
    }
    if ((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD) {
        return;
    }
    if (state_flags & STATE_FLAG_COMPOSING) {
        return;
    }
    if (!is_chat_shortcut_set(CHAT_SHORTCUT_F11)) {
        return;
    }
    active_chat_shortcut = CHAT_SHORTCUT_F11;
    state_flags = (u16)(state_flags | STATE_FLAG_CONFIRMED | STATE_FLAG_SHORTCUT_CHOSEN);
}

void TWindowKeyBoardBase::key_f12() {
    if (request_flags & REQUEST_FLAG_NO_CHAT_SHORTCUTS) {
        return;
    }
    if ((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD) {
        return;
    }
    if (state_flags & STATE_FLAG_COMPOSING) {
        return;
    }
    if (!is_chat_shortcut_set(CHAT_SHORTCUT_F12)) {
        return;
    }
    active_chat_shortcut = CHAT_SHORTCUT_F12;
    state_flags = (u16)(state_flags | STATE_FLAG_CONFIRMED | STATE_FLAG_SHORTCUT_CHOSEN);
}

void TWindowKeyBoardBase::key_home() {
    if (!(state_flags & STATE_FLAG_CONVERTING)) {
        active_text->cursor = 0;
    }
}

void TWindowKeyBoardBase::key_end() {
    if (!(state_flags & STATE_FLAG_CONVERTING)) {
        active_text->cursor = active_text->length;
    }
}

void TWindowKeyBoardBase::update_input_state() {
    u16 flags;

    flags = state_flags;
    if (flags & STATE_FLAG_CONVERTING) {
        if ((s32)composition_flags & COMPOSITION_FLAG_SHIFT_HELD) {
            select_previous();
            return;
        }
        select_next();
        return;
    }
    if (flags & STATE_FLAG_COMPOSING) {
        convert_input_text();
    }
}

void TWindowKeyBoardBase::convert_composition() {
    char text[256];
    char name[256];
    s32 count;
    u16 flags = state_flags;
    if (flags & STATE_FLAG_COMPOSING) {
        if (!(flags & STATE_FLAG_CONVERTING)) {
            convert_input_text();
            count = this->candidate_count;
            if (state_flags & STATE_FLAG_CONVERSION_FIXED) {
                return;
            }
            do {
                this->candidate_count = count;
                count = ime_request_extend_segment(name, text);
            } while (count != 0);
            add_conversion_candidate(name);
            name[0] = 0;
            write_name_and_text(name, name);
        }
        if ((s32)this->candidate_index != 241) {
            set_kana_mode();
            return;
        }
        set_kanji_mode();
    }
}

void TWindowKeyBoardBase::key_none() {}

void TWindowKeyBoardBase::key_clear() {
    if (state_flags & STATE_FLAG_COMPOSING) {
        init();
    }
    if (m_text.length != 0) {
        this->m_text.reset_state();
    }
    state_flags = (u16)(state_flags | STATE_FLAG_CANCELLED);
}

s32 TWindowKeyBoardBase::get_state() {
    return m_text.cursor;
}

int TWindowKeyBoardBase::is_alnum(u16 code) {
    if ((s32)code < '0') {
        return 0;
    }
    if ((s32)code <= '9') {
        return 1;
    }
    if ((s32)code < 'A') {
        return 0;
    }
    if ((s32)code <= 'Z') {
        return 1;
    }
    if ((s32)code < 'a') {
        return 0;
    }
    if ((s32)code <= 'z') {
        return 1;
    }
    return 0;
}

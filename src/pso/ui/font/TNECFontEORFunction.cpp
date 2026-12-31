#include "ByteOrder.h"
#include "pso/ui/font/TNECFontEORFunction.h"
#include <ginja/GinjaTextureHeader.h>
#include "types.h"
#include "pso/system/task/TObject.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/font/MenuFontGlyphs.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/ui/window/TWindowCtrl.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/ui/Language.h"
#include "pso/render/render_util.h"
#include <dolphin/os/OSCache.h>
#include "pso/ui/frontend/TAdSubPlyItemGC.h"
#include "pso/system/memory.h"
#include <ginja/GinjaTextureInput.h>
#include "pso/system/ResourceFile.h"
#include "pso/ui/MenuText.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include <ginja/TextureLoad.h>
#include "pso/render/GinjaTexture.h"
#include "pso/network/TLobby.h"
#include "pso/system/TLanguage.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/system/MallocLoadFilePrc.h"

/* Colours of the "\tC0".."\tC9" text control codes (parse_text_control_codes), ARGB. */
const u32 text_control_color_palette[10] = {
    0xFF000000, 0xFF0000FF, 0xFF00FF00, 0xFF00FFFF, 0xFFFF0000,
    0xFFFF00FF, 0xFFFFFF00, 0xFFFFFFFF, 0xFFFF8080, 0xFF8080FF,
};

u32 *menu_font_glyph_pixel_buffers[2];
GinjaTextureInput menu_font_render_rects[2];
NJS_TEXNAME menu_font_texnames[2];
NJS_TEXLIST menu_font_texture_list[1] = { { menu_font_texnames, 2 } };
s32 menu_font_char_advance_table[191] = {
    7,  9,  13, 11, 15, 14, 7,  8,  8,  11, 11, 7,  11, 7,  11, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 7,  7,  9,
    11, 9,  10, 15, 13, 12, 13, 12, 11, 11, 13, 12, 8,  11, 12, 11, 15, 12, 13, 11, 13, 12, 11, 13, 12, 13, 15, 12,
    13, 11, 8,  11, 8,  8,  9,  8,  12, 11, 12, 11, 12, 10, 12, 11, 6,  9,  11, 6,  14, 11, 12, 11, 11, 9,  11, 10,
    11, 12, 15, 11, 11, 11, 9,  8,  9,  9,  9,  12, 7,  10, 13, 10, 10, 7,  10, 8,  17, 9,  12, 11, 9,  17, 9,  7,
    11, 8,  8,  8,  11, 11, 8,  7,  6,  9,  12, 13, 13, 13, 10, 13, 13, 13, 13, 13, 13, 17, 13, 11, 11, 11, 11, 8,
    8,  8,  8,  12, 12, 13, 13, 13, 13, 13, 11, 13, 12, 12, 12, 12, 15, 11, 10, 12, 12, 12, 12, 12, 12, 17, 12, 12,
    12, 12, 12, 6,  6,  6,  6,  11, 11, 12, 12, 12, 12, 12, 11, 12, 11, 11, 11, 11, 11, 11, 11,
};

const char *nec_font_eor_class_name = "TNECFontEORFunction";

u8 *menu_font_glyph_data;

// The menu font's palette, loaded as one TLUT.
enum MenuFontPaletteEntries { MENU_FONT_PALETTE_ENTRIES = 128 };

u16 *menu_font_palette;
s32 menu_font_upload_flags;
MenuGlyphEntry *menu_font_glyph_table;
u8 menu_font_upload_epoch;
TObject *menu_font_object;

s32 TWindowCtrl::get_pulse_color() {
    if (instance == NULL) {
        return -0x1600;
    }
    return instance->pulse_color;
}

void load_menu_font(void) {
    u32 m;
    MenuGlyphEntry *g;
    u32 i;
    u32 j;
    u32 k;
    u32 u;
    u32 v;
    load_font_texture();
    menu_font_glyph_data = load_disc_file("S18all04.fon");
    release_menu_font();
    for (i = 0; i < 2; i++) {
        set_render_rect(&menu_font_render_rects[i], NULL, 0x208, 256, 256);
        set_texture_name(menu_font_texnames + i, menu_font_render_rects + i, i + 0xDCF28, 0x08800000);
    }
    load_texture_list(menu_font_texture_list);
    for (m = 0; m < 2; m++) {
        menu_font_glyph_pixel_buffers[m] = menu_font_texture_list[0].textures[m].texture->surface->header.pixels;
        {
            u32 *p = menu_font_glyph_pixel_buffers[m];
            s32 n;
            for (n = 0; n < (s32)(MENU_FONT_PAGE_SIZE / sizeof(u32)); n++) {
                *p++ = 0;
            }
        }
    }
    menu_font_palette = new u16[MENU_FONT_PALETTE_ENTRIES];
    {
        u32 *p = (u32 *)menu_font_palette;
        s32 n;
        for (n = 0; n < 64; n++) {
            *p++ = 0;
        }
    }
    // GX reads the palette as big-endian halfwords.
    pso_write_be16(&menu_font_palette[0], 0xFFF);
    pso_write_be16(&menu_font_palette[1], 0x3FFF);
    pso_write_be16(&menu_font_palette[2], 0x5FFF);
    pso_write_be16(&menu_font_palette[3], 0x7FFF);
    set_texture_list(menu_font_texture_list);
    for (i = 0; i < 2; i++) {
        set_context_texture_palette_bank(i, 0);
    }
    g = new MenuGlyphEntry[288];
    menu_font_glyph_table = g;
    for (i = 0; i < 2; i++) {
        v = 0;
        for (j = 0; j < 12; j++) {
            u = 0;
            for (k = 0; k < 12; k++) {
                g->code = 0x2EF;
                g->width = 9;
                g->epoch = 240;
                g->page = i;
                g->x = u;
                g->y = v;
                g++;
                u += 20;
            }
            v += 20;
        }
    }
    menu_font_upload_epoch = 0;
    menu_font_upload_flags = 3;
    menu_font_object = new TNECFontEORFunction();
}

void free_menu_font() {
    delete menu_font_object;
    release_texture_list(menu_font_texture_list);
    delete[] menu_font_glyph_table;
    delete[] menu_font_palette;
    safe_free(menu_font_glyph_data);
}

void draw_menu_font_string_white(const char *text, f32 x, f32 y) {
    draw_menu_font_string(text, -1, 0, x, y, 0.5f);
}

void draw_menu_text(f32 x, f32 y, const char *text, u32 color) {
    draw_menu_font_string(text, color, 0, x, y, 0.5f);
}

void draw_menu_text_scaled(f32 x, f32 y, f32 scale, const char *text, u32 color) {
    draw_menu_font_string(text, color, 0, x, y, scale);
}

void draw_menu_font_string(const char *s, s32 color, u32 flags, f32 x, f32 y, f32 scale) {
    s32 mb = 0;
    TexturedQuad quad;
    s32 c;
    unsigned char hi;
    u8 lo;
    u16 code;
    u8 w;
    if ((*s) == 0) {
        return;
    }
    if (current_language == LANGUAGE_JAPANESE) {
        mb = 1;
    }
    quad.x0 = x;
    quad.y0 = y;
    set_default_alpha_blend();
    reset_gauge(0);
    flags &= 1;
    while ((*s) != 0) {
        s = parse_text_control_codes(s, &mb, 0);
        c = *((u8 *)s);
        if (((s8)c) == 0) {
            continue;
        }
        hi = c;
        s++;
        if (c == 10) {
            if (flags != 0) {
                quad.x0 += 9.0f;
            } else {
                quad.x0 = x;
                quad.y0 += 20.0f;
            }
        } else if (c == ' ') {
            quad.x0 += 9.0f;
        } else {
            if ((mb != 0) && (((c & 0xE0) == 0x80) || ((c & 0xE0) == 0xE0))) {
                lo = *((u8 *)s);
                s++;
            } else {
                lo = hi;
                hi = 0;
            }
            code = hi << 8;
            code |= lo;
            w = bind_menu_font_glyph(map_char_to_font_code(code), &quad, color);
            set_glyph_quad_extents(w, &quad);
            draw_textured_quad_at_depth(&quad.x0, scale);
            quad.x0 += (f32)w;
        }
    }
    end_render_forward();
}

void reset_gauge(void *p) {
    begin_screen_draw(1);
    set_gauge_param(p);
    set_draw_texture_and_color(0, -1);
}

void end_render_forward() {
    end_screen_draw();
}

void set_gauge_param(void *gauge) {
    set_texture_list(menu_font_texture_list);
}

// Binds the cached glyph's page and color, sets the quad's top-left uv and returns the glyph width.
u8 bind_menu_font_glyph(u16 glyph, TexturedQuad *pos, s32 color) {
    MenuGlyphEntry *entry = find_cached_glyph(glyph);
    entry->epoch = menu_font_upload_epoch;
    set_draw_texture_and_color(entry->page, color);
    pos->u0 = (f32)entry->x / 256.0f;
    pos->v0 = (f32)entry->y / 256.0f;
    return entry->width;
}

MenuGlyphEntry *find_cached_glyph(u16 code) {
    MenuGlyphEntry *free_slot;
    MenuGlyphEntry *g;
    MenuGlyphEntry *p;
    MenuGlyphEntry *q;
    u32 i;
    u32 j;

    free_slot = NULL;
    g = &menu_font_glyph_table[code & 0x7F];
    if (g->code == code) {
        return g;
    }
    if (g[128].code == code) {
        return &g[128];
    }
    if (upload_glyph_if_needed(code, g, &free_slot) != 0) {
        return g;
    }
    if (upload_glyph_if_needed(code, &g[128], &free_slot) != 0) {
        return &g[128];
    }
    p = &menu_font_glyph_table[256];
    for (i = 0; i < 31; i++, p++) {
        if (p->code == code) {
            return p;
        }
        if (upload_glyph_if_needed(code, p, &free_slot) != 0) {
            return p;
        }
    }
    q = menu_font_glyph_table;
    for (j = 0; j < 256; j++, q++) {
        if (q->code == code) {
            return q;
        }
        if (upload_glyph_if_needed(code, q, &free_slot) != 0) {
            return q;
        }
    }
    if (free_slot == NULL) {
        return &menu_font_glyph_table[287];
    }
    upload_font_glyph(code, free_slot);
    return free_slot;
}

s32 upload_glyph_if_needed(u16 code, MenuGlyphEntry *free_slot, MenuGlyphEntry **pending_slot) {
    u8 slot_epoch = free_slot->epoch;
    if (slot_epoch == menu_font_upload_epoch) {
        return 0;
    }
    if (slot_epoch != (u8)(menu_font_upload_epoch - 1)) {
        upload_font_glyph(code, free_slot);
        return 1;
    }
    if (*pending_slot == NULL) {
        *pending_slot = free_slot;
    }
    return 0;
}

void upload_font_glyph(u16 c, MenuGlyphEntry *g) {
    u8 *tex;
    u32 i;
    u32 j;
    u8 *src;
    u8 x;
    u8 y;
    g->code = c;
    if (c >= 0xE000) {
        c -= 0xDF20;
    }
    g->width = get_font_char_advance(c);
    tex = (u8 *)menu_font_glyph_pixel_buffers[g->page];
    y = g->y;
    x = g->x;
    src = menu_font_glyph_data + (u16)(c - 0x20) * 90;
    for (j = 0; j < 18; j++) {
        for (i = 0; i < 5; i++) {
            u8 b = *src;
            u8 *dst = tex + calc_ci4_tile_offset((u32)(x + i * 4), (u32)(y + j));
            pack_ci4_texels(dst, b);
            src++;
        }
    }
    DCStoreRange(tex, MENU_FONT_PAGE_SIZE);
    menu_font_upload_flags |= 1;
}

s32 calc_ci4_tile_offset(u32 x, u32 y) {
    s32 tile = (x * 4) & 0x7FFFFFE0;
    s32 r = tile + ((s32)(x & 6) >> 1);
    r += (y << 7) & 0x7FFFFC00;
    r += (s32)((y & 7) << 3) >> 1;
    return r;
}

void pack_ci4_texels(u8 *dst, u32 pixel) {
    dst[0] = (pixel >> 4) & 3;
    dst[0] |= (pixel >> 2) & 0x30;
    dst[1] = pixel & 3;
    dst[1] |= (pixel * 4) & 0x30;
}

u16 map_char_to_font_code(u16 c) {
    if (c & 0x80) {
        c--;
    }
    if (c < 0x9F) {
        return c;
    }
    if (c < 0x8140) {
        c -= 0x1F;
    } else if (c < 0x824F) {
        c += 0x5EC0;
    } else if (c < 0x829E) {
        c += 0x5E6E;
    } else if (c < 0x8340) {
        c += 0x5E6B;
    } else if (c < 0x839E) {
        c += 0x5E1C;
    } else if (c < 0x8440) {
        c += 0x5E15;
    } else if (c < 0x849E) {
        c += 0x5DAB;
    } else if (c < 0x889E) {
        c += 0x5D9F;
    } else if (c < 0xF040) {
        if (c > 0xA000) {
            c -= 0x4000;
        }
        c -= (u8)((u32)(c - 0x8800) >> 8) * 0x44;
        c += 0x59BF;
    } else {
        c += 0xB1B;
    }
    return c;
}

s32 is_alpha_char(u16 code) {
    if (code < 0x41U) {
        return 0;
    }
    if (code > 0x7AU) {
        return 0;
    }
    if (code >= 0x61U) {
        return 1;
    }
    return code <= 0x5AU ? 1 : 0;
}

u8 get_font_char_advance(u16 c) {
    if (c < 0x21) {
        return 9;
    }
    if (c > 0xDF) {
        return 18;
    }
    return menu_font_char_advance_table[(u16)(c - 0x21)];
}

u32 calc_fullwidth_text_width(const char *s) {
    f32 max = 0.0f;
    u32 w = 0;
    u8 c;
    s32 hi;
    u16 code;
    u8 lo;
    if (s == NULL) {
        return 0;
    }
    while (*s != 0) {
        c = *s++;
        hi = c;
        if (c == '\n') {
            if (max < (f32)w) {
                max = (f32)w;
            }
            w = 0;
        } else if (c == ' ') {
            w += 18;
        } else {
            if ((c & 0xE0) == 0xE0) {
                lo = *s++;
            } else {
                lo = c;
                hi = 0;
            }
            code = hi << 8;
            code |= lo;
            w += get_font_char_advance(code);
        }
    }
    if (max < (f32)w) {
        max = (f32)w;
    }
    return max;
}

u32 calc_text_width(const char *s) {
    f32 max = 0.0f;
    u32 w = 0;
    u8 c;
    s32 hi;
    u16 code;
    u8 lo;
    if (s == 0) {
        return 0;
    }
    while ((*s) != 0) {
        c = *(s++);
        hi = c;
        if (c == '\n') {
            if (max < ((f32)w)) {
                max = (f32)w;
            }
            w = 0;
        } else if (c == ' ') {
            w += 9;
        } else {
            if ((c & 0xE0) == 0x80) {
                lo = *(s++);
            } else {
                lo = c;
                hi = 0;
            }
            code = hi << 8;
            code |= lo;
            w += get_font_char_advance(map_char_to_font_code(code));
        }
    }
    if (max < ((f32)w)) {
        max = (f32)w;
    }
    return max;
}

u32 calc_single_line_text_width(const char *s) {
    f32 max = 0.0f;
    u32 w = 0;
    u8 c;
    s32 hi;
    u16 code;
    u8 lo;
    if (s == NULL) {
        return 0;
    }
    while (*s != 0) {
        c = *s++;
        hi = c;
        if (c == '\n') {
            continue;
        }
        if (c == ' ') {
            w += 9;
        } else {
            if ((c & 0xE0) == 0x80) {
                lo = *s++;
            } else {
                lo = c;
                hi = 0;
            }
            code = hi << 8;
            code |= lo;
            w += get_font_char_advance(map_char_to_font_code(code));
        }
    }
    if (0.0f < (f32)w) {
        max = (f32)w;
    }
    return max;
}

void set_glyph_quad_extents(u8 advance, TexturedQuad *quad) {
    quad->x1 = quad->x0 + advance;
    quad->y1 = 18.0f + quad->y0;
    quad->u1 = __fmadds(advance, 1.0f / 256.0f, quad->u0);
    quad->v1 = 0.0703125f + quad->v0;
}

char *parse_text_control_codes(const char *p, s32 *mb, s32 *color) {
    while (*p == '\t') {
        switch (*++p) {
        case 'J':
            p++;
            *mb = 1;
            break;
        case 'E':
            p++;
            *mb = 0;
            break;
        case 'C':
            if (color != NULL) {
                if (p[1] == 'G') {
                    *color = TWindowCtrl::get_pulse_color();
                } else if (p[1] >= '0' && p[1] <= '9') {
                    *color = text_control_color_palette[p[1] - '0'];
                }
            }
            p += 2;
            break;
        }
    }
    return const_cast<char *>(p);
}

TNECFontEORFunction::TNECFontEORFunction() : TObject(&end_of_render_root) {
    this->m_name = nec_font_eor_class_name;
}

TNECFontEORFunction::~TNECFontEORFunction() {}

void TNECFontEORFunction::run_task() {
    if (menu_font_upload_flags & 2) {
        // The entry count is passed as the byte count, so only the palette's first half is flushed.
        DCFlushRange(menu_font_palette, MENU_FONT_PALETTE_ENTRIES);
        init_and_load_tlut(0, 2, MENU_FONT_PALETTE_ENTRIES, menu_font_palette);
        menu_font_upload_flags &= ~0x2;
    }
    if (menu_font_upload_flags & 1) {
        menu_font_upload_flags &= ~0x1;
        menu_font_upload_epoch += 1;
    }
}

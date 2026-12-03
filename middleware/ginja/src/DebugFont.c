#include <ginja/DebugFont.h>
#define PSO_SDK_COMPACT_MATH
#include <dolphin/gx/GXStruct.h>
#undef PSO_SDK_COMPACT_MATH

#include "types.h"

#include <stdarg.h>
// The game links the SDK's GXInitTexObj and GXSetVtxDesc under these names.
#include <dolphin/gx.h>
#undef GXInitTexObj
#undef GXSetVtxDesc
#include <dolphin/mtx.h>
#include <string.h>
#include <stdio.h>
#include <ginja/RenderSbssGlobals.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixReflect.h>


s32 debug_text_global_count;
f32 debug_text_scale;
DebugTextRecord *debug_text_records;
char *debug_text_pool;
s32 debug_text_record_count;
s32 debug_text_pool_size;
DebugTextRecord *debug_text_record_cursor;
char *debug_text_pool_cursor;

#pragma push
#pragma scheduling off
void init_debug_text_buffer(DebugTextRecord *records, s32 record_count, s32 pool_size) {
    debug_text_records = records;
    debug_text_pool = (char *)(records + record_count);
    debug_text_record_count = record_count;
    debug_text_pool_size = pool_size;
    debug_text_record_cursor = records;
    debug_text_pool_cursor = (char *)(records + record_count);
    debug_text_global_count = -1;
    debug_text_scale = 16.0f;
}
#pragma pop

void set_debug_text_scale(u16 scale) {
    debug_text_scale = (f32)scale;
}

void set_debug_text_color(s32 color) {
    debug_text_global_count = color;
}

void queue_debug_text(s32 position, const char *text) {
    s16 len;
    s16 x;
    f32 scale;
    DebugTextRecord *r;
    strlen(text);
    x = (s16) ((s16) (position >> 16) * (scale = debug_text_scale));
    len = strlen(text);
    r = debug_text_record_cursor++;
    r->x = x;
    r->y = (s16) ((s16) (position & 0xFFFF) * scale);
    r->size = debug_text_scale;
    r->color = debug_text_global_count;
    r->text = debug_text_pool_cursor;
    strncpy(debug_text_pool_cursor, text, len);
    debug_text_pool_cursor[len] = 0;
    debug_text_pool_cursor += len + 1;
}

void print_float_padded(s32 position, s32 prec, f32 val) {
    char buf[24];
    s16 y;
    f32 scale;
    DebugTextRecord *r;
    char *p;
    s32 n;
    s32 i;
    s32 pad;
    s32 total;
    s32 j;

    y = (s16) ((s16) (position & 0xFFFF) * (scale = debug_text_scale));
    r = debug_text_record_cursor++;
    r->x = (s16) ((s16) (position >> 16) * scale);
    r->y = y;
    r->size = debug_text_scale;
    r->color = debug_text_global_count;
    r->text = debug_text_pool_cursor;
    p = debug_text_pool_cursor;
    if (val < 0.0f) {
        *p++ = '-';
        val *= -1.0f;
    }
    sprintf(buf, "%0.*f", 5, val);
    n = strlen(buf);
    for (i = 0; i < n; i++) {
        if (buf[i] == '.') {
            break;
        }
    }
    pad = prec - i;
    total = n + pad;
    for (j = total; j >= pad; j--) {
        buf[j] = buf[n--];
    }
    for (j = 0; j < pad; j++) {
        buf[j] = '0';
    }
    for (j = 0; j < total; j++) {
        *p++ = buf[j];
    }
    debug_text_pool_cursor[total] = 0;
    debug_text_pool_cursor += total + 1;
}

void debug_printf_at(s32 position, const char *fmt, ...) {
    va_list ap;
    char buf[128];
    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    queue_debug_text(position, buf);
}

#pragma push
#pragma use_lmw_stmw off
static inline void put_debug_text_vertex(s32 x, s32 y, u32 color, s32 s, s32 t) {
    GXPosition3s16(x, y, -1);
    GXColor1u32(color);
    GXTexCoord2s16(s, t);
}

void render_debug_text(u32 enabled) {
    GC_Mtx texMtx;
    Mtx44 proj;
    GC_Mtx ident;
    DebugTextRecord *r;

    GXInitTexObj(&debug_font_texture_object, debug_font_texture_i4, 128, 128, GX_TF_I4, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&debug_font_texture_object, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&debug_font_texture_object, GX_TEXMAP0);
    PSMTXScale(texMtx, 1.0f / 128.0f, 1.0f / 128.0f, 1.0f);
    GXLoadTexMtxImm(texMtx, GX_TEXMTX0, GX_MTX2x4);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    C_MTXOrtho(proj, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 100.0f);
    GXSetProjection(proj, GX_ORTHOGRAPHIC);
    PSMTXIdentity(ident);
    GXLoadPosMtxImm(ident, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_MODULATE);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetNumChans(1);
    GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_CLAMP, GX_AF_NONE);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    if (enabled == 1) {
        GXClearVtxDesc();
        GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
        GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_S16, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 1);
        for (r = debug_text_records; r != debug_text_record_cursor; r++) {
            u32 color;
            s32 len;
            s16 x;
            s16 size;
            s16 y;
            s32 i;
            x = r->x;
            y = r->y;
            size = r->size;
            len = strlen(r->text);
            color = r->color;
            GXBegin(GX_QUADS, GX_VTXFMT0, len * 4);
            for (i = 0; i < len; i++, x += size) {
                char c = r->text[i];
                s16 s = (c & 0xF) << 4;
                s16 t = c & ~0xF;
                put_debug_text_vertex(x, y, color, s, t);
                put_debug_text_vertex(x + size, y, color, s + 16, t);
                put_debug_text_vertex(x + size, y + size, color, s + 16, t + 16);
                put_debug_text_vertex(x, y + size, color, s, t + 16);
            }
        }
    }
    debug_text_record_cursor = debug_text_records;
    debug_text_pool_cursor = debug_text_pool;
}
#pragma pop

asm void vec3_add_to(Vec *dst, const Vec *src) {
#include "orig_asm/DebugFont/vec3_add_to.inc"
}

#pragma push
#pragma scheduling off
void matrix_mult_vec(f32 (*m)[4], const Vec *src, Vec *dst) {
    if (m == NULL) {
        m = (f32 (*)[4])current_matrix;
    }
    PSMTXMultVec(m, src, dst);
}
#pragma pop

#pragma push
#pragma scheduling off
void matrix_mult_vec_array(f32 (*m)[4], const Vec *src, Vec *dst, u32 count) {
    if (m == NULL) {
        m = (f32 (*)[4])current_matrix;
    }
    PSMTXMultVecArray(m, src, dst, count);
}
#pragma pop

#pragma push
#pragma scheduling off
#pragma peephole off
void get_current_matrix(GC_Mtx *dest) {
    GC_Mtx *src = current_matrix;
    if (dest == NULL) {
        dest = src;
    }
    PSMTXCopy(*src, *dest);
}
#pragma pop

asm f32 vec3_dot(const Vec *a, const Vec *b) {
#include "orig_asm/DebugFont/vec3_dot.inc"
}

#pragma push
#pragma scheduling off

void invert_matrix_in_place(MtxP matrix) {
    if (matrix == NULL) {
        matrix = *current_matrix;
    }
    PSMTXInverse(matrix, matrix);
}
#pragma pop

asm f32 vec3_cross(const Vec *a, const Vec *b, Vec *out) {
#include "orig_asm/DebugFont/vec3_cross.inc"
}

#pragma push
#pragma scheduling off
void rotate_matrix_zyx(MtxP m, s32 x, s32 y, s32 z) {
    if (z != 0) {
        rotate_matrix_z(m, z);
    }
    if (y != 0) {
        rotate_matrix_y(m, y);
    }
    if (x != 0) {
        rotate_matrix_x(m, x);
    }
}
#pragma pop

void rotate_matrix_yxz(MtxP matrix, s32 x, s32 y, s32 z) {
    if (y != 0) {
        rotate_matrix_y(matrix, y);
    }
    if (x != 0) {
        rotate_matrix_x(matrix, x);
    }
    if (z != 0) {
        rotate_matrix_z(matrix, z);
    }
}
void scale_matrix(f32 (*m)[4], f32 sx, f32 sy, f32 sz) {
    Mtx34 tmp;
    f32 (*t)[4];
    if (m == NULL) t = (f32 (*)[4])current_matrix;
    else t = m;
    PSMTXScale(tmp, sx, sy, sz);
    PSMTXConcat(t, tmp, t);
}

u8 debug_font_texture_i4[DEBUG_FONT_TEXTURE_BYTES] ATTRIBUTE_ALIGN(32) = {
#include "assets/debug_font_texture.inc"
};

GXTexObj debug_font_texture_object;
LAYOUT_ASSERT(DebugFontTextureObjectSize, sizeof(GXTexObj)==32);
LAYOUT_ASSERT(DebugFontTextureFormat, GX_TF_I4==0);

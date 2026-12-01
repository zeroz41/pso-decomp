#define PSO_SDK_COMPACT_MATH
#include <dolphin/dvd.h>
#include <dolphin/gx/GXStruct.h>
#undef PSO_SDK_COMPACT_MATH
#include "pso/render/GinjaMaterialState.h"
#include "pso/ui/frontend/TextureNameExtension.h"
#include "pso/render/GinjaTexture.h"
#include "pso/render/GinjaTextureInput.h"
#include "pso/render/GvmTextureArchive.h"
#include "pso/render/RenderSbssGlobals.h"
#include "types.h"
#include <string.h>
#include <dolphin/os/OSCache.h>
#include "pso/system/MatrixStack.h"
#include "pso/render/TextureState.h"
#include "pso/render/TextureLoad.h"
#include "pso/system/memory.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/MemoryMove.h"
#include "pso/system/FourCC.h"

u8 *gvm_stream_cursor;

// The texture loaders load_texture_entry picks from an entry's format bits.
s32 (*texture_loaders[4])(NJS_TEXLIST *, s32) = {
    read_gvrt_file_header, load_texture_from_memory, create_texture_from_input, reference_texture_by_global_index,
};

void set_ginja_draw_flags(s32 flags) {
    ginja_draw_flags = flags;
}

void bind_texture_name_table(NJS_TEXLIST *list, NJS_TEXNAME *entries, uaddr names, s32 count) {
    int i;

    for (i = 0; i < count; ++i) {
        entries[i].filename = (char *)(names + i * 28);
    }
    list->textures = entries;
}

s32 load_texture_entry(NJS_TEXLIST *list, s32 index) {
    s32 loader;

    switch (list->textures[index].attr & 0x5C000000) {
    case 0x0:
        loader = 0;
        break;
    case 0x40000000:
        loader = 1;
        break;
    case 0x8000000:
        loader = 2;
        break;
    case 0x4000000:
        loader = 3;
        break;
    default:
        loader = 2;
        break;
    }
    return texture_loaders[loader](list, index);
}

u8 *gvm_stream_base;

#pragma push
#pragma optimize_for_size off
#pragma use_lmw_stmw off
s32 read_gvrt_file_header(NJS_TEXLIST *list, s32 index) {
    s32 global_index;
    s32 id;
    s32 tlut_name;
    s32 slot;
    GvrTextureDesc desc;
    char name[32];
    DVDFileInfo file;
    u8 *chunk;
    s32 r;
    u8 *header = gvrt_header_read_buffer;
    DVDFileInfo *pfile;
    u32 size;
    reset_texture_error();
    r = resolve_texlist_entry(list, index, &id, (u32 *)&tlut_name);
    if (r != 0) {
        return r;
    }
    append_extension_if_missing(name, list->textures[index].filename, ".GVR");
    pfile = &file;
    if (DVDOpen(name, pfile) == 0) {
        texture_error.code = 2;
        return -1;
    }
    size = (file.length + 0x1F) & ~0x1F;
    if (DVDReadPrio(pfile, header, 32, 0, 2) == -1) {
        DVDClose(pfile);
        return -1;
    }
    chunk = (u8 *)find_gvrt_texture_chunk(&desc, (u32 *)&global_index, (u32 *)header);
    if (chunk == NULL) {
        DVDClose(pfile);
        return -1;
    }
    if ((u32)id != 0xFFFFFFFF) {
        global_index = id;
    }
    r = bind_texlist_texture(list, index, global_index, tlut_name, &desc, &slot);
    if (r != 0) {
        DVDClose(pfile);
        return r;
    }
    DVDReadPrio(pfile, texture_states[slot].surface->header.pixels, size - (chunk - header), chunk - header, 2);
    DVDClose(pfile);
    return 1;
}
#pragma pop

s32 load_texture_from_memory(NJS_TEXLIST *list, s32 index) {
    s32 global_index;
    s32 id;
    s32 tlut_name;
    s32 slot;
    GvrTextureDesc desc;
    s32 r;
    const void *chunk;
    GinjaTextureInput *input;
    reset_texture_error();
    r = resolve_texlist_entry(list, index, &id, (u32 *)&tlut_name);
    if (r != 0) {
        return r;
    }
    chunk = find_gvrt_texture_chunk(&desc, (u32 *)&global_index, (u32 *)list->textures[index].filename);
    if (chunk == 0) {
        chunk = find_gvrt_texture_chunk(&desc, (u32 *)&global_index,
                                               (u32 *)reinterpret_cast<GinjaTextureInput *>(list->textures[index].filename)->data);
        if (chunk == 0) {
            input = reinterpret_cast<GinjaTextureInput *>(list->textures[index].filename);
            desc.width = input->width;
            desc.height = input->height;
            desc.format = input->format;
            chunk = input->data;
        }
    }
    if ((u32)id != 0xFFFFFFFF) {
        global_index = id;
    }
    r = bind_texlist_texture(list, index, global_index, tlut_name, &desc, &slot);
    if (r != 0) {
        return r;
    }
    if (reload_texture_slot_pixels(slot, chunk) < 0) {
        release_texture_slot(slot);
        return -1;
    }
    while (is_gvm_load_ok() != 1) {
    }
    return 1;
}

s32 create_texture_from_input(NJS_TEXLIST *list, s32 index) {
    s32 id;
    GvrTextureDesc desc;
    s32 tlut_name;
    s32 slot;
    s32 r;
    s32 global_index;
    GinjaTextureInput *input;
    reset_texture_error();
    r = resolve_texlist_entry(list, index, &id, (u32 *)&tlut_name);
    if (r != 0) {
        return r;
    }
    input = reinterpret_cast<GinjaTextureInput *>(list->textures[index].filename);
    desc.width = input->width;
    desc.height = input->height;
    desc.format = input->format;
    global_index = list->textures[index].global_index;
    if ((u32)id != 0xFFFFFFFF) {
        global_index = id;
    }
    if (bind_texlist_texture(list, index, global_index, tlut_name, &desc, &slot) >= 0) {
        return 1;
    }
    return -1;
}

s32 reference_texture_by_global_index(NJS_TEXLIST *list, s32 index) {
    s32 id;
    s32 tlut_name;
    s32 slot;
    GinjaTextureState *texture;
    GinjaSurfaceState *surface;
    s32 r;
    s32 global_index;
    reset_texture_error();
    r = resolve_texlist_entry(list, index, &id, (u32 *)&tlut_name);
    if (r != 0) {
        return r;
    }
    global_index = list->textures[index].global_index;
    if ((u32)id != 0xFFFFFFFF) {
        global_index = id;
    }
    switch (reference_loaded_texture(global_index, tlut_name, 0, &slot)) {
    case -1:
        return -1;
    case 0:
        slot = find_free_texture_slot(&texture, &surface);
        if (slot < 0) {
            return -1;
        }
        texture->surface = surface;
        if ((u32)global_index != 0xFFFFFFFF) {
            texture->surface->id = global_index;
        }
        active_texture_surface_count++;
        set_texlist_texture(list, index, slot);
        break;
    }
    return 1;
}

s32 load_texture_list(NJS_TEXLIST *list) {
    u32 i;
    if (list->nbTexture == 0) {
        texture_error.code = 1;
        return -1;
    }
    for (i = 0; i < list->nbTexture; i++) {
        if (load_texture_entry(list, i) < 0) {
            texture_error.entry_index = i;
            return -1;
        }
    }
    return 1;
}

#pragma push
#pragma scheduling off
#pragma peephole off
void bswap32_in_place(u32 *p) {
    u32 v = *p;
    *p = ((v & 0xFF000000) >> 24) | ((v & 0xFF0000) >> 8) | ((v & 0xFF00) << 8) | ((v & 0xFF) << 24);
}
#pragma pop

void gvm_stream_begin(void *buf) {
    gvm_stream_base = (u8 *)buf;
    gvm_stream_cursor = (u8 *)buf;
}

void *gvm_stream_read(s32 stride) {
    u8 *prevCursor;
    prevCursor = gvm_stream_cursor;
    gvm_stream_cursor = prevCursor + stride;
    return prevCursor;
}

void gvm_stream_seek(s32 offset, s32 whence) {
    switch (whence) {
    case 1:
        gvm_stream_cursor += offset;
        return;
    case 0:
        gvm_stream_cursor = gvm_stream_base + offset;
        return;
    }
}
#pragma push
#pragma scheduling off
#pragma peephole off
void copy_u16_bytes(s8 *dst, s8 *src) {
    s32 hi = src[0];
    dst[0] = hi;
    s32 lo = src[1];
    dst[1] = lo;
}
#pragma pop

#pragma push
#pragma scheduling off
#pragma peephole off
void copy_4word_struct(void *dst, void *src) {
    s8 *d = (s8 *)dst;
    s8 *s = (s8 *)src;
    s32 t;
    t = s[0];
    d[0] = t;
    t = s[1];
    d[1] = t;
    t = s[2];
    d[2] = t;
    t = s[3];
    d[3] = t;
}
#pragma pop

#pragma push
#pragma use_lmw_stmw off
void replace_gvm_texture_directory(NJS_TEXLIST* list, s32 stride, const GvmTextureHeader* header) {
    u16 image;
    s32 off;
    u16 flags;
    s32 names;
    s32 formats;
    s32 dimensions;
    s32 alternateGlobal;
    s32 globals;
    s32 count;
    u8* record;
    NJS_TEXNAME* texture;
    s32 index;
    index = 0;
    off = 0;
    flags = header->flags;
    names = flags & 1;
    formats = flags & 2;
    dimensions = flags & 4;
    alternateGlobal = flags & 0x400;
    globals = flags & 8;
    count = header->texture_count;
    while (index < count) {
        record = (u8*)gvm_stream_read(stride);
        texture = (NJS_TEXNAME*)((u8*)list->textures + off);
        copy_u16_bytes((s8 *)&image, (s8 *)record);
        texture->attr = (texture->attr & 0xFFFF0000) | image;
        record += 2;
        if (names) {
            s32 length = strlen((char*)record);
            if (length > 0) {
                move_data(texture->filename, record, length);
            }
            record += 28;
        }
        if (formats) record += 2;
        if (dimensions) record += 2;
        if (alternateGlobal) {
            if (globals) {
                copy_4word_struct(&texture->global_index, record);
                texture->attr |= 0x01000000;
            }
        } else if (globals) {
            copy_4word_struct(&texture->global_index, record);
            texture->attr |= 0x00800000;
        }
        off += sizeof(NJS_TEXNAME);
        index++;
    }
}
#pragma pop

s32 calc_gvm_entry_stride(u16 flags) {
    s32 r = 2;
    if (flags & 1) r = 30;
    if (flags & 2) r += 2;
    if (flags & 4) r += 2;
    if (flags & 8) r += 4;
    return r;
}

void seek_gvrt_chunk() {
    s32 magic;
    s32 size;
    do {
        magic = *(s32 *)gvm_stream_read(4);
        bswap32_in_place((u32 *)&magic);
        switch (magic) {
        case FOURCC_LE('C', 'O', 'M', 'M'):
        case FOURCC_LE('C', 'O', 'N', 'V'):
        case FOURCC_LE('M', 'D', 'L', 'N'):
        case FOURCC_LE('P', 'V', 'M', 'I'):
        case FOURCC_LE('G', 'V', 'P', 'L'):
        case FOURCC_LE('I', 'M', 'G', 'C'):
            size = *(s32 *)gvm_stream_read(4);
            bswap32_in_place((u32 *)&size);
            gvm_stream_seek(size, 1);
            break;
        case FOURCC_LE('G', 'V', 'R', 'T'):
            gvm_stream_seek(-4, 1);
            break;
        default:
            size = *(s32 *)gvm_stream_read(4);
            bswap32_in_place((u32 *)&size);
            gvm_stream_seek(size, 1);
            break;
        }
    } while (magic != FOURCC_LE('G', 'V', 'R', 'T'));
}

#pragma push
#pragma use_lmw_stmw off
s32 load_gvm_texture_archive(void *buf, NJS_TEXLIST *list) {
    s32 id;
    s32 tlut_name;
    s32 slot;
    GvrTextureChunk *chunk;
    s32 r;
    s32 i;
    s32 k;
    void *data;
    GvmTextureHeader *header;
    s32 n;
    tlut_name = -1;
    reset_texture_error();
    if (buf == NULL) {
        texture_error.code = 1;
        return -1;
    }
    gvm_stream_begin(buf);
    header = (GvmTextureHeader *)gvm_stream_read(sizeof(GvmTextureHeader));
    bswap32_in_place(&header->magic);
    bswap32_in_place(&header->size);
    if (header->magic != FOURCC_LE('G', 'V', 'M', 'H')) {
        texture_error.code = 4;
        return -1;
    }
    list->nbTexture = header->texture_count;
    replace_gvm_texture_directory(list, calc_gvm_entry_stride(header->flags), header);
    gvm_stream_seek(header->size + 8, 0);
    seek_gvrt_chunk();
    n = list->nbTexture;
    for (i = 0; i < n; i++) {
        for (k = 0; k < n; k++) {
            if (i == (list->textures[k].attr & 0xFFFF)) {
                break;
            }
        }
        r = resolve_texlist_entry(list, k, &id, (u32 *)&tlut_name);
        if (r == -1) {
            texture_error.code = 7;
            return -1;
        }
        chunk = (GvrTextureChunk *)gvm_stream_read(sizeof(GvrTextureChunk));
        bswap32_in_place(&chunk->magic);
        bswap32_in_place(&chunk->size);
        if (chunk->magic != FOURCC_LE('G', 'V', 'R', 'T')) {
            texture_error.code = 4;
            return -1;
        }
        data = gvm_stream_read(chunk->size - 8);
        if (r == 0) {
            switch (bind_texlist_texture(list, k, id, tlut_name, &chunk->desc, &slot)) {
            case -1:
                texture_error.code = 6;
                return -1;
            case 0:
                if (reload_texture_slot_pixels(slot, data) == -1) {
                    release_texture_slot(slot);
                    return -1;
                }
                do {
                } while (is_gvm_load_ok() != 1);
                break;
            }
        }
    }
    return 1;
}
#pragma pop

#pragma push
#pragma scheduling off
#pragma peephole off
void bswap_u32(u32 *p) {
    u32 v = *p;
    *p = ((v & 0xFF000000) >> 24) | ((v & 0xFF0000) >> 8) | ((v & 0xFF00) << 8) | ((v & 0xFF) << 24);
}
#pragma pop

#pragma push
#pragma scheduling off
#pragma peephole off
u32 bswap32_value(u32 v) {
    return ((v & 0xFF) << 24) | ((v & 0xFF00) << 8) | ((v & 0xFF0000) >> 8) | ((v & 0xFF000000) >> 24);
}
#pragma pop

void *load_nj_chunk_model_resource(u8 *base, u32 *off, u32 *out) {
    u32 magic;
    u32 size;
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 *src;
    u8 *buf;
    u32 pos;
    u32 v;
    pos = 0;
    src = base + *off;
    move_data(&magic, src, sizeof(magic));
    bswap_u32(&magic);
    move_data(&size, src + sizeof(magic), sizeof(size));
    bswap_u32(&size);
    src += 8;
    *off += 8;
    magic = bswap32_value(magic);
    switch ((s32) magic) {
    case FOURCC('N', 'J', 'I', 'N'):
        *out = FOURCC('N', 'J', 'I', 'N');
        break;
    case FOURCC('N', 'J', 'C', 'M'):
    case FOURCC('G', 'J', 'C', 'M'):
        *out = FOURCC('N', 'J', 'C', 'M');
        break;
    case FOURCC('G', 'J', 'B', 'M'):
        *out = FOURCC('N', 'J', 'B', 'M');
        break;
    case FOURCC('N', 'J', 'T', 'L'):
    case FOURCC('G', 'J', 'T', 'L'):
        *out = FOURCC('N', 'J', 'T', 'L');
        break;
    case FOURCC('N', 'J', 'L', 'I'):
        *out = FOURCC('N', 'J', 'L', 'I');
        break;
    case FOURCC('N', 'J', 'C', 'A'):
        *out = FOURCC('N', 'J', 'C', 'A');
        break;
    case FOURCC('N', 'M', 'D', 'M'):
    case FOURCC('G', 'M', 'D', 'M'):
        *out = FOURCC('N', 'M', 'D', 'M');
        break;
    case FOURCC('G', 'L', 'I', 'M'):
        *out = FOURCC('N', 'L', 'I', 'M');
        break;
    case FOURCC('G', 'C', 'A', 'M'):
        *out = FOURCC('N', 'C', 'A', 'M');
        break;
    case FOURCC('N', 'S', 'S', 'M'):
    case FOURCC('G', 'S', 'S', 'M'):
        *out = FOURCC('N', 'S', 'S', 'M');
        break;
    default:
        goto unknown;
    }
    buf = (u8 *) xmalloc(size);
    if (buf == NULL) {
        return NULL;
    }
    move_data((buf), (src), size);
    DCFlushRange(buf, size);
    src += size;
    *off += size;
    goto relocate;
unknown:
    *out = FOURCC('*', '*', '*', '*');
    return NULL;
relocate:
    move_data(&magic, src, sizeof(magic));
    bswap_u32(&magic);
    *off += 4;
    magic = bswap32_value(magic);
    if (magic == FOURCC('P', 'O', 'F', '0')) {
        move_data(&size, src + sizeof(magic), sizeof(size));
        bswap_u32(&size);
        src += 8;
        *off += 4;
        while (size != 0) {
            move_data(((&b0)), (src), 1);
            src++;
            (*off)++;
            size--;
            switch (b0 & 0xC0) {
            case 0x40:
                v = b0 & 0x3F;
                break;
            case 0x80:
                move_data(((&b1)), (src), 1);
                src++;
                size--;
                (*off)++;
                v = ((b0 & 0x3F) << 8) | b1;
                break;
            case 0xC0:
                move_data(((&b1)), (src), 1);
                size--;
                move_data(((&b2)), (src + 1), 1);
                size--;
                move_data(((&b3)), (src + 2), 1);
                src += 3;
                size--;
                *off += 3;
                v = ((b0 & 0x3F) << 24) | (b1 << 16) | (b2 << 8) | b3;
                break;
            case 0:
            default:
                continue;
            }
            pos += v * 4;
            if (*(uaddr *)(buf + pos) != 0) {
                *(uaddr *)(buf + pos) += (uaddr) buf;
            }
        }
    }
    return buf;
}

GXLightObj gx_light_objects[5];
s16 *chunk_polygon_list_cache[126];
u8 gvrt_header_read_buffer[32];

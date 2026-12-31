#include "pso/system/memory.h"
#include <string.h>
#include <ginja/GvmTextureArchive.h>
#include "ByteOrder.h"
#include "types.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/system/byteswap.h"
#include "pso/network/TProtocol.h"
#include "pso/system/TGStream.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/render/GinjaTexture.h"
#include <ginja/TextureLoad.h>
#include "pso/system/GlobalNewDelete.h"
#include "pso/system/BmlResource.h"
#include "pso/system/AsyncFileRead.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/system/FileExtension.h"

u8 *gvm_read_cursor;

s32 read_u16_le() {
    s32 lo = *gvm_read_cursor++;
    lo |= *gvm_read_cursor++ << 8;
    return lo;
}

s32 read_u32_le() {
    s32 v = *gvm_read_cursor++;
    v |= *gvm_read_cursor++ << 8;
    v |= *gvm_read_cursor++ << 16;
    v |= *gvm_read_cursor++ << 24;
    return v;
}

void read_into_buffer(void *destination, s32 length) {
    move_data(destination, gvm_read_cursor, length);
    gvm_read_cursor += length;
}

int read_file_header(u8 *cursor, GvmFileHeader *hdr) {
    gvm_read_cursor = cursor;
    read_into_buffer(hdr, 4);
    hdr->size = read_u32_le();
    hdr->flags = read_u16_le();
    hdr->count = read_u16_le();
    // The fields are big-endian, so reading them low byte first reverses them whatever the CPU's order.
#if PSO_LITTLE_ENDIAN
    pso_be32_to_cpu(&hdr->size);
    pso_be16_to_cpu(&hdr->flags);
    pso_be16_to_cpu(&hdr->count);
#else
    bswap_32(&hdr->size);
    bswap_16(&hdr->flags);
    bswap_16(&hdr->count);
#endif
    return hdr->count;
}

NJS_TEXLIST *LoadPvmFileTls(const char *name) {
    s32 count;
    s32 i;
    NJS_TEXLIST *res;
    NJS_TEXNAME *ent;
    char *str;
    u8 *buf;
    u8 *big;
    s32 size;
    GvmFileHeader hdr;
    big = NULL;
    pump_frames();
    size = TGStream::get_resource_file_size(name);
    if (size <= 0) {
        file_debug_printf("LoadPvmFileTls:%s load error.", name);
        return NULL;
    }
    size = ((size + 0x7FF) / 0x800) * 0x800;
    if (size > 0x40000) {
        big = static_cast<u8 *>(alloc(size));
        buf = big;
    } else {
        buf = tmp_buf_use_req("LoadPvmFileTls");
    }
    TGStream::gsSctLoadFile(name, buf);
    count = read_file_header(buf, &hdr);
    if (count == 0) {
        if (big != NULL) {
            safe_free(big);
        } else {
            tmp_buf_release("LoadPvmFileTls");
        }
        return NULL;
    }
    res = (NJS_TEXLIST *)alloc_zeroed_array(1, sizeof(NJS_TEXLIST) + count * (sizeof(NJS_TEXNAME) + 32));
    res->nbTexture = count;
    i = 0;
    res->textures = (NJS_TEXNAME *)(res + 1);
    ent = (NJS_TEXNAME *)(res + 1);
    str = (char *)(ent + count);
    for (; i < count; i++, ent++, str += 32) {
        ent->filename = str;
        gvm_read_cursor += 2;
        if (hdr.flags & 1) {
            read_into_buffer(str, 28);
            str[28] = 0;
        }
        if (hdr.flags & 2) {
            gvm_read_cursor += 2;
        }
        if (hdr.flags & 4) {
            gvm_read_cursor += 2;
        }
        if (hdr.flags & 8) {
            gvm_read_cursor += 4;
        }
    }
    load_gvm_texture_archive(buf, res);
    if (big != NULL) {
        safe_free(big);
    } else {
        tmp_buf_release("LoadPvmFileTls");
    }
    return res;
}

void free_if_valid(NJS_TEXLIST *texlist) {
    if (texlist != 0) {
        release_texture_list(texlist);
        safe_free(texlist);
    }
}

s32 psoLoadTexture(NJS_TEXLIST *texlist) {
    s32 r;
    s32 ret;
    pump_frames();
    while (1) {
        r = load_texture_list(texlist);
        if (r == 1) {
            ret = 1;
            break;
        }
        if (r == -1) {
            ret = -1;
            file_debug_printf("psoLoadTexture:%s load error.", texlist->textures->filename);
            break;
        }
        run_frame();
    }
    return ret;
}

s32 psoLoadTexturePvmFile(const char *name, NJS_TEXLIST *texlist) {
    char path[64];
    u8 *buf;
    s32 allocated;
    s32 size;
    s32 ret;
    pump_frames();
    strncpy(path, name, sizeof(path));
    if (compare_file_extension(path, "gvm") != 0) {
        change_file_extension(0, path, "gvm");
    }
    size = TGStream::get_resource_file_size(path);
    if (size <= 0) {
        file_debug_printf("psoLoadTexturePvmFile:%s file not found.", name);
        return -1;
    }
    allocated = 0;
    size = ((size + 0x7FF) / 0x800) * 0x800;
    if (size > 0x40000) {
        buf = static_cast<u8 *>(alloc(size));
        if (buf == 0) {
            return -1;
        }
        allocated = 1;
    } else {
        buf = tmp_buf_use_req("LoadTexturePvm");
    }
    TGStream::gsSctLoadFile(path, buf);
    ret = load_gvm_texture_archive(buf, texlist);
    if (allocated != 0) {
        safe_free(buf);
    } else {
        tmp_buf_release("LoadTexturePvm");
    }
    if (ret < 0) {
        file_debug_printf("psoLoadTexturePvmFile:%s load error.", name);
    }
    return ret;
}

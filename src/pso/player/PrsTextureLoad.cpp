#include <ginja/GvmTextureArchive.h>
#include "pso/render/GinjaTexture.h"
#include <cri/adx/Adxf.h>
#include "pso/system/ResourceFile.h"
#include "types.h"
#include <string.h>
#include <stdio.h>
#include <ginja/TextureState.h>
#include "pso/player/PrsTextureLoad.h"
#include "pso/system/prs.h"
#include "pso/network/TLobby.h"
#include "pso/player/TObjPlayer.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/system/scene/TScene.h"
#include <ginja/TextureLoad.h>
#include "pso/system/memory.h"
#include "pso/render/psoLoadTexture.h"

char texture_prs_disc_filename_buffer[128];
char texture_prs_stream_filename_buffer[128];
// The texture entries and the 28-byte name slots bind_gvm_texture_list loads a PVM through (512 of each,
// allocated by init_buffers).
NJS_TEXNAME *temporary_texture_entries;
char *temporary_texture_names;

void init_buffers(void) {
    NJS_TEXNAME *entries = static_cast<NJS_TEXNAME *>(xmalloc(TEMPORARY_TEXTURE_COUNT * sizeof(NJS_TEXNAME)));
    temporary_texture_entries = entries;
    memset(entries, 0, TEMPORARY_TEXTURE_COUNT * sizeof(NJS_TEXNAME));
    temporary_texture_names = (char *)xmalloc(TEMPORARY_TEXTURE_COUNT * 28);
}

s32 load_texture_if_valid(NJS_TEXLIST *texlist) {
    if (texlist == NULL) {
        return 0;
    }
    load_texture_list(texlist);
    return 1;
}

s32 free_texture_if_valid(NJS_TEXLIST *texlist) {
    if (texlist == NULL) {
        return 0;
    }
    release_texture_list(texlist);
    return 1;
}

s32 bind_gvm_texture_list(const char *name, NJS_TEXLIST *texlist) {
    NJS_TEXLIST temporary_texture_list;
    NJS_TEXNAME *d;
    s32 i;
    s32 n;
    if (name == NULL || texlist == NULL) {
        return 0;
    }
    memset(temporary_texture_entries, 0, TEMPORARY_TEXTURE_COUNT * sizeof(NJS_TEXNAME));
    bind_texture_name_table(&temporary_texture_list, temporary_texture_entries, temporary_texture_names,
                            TEMPORARY_TEXTURE_COUNT);
    if (psoLoadTexturePvmFile(name, &temporary_texture_list) == -1) {
        return 0;
    }
    n = texlist->nbTexture;
    d = texlist->textures;
    for (i = 0; i < n; i++) {
        d[i].texture = temporary_texture_entries[i].texture;
        d[i].attr = temporary_texture_entries[i].attr;
    }
    return 1;
}

// A PRS texture archive read from disc is unpacked into a 2 MB buffer, a streamed one into a 1 MB buffer.
enum DiscPrsTextureBufferSize { DISC_PRS_TEXTURE_BUFFER_SIZE = 0x200000 };

enum StreamedPrsTextureBufferSize { STREAMED_PRS_TEXTURE_BUFFER_SIZE = 0x100000 };

s32 load_disc_prs_texture(const char *name, NJS_TEXLIST *texlist) {
    AdxfHandle *file;
    s32 sectors;
    void *c;
    void *b;
    sprintf(texture_prs_disc_filename_buffer, "%s.prs", name);
    if (get_resource_file_size(texture_prs_disc_filename_buffer) != -1) {
        file = ADXF_Open(texture_prs_disc_filename_buffer, 0);
        sectors = ADXF_GetFsizeSct(file);
        ADXF_Close(file);
        b = xmalloc(sectors << 11);
        if (read_disc_file(texture_prs_disc_filename_buffer, b) != -1) {
            c = xmalloc(DISC_PRS_TEXTURE_BUFFER_SIZE);
            prs_decompress_buffer(b, c);
            load_gvm_texture_archive(c, texlist);
            xfree(c);
        }
        xfree(b);
        return 1;
    }
    return 0;
}

s32 load_streamed_prs_texture(const char *name, NJS_TEXLIST *texlist) {
    void *h;
    void *buf;
    sprintf(texture_prs_stream_filename_buffer, "%s.prs", name);
    h = load_disc_file(texture_prs_stream_filename_buffer);
    if (h == NULL) {
        safe_free(h);
        return 0;
    }
    buf = alloc(STREAMED_PRS_TEXTURE_BUFFER_SIZE);
    prs_decompress_buffer(h, buf);
    load_gvm_texture_archive(buf, texlist);
    safe_free(buf);
    safe_free(h);
    return 1;
}

s32 set_texlist(NJS_TEXLIST *texlist) {
    if (texlist == NULL) {
        return 0;
    }
    set_texture_list(texlist);
    return 1;
}

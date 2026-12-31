#include "types.h"
#include "ByteOrder.h"
#include <dolphin/gx/GXManage.h>
#include <dolphin/os/OSCache.h>
#include "pso/system/TLanguage.h"
#include "pso/system/BmlResource.h"
#include <ginja/GinjaTextureHeader.h>
#include "pso/system/memory.h"
#include "pso/system/ResourceFile.h"

void load_gvpl_palette_file(const char *filename, GvplPalette *palette) {
    GvplChunk *file = (GvplChunk *)load_disc_file(filename);
    load_gvpl_palette(file, palette);
    // The entries are copied into the temporary buffer (TLanguage::load_fonts), which is stored whole.
    DCStoreRange(palette->data, TMP_BUF_SIZE);
    safe_free(file);
}

void TLanguage::load_palette_tlut(const char *filename, GvplPalette *palette, s32 tlut_name) {
    load_gvpl_palette_file(filename, palette);
    init_and_load_tlut(tlut_name, palette->format, palette->entry_count, palette->data);
    GXDrawDone();
}

// Loads the palette into `tlut_name`, then a copy with every colour inverted (opaque
// where it was translucent) into `inverted_tlut_name`.
void TLanguage::decode_font_data(const char *filename, GvplPalette *palette, s32 tlut_name, s32 inverted_tlut_name) {
    s32 i;
    u16 *entry;
    u16 color;

    load_palette_tlut(filename, palette, tlut_name);
    entry = (u16 *)palette->data;
    for (i = palette->entry_count; i > 0; i--) {
        color = pso_read_be16(entry);
        if (color & 0x8000) {
            pso_write_be16(entry, color ^ 0x7FFF);
        } else {
            pso_write_be16(entry, color ^ 0xFFF);
            pso_write_be16(entry, pso_read_be16(entry) | 0x7000);
        }
        entry += 1;
    }
    // The entries sit in the temporary buffer (TLanguage::load_fonts), which is stored whole.
    DCStoreRange(palette->data, TMP_BUF_SIZE);
    init_and_load_tlut(inverted_tlut_name, palette->format, palette->entry_count, palette->data);
    GXDrawDone();
}

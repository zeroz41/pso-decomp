#include "pso/system/memory.h"
#include "pso/system/ResourceFile.h"
#include "types.h"
#include "pso/render/GvplPaletteFile.h"
#include "pso/system/BmlResource.h"
#include <ginja/GinjaTextureHeader.h>
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include <dolphin/os/OSCache.h>

void load_gvpl_palette_file(const char *filename, GvplPalette *palette) {
    GvplChunk *file;
    file = (GvplChunk *)load_disc_file(filename);
    load_gvpl_palette(file, palette);
    // The entries are copied into the temporary buffer (TLanguage::load_fonts), which is stored whole.
    DCStoreRange(palette->data, TMP_BUF_SIZE);
    safe_free(file);
}

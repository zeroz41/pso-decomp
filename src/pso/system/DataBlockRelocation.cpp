#include "types.h"
#include "pso/system/DataBlockRelocation.h"
#include "pso/item/TRelDataFile.h"
#include "pso/item/drop/TItemDrop.h"

// Relocates a loaded data block in place through a temporary resource file
// object (the same pass as apply_rel_relocations) and returns its root.
void *relocate_data_block_pointers(void *data, u32 size) {
    TRelDataFile c;
    u16 *idx;
    uaddr p;
    RelFileTrailer *h;
    u32 i;
    u32 n;
    void *r;
    c.data = (u8 *)data;
    c.size = size;
    h = (RelFileTrailer *)(c.data + c.size) - 1;
    p = (uaddr)c.data;
    idx = (u16 *)(h->reloc_offset + (uaddr)c.data);
    n = h->reloc_count;
    for (i = 0; i < n; i++) {
        p += *idx++ * 4;
        *(uaddr *)p += (uaddr)c.data;
    }
    r = (void *)(h->root_offset + (uaddr)c.data);
    c.root = r;
    return r;
}

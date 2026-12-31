#ifndef PSO_ITEM_TITEMBUFF_H
#define PSO_ITEM_TITEMBUFF_H

#include "types.h"

struct TItemBuff {
    static void free_all_and_init();
};

// The item buffer: one block from the temporary buffer or the heap.
extern s32 item_buffer_temp_mode;
extern void *item_buff_buffer;
void *create_item_buff(s32 size);
// Releases item_buff_buffer back to the temporary buffer or the heap.
void free_item_buff();

// Two 512-byte scratch buffers (init_item_chunk_buffers allocates them) used for item name and
// description text.
extern char *item_nj_chunk_buffer_table[];
void init_item_chunk_buffers(void);
char *get_item_chunk_buffer(int index);

#endif

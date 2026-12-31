#include "types.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/weapon/TItemAttacker.h"
#include "pso/item/TItemBuff.h"
#include "pso/system/memory.h"

s32 item_buffer_temp_mode;
void *item_buff_buffer;

char *item_nj_chunk_buffer_table[2];

// inferred: clears the item buffer state and allocates the two 512-byte NJ chunk buffers; init_game_resources calls it first.
void init_item_chunk_buffers(void) {
    s32 i;
    item_buffer_temp_mode = 0;
    item_buff_buffer = NULL;
    for (i = 0; i != 2; i++) {
        item_nj_chunk_buffer_table[i] = new char[512];
    }
}

void TItemBuff::free_all_and_init() {
    s32 i;
    char **table;
    s32 index;

    free_item_buff();
    index = 0;
    i = 0;
    table = item_nj_chunk_buffer_table;
    do {
        delete[] table[index];
        i += 1;
        table[index] = NULL;
        index += 1;
    } while (i != 2);
}

void *create_item_buff(s32 size) {
    s32 temp_available;

    if (size != 0) {
        free_item_buff();
        temp_available = tmp_buf_is_free();
        item_buffer_temp_mode = temp_available;
        if ((temp_available != 0) && (size < 0x40000)) {
            item_buff_buffer = tmp_buf_use_req("TItemBuff");
        } else {
            item_buff_buffer = ::operator new[](size);
        }
    }
    return item_buff_buffer;
}

void free_item_buff() {
    if (item_buff_buffer != NULL) {
        if (item_buffer_temp_mode != 0) {
            tmp_buf_release("TItemBuff");
        } else {
            ::operator delete[](item_buff_buffer);
        }
        item_buff_buffer = NULL;
    }
}

char *get_item_chunk_buffer(int index) {
    return item_nj_chunk_buffer_table[index];
}

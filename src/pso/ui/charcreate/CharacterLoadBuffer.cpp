#include "pso/system/task/TMainTask.h"
#include "pso/system/memory.h"
#include "types.h"
#include "pso/ui/charcreate/CharacterLoadBuffer.h"
#include "pso/ui/charcreate/TChCrLoadAfs.h"
#include "pso/network/TLobby.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/charcreate/TChCrEffCtrlPl.h"
#include "pso/ui/charcreate/TChCrEffWall.h"
#include "pso/ui/charcreate/TChCrEffTag.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "ArrayCount.h"

u8 *chr_select_load_buffer_base_table[4];
u8 *chr_select_load_buffer_table[8];
u8 *chr_select_load_buffer_base;
u8 *chr_select_load_buffer;

void create_character_creation_effects(void) {
    character_creation_effects.wall = create_TChCrEffWall(tl_03);
    character_creation_effects.heading = create_TChCrEffTag(tl_03);
    character_creation_effects.controller_plate = NULL;
    if (should_show_controller_plate()) {
        character_creation_effects.controller_plate = TChCrEffCtrlPl::create(tl_03);
    }
}

void destroy_character_creation_effects(void) {
    if (character_creation_effects.wall != NULL) {
        character_creation_effects.wall->queue_destruction();
    }
    if (character_creation_effects.heading != NULL) {
        character_creation_effects.heading->queue_destruction();
    }
}

void alloc_quest_download_buffer(void) {
    if (chr_select_load_buffer_base == 0) {
        if ((chr_select_load_buffer_base = static_cast<u8 *>(alloc(4 * CHARACTER_LOAD_SLOT_SIZE))) == NULL)
            return;
    }
}

void free_chr_select_singleton() {
    if (chr_select_load_buffer_base != NULL) {
        safe_free(chr_select_load_buffer_base);
        chr_select_load_buffer_base = NULL;
    }
}

void alloc_download_server() {
    if ((chr_select_load_buffer_base != NULL) && (chr_select_load_buffer == NULL)) {
        chr_select_load_buffer = static_cast<u8 *>(alloc(8 * CHARACTER_LOAD_SLOT_SIZE));
        if (chr_select_load_buffer == NULL) {
            return;
        }
    }
}

void free_single_player_chr_select() {
    if ((chr_select_load_buffer_base != NULL) && (chr_select_load_buffer != NULL)) {
        safe_free(chr_select_load_buffer);
        chr_select_load_buffer = NULL;
    }
}

void check_load_buffer_slot_stub(s32 i) {
    s32 n = 4;
    if (chr_select_load_buffer_base == 0)
        return;
    if (chr_select_load_buffer != 0)
        n = 12;
    if (i < 0)
        return;
    if (i >= n)
        return;
}

u8 *reset_character_load_buffer(s32 slot) {
    u8 *address;
    s32 extended_slot;
    if (chr_select_load_buffer_base == NULL) {
        return NULL;
    }
    check_load_buffer_slot_stub(slot);
    if (slot < ARRAY_COUNT(chr_select_load_buffer_base_table)) {
        address = chr_select_load_buffer_base + slot * CHARACTER_LOAD_SLOT_SIZE;
        chr_select_load_buffer_base_table[slot] = address;
        return address;
    }
    extended_slot = slot - 4;
    address = chr_select_load_buffer + extended_slot * CHARACTER_LOAD_SLOT_SIZE;
    chr_select_load_buffer_table[extended_slot] = address;
    return address;
}

void *get_character_load_buffer(s32 slot) {
    return advance_character_load_buffer(slot, 0);
}

u8 *advance_character_load_buffer(s32 slot, s32 size) {
    u8 *p;
    if (chr_select_load_buffer_base == NULL) {
        return NULL;
    }
    check_load_buffer_slot_stub(slot);
    if ((size < 0) || (size > CHARACTER_LOAD_SLOT_SIZE)) {
        return NULL;
    }
    size = (size + 0x1F) & ~0x1F;
    if (slot < ARRAY_COUNT(chr_select_load_buffer_base_table)) {
        p = chr_select_load_buffer_base_table[slot];
        p += size;
        if (p >= chr_select_load_buffer_base + (slot + 1) * CHARACTER_LOAD_SLOT_SIZE) {
            return NULL;
        }
        chr_select_load_buffer_base_table[slot] = p;
        return p;
    }
    {
        s32 j = slot - 4;
        p = chr_select_load_buffer_table[j];
        p += size;
        if (p >= chr_select_load_buffer + (j + 1) * CHARACTER_LOAD_SLOT_SIZE) {
            return NULL;
        }
        chr_select_load_buffer_table[j] = p;
    }
    return p;
}

u8 *TChCrLoadAfs::get_load_buffer() {
    if (is_load_complete() != 0) {
        return buffer_address;
    }
    return 0;
}

s32 TChCrLoadAfs::is_load_complete() {
    return load_state == CHCR_LOAD_AFS_STATE_DONE;
}

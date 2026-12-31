#ifndef PSO_SYSTEM_SAVE_CARD_SAVE_FILE_H
#define PSO_SYSTEM_SAVE_CARD_SAVE_FILE_H

#include "types.h"
#include <stddef.h>

struct CardSaveDescriptor {
    char filename[18];
    char title[34];
    u8 key[16];
    const void *banner;
    const void *icon;
    s16 pad_4c;
    s16 pad_4e;
    const void *pad_50;
    u16 omit_title_space;
    u8 *data;
    s32 size;
};

LAYOUT_ASSERT(CardSaveDescriptor_banner_offset, offsetof(CardSaveDescriptor, banner) == 0x44);
LAYOUT_ASSERT(CardSaveDescriptor_data_offset, offsetof(CardSaveDescriptor, data) == 0x58);
LAYOUT_ASSERT(CardSaveDescriptor_size, sizeof(CardSaveDescriptor) == 0x60);

// The memory card file names of the saves, and the title and key each save's header is built with. The three saves
// share episode_i_and_ii_card_filename as their descriptor's filename.
extern char episode_i_and_ii_card_filename[18];
extern char pso_character_card_filename[32];
extern char pso_character_card_title[34];
extern u8 pso_character_card_key[16];
extern char pso_system_card_filename[32];
extern char pso_system_card_title[34];
extern u8 pso_system_card_key[16];
extern char pso_guildcard_card_filename[32];
extern char pso_guildcard_card_title[34];

void set_card_banner_and_icon(CardSaveDescriptor *file, s32 index);
s32 verify_card_save_header(CardSaveDescriptor *file, void *image);
// Empty counterpart of set_card_banner_and_icon, called once the save image is built.
void release_card_banner_and_icon(CardSaveDescriptor *file);

#endif

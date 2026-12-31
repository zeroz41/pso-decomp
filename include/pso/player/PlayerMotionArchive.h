#ifndef PSO_PLAYER_PLAYERMOTIONARCHIVE_H
#define PSO_PLAYER_PLAYERMOTIONARCHIVE_H

#include "types.h"
#include "pso/system/TRelChunk.h"

const char *get_player_motion_filename(void);

// The player motion archive (PlyMotionData.rlc) lives in auxiliary RAM. Only its header and
// directory stay in main memory; motions are read back from ARAM one entry at a time.
struct PlayerMotionAramEntry {
    s32 aram_addr;
    s32 size;

    void clear();
    void set_size(s32 v);
    void set_aram_addr(s32 v);
    s32 get_aram_addr();
    s32 get_size();
};

LAYOUT_ASSERT(PlayerMotionAramEntry_size, sizeof(PlayerMotionAramEntry) == 8);

extern TRelChunk *player_motion_archive;
extern RlcHeader *player_motion_directory;
extern s32 player_motion_directory_size;
extern s32 player_motion_aram_addr;
extern int player_motion_aram_size;

// The directory buffer holds the archive header and up to get_player_motion_max_entries() entries.
int get_rlc_header_size();
int get_rlc_directory_entry_size();
int get_player_motion_max_entries();

void free_player_motion_directory();
s32 copy_player_motion_directory();
void alloc_player_motion_directory();
void get_player_motion_entry(s32 index, PlayerMotionAramEntry *entry);
void read_player_motion(s32 aram_addr, void *dest, s32 size);
void upload_player_motion_data();
void snapshot_shutdown_stub(void);
void alloc_player_motion_aram();
s32 load_player_motion_data(void);
void free_player_motion_archive();

inline s32 PlayerMotionAramEntry::get_aram_addr() {
    return aram_addr;
}

inline s32 PlayerMotionAramEntry::get_size() {
    return size;
}

inline void PlayerMotionAramEntry::clear() {
    aram_addr = 0;
    size = 0;
}

#endif

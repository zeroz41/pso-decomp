#include "pso/system/TGStream.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/system/TRelChunk.h"
#include "pso/system/ControllerInputState.h"
#include "types.h"
#include "pso/system/GameUtil.h"
#include "pso/player/TPlyMotionCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSnapShot.h"
#include "pso/player/PlayerMotionArchive.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/system/BmlResource.h"
#include "pso/quest/TQuestListVM.h"
#include <string.h>
#include "pso/player/TObjPlayer.h"
#include "pso/ui/window/WindowTextDraw.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowDuelResult.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/system/ControllerInput.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/AramPool.h"
#include <dolphin/ar.h>
#include "pso/system/TextGroup.h"

const char *player_motion_data_filename_ptr = "PlyMotionData.rlc";

const char *get_player_motion_filename(void) {
    return player_motion_data_filename_ptr;
}

int get_player_motion_max_entries() {
    return 600;
}

u8 *TRelChunk::get_buffer() {
    return buffer;
}

RlcHeader *TRelChunk::get_header() {
    return header;
}

s32 load_player_motion_data(void) {
    if (player_motion_archive != NULL) {
        return 0;
    }
    player_motion_archive = new TRelChunk;
    if (player_motion_archive == NULL) {
        return 0;
    }
    player_motion_archive->start_capture(player_motion_data_filename_ptr);
    return 1;
}

void free_player_motion_archive() {
    player_motion_archive->update_both();
    delete player_motion_archive;
    player_motion_archive = NULL;
}

void alloc_player_motion_aram() {
    s32 file_size = TGStream::get_resource_file_size(get_player_motion_filename());
    player_motion_aram_size = (file_size + 31) & ~31;
    player_motion_aram_addr = ARAlloc(file_size);
}

void snapshot_shutdown_stub(void) {}

void upload_player_motion_data() {
    aram_transfer_sync(1, player_motion_archive->get_buffer(), player_motion_aram_addr, player_motion_aram_size);
}

void read_player_motion(s32 aram_addr, void *dest, s32 size) {
    aram_dma_blocking(2, aram_addr, dest, size);
}

void get_player_motion_entry(s32 index, PlayerMotionAramEntry *entry) {
    RlcDirectoryEntry *dir;
    dir = (RlcDirectoryEntry *)((u8 *)player_motion_directory + player_motion_directory->get_directory_offset());
    dir += index;
    entry->set_aram_addr(player_motion_aram_addr + dir->get_offset());
    entry->set_size(dir->get_size());
}

void alloc_player_motion_directory() {
    s32 count;
    s32 entries_size;
    s32 size;
    RlcHeader *directory;
    s32 header_size;
    if (player_motion_directory == NULL) {
        count = get_player_motion_max_entries();
        entries_size = get_rlc_directory_entry_size();
        entries_size *= count;
        header_size = get_rlc_header_size();
        size = header_size + entries_size;
        directory = (RlcHeader *)::operator new[](size);
        player_motion_directory = directory;
        if (directory != NULL) {
            player_motion_directory_size = size;
        }
    }
}

s32 copy_player_motion_directory() {
    if (player_motion_archive->get_chunk_count() >= 600) {
        return 0;
    }
    memcpy(player_motion_directory, player_motion_archive->get_header(), player_motion_directory_size);
    return 1;
}

void free_player_motion_directory() {
    if (player_motion_directory != NULL) {
        delete[] player_motion_directory;
        player_motion_directory = NULL;
    }
}

TRelChunk *player_motion_archive;
RlcHeader *player_motion_directory;
s32 player_motion_directory_size;
s32 player_motion_aram_addr;
int player_motion_aram_size;

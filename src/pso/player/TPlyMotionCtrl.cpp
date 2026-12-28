// TPlyMotionCtrl, the base of the player action providers: its constructor,
// destructor and key function (get_cell_address), so its table is emitted here.
#include <string.h>
#include "pso/system/TRelChunk.h"
#include "pso/system/ControllerInputState.h"
#include "types.h"
#include "pso/player/TPlyMotionCtrl.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSnapShot.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/window/WindowTextDraw.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowDuelResult.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/system/ControllerInput.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/system/AramPool.h"
#include "pso/system/BmlResource.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/quest/TQuestListVM.h"

int ply_motion_ctrl_selector;

void PlayerMotionAramEntry::clear() {
    aram_addr = 0;
    size = 0;
}

s32 PlayerMotionAramEntry::get_size() {
    return size;
}

s32 PlayerMotionAramEntry::get_aram_addr() {
    return aram_addr;
}

int TPlyMotionCtrl::get_motion_count() {
    return 0;
}

void TPlyMotionCtrl::mark_attack_motions() {}

int TPlyMotionCtrl::get_motion_file(s32, s32, s32) {
    return 0;
}

const s32 *TPlyMotionCtrl::get_motion_files(s32, s32) {
    return NULL;
}

u8 *TPlyMotionCtrl::get_motion_buffer() {
    return NULL;
}

u8 *TPlyMotionCtrl::get_cell_address(s32, s32) {
    return NULL;
}

TPlyMotionCtrl::TPlyMotionCtrl() {}

TPlyMotionCtrl::~TPlyMotionCtrl() {}

s32 TPlyMotionCtrl::load_action_motion_pairs(s32 set, s32 body_type, s32 motion_type) {
    PlayerMotionAramEntry entry;
    const s32 *slots;
    s32 i;
    s32 size;
    s32 decrypted_size;
    BmlMotionEntry *dst;
    BmlMotionEntry **root;
    if (this->get_motion_buffer() == NULL) {
        return 0;
    }
    slots = this->get_motion_files(body_type, motion_type);
    if (slots == NULL) {
        return 0;
    }
    entry.clear();
    dst = this->get_motion_list(body_type);
    for (i = 0; i < this->get_motion_count(); i++) {
        get_player_motion_entry(*slots, &entry);
        size = entry.get_size();
        decrypted_size = load_motion(set, i, size, entry.get_aram_addr());
        if (decrypted_size != 0) {
            root = (BmlMotionEntry **)relocate_rel_data(this->get_cell_address(set, i), decrypted_size);
        }
        *dst = **root;
        slots++;
        dst++;
    }
    return 1;
}

s32 TPlyMotionCtrl::load_motion(s32 set, s32 index, s32 size, s32 aram_addr) {
    s32 result;
    s32 aligned;
    QuestDownloadFile *file;
    u8 *dst;
    aligned = (size + 0x1F) & ~0x1F;
    file = (QuestDownloadFile *)::operator new[](aligned);
    if (file == 0) {
        return 0;
    }
    read_player_motion(aram_addr, file, aligned);
    dst = get_cell_address(set, index);
    result = file->decrypt(size, dst, PLAYER_MOTION_CELL_SIZE);
    delete[] file;
    return result;
}

s32 get_player_action_motion_count() {
    s32 selector;
    selector = get_ply_motion_ctrl_selector();
    switch (selector) {
    case 0:
        return 56;
    case 1:
        return 16;
    default:
        return 0;
    }
}

void PlayerMotionKey::set_motion_type(s32 motion_type) {
    this->motion_type = motion_type;
}

void set_ply_motion_ctrl_selector(int selector) {
    ply_motion_ctrl_selector = selector;
}

int TPlyMotionCtrl::matches_motion_key(s32 body_type, s32 motion_type) {
    return key.matches(body_type, motion_type);
}

void TPlyMotionCtrl::set_motion_type(s32 motion_type) {
    key.set_motion_type(motion_type);
}

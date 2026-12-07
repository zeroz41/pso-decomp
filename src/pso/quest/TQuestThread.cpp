#include "pso/system/TextGroup.h"
#include "pso/system/memory.h"
#include "pso/system/ResourceFile.h"
#include "pso/system/Difficulty.h"
#include "pso/system/ControllerInputState.h"
#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/network/client_id.h"
#include "pso/ui/TLevelSelect.h"
#include "types.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowHelpItem.h"
#include <string.h>
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/ui/window/TWindowKeyBoardBase.h"
#include "pso/network/TProtocol.h"
#include "pso/item/TObjItemNameSelect.h"
#include "pso/item/TObjItemOKWindow.h"
#include "pso/quest/QuestOpcodeHandlers.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/quest/TQuestListOnline.h"
#include "pso/quest/TQuestListVM.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/system/scene/TScene.h"
#include "pso/quest/TQuestManager.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowMakeTeam.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/quest/AreaDialogueScripts.h"
#include "pso/quest/QuestVm.h"
#include "pso/quest/QuestScriptFormat.h"
#include "pso/quest/TQuestThread.h"
#include "pso/ui/Language.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "stdio.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/item/MaterialStats.h"
#include "pso/player/PlayerCommands.h"
#include "pso/math/Vec2Constants.h"
#include "pso/map/FloorArea.h"
#include "pso/system/ControllerInput.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/player/PlayerSlots.h"
#include "pso/quest/QuestFlagCommand.h"
#include "pso/system/TScreenFadeController.h"
#include "pso/system/ByteBlocks.h"
#include "pso/map/Episode.h"

extern const char area_dialogue_file_city_off_j[] = "map_city_off_j.bin";
extern const char area_dialogue_file_city_on_j[] = "map_city_on_j.bin";
extern const char area_dialogue_file_forest_j[] = "map_forest_j.bin";
extern const char area_dialogue_file_cave_j[] = "map_cave_j.bin";
extern const char area_dialogue_file_machine_j[] = "map_machine_j.bin";
extern const char area_dialogue_file_ancient_j[] = "map_ancient_j.bin";
extern const char area_dialogue_file_labo_off_j[] = "map_labo_off_j.bin";
extern const char area_dialogue_file_labo_on_j[] = "map_labo_on_j.bin";
extern const char area_dialogue_file_ruin_j[] = "map_ruin_j.bin";
extern const char area_dialogue_file_space_j[] = "map_space_j.bin";
extern const char area_dialogue_file_jungle_j[] = "map_jungle_j.bin";
extern const char area_dialogue_file_seabed_j[] = "map_seabed_j.bin";
extern const char area_dialogue_file_city_off_e[] = "map_city_off_e.bin";
extern const char area_dialogue_file_city_on_e[] = "map_city_on_e.bin";
extern const char area_dialogue_file_forest_e[] = "map_forest_e.bin";
extern const char area_dialogue_file_cave_e[] = "map_cave_e.bin";
extern const char area_dialogue_file_machine_e[] = "map_machine_e.bin";
extern const char area_dialogue_file_ancient_e[] = "map_ancient_e.bin";
extern const char area_dialogue_file_labo_off_e[] = "map_labo_off_e.bin";
extern const char area_dialogue_file_labo_on_e[] = "map_labo_on_e.bin";
extern const char area_dialogue_file_ruin_e[] = "map_ruin_e.bin";
extern const char area_dialogue_file_space_e[] = "map_space_e.bin";
extern const char area_dialogue_file_jungle_e[] = "map_jungle_e.bin";
extern const char area_dialogue_file_seabed_e[] = "map_seabed_e.bin";
extern const char area_dialogue_file_city_off_g[] = "map_city_off_g.bin";
extern const char area_dialogue_file_city_on_g[] = "map_city_on_g.bin";
extern const char area_dialogue_file_forest_g[] = "map_forest_g.bin";
extern const char area_dialogue_file_cave_g[] = "map_cave_g.bin";
extern const char area_dialogue_file_machine_g[] = "map_machine_g.bin";
extern const char area_dialogue_file_ancient_g[] = "map_ancient_g.bin";
extern const char area_dialogue_file_labo_off_g[] = "map_labo_off_g.bin";
extern const char area_dialogue_file_labo_on_g[] = "map_labo_on_g.bin";
extern const char area_dialogue_file_ruin_g[] = "map_ruin_g.bin";
extern const char area_dialogue_file_space_g[] = "map_space_g.bin";
extern const char area_dialogue_file_jungle_g[] = "map_jungle_g.bin";
extern const char area_dialogue_file_seabed_g[] = "map_seabed_g.bin";
extern const char area_dialogue_file_city_off_f[] = "map_city_off_f.bin";
extern const char area_dialogue_file_city_on_f[] = "map_city_on_f.bin";
extern const char area_dialogue_file_forest_f[] = "map_forest_f.bin";
extern const char area_dialogue_file_cave_f[] = "map_cave_f.bin";
extern const char area_dialogue_file_machine_f[] = "map_machine_f.bin";
extern const char area_dialogue_file_ancient_f[] = "map_ancient_f.bin";
extern const char area_dialogue_file_labo_off_f[] = "map_labo_off_f.bin";
extern const char area_dialogue_file_labo_on_f[] = "map_labo_on_f.bin";
extern const char area_dialogue_file_ruin_f[] = "map_ruin_f.bin";
extern const char area_dialogue_file_space_f[] = "map_space_f.bin";
extern const char area_dialogue_file_jungle_f[] = "map_jungle_f.bin";
extern const char area_dialogue_file_seabed_f[] = "map_seabed_f.bin";
extern const char area_dialogue_file_city_off_s[] = "map_city_off_s.bin";
extern const char area_dialogue_file_city_on_s[] = "map_city_on_s.bin";
extern const char area_dialogue_file_forest_s[] = "map_forest_s.bin";
extern const char area_dialogue_file_cave_s[] = "map_cave_s.bin";
extern const char area_dialogue_file_machine_s[] = "map_machine_s.bin";
extern const char area_dialogue_file_ancient_s[] = "map_ancient_s.bin";
extern const char area_dialogue_file_labo_off_s[] = "map_labo_off_s.bin";
extern const char area_dialogue_file_labo_on_s[] = "map_labo_on_s.bin";
extern const char area_dialogue_file_ruin_s[] = "map_ruin_s.bin";
extern const char area_dialogue_file_space_s[] = "map_space_s.bin";
extern const char area_dialogue_file_jungle_s[] = "map_jungle_s.bin";
extern const char area_dialogue_file_seabed_s[] = "map_seabed_s.bin";
extern const char area_dialogue_file_forest_j_u[] = "map_forest_j_u.bin";
extern const char area_dialogue_file_cave_j_u[] = "map_cave_j_u.bin";
extern const char area_dialogue_file_machine_j_u[] = "map_machine_j_u.bin";
extern const char area_dialogue_file_ancient_j_u[] = "map_ancient_j_u.bin";
extern const char area_dialogue_file_labo_off_j_u[] = "map_labo_off_j_u.bin";
extern const char area_dialogue_file_labo_on_j_u[] = "map_labo_on_j_u.bin";
extern const char area_dialogue_file_ruin_j_u[] = "map_ruin_j_u.bin";
extern const char area_dialogue_file_space_j_u[] = "map_space_j_u.bin";
extern const char area_dialogue_file_jungle_j_u[] = "map_jungle_j_u.bin";
extern const char area_dialogue_file_seabed_j_u[] = "map_seabed_j_u.bin";
extern const char area_dialogue_file_forest_e_u[] = "map_forest_e_u.bin";
extern const char area_dialogue_file_cave_e_u[] = "map_cave_e_u.bin";
extern const char area_dialogue_file_machine_e_u[] = "map_machine_e_u.bin";
extern const char area_dialogue_file_ancient_e_u[] = "map_ancient_e_u.bin";
extern const char area_dialogue_file_labo_off_e_u[] = "map_labo_off_e_u.bin";
extern const char area_dialogue_file_labo_on_e_u[] = "map_labo_on_e_u.bin";
extern const char area_dialogue_file_ruin_e_u[] = "map_ruin_e_u.bin";
extern const char area_dialogue_file_space_e_u[] = "map_space_e_u.bin";
extern const char area_dialogue_file_jungle_e_u[] = "map_jungle_e_u.bin";
extern const char area_dialogue_file_seabed_e_u[] = "map_seabed_e_u.bin";
extern const char area_dialogue_file_forest_g_u[] = "map_forest_g_u.bin";
extern const char area_dialogue_file_cave_g_u[] = "map_cave_g_u.bin";
extern const char area_dialogue_file_machine_g_u[] = "map_machine_g_u.bin";
extern const char area_dialogue_file_ancient_g_u[] = "map_ancient_g_u.bin";
extern const char area_dialogue_file_labo_off_g_u[] = "map_labo_off_g_u.bin";
extern const char area_dialogue_file_labo_on_g_u[] = "map_labo_on_g_u.bin";
extern const char area_dialogue_file_ruin_g_u[] = "map_ruin_g_u.bin";
extern const char area_dialogue_file_space_g_u[] = "map_space_g_u.bin";
extern const char area_dialogue_file_jungle_g_u[] = "map_jungle_g_u.bin";
extern const char area_dialogue_file_seabed_g_u[] = "map_seabed_g_u.bin";
extern const char area_dialogue_file_forest_f_u[] = "map_forest_f_u.bin";
extern const char area_dialogue_file_cave_f_u[] = "map_cave_f_u.bin";
extern const char area_dialogue_file_machine_f_u[] = "map_machine_f_u.bin";
extern const char area_dialogue_file_ancient_f_u[] = "map_ancient_f_u.bin";
extern const char area_dialogue_file_labo_off_f_u[] = "map_labo_off_f_u.bin";
extern const char area_dialogue_file_labo_on_f_u[] = "map_labo_on_f_u.bin";
extern const char area_dialogue_file_ruin_f_u[] = "map_ruin_f_u.bin";
extern const char area_dialogue_file_space_f_u[] = "map_space_f_u.bin";
extern const char area_dialogue_file_jungle_f_u[] = "map_jungle_f_u.bin";
extern const char area_dialogue_file_seabed_f_u[] = "map_seabed_f_u.bin";
extern const char area_dialogue_file_forest_s_u[] = "map_forest_s_u.bin";
extern const char area_dialogue_file_cave_s_u[] = "map_cave_s_u.bin";
extern const char area_dialogue_file_machine_s_u[] = "map_machine_s_u.bin";
extern const char area_dialogue_file_ancient_s_u[] = "map_ancient_s_u.bin";
extern const char area_dialogue_file_labo_off_s_u[] = "map_labo_off_s_u.bin";
extern const char area_dialogue_file_labo_on_s_u[] = "map_labo_on_s_u.bin";
extern const char area_dialogue_file_ruin_s_u[] = "map_ruin_s_u.bin";
extern const char area_dialogue_file_space_s_u[] = "map_space_s_u.bin";
extern const char area_dialogue_file_jungle_s_u[] = "map_jungle_s_u.bin";
extern const char area_dialogue_file_seabed_s_u[] = "map_seabed_s_u.bin";

const char *area_dialogue_script_files[LANGUAGE_COUNT][12] = {
    {
        area_dialogue_file_city_off_j,
        area_dialogue_file_city_on_j,
        area_dialogue_file_forest_j,
        area_dialogue_file_cave_j,
        area_dialogue_file_machine_j,
        area_dialogue_file_ancient_j,
        area_dialogue_file_labo_off_j,
        area_dialogue_file_labo_on_j,
        area_dialogue_file_ruin_j,
        area_dialogue_file_space_j,
        area_dialogue_file_jungle_j,
        area_dialogue_file_seabed_j,
    },
    {
        area_dialogue_file_city_off_e,
        area_dialogue_file_city_on_e,
        area_dialogue_file_forest_e,
        area_dialogue_file_cave_e,
        area_dialogue_file_machine_e,
        area_dialogue_file_ancient_e,
        area_dialogue_file_labo_off_e,
        area_dialogue_file_labo_on_e,
        area_dialogue_file_ruin_e,
        area_dialogue_file_space_e,
        area_dialogue_file_jungle_e,
        area_dialogue_file_seabed_e,
    },
    {
        area_dialogue_file_city_off_g,
        area_dialogue_file_city_on_g,
        area_dialogue_file_forest_g,
        area_dialogue_file_cave_g,
        area_dialogue_file_machine_g,
        area_dialogue_file_ancient_g,
        area_dialogue_file_labo_off_g,
        area_dialogue_file_labo_on_g,
        area_dialogue_file_ruin_g,
        area_dialogue_file_space_g,
        area_dialogue_file_jungle_g,
        area_dialogue_file_seabed_g,
    },
    {
        area_dialogue_file_city_off_f,
        area_dialogue_file_city_on_f,
        area_dialogue_file_forest_f,
        area_dialogue_file_cave_f,
        area_dialogue_file_machine_f,
        area_dialogue_file_ancient_f,
        area_dialogue_file_labo_off_f,
        area_dialogue_file_labo_on_f,
        area_dialogue_file_ruin_f,
        area_dialogue_file_space_f,
        area_dialogue_file_jungle_f,
        area_dialogue_file_seabed_f,
    },
    {
        area_dialogue_file_city_off_s,
        area_dialogue_file_city_on_s,
        area_dialogue_file_forest_s,
        area_dialogue_file_cave_s,
        area_dialogue_file_machine_s,
        area_dialogue_file_ancient_s,
        area_dialogue_file_labo_off_s,
        area_dialogue_file_labo_on_s,
        area_dialogue_file_ruin_s,
        area_dialogue_file_space_s,
        area_dialogue_file_jungle_s,
        area_dialogue_file_seabed_s,
    },
};

const char *area_dialogue_ultimate_script_files[LANGUAGE_COUNT][12] = {
    {
        area_dialogue_file_city_off_j,
        area_dialogue_file_city_on_j,
        area_dialogue_file_forest_j_u,
        area_dialogue_file_cave_j_u,
        area_dialogue_file_machine_j_u,
        area_dialogue_file_ancient_j_u,
        area_dialogue_file_labo_off_j_u,
        area_dialogue_file_labo_on_j_u,
        area_dialogue_file_ruin_j_u,
        area_dialogue_file_space_j_u,
        area_dialogue_file_jungle_j_u,
        area_dialogue_file_seabed_j_u,
    },
    {
        area_dialogue_file_city_off_e,
        area_dialogue_file_city_on_e,
        area_dialogue_file_forest_e_u,
        area_dialogue_file_cave_e_u,
        area_dialogue_file_machine_e_u,
        area_dialogue_file_ancient_e_u,
        area_dialogue_file_labo_off_e_u,
        area_dialogue_file_labo_on_e_u,
        area_dialogue_file_ruin_e_u,
        area_dialogue_file_space_e_u,
        area_dialogue_file_jungle_e_u,
        area_dialogue_file_seabed_e_u,
    },
    {
        area_dialogue_file_city_off_g,
        area_dialogue_file_city_on_g,
        area_dialogue_file_forest_g_u,
        area_dialogue_file_cave_g_u,
        area_dialogue_file_machine_g_u,
        area_dialogue_file_ancient_g_u,
        area_dialogue_file_labo_off_g_u,
        area_dialogue_file_labo_on_g_u,
        area_dialogue_file_ruin_g_u,
        area_dialogue_file_space_g_u,
        area_dialogue_file_jungle_g_u,
        area_dialogue_file_seabed_g_u,
    },
    {
        area_dialogue_file_city_off_f,
        area_dialogue_file_city_on_f,
        area_dialogue_file_forest_f_u,
        area_dialogue_file_cave_f_u,
        area_dialogue_file_machine_f_u,
        area_dialogue_file_ancient_f_u,
        area_dialogue_file_labo_off_f_u,
        area_dialogue_file_labo_on_f_u,
        area_dialogue_file_ruin_f_u,
        area_dialogue_file_space_f_u,
        area_dialogue_file_jungle_f_u,
        area_dialogue_file_seabed_f_u,
    },
    {
        area_dialogue_file_city_off_s,
        area_dialogue_file_city_on_s,
        area_dialogue_file_forest_s_u,
        area_dialogue_file_cave_s_u,
        area_dialogue_file_machine_s_u,
        area_dialogue_file_ancient_s_u,
        area_dialogue_file_labo_off_s_u,
        area_dialogue_file_labo_on_s_u,
        area_dialogue_file_ruin_s_u,
        area_dialogue_file_space_s_u,
        area_dialogue_file_jungle_s_u,
        area_dialogue_file_seabed_s_u,
    },
};

extern const char *quest_thread_class_name;
extern const char *quest_thread_board_class_name;
extern const char *obj_item_name_entry_class_name;
extern const char *obj_item_name_select_class_name;
extern const char *obj_item_ok_window_class_name;
extern const char obj_item_ok_window_text_format[];

ItemNameEntry item_name_table_a[] = {
    { 0x165, 0x70 }, { 0x166, 0x71 }, { 0x167, 0x72 }, { 0x168, 0x73 }, { 0x169, 0x74 },
    { 0x16A, 0x75 }, { 0x16B, 0x76 }, { 0x16C, 0x77 }, { 0x16D, 0x78 }, { 0x16E, 0x79 },
    { 0x16F, 0x7A }, { 0x170, 0x7B }, { 0x171, 0x7C }, { 0x172, 0x7D }, { -1, -1 },
};

ItemNameEntry item_name_table_b[] = {
    { 0x173, 0x7E }, { 0x174, 0x7F }, { 0x175, 0x80 }, { 0x176, 0x81 }, { 0x177, 0x82 }, { 0x178, 0x83 },
    { 0x179, 0x84 }, { 0x17A, 0x85 }, { 0x17B, 0x86 }, { 0x17C, 0x87 }, { 0x17D, 0x88 }, { 0x1C7, 0xA5 },
    { 0x1C8, 0xA6 }, { 0x1C9, 0xA7 }, { 0x1CA, 0xA8 }, { 0x1CB, 0xA9 }, { -1, -1 },
};

TQuestManager *quest_mission_manager;
TQuestManager *quest_area_manager;
TQuestThreadBoard *quest_thread_board;
int item_name_selection_index;
ItemNameEntry *item_name_selection_table;
QuestBoardHandler quest_board_handlers[6];
s32 quest_thread_floor_handler_ids[FLOOR_COUNT];
char entered_item_name[16];

char *get_offline_quest_filename() {
    return offline_quest_filename_buffer_a;
}

u8 *TQuestListOnline::get_quest_data() {
    return online_quest_bin_data;
}

int TQuestListOnline::get_quest_size() {
    return quest_bin_decompressed_size;
}

u32 TQuestListVM::get_quest_size() {
    return decompression_capacity;
}

void TWindowKeyBoardBase::clear_flag60_bit1() {
    state_flags &= 0xfffe;
}

void TKeyBoardControl::clear_keyboard_flag60_bit1() {
    TWindowKeyBoardBase *composer = m_base;
    if (composer != NULL) {
        composer->clear_flag60_bit1();
    }
}

void TQuestThread::queue_destruction(TObject *obj) {
    obj->queue_destruction();
}

void TObjItemNameSelect::set_selection_index(int index) {
    item_name_selection_index = index;
}

void TWindowMenu::set_status_flag_80() {
    menu_flags |= 0x80;
}

TQuestManager::TQuestManager(TObject *parent, const char *filename) : TObject(parent) {
    s32 size;
    copy_name("QUEST");
    size = get_resource_file_size(filename);
    if (size < 0) {
        queue_destruction();
    } else {
        script = static_cast<QuestBinHeader *>(alloc(size + QUEST_REGISTER_COUNT * sizeof(QuestValue)));
        read_disc_file(filename, script);
        copy_name("..");
        quest_mission_manager = this;
        init_quest_script_context(script, &ctx);
        kind = QUEST_MANAGER_MISSION;
    }
    TQuestThread::clear_thread_state();
}

TQuestManager::TQuestManager(TObject *parent, const char *filename, quest_manager_kind kind) : TObject(parent) {
    s32 size;
    this->kind = kind;
    script = NULL;
    switch (this->kind) {
    case QUEST_MANAGER_MISSION:
        copy_name("QUEST");
        size = get_resource_file_size(filename);
        if (size < 0) {
            queue_destruction();
        } else {
            script = static_cast<QuestBinHeader *>(alloc(size + QUEST_REGISTER_COUNT * sizeof(QuestValue)));
            read_disc_file(filename, script);
            copy_name("..");
            quest_mission_manager = this;
            init_quest_script_context(script, &ctx);
            new TQuestThread(this, 0);
        }
        TQuestThread::clear_thread_state();
        break;
    case QUEST_MANAGER_AREA:
        size = get_resource_file_size(filename);
        if (size < 0) {
            queue_destruction();
        } else {
            script = static_cast<QuestBinHeader *>(alloc(size + QUEST_REGISTER_COUNT * sizeof(QuestValue)));
            read_disc_file(filename, script);
            quest_area_manager = this;
            init_quest_script_context(script, &ctx);
        }
        break;
    default:
        queue_destruction();
        break;
    }
}

TQuestManager::TQuestManager(TObject *parent, void *data, s32 size) : TObject(parent) {
    s32 alloc_size;
    if (size < 0) {
        queue_destruction();
    } else {
        alloc_size = size + QUEST_REGISTER_COUNT * sizeof(QuestValue);
        script = static_cast<QuestBinHeader *>(alloc(alloc_size));
        memcpy(script, data, alloc_size);
        quest_mission_manager = this;
        init_quest_script_context(script, &ctx);
        kind = QUEST_MANAGER_MISSION;
    }
    TQuestThread::clear_thread_state();
}

TQuestManager *TQuestThread::create_by_mode() {
    switch (quest_source) {
    case QUEST_SOURCE_OFFLINE_FILE:
        return new TQuestManager(tl_su, get_offline_quest_filename());
    case QUEST_SOURCE_ONLINE:
        return new TQuestManager(tl_su, TQuestListOnline::get_quest_data(), TQuestListOnline::get_quest_size());
    case QUEST_SOURCE_MEMCARD_DOWNLOAD: {
        TQuestManager *root = new TQuestManager(tl_su, TQuestListVM::get_quest_bin(), TQuestListVM::get_quest_size());
        TQuestListVM::reset();
        return root;
    }
    case QUEST_SOURCE_ONLINE_CHALLENGE:
        return new TQuestManager(tl_su, TQuestListOnline::get_quest_data(), TQuestListOnline::get_quest_size());
    case QUEST_SOURCE_OFFLINE_FILE_REFRESH:
        return new TQuestManager(tl_su, get_offline_quest_filename());
    default:
        return NULL;
    }
}

void load_area_dialogue_script() {
    s32 bank;

    switch (get_current_floor_area()) {
    case AREA_PIONEER2_EP1:
        if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME) {
            bank = 0;
        } else {
            bank = 1;
        }
        break;
    case AREA_FOREST1:
    case AREA_FOREST2:
        bank = 2;
        break;
    case AREA_CAVE1:
    case AREA_CAVE2:
    case AREA_CAVE3:
        bank = 3;
        break;
    case AREA_MINE1:
    case AREA_MINE2:
    case AREA_VOL_OPT:
        bank = 4;
        break;
    case AREA_RUINS1:
    case AREA_RUINS2:
    case AREA_RUINS3:
        bank = 5;
        break;
    case AREA_PIONEER2_EP2:
        if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME) {
            bank = 6;
        } else {
            bank = 7;
        }
        break;
    case AREA_VR_TEMPLE_ALPHA:
    case AREA_VR_TEMPLE_BETA:
    case AREA_BARBA_RAY:
        bank = 8;
        break;
    case AREA_VR_SPACESHIP_ALPHA:
    case AREA_VR_SPACESHIP_BETA:
    case AREA_GOL_DRAGON:
        bank = 9;
        break;
    case AREA_CENTRAL_CONTROL_AREA:
    case AREA_JUNGLE_NORTH:
    case AREA_JUNGLE_EAST:
    case AREA_MOUNTAIN:
    case AREA_SEASIDE:
    case AREA_GAL_GRYPHON:
        bank = 10;
        break;
    case AREA_SEABED_UPPER:
    case AREA_SEABED_LOWER:
    case AREA_OLGA_FLOW:
        bank = 11;
        break;
    default:
        return;
    }
    if (enable_v2_features == 1 && game_difficulty_selection == DIFFICULTY_ULTIMATE) {
        new TQuestManager(tl_04, area_dialogue_ultimate_script_files[current_language][bank], QUEST_MANAGER_AREA);
    } else {
        new TQuestManager(tl_04, area_dialogue_script_files[current_language][bank], QUEST_MANAGER_AREA);
    }
}

void TQuestThread::destroy_quest_obj() {
    if (quest_area_manager != NULL) {
        quest_area_manager->queue_destruction();
        quest_area_manager = NULL;
    }
}

TQuestManager::~TQuestManager() {
    if (kind == QUEST_MANAGER_MISSION) {
        quest_mission_manager = NULL;
        TQuestThread::clear_thread_state();
    } else {
        quest_area_manager = NULL;
    }
    safe_free(script);
}

void TQuestManager::run_task() {}

s32 TQuestThread::get_register(const TQuestManager *root, int index) {
    if (root != NULL) {
        return root->ctx.registers[index].i;
    }
    return 0;
}

void TQuestThread::clear_thread_state() {
    memset(quest_board_handlers, 0, sizeof(quest_board_handlers));
}

// The name get_quest_name reports when no quest is loaded.
static const char no_quest_name[] = "ERROR";
const char *quest_thread_class_name = "TQuestThread";
const char *quest_thread_board_class_name = "TQuestThreadBoard";
const char *obj_item_name_entry_class_name = "TObjItemNameEntry";
const char *obj_item_name_select_class_name = "TObjItemNameSelect";
const char *obj_item_ok_window_class_name = "TObjItemOKWindow";
__declspec(section ".rodata") extern const char obj_item_ok_window_text_format[] = "%s %s";

const char *TQuestThread::get_quest_name() {
    if (quest_mission_manager != NULL) {
        return quest_mission_manager->script->name;
    }
    return no_quest_name;
}

void handle_6x77_sync_quest_register(game_subcommand *subcommand) {
    G_SyncQuestRegister_6x77 *cmd = static_cast<G_SyncQuestRegister_6x77 *>(subcommand);
    TQuestManager *root;
    QuestValue *registers;
    u16 index;
    cmd->bswap();
    root = quest_mission_manager;
    if (root != NULL) {
        index = cmd->register_number;
        registers = root->ctx.registers;
        if (index <= QUEST_REGISTER_COUNT - 1U) {
            registers[index].i = cmd->value;
        }
    }
}

void TQuestThread::clear_buffer(TQuestManager *root) {
    if (root->ctx.registers != NULL) {
        memset(root->ctx.registers, 0, QUEST_REGISTER_COUNT * sizeof(QuestValue));
    }
}

void TQuestThread::clear_all_floor_handlers() {
    s32 i;
    for (i = 0; i < FLOOR_COUNT; i++) {
        quest_thread_floor_handler_ids[i] = -1;
    }
}

void clear_quest_floor_handlers(void) {
    TQuestThread::clear_all_floor_handlers();
}

void TQuestThread::set_floor_handler(s32 floor, s32 label) {
    if (floor < 0 || floor > FLOOR_COUNT - 1) {
        return;
    }
    quest_thread_floor_handler_ids[floor] = label;
}

void TQuestThread::clear_floor_handler(s32 floor) {
    if (floor < 0 || floor > FLOOR_COUNT - 1) {
        return;
    }
    quest_thread_floor_handler_ids[floor] = -1;
}

TQuestThread::TQuestThread(TQuestManager *root, s32 label) : TObject(root) {
    m_name = quest_thread_class_name;
    ctx.copy(&root->ctx);
    ctx.pc = ctx.function_table[label];
    state = QST_RUNNING;
    if (ctx.pc == -1) {
        ((TObject *)this)->queue_destruction();
    }
}

TQuestThread *TQuestThread::create_in_root(s32 label) {
    if (quest_mission_manager != NULL) {
        return new TQuestThread(quest_mission_manager, label);
    }
    return NULL;
}

TQuestThread *TQuestThread::create(int label) {
    TQuestThread *thread;

    if (quest_mission_manager != NULL) {
        thread = new TQuestThread(quest_mission_manager, label);
        if (thread != NULL) {
            thread->set_parent(tl_00);
            return thread;
        }
        return NULL;
    }
    return NULL;
}

TQuestThread *TQuestThread::create_for_floor() {
    s32 floor = get_current_floor();
    if (quest_thread_floor_handler_ids[floor] != -1 && quest_mission_manager != NULL) {
        return new TQuestThread(quest_mission_manager, quest_thread_floor_handler_ids[floor]);
    }
    return NULL;
}

TQuestThread::~TQuestThread() {}

void TQuestThread::run_task() {
    TObject *parent = m_up;

    switch (state) {
    case QST_RUNNING:
    case QST_SUSPEND_SYNC:
        state = ctx.dispatch();
        break;
    case QST_SUSPEND_RETURN:
        ((TObject *)this)->queue_destruction();
        break;
    case QST_SUSPEND_EXIT:
        queue_destruction(parent);
        break;
    case QST_WAIT_MESSAGE: {
        TObjPlayer *player = get_player_by_client_id(local_client_id);
        if (player != NULL && !player->is_controls_locked() &&
            test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_A)) {
            u16 id = TWindowCtrl::get_window_id();
            if (!is_actor_speech_balloon_done(id)) {
                complete_actor_speech_balloons(id);
            } else {
                state = QST_RUNNING;
            }
        }
        break;
    }
    case QST_WAIT_MESSAGE_QB:
        if (get_player_by_client_id(local_client_id) != NULL) {
            ControllerInputContext *pad = &controller_input_state.controllers[0];
            if (test_pressed_buttons_packed(pad, BUTTON_A)) {
                state = QST_RUNNING;
            }
            if (test_pressed_buttons_packed(pad, BUTTON_START)) {
                close_windows();
                ((TObject *)this)->queue_destruction();
            }
        }
        break;
    case QST_WAIT_LIST:
        if (ctx.list_window->is_decided()) {
            ctx.registers[ctx.result_register].i = ctx.list_window->get_selected_value();
            ctx.list_window->close();
            ctx.list_window = NULL;
            state = QST_RUNNING;
            TWindowCtrl::enable_client_main_menu(local_client_id);
            TWindowCtrl::clear_flag();
            TWindowCtrl::clear_flag_2();
        }
        break;
    case QST_WAIT_FADE:
        if (get_quest_thread_state() == TScreenFadeController::MODE_IDLE) {
            state = QST_RUNNING;
        }
        break;
    case QST_WAIT_ITEM_NAME_ENTRY:
        if (ctx.item_name_entry->process_keyboard_input() != 0) {
            ctx.item_name_entry->queue_destruction();
            ctx.item_name_entry = NULL;
            state = QST_RUNNING;
        }
        break;
    case QST_WAIT_ITEM_NAME_SELECT: {
        s32 selection = ctx.item_name_select->get_result();
        if (selection >= 0) {
            TObjItemNameSelect::set_selection_index(selection);
            ctx.item_name_select->queue_destruction();
            ctx.item_name_select = NULL;
            state = QST_RUNNING;
        }
        break;
    }
    case QST_WAIT_ITEM_OK:
        if (ctx.item_ok_window->is_done()) {
            ctx.registers[ctx.result_register].i = ctx.item_ok_window->get_result();
            ctx.item_ok_window->queue_destruction();
            ctx.item_ok_window = NULL;
            state = QST_RUNNING;
        }
        break;
    case QST_WAIT_ITEM_CHOICE: {
        s32 item = ctx.pack_select_window->get_cursor_value();
        if (item != ctx.registers[ctx.result_register].i) {
            ctx.registers[ctx.result_register].i = item;
            ctx.pack_select_help_window->set_displayed_item_by_id(item);
        }
        if (ctx.pack_select_window->is_decided() || ctx.pack_select_window->is_cancelled()) {
            if (ctx.pack_select_window->is_cancelled()) {
                ctx.registers[ctx.result_register].i = -1;
            }
            ctx.pack_select_window->close();
            ctx.pack_select_window = NULL;
            ctx.pack_select_help_window->close();
            ctx.pack_select_help_window = NULL;
            state = QST_RUNNING;
            TWindowCtrl::enable_client_main_menu(local_client_id);
            TWindowCtrl::clear_flag_bit2();
            TWindowCtrl::clear_flag();
            TWindowCtrl::clear_flag_2();
        }
        break;
    }
    }
}

void TQuestThread::destroy_all_in(TObject *parent) {
    TObject *child = parent->m_down;
    while (parent->m_down != NULL && child != NULL) {
        TObject *cur = child;
        child = child->m_next;
        if (cur->check_value_equals(quest_thread_class_name)) {
            cur->queue_destruction();
        } else {
            destroy_all_in(cur);
        }
    }
}

void QuestVmContext::copy(QuestVmContext *src) {
    saddr tmp;
    saddr to;
    u8 *from;
    tmp = (saddr)src->code;
    from = (u8 *)src + 0x30;
    to = (saddr)((u8 *)this + 0x30);
    code = (u8 *)tmp;
    function_table = src->function_table;
    registers = src->registers;
    message_window = src->message_window;
    list_window = src->list_window;
    result_register = src->result_register;
    pad_18 = src->pad_18;
    call_stack_depth = src->call_stack_depth;
    pc = src->pc;
    pad_24 = src->pad_24;
    pad_28 = src->pad_28;
    message_speaker = src->message_speaker;
    tmp = *(s32 *)((s8 *)src + 0x30);
    *(s32 *)((s8 *)this + 0x30) = tmp;
    *(ByteBlock_20 *)(to + 4) = *(const ByteBlock_20 *)((saddr)from + 4);
    to = (saddr)((u8 *)this + 0x50);
    from = (u8 *)src + 0x50;
    *(ByteBlock_100 *)(to + 4) = *(const ByteBlock_100 *)((saddr)from + 4);
    pad_154 = src->pad_154;
    pad_155 = src->pad_155;
    pad_156 = src->pad_156;
    pad_158 = src->pad_158;
    item_name_entry = src->item_name_entry;
    item_name_select = src->item_name_select;
    item_ok_window = src->item_ok_window;
    pack_select_window = src->pack_select_window;
    pack_select_help_window = src->pack_select_help_window;
    statistic_arg1 = src->statistic_arg1;
    statistic_arg2 = src->statistic_arg2;
}

TQuestThreadBoard::TQuestThreadBoard(TQuestManager *root, s32 label) : TObject(NULL) {
    m_name = quest_thread_board_class_name;
    ctx.copy(&root->ctx);
    ctx.pc = ctx.function_table[label];
    state = QST_RUNNING;
    quest_thread_board = this;
}

TQuestThreadBoard::~TQuestThreadBoard() {
    if (ctx.message_window != nullptr) {
        ((TWindowBase *)ctx.message_window)->close();
        ctx.message_window = nullptr;
    }
    if (ctx.list_window != nullptr) {
        ctx.list_window->close();
        ctx.list_window = nullptr;
    }
    close_windows();
    quest_thread_board = NULL;
}

void TQuestThreadBoard::run_task() {
    TObject *parent = m_up;

    switch (state) {
    case QST_RUNNING:
    case QST_SUSPEND_SYNC:
        state = ctx.dispatch();
        break;
    case QST_SUSPEND_RETURN:
        queue_destruction();
        break;
    case QST_SUSPEND_EXIT:
        TQuestThread::queue_destruction(parent);
        break;
    case QST_WAIT_MESSAGE: {
        TObjPlayer *player = get_player_by_client_id(local_client_id);
        if (player != NULL && !player->is_controls_locked() &&
            test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_A)) {
            u16 id = TWindowCtrl::get_window_id();
            if (!is_actor_speech_balloon_done(id)) {
                complete_actor_speech_balloons(id);
            } else {
                state = QST_RUNNING;
            }
        }
        break;
    }
    case QST_WAIT_MESSAGE_QB:
        if (get_player_by_client_id(local_client_id) != NULL &&
            test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_A)) {
            state = QST_RUNNING;
        }
        if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_START) ||
            !TWindowCtrl::has_player_active_menu(local_client_id)) {
            TWindowCtrl::clear_flag();
            TWindowCtrl::clear_flag_2();
            close_windows();
            queue_destruction();
        }
        break;
    case QST_SUSPEND_6:
        break;
    case QST_WAIT_LIST:
        if (ctx.list_window->is_decided()) {
            ctx.registers[ctx.result_register].i = ctx.list_window->get_selected_value();
            ctx.list_window->close();
            ctx.list_window = NULL;
            state = QST_RUNNING;
            TWindowCtrl::enable_client_main_menu(local_client_id);
            TWindowCtrl::clear_flag();
            TWindowCtrl::clear_flag_2();
        }
        if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_START) ||
            !TWindowCtrl::has_player_active_menu(local_client_id)) {
            if (ctx.message_window != NULL) {
                ((TWindowBase *)ctx.message_window)->close();
                ctx.message_window = NULL;
            }
            if (ctx.list_window != NULL) {
                ctx.list_window->close();
                ctx.list_window = NULL;
            }
            TWindowCtrl::clear_flag();
            TWindowCtrl::clear_flag_2();
            close_windows();
            queue_destruction();
        }
        break;
    case QST_WAIT_FADE:
        if (get_quest_thread_state() == TScreenFadeController::MODE_IDLE) {
            state = QST_RUNNING;
        }
        break;
    case QST_WAIT_ITEM_NAME_ENTRY:
        if (ctx.item_name_entry->process_keyboard_input() != 0) {
            ctx.item_name_entry->queue_destruction();
            ctx.item_name_entry = NULL;
            state = QST_RUNNING;
        }
        break;
    case QST_WAIT_ITEM_NAME_SELECT: {
        s32 selection = ctx.item_name_select->get_result();
        if (selection >= 0) {
            TObjItemNameSelect::set_selection_index(selection);
            ctx.item_name_select->queue_destruction();
            ctx.item_name_select = NULL;
            state = QST_RUNNING;
        }
        break;
    }
    case QST_WAIT_ITEM_OK:
        if (ctx.item_ok_window->is_done()) {
            ctx.registers[ctx.result_register].i = ctx.item_ok_window->get_result();
            ctx.item_ok_window->queue_destruction();
            ctx.item_ok_window = NULL;
            state = QST_RUNNING;
        }
        break;
    case QST_WAIT_ITEM_CHOICE: {
        s32 item = ctx.pack_select_window->get_cursor_value();
        if (item != ctx.registers[ctx.result_register].i) {
            ctx.registers[ctx.result_register].i = item;
            ctx.pack_select_help_window->set_displayed_item_by_id(item);
        }
        if (ctx.pack_select_window->is_decided()) {
            ctx.pack_select_window->close();
            ctx.pack_select_window = NULL;
            ctx.pack_select_help_window->close();
            ctx.pack_select_help_window = NULL;
            state = QST_RUNNING;
            TWindowCtrl::enable_client_main_menu(local_client_id);
            TWindowCtrl::clear_flag_bit2();
        }
        break;
    }
    }
}

TQuestThreadBoard *TQuestThreadBoard::create_instance(int label) {
    TQuestThreadBoard *board;

    if (quest_mission_manager != NULL) {
        board = new TQuestThreadBoard(quest_mission_manager, label);
        board->set_parent(tl_00);
        return board;
    }
    return NULL;
}

TObjItemNameEntry::TObjItemNameEntry(TObject *parent) : TObject(parent) {
    m_name = obj_item_name_entry_class_name;
    keyboard = new TKeyBoardControl(this, ITEM_NAME_ENTRY_LENGTH, 0, 1, local_client_id);
    if (keyboard != NULL) {
        keyboard->set_sub_position((u8 *)get_window_layout_position(191));
        keyboard->set_soft_position((u8 *)get_window_layout_position(192));
        keyboard->set_hard_position((u8 *)get_large_vec2());
    }
    prompt_menu = create_window_menu_default(get_window_layout_position(86), 1);
    if (prompt_menu != NULL) {
        prompt_menu->add_text_entry(get_message_text(TEXT_GAME_MESSAGES_REWARD_NAME_NOTICE), 0x81, 0);
    }
    prompt_menu->set_scroll_target(442.0f, 64.0f);
    prompt_menu->align_menu_entry_positions();
    prompt_menu->set_status_flag_80();
}

TObjItemNameEntry::~TObjItemNameEntry() {
    if (prompt_menu != nullptr) {
        prompt_menu->close();
        prompt_menu = nullptr;
    }
    if (keyboard != nullptr) {
        keyboard->queue_destruction();
        keyboard = nullptr;
    }
}

TObjItemNameEntry *TObjItemNameEntry::create(TObject *parent) {
    return new TObjItemNameEntry(parent);
}

s32 TObjItemNameEntry::process_keyboard_input() {
    char *text;

    if (keyboard != NULL && keyboard->is_confirmed()) {
        text = keyboard->realloc_buffer();
        if (strcmp(text, "") == 0) {
            delete[] text;
            keyboard->clear_keyboard_flag60_bit1();
            return 0;
        }
        if (contains_profanity(text) != 0) {
            keyboard->clear_keyboard_flag60_bit1();
            delete[] text;
            return 0;
        }
        set_entered_name(text);
        delete[] text;
        return 1;
    }
    return 0;
}

void TObjItemNameEntry::set_entered_name(const char *name) {
    strncpy(entered_item_name, name, ITEM_NAME_ENTRY_LENGTH);
    entered_item_name[ITEM_NAME_ENTRY_LENGTH] = 0;
}

TObjItemNameSelect::TObjItemNameSelect(TObject *parent) : TObject(parent) {
    NJS_POINT2 pos;
    s32 i;

    m_name = obj_item_name_select_class_name;
    item_name_selection_table = get_episode() == EPISODE_1 ? item_name_table_a : item_name_table_b;
    selection_menu = create_window_menu_default(get_window_layout_position(88), 25);
    for (i = 0; item_name_selection_table[i].text_id != -1; i++) {
        selection_menu->add_text_entry(get_text_collection(item_name_selection_table[i].text_id), 6, i);
    }
    selection_menu->set_scroll_target(216.0f, 144.0f);
    selection_menu->clamp_scroll_offset();
    selection_menu->set_depth(39000.0f);
    pos.x = 332.0f;
    pos.y = 80.0f;
    message_window = (void *)create_message_window_for_size((NJS_POINT2 *)get_window_layout_position(85), &pos);
    if (message_window != NULL) {
        ((TWindowMessage *)message_window)->append_line(get_message_text(TEXT_GAME_MESSAGES_CHOOSE_REWARD_TYPE), 0x81);
    }
}

TObjItemNameSelect::~TObjItemNameSelect() {
    if (message_window != nullptr) {
        ((TWindowBase *)message_window)->close();
        message_window = nullptr;
    }
    if (selection_menu != nullptr) {
        selection_menu->close();
        selection_menu = nullptr;
    }
}

s32 TObjItemNameSelect::get_result() {
    if (selection_menu != NULL) {
        if (selection_menu->is_decided()) {
            return selection_menu->get_selected_value();
        }
    }
    return -1;
}

TObjItemNameSelect *TObjItemNameSelect::create(TObject *parent) {
    return new TObjItemNameSelect(parent);
}

const char *TObjItemNameSelect::get_selected_name() {
    if (item_name_selection_index >= 0) {
        return get_text_collection(item_name_selection_table[item_name_selection_index].text_id);
    }
    return "";
}

s32 TObjItemNameSelect::get_selected_value() {
    if (item_name_selection_index >= 0) {
        return item_name_selection_table[item_name_selection_index].value;
    }
    return -1;
}

TObjItemOKWindow::TObjItemOKWindow(TObject *parent) : TObject(parent) {
    NJS_POINT2 pos;
    const char *name;

    m_name = obj_item_ok_window_class_name;
    confirm_menu = init_shop_judgment_window(get_window_layout_position(87));
    if (confirm_menu != NULL) {
        confirm_menu->set_scroll_target(104.0f, 74.0f);
        confirm_menu->align_menu_entry_positions();
    }
    name_menu = create_window_menu_default(get_window_layout_position(86), 1);
    if (name_menu != NULL) {
        name = TObjItemNameSelect::get_selected_name();
        if (name != NULL) {
            sprintf(m_text, obj_item_ok_window_text_format, get_entered_item_name(), name);
        } else {
            sprintf(m_text, "%s", get_entered_item_name());
        }
        m_text[63] = 0;
        name_menu->add_text_entry(m_text, 0x81, 0);
    }
    name_menu->set_scroll_target(442.0f, 64.0f);
    name_menu->align_menu_entry_positions();
    name_menu->set_status_flag_80();
    pos.x = 332.0f;
    pos.y = 80.0f;
    message_window = (void *)create_message_window_for_size((NJS_POINT2 *)get_window_layout_position(85), &pos);
    if (message_window != NULL) {
        ((TWindowMessage *)message_window)
            ->append_line(get_message_text(TEXT_GAME_MESSAGES_REWARD_CONFIRM_PROMPT), 0x81);
    }
}

TObjItemOKWindow::~TObjItemOKWindow() {
    if (message_window != nullptr) {
        ((TWindowBase *)message_window)->close();
        message_window = nullptr;
    }
    if (name_menu != nullptr) {
        name_menu->close();
        name_menu = nullptr;
    }
    if (confirm_menu != nullptr) {
        confirm_menu->close();
        confirm_menu = nullptr;
    }
}

s32 TObjItemOKWindow::is_done() {
    if (confirm_menu != NULL) {
        return confirm_menu->is_decided();
    }
    return 0;
}

s32 TObjItemOKWindow::get_result() {
    if (confirm_menu != NULL) {
        return confirm_menu->get_selected_value();
    }
    return -1;
}

TObjItemOKWindow *TObjItemOKWindow::create(TObject *parent) {
    return new TObjItemOKWindow(parent);
}

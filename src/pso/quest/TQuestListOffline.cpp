#include "types.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/map/Episode.h"
#include "pso/quest/TQuestListOffline.h"
#include "pso/quest/StoryQuestProgress.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/window/TWindowShop.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/network/TLobby.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/quest/QuestFlagCommand.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/ui/CounterTextLookup.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/object/base/TObjBase.h"
#include "pso/system/GameModeQueries.h"

OfflineQuestEntry offline_quest_catalog_ep1[28] = {
    { 1, 0, 1, 2, 106, 107, 0, "quest04" },     { 2, 3, 4, 5, 102, 103, 0, "quest02" },
    { 3, 6, 7, 8, 100, 101, 0, "quest01" },     { 4, 9, 10, 11, 104, 105, 0, "quest03" },
    { 5, 12, 13, 14, 108, 109, 0, "quest05" },  { 6, 15, 16, 17, 110, 111, 0, "quest06" },
    { 7, 18, 19, 20, 112, 113, 0, "quest07" },  { 8, 21, 22, 23, 114, 115, 0, "quest08" },
    { 9, 24, 25, 26, 116, 117, 0, "quest09" },  { 10, 27, 28, 29, 118, 119, 0, "quest10" },
    { 11, 30, 31, 32, 120, 121, 0, "quest11" }, { 12, 33, 34, 35, 122, 123, 0, "quest12" },
    { 13, 36, 37, 38, 124, 125, 0, "quest13" }, { 14, 39, 40, 41, 126, 127, 0, "quest14" },
    { 15, 42, 43, 44, 128, 129, 0, "quest15" }, { 16, 45, 46, 47, 130, 131, 0, "quest16" },
    { 17, 48, 49, 50, 132, 133, 0, "quest17" }, { 18, 51, 52, 53, 134, 135, 0, "quest18" },
    { 19, 54, 55, 56, 136, 137, 0, "quest19" }, { 20, 57, 58, 59, 138, 139, 0, "quest20" },
    { 21, 60, 61, 62, 140, 141, 0, "quest21" }, { 22, 63, 64, 65, 142, 143, 0, "quest22" },
    { 23, 66, 67, 68, 144, 145, 0, "quest23" }, { 24, 69, 70, 71, 146, 147, 0, "quest24" },
    { 25, 72, 73, 74, 148, 149, 0, "quest25" }, { 26, 75, 76, 77, 159, 160, 0, "quest26" },
    { 0, 87, 88, 89, -1, -1, 1, "" },           { -1, -1, -1, -1, -1, -1, (u32)-1, "" },
};

OfflineQuestEntry offline_quest_entries[5] = {
    { 27, 78, 79, 80, -1, 161, 0, "quest27" },  { 28, 81, 82, 83, 162, 163, 0, "quest28" },
    { 29, 84, 85, 86, 164, 165, 0, "quest29" }, { 0, 87, 88, 89, -1, -1, 1, "" },
    { -1, -1, -1, -1, -1, -1, (u32)-1, "" },
};

const char *quest_list_offline_class_name = "TQuestListOffline";

void *story_quest_list_resource;

void TQuestListOffline::reset_global_if_not_split_screen() {
    if (is_split_screen_active() != 1) {
        story_quest_list_resource = NULL;
    }
}

void TQuestListOffline::free_global() {
    if (story_quest_list_resource != NULL) {
        free_resource_files_with_root(story_quest_list_resource);
        story_quest_list_resource = NULL;
    }
}

TQuestListOffline::TQuestListOffline(TObject *parent, TShopWindowBase *sequence, TObjPlayer *player)
    : TShopWindowBase(parent) {
    m_name = quest_list_offline_class_name;
    this->sequence = sequence;
    list_window = NULL;
    confirm_menu = NULL;
    description_window = NULL;
    confirm_window = NULL;
    this->player = player;
    pad_48 = 0;
    shown_index = 0;
    on_cancel = NULL;
    on_accept = NULL;
    on_download = NULL;
    if (get_episode() == EPISODE_1) {
        quests = offline_quest_catalog_ep1;
    } else {
        quests = offline_quest_entries;
    }
    set_state(QUEST_LIST_OFFLINE_CREATE_LIST);
}

TQuestListOffline::~TQuestListOffline() {
    if (list_window != NULL) {
        list_window->close();
        list_window = NULL;
    }
    // The confirm menu's block clears list_window, not confirm_menu.
    if (confirm_menu != NULL) {
        confirm_menu->close();
        list_window = NULL;
    }
    if (description_window != NULL) {
        description_window->close();
        description_window = NULL;
    }
    if (confirm_window != NULL) {
        confirm_window->close();
        confirm_window = NULL;
    }
}

void TQuestListOffline::update_state() {
    switch (state) {
    case QUEST_LIST_OFFLINE_CREATE_LIST:
        init_quest_list_window();
        break;
    case QUEST_LIST_OFFLINE_SELECT:
        update_list_navigation();
        break;
    case QUEST_LIST_OFFLINE_CONFIRM:
        handle_confirm_dialog();
        break;
    case QUEST_LIST_OFFLINE_ACCEPT:
        if (on_accept) {
            on_accept(sequence);
        }
        queue_destruction();
        break;
    case QUEST_LIST_OFFLINE_CANCEL:
        if (on_cancel) {
            on_cancel(sequence);
        }
        queue_destruction();
        break;
    case QUEST_LIST_OFFLINE_DOWNLOAD:
        if (on_download) {
            on_download(sequence);
        }
        queue_destruction();
        break;
    case 6:
        break;
    }
}

void TQuestListOffline::init_quest_list_window() {
    if (!sequence->is_message_ready()) {
        return;
    }
    refresh_story_quest_availability(story_quest_list_resource);
    if (list_window == NULL) {
        const char *title = get_guild_text(GUILD_TEXT_TITLE);
        list_window = create_item_list_window(title, 64, player->get_entity_id());
        if (are_all_story_quests_complete() == 1) {
            OfflineQuestEntry *quest = quests;
            s32 i = 0;
            while (quest->name_text != -1) {
                if (quest->clear_flag == -1) {
                    list_window->add_list_entry(
                        44, get_quest_list_text(SHOP_TEXT_GROUP_OFFLINE_QUESTS, quest->name_text), i);
                } else if (get_story_flag(quest->unlock_flag) != 0) {
                    list_window->add_list_entry(
                        22, get_quest_list_text(SHOP_TEXT_GROUP_OFFLINE_QUESTS, quest->name_text), i);
                }
                i++;
                quest++;
            }
        } else {
            OfflineQuestEntry *quest = quests;
            s32 i = 0;
            while (quest->name_text != -1) {
                if (quest->clear_flag == -1) {
                    list_window->add_list_entry(
                        44, get_quest_list_text(SHOP_TEXT_GROUP_OFFLINE_QUESTS, quest->name_text), i);
                } else if (get_story_flag(quest->unlock_flag) != 0) {
                    if (get_story_flag(quest->clear_flag) != 0) {
                        list_window->add_list_entry(
                            24, get_quest_list_text(SHOP_TEXT_GROUP_OFFLINE_QUESTS, quest->name_text), i);
                    } else {
                        list_window->add_list_entry(
                            23, get_quest_list_text(SHOP_TEXT_GROUP_OFFLINE_QUESTS, quest->name_text), i);
                    }
                }
                i++;
                quest++;
            }
        }
        list_window->calc_content_extent();
        if (description_window == NULL) {
            f32 size[2] = { 228.0f, 184.0f };
            description_window = TWindowMessage::create(get_window_layout_position(45), size, 1);
            description_window->append_line(
                get_quest_list_text(SHOP_TEXT_GROUP_OFFLINE_QUESTS, quests->description_text), 0x80);
            shown_index = 0;
        } else {
            description_window->append_line(
                get_quest_list_text(SHOP_TEXT_GROUP_OFFLINE_QUESTS, quests->description_text), 0x80);
            shown_index = 0;
        }
    }
    set_state(QUEST_LIST_OFFLINE_SELECT);
}

void TQuestListOffline::update_list_navigation() {
    s32 sel;
    if (!sequence->is_message_ready()) {
        return;
    }
    if (list_window != NULL && description_window != NULL) {
        sel = list_window->get_cursor_value();
        if (sel != shown_index) {
            const char *text = get_quest_list_text(SHOP_TEXT_GROUP_OFFLINE_QUESTS, quests[sel].description_text);
            description_window->append_line(text, 0x80);
            shown_index = sel;
            if (confirm_window != NULL) {
                confirm_window->close();
                confirm_window = NULL;
            }
        }
    }
    if (list_window != NULL && list_window->is_cancelled()) {
        set_state(QUEST_LIST_OFFLINE_CANCEL);
        return;
    }
    if (list_window != NULL && list_window->is_decided()) {
        sel = list_window->get_cursor_value();
        if (quests[sel].flags & 1) {
            set_state(QUEST_LIST_OFFLINE_DOWNLOAD);
            return;
        }
        if (confirm_window == NULL) {
            f32 size[2] = { 332.0f, 210.0f };
            confirm_window = TWindowMessage::create(get_window_layout_position(46), size, 1, player->get_entity_id());
            const char *text = get_quest_list_text(SHOP_TEXT_GROUP_OFFLINE_QUESTS, quests[sel].confirm_text);
            confirm_window->append_line(text, 0x80);
            confirm_window->set_depth(-13000.0f);
            if (TCameraCtrl::get_camera_view_count() >= 2) {
                confirm_window->set_position_xy(0.75f, 0.75f);
            }
        }
        if (confirm_menu == NULL) {
            confirm_menu = create_yes_no_window(get_window_layout_position(43), player->get_entity_id(), NULL, NULL);
            confirm_menu->set_position_xy(get_scale(), get_scale());
            if (sequence != NULL) {
                sequence->display_guild_message(GUILD_TEXT_TAKE_OFFER, 1);
            }
            set_state(QUEST_LIST_OFFLINE_CONFIRM);
        }
    }
}

void TQuestListOffline::handle_confirm_dialog() {
    if (sequence->is_message_ready()) {
        if (confirm_menu != NULL && confirm_menu->is_decided()) {
            s32 choice = confirm_menu->get_selected_value();
            if (choice == 0) {
                s32 cursor = list_window->get_cursor_value();
                prepare_offline_quest_filenames(quests[cursor].filename);
                set_state(QUEST_LIST_OFFLINE_ACCEPT);
                return;
            }
            if (choice == 1) {
                close_sub_windows();
                if (sequence != NULL) {
                    sequence->display_guild_message(GUILD_TEXT_RECOMMENDATIONS, 1);
                }
                set_state(QUEST_LIST_OFFLINE_CREATE_LIST);
                return;
            }
        }
        if (confirm_menu != NULL && confirm_menu->is_cancelled()) {
            close_sub_windows();
            if (sequence != NULL) {
                sequence->display_guild_message(GUILD_TEXT_RECOMMENDATIONS, 1);
            }
            set_state(QUEST_LIST_OFFLINE_CREATE_LIST);
        }
    }
}

void TQuestListOffline::close_sub_windows() {
    if (confirm_menu != NULL) {
        confirm_menu->close();
        confirm_menu = NULL;
    }
    if (confirm_window != NULL) {
        confirm_window->close();
        confirm_window = NULL;
    }
    if (description_window != NULL) {
        description_window->close();
        description_window = NULL;
    }
    if (list_window != NULL) {
        list_window->close();
        list_window = NULL;
    }
}

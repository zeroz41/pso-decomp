#include "types.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowShop.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/window/TWindowSubComCard_CardSlots.h"
#include "pso/system/BmlAccessors.h"
#include "pso/system/prs.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/city/TShopArmorListWindow.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/quest/TQuestListOnline.h"
#include "pso/quest/OnlineQuestMenuRecords.h"
#include "pso/quest/OnlineQuestDownloadState.h"
#include <stddef.h>
#include "pso/network/TProtocol.h"
#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/system/TMemberCheck.h"
#include "pso/network/TLobby.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/map/Episode.h"
#include "pso/ui/city/TShopWindowBase.h"
#include "pso/network/TPlyJoinLobbyEntry.h"
#include "pso/quest/TQuestListVM.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjBase.h"
#include "pso/ui/CounterTextLookup.h"
#include "pso/ui/window/HeadingEntry.h"
#include "pso/system/BmlResource.h"

// Owner token for tmp_buf_use_req/tmp_buf_release_if_owner, like TQuestListVM's tmp_buf_owner_name
static const char online_tmp_buf_owner_name[] = "quest_online";
const char *quest_list_online_class_name = "TQuestListOnline";
// Size of the description window build_list_window creates (TQuestListVM's description window uses the same size)
static const WindowSize online_description_window_size = { { 228.0f, 184.0f } };
// Size of the info window show_info_window creates (TQuestListVM's detail window uses the same size)
static const WindowSize online_info_window_size = { { 332.0f, 210.0f } };

TQuestListOnline *quest_list_online_instance;
u8 *quest_list_online_decompression_cursor;
u8 *online_quest_bin_data;
u8 *online_quest_dat_buffer;
s32 quest_bin_decompressed_size;
s32 online_quest_list_decompressed_size;
episode_id online_quest_list_state; // the episode of the chosen list entry

void TWindowMenu::clear_flag_and_release() {
    WindowHeading *temp;
    menu_flags &= ~2;
    temp = heading;
    if (temp != NULL) {
        temp->set_state(HEADING_STATE_ACTIVE);
    }
}

s32 TQuestListOnline::get_selection_stage() {
    return selection_stage;
}

TQuestListOnline::TQuestListOnline(TObject *parent, TShopWindowBase *sequence, TObjPlayer *player)
    : TShopWindowBase(parent) {
    m_name = quest_list_online_class_name;
    list_window = NULL;
    description_window = NULL;
    info_window = NULL;
    confirm_window = NULL;
    this->sequence = sequence;
    selected_index = 0;
    cancelled_callback = NULL;
    callback2c = NULL;
    download_failed_callback = NULL;
    selection_stage = 0;
    this->player = player;
    memset(&selected_entry, 0, sizeof(selected_entry));
    set_state(QUEST_LIST_ONLINE_REQUEST_MENU);
    quest_list_online_instance = this;
}

TQuestListOnline::~TQuestListOnline() {
    if (list_window != NULL) {
        list_window->close();
        list_window = NULL;
    }
    if (description_window != NULL) {
        description_window->close();
        description_window = NULL;
    }
    if (info_window != NULL) {
        info_window->close();
        info_window = NULL;
    }
    if (confirm_window != NULL) {
        confirm_window->close();
        confirm_window = NULL;
    }
    quest_list_online_instance = 0;
}

void TQuestListOnline::update_state() {
    switch (this->state) {
    case QUEST_LIST_ONLINE_REQUEST_MENU:
        request_menu();
        break;
    case QUEST_LIST_ONLINE_BUILD_LIST:
        build_list_window();
        break;
    case QUEST_LIST_ONLINE_SHOW_INFO:
        show_info_window();
        break;
    case QUEST_LIST_ONLINE_SELECT:
        handle_list_selection();
        break;
    case QUEST_LIST_ONLINE_CONFIRM:
        handle_quest_confirm();
        break;
    case QUEST_LIST_ONLINE_BEGIN_DOWNLOAD:
        begin_buffer_request();
        break;
    case QUEST_LIST_ONLINE_REQUEST_DOWNLOAD:
        request_download_buffer();
        break;
    case QUEST_LIST_ONLINE_DECOMPRESS:
        decompress_quest_list_buffers();
        break;
    case QUEST_LIST_ONLINE_CANCELLED:
        finish_cancelled();
        break;
    case 10:
        invoke_callback_2c_and_queue_destruction();
        break;
    case QUEST_LIST_ONLINE_DOWNLOADED:
        finish_downloaded();
        break;
    case QUEST_LIST_ONLINE_DOWNLOAD_FAILED:
        finish_download_failed();
        break;
    case QUEST_LIST_ONLINE_WAIT:
        return;
    }
}

void TQuestListOnline::request_menu() {
    TLobby::protocol_instance->send_quest_menu_request();
    online_quest_bin_data = NULL;
    quest_bin_decompressed_size = 0;
    online_quest_dat_buffer = NULL;
    online_quest_list_decompressed_size = 0;
    set_state(QUEST_LIST_ONLINE_WAIT);
}

void TQuestListOnline::build_list_window() {
    s32 id;
    s32 off;
    s32 i;
    QuestListEntry *entry;
    if (sequence->is_message_ready()) {
        if (list_window == NULL) {
            id = player->get_entity_id();
            list_window = create_item_list_window(get_guild_text(GUILD_TEXT_TITLE), 64, id);
        } else {
            list_window->reset_list();
        }
        if (quest_list_online_quest_list_buffer != NULL && quest_list_online_quest_list_buffer->header.flags == 0) {
            set_state(QUEST_LIST_ONLINE_DOWNLOAD_FAILED);
            return;
        }
        if (quest_list_online_quest_list_buffer != NULL) {
            for (i = 0, off = 0; i < quest_list_online_quest_list_buffer->header.flags;
                 i++, off += sizeof(QuestListEntry)) {
                entry = (QuestListEntry *)((u8 *)&quest_list_online_quest_list_buffer->entries + off);
                switch (entry->tag.m_tag1) {
                case 0:
                    list_window->add_list_entry(44, entry->name, i);
                    break;
                case 1:
                    list_window->add_list_entry(23, entry->name, i);
                    break;
                case 2:
                    list_window->add_list_entry(49, entry->name, i);
                    break;
                default:
                    list_window->add_list_entry(23, entry->name, i);
                    break;
                }
            }
            list_window->calc_content_extent();
        }
        if (description_window == NULL) {
            WindowSize size = online_description_window_size;
            description_window = TWindowMessage::create(get_window_layout_position(45), size.dimensions, 1);
            description_window->append_line(quest_list_online_quest_list_buffer->entries[0].short_description,
                                            (int)0x80);
        } else {
            description_window->append_line(quest_list_online_quest_list_buffer->entries[0].short_description,
                                            (int)0x80);
        }
        selected_index = 0;
        set_state(QUEST_LIST_ONLINE_SELECT);
    }
}

void TQuestListOnline::show_info_window() {
    s32 entity_id;
    if (info_window == NULL) {
        WindowSize size = online_info_window_size;
        entity_id = player->get_entity_id();
        info_window = TWindowMessage::create(get_window_layout_position(46), size.dimensions, 1, entity_id);
        info_window->set_depth(37000.0f);
        if (TCameraCtrl::get_camera_id() >= 2) {
            info_window->set_position_xy(0.75f, 0.75f);
        }
    }
    if (quest_list_online_selected_quest_info != NULL) {
        info_window->append_line(quest_list_online_selected_quest_info->text, (int)0x80);
    }
    this->set_state(QUEST_LIST_ONLINE_SELECT);
}

void TQuestListOnline::handle_list_selection() {
    if (!sequence->is_message_ready()) {
        return;
    }
    if (list_window != NULL) {
        s32 sel = list_window->get_cursor_value();
        if (description_window != NULL && sel != selected_index) {
            description_window->append_line((quest_list_online_quest_list_buffer->entries[sel].short_description),
                                            (int)0x80);
        }
        if (info_window != NULL && sel != selected_index) {
            info_window->close();
            info_window = NULL;
        }
        selected_index = sel;
    }
    if (list_window != NULL && list_window->is_decided()) {
        if (selection_stage == 0) {
            s32 idx = list_window->get_cursor_value();
            __as__16TPlyGuildCardTagFRC16TPlyGuildCardTag(&selected_entry.tag,
                                                          &quest_list_online_quest_list_buffer->entries[idx].tag);
            switch (quest_list_online_quest_list_buffer->entries[idx].tag.m_tag0) {
            case 1:
                online_quest_list_state = EPISODE_1;
                break;
            case 2:
                online_quest_list_state = EPISODE_2;
                break;
            default:
                online_quest_list_state = EPISODE_1;
                break;
            }
            TLobby::protocol_instance->send_action(selected_entry, get_unlocked_tier(), "", "");
            if (description_window != NULL) {
                description_window->close();
                description_window = NULL;
            }
            list_window->close();
            list_window = NULL;
            set_state(QUEST_LIST_ONLINE_WAIT);
            selection_stage++;
            return;
        } else if (selection_stage == 1) {
            s32 idx = list_window->get_cursor_value();
            __as__16TPlyGuildCardTagFRC16TPlyGuildCardTag(&selected_entry.tag,
                                                          &quest_list_online_quest_list_buffer->entries[idx].tag);
            TLobby::protocol_instance->send_info(selected_entry.tag);
            set_state(QUEST_LIST_ONLINE_WAIT);
            selection_stage++;
            return;
        } else if (selection_stage == 2) {
            if (confirm_window == NULL) {
                s32 id = player->get_entity_id();
                confirm_window = create_yes_no_window(get_window_layout_position(43), id, NULL, NULL);
                confirm_window->set_position_xy(get_scale(), get_scale());
                if (sequence != NULL) {
                    sequence->display_guild_message(GUILD_TEXT_TAKE_OFFER, 1);
                }
                set_state(QUEST_LIST_ONLINE_CONFIRM);
            }
        }
    }
    if (list_window != NULL && list_window->is_cancelled()) {
        set_state(QUEST_LIST_ONLINE_CANCELLED);
    }
}

void TQuestListOnline::begin_buffer_request() {
    set_state(QUEST_LIST_ONLINE_REQUEST_DOWNLOAD);
}

void TQuestListOnline::request_download_buffer() {
    if (tmp_buf_is_free()) {
        quest_list_online_decompression_cursor = tmp_buf_use_req(online_tmp_buf_owner_name);
        set_state(QUEST_LIST_ONLINE_DECOMPRESS);
    }
}

#pragma push
#pragma optimization_level 2
#pragma dont_inline on

void TQuestListOnline::decompress_quest_list_buffers() {
    quest_bin_decompressed_size =
        prs_decompress_buffer(quest_list_online_bin_download_state.buffer, quest_list_online_decompression_cursor);
    online_quest_bin_data = quest_list_online_decompression_cursor;
    quest_list_online_decompression_cursor += quest_bin_decompressed_size;
    online_quest_list_decompressed_size =
        prs_decompress_buffer(quest_list_online_dat_download_state.buffer, quest_list_online_decompression_cursor);
    online_quest_dat_buffer = quest_list_online_decompression_cursor;
    set_state(QUEST_LIST_ONLINE_DOWNLOADED);
}

#pragma pop

void TQuestListOnline::handle_quest_confirm() {
    s32 v;
    s32 n;
    if (this->confirm_window != NULL && this->confirm_window->is_decided()) {
        v = this->confirm_window->get_selected_value();
        if (v == 0) {
            if (check_party_gathered() == PARTY_GATHERED) {
                if (this->sequence != NULL) {
                    sequence->display_guild_message(GUILD_TEXT_LOADING_ONLINE_QUEST, 1);
                }
                TLobby::protocol_instance->send_action(selected_entry, 0, "", "");
                this->confirm_window->queue_destruction();
                this->confirm_window = NULL;
                if (this->info_window != NULL) {
                    this->info_window->queue_destruction();
                    this->info_window = NULL;
                }
                if (this->description_window != NULL) {
                    this->description_window->queue_destruction();
                    this->description_window = NULL;
                }
                if (this->list_window != NULL) {
                    this->list_window->queue_destruction();
                    this->list_window = NULL;
                }
                set_state(QUEST_LIST_ONLINE_WAIT);
                return;
            }
            if (this->sequence != NULL) {
                sequence->display_guild_message(GUILD_TEXT_PARTY_NOT_READY, 1);
            }
            ((TWindowMenu *)(this->confirm_window))->clear_flag_and_release();
            return;
        }
        if (v == 1) {
            this->confirm_window->close();
            this->confirm_window = NULL;
            if (this->info_window != NULL) {
                this->info_window->close();
                this->info_window = NULL;
            }
            if (this->list_window != NULL) {
                this->list_window->clear_decided();
            }
            n = selection_stage;
            selection_stage = n - 1;
            close_windows();
            if (this->sequence != NULL) {
                sequence->display_guild_message(GUILD_TEXT_RECOMMENDATIONS, 1);
            }
            set_state(QUEST_LIST_ONLINE_BUILD_LIST);
            return;
        }
    }
    if (this->confirm_window != NULL && this->confirm_window->is_cancelled()) {
        this->confirm_window->close();
        this->confirm_window = NULL;
        if (this->info_window != NULL) {
            this->info_window->close();
            this->info_window = NULL;
        }
        if (this->list_window != NULL) {
            this->list_window->clear_decided();
        }
        n = selection_stage;
        selection_stage = n - 1;
        close_windows();
        if (this->sequence != NULL) {
            sequence->display_guild_message(GUILD_TEXT_RECOMMENDATIONS, 1);
        }
        set_state(QUEST_LIST_ONLINE_BUILD_LIST);
    }
}

void TQuestListOnline::finish_downloaded() {
    void (*callback)();

    callback = downloaded_callback;
    if (callback != NULL) {
        callback();
    }
    queue_destruction();
}

void TQuestListOnline::ensure_online_quests_loaded() {
    if (!tmp_buf_is_free()) {
        tmp_buf_release_if_owner(online_tmp_buf_owner_name);
    }
}

void TQuestListOnline::finish_cancelled() {
    void (*callback)();

    callback = cancelled_callback;
    if (callback != NULL) {
        callback();
    }
    queue_destruction();
}

void TQuestListOnline::finish_download_failed() {
    void (*callback)();

    callback = download_failed_callback;
    if (callback != NULL) {
        callback();
    }
    queue_destruction();
}

void TQuestListOnline::invoke_callback_2c_and_queue_destruction() {
    void (*callback)();

    callback = callback2c;
    if (callback != NULL) {
        callback();
    }
    queue_destruction();
}

s32 TQuestListOnline::init() {
    quest_list_online_decompression_cursor = NULL;
    if (tmp_buf_is_free()) {
        quest_list_online_decompression_cursor = tmp_buf_use_req(online_tmp_buf_owner_name);
        return 1;
    }
    return 0;
}

void TQuestListOnline::decompress_quest_buffer(const u8 *data, s32) {
    s32 decompressed_size;
    if (quest_list_online_decompression_cursor != NULL) {
        decompressed_size = prs_decompress_buffer(data, quest_list_online_decompression_cursor);
        quest_bin_decompressed_size = decompressed_size;
        online_quest_bin_data = quest_list_online_decompression_cursor;
        quest_list_online_decompression_cursor += decompressed_size;
    }
}

void decompress_online_quest_dat(const u8 *data, s32) {
    if (quest_list_online_decompression_cursor != NULL) {
        online_quest_list_decompressed_size = prs_decompress_buffer(data, quest_list_online_decompression_cursor);
        online_quest_dat_buffer = quest_list_online_decompression_cursor;
    }
}

void TQuestListOnline::close_windows() {
    if (confirm_window != NULL) {
        this->confirm_window->close();
        confirm_window = NULL;
    }
    if (info_window != NULL) {
        this->info_window->close();
        info_window = NULL;
    }
    if (description_window != NULL) {
        this->description_window->close();
        description_window = NULL;
    }
    if (list_window != NULL) {
        this->list_window->close();
        list_window = NULL;
    }
}

u8 TQuestListOnline::get_unlocked_tier() {
    if (is_challenge_mode()) {
        switch (online_quest_list_state) {
        case EPISODE_1:
            return (u8)party_min_cleared_stages(RECORD_SET_EP1);
        case EPISODE_2:
            return (u8)party_min_cleared_stages(RECORD_SET_EP2);
        default:
            return 0U;
        }
    } else {
        if (get_story_flag(STORY_FLAG_DARK_FALZ_FIRST_FORM_DEFEATED) != 0) {
            return 4U;
        }
        if (get_story_flag(STORY_FLAG_VOL_OPT_DEFEATED) != 0) {
            return 3U;
        }
        if (get_story_flag(STORY_FLAG_DE_ROL_LE_DEFEATED) != 0) {
            return 2U;
        }
        return (u8)(get_story_flag(STORY_FLAG_DRAGON_DEFEATED) != 0);
    }
}

int TQuestListOnline::get_selected_quest_id() {
    if (quest_list_online_instance != NULL && quest_list_online_instance->info_window != NULL) {
        return quest_list_online_selected_quest_info->header.flags;
    }
    return -1;
}

const char *TQuestListOnline::get_selected_entry() {
    TQuestListOnline *list = quest_list_online_instance;
    if (list != NULL) {
        TWindowMenuIconLine *window = list->list_window;
        if (window != NULL && quest_list_online_quest_list_buffer != NULL) {
            return quest_list_online_quest_list_buffer->entries[window->get_cursor_value()].name;
        }
    }
    return NULL;
}

quest_list_online_open_list_id TQuestListOnline::get_list_state() {
    if ((void *)quest_list_online_instance == NULL) {
        return QUEST_LIST_ONLINE_OPEN_NONE;
    }
    if (quest_list_online_instance->list_window == NULL) {
        return QUEST_LIST_ONLINE_OPEN_NONE;
    }
    switch (quest_list_online_instance->get_selection_stage()) {
    case 0:
        return QUEST_LIST_ONLINE_OPEN_CATEGORIES;
    case 1:
    case 2:
        switch (online_quest_list_state) {
        case EPISODE_1:
            return QUEST_LIST_ONLINE_OPEN_EPISODE_1;
        case EPISODE_2:
            return QUEST_LIST_ONLINE_OPEN_EPISODE_2;
        default:
            return QUEST_LIST_ONLINE_OPEN_EPISODE_1;
        }
    default:
        return QUEST_LIST_ONLINE_OPEN_NONE;
    }
}

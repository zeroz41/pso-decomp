#include "pso/system/TextGroup.h"
#include "pso/system/memory.h"
#include "pso/map/Episode.h"
#include "pso/system/save/CardFileInfo.h"
#include "pso/system/save/CardSaveFile.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include <stdio.h>
#include <string.h>
#include "types.h"
#include "pso/quest/TQuestListVM.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/city/TShopWindowBase.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/network/TLobby.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/window/TWindowShop.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/Language.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/object/base/TObjBase.h"
#include "pso/system/BmlResource.h"
#include "pso/quest/QuestOpcodeHandlers.h"
#include "pso/quest/QuestActiveFlag.h"
#include "pso/ui/frontend/CardFileAccess.h"
#include "pso/ui/CounterTextLookup.h"

extern const char quest_file_prefix[] = "PSO______0";
extern const char quest_file_99_name[] = "PSO______099";
extern const s32 quest_file_first_index = 4;
extern const s32 quest_file_index_limit = 95;

static const char download_list_title_jp[] = "\x83\x5F\x83\x45\x83\x93\x83\x8D\x81\x5B\x83\x68"; // ダウンロード
static const char download_list_title[] = "Down Load";
static const char tmp_buf_owner_name[] = "quest_vm_load";
const char *TQuestListVM_class_name = "TQuestListVM";
static const WindowSize description_window_size = { { 228.0f, 184.0f } };
static const WindowSize detail_window_size = { { 332.0f, 210.0f } };
static const char quest_file_name_format[] = "%s%02d";

u8 *decrypted_quest_buffer;
u32 decompression_capacity;
u8 *quest_data_output_cursor;
u32 quest_decrypt_result_size;
TQuestListVM *quest_list_vm_instance;

void seed_download_rng(s32 seed) {
    download_rng_seed_pair[1] = seed;
    download_rng_seed_pair[0] = seed;
}

void TWindowMenuIconLine::disable_cancel() {
    state_flags |= 8;
}

TQuestListVM::TQuestListVM(TObject *parent, TShopWindowBase *owner, TObjPlayer *player) : TShopWindowBase(parent) {
    m_name = TQuestListVM_class_name;
    entry_count = 0;
    resume_state = 0;
    list_window = NULL;
    description_window = NULL;
    detail_window = NULL;
    confirm_window = NULL;
    tmp_buffer = NULL;
    card_buffer = alloc(QUEST_CARD_BUFFER_SIZE);
    pad_2390 = 0;
    decrypted_quest_buffer = NULL;
    decompression_capacity = 0;
    quest_data_output_cursor = NULL;
    quest_decrypt_result_size = 0;
    scan_index = 4;
    scan_card_slot = 0;
    this->owner = owner;
    on_close = NULL;
    on_error = NULL;
    on_finish = NULL;
    set_state(0);
    quest_list_vm_instance = this;
    this->player = player;
    prev_card_mask = 0;
    card_mask = 0;
    update_load_status();
    scan_card_error = 0;
    scan_download_error = 0;
    deferred_state = 0;
}

TQuestListVM::~TQuestListVM() {
    if (detail_window != NULL) {
        detail_window->close();
        detail_window = NULL;
    }
    if (description_window != NULL) {
        description_window->close();
        description_window = NULL;
    }
    if (confirm_window != NULL) {
        confirm_window->close();
        confirm_window = NULL;
    }
    if (list_window != NULL) {
        list_window->close();
        list_window = NULL;
    }
    if (card_buffer != NULL) {
        safe_free(card_buffer);
        card_buffer = NULL;
    }
    quest_list_vm_instance = NULL;
    tmp_buf_release_if_owner(tmp_buf_owner_name);
}

void TQuestListVM::update_state() {
    if (update_load_status() != 0) {
        display_message(get_message_text(68), 1);
        set_state(18);
    }
    switch (state) {
    case 0:
        init();
        return;
    case 1:
        load_quest_vm();
        return;
    case 2:
        scan_memcard_quest_files();
        return;
    case 3:
        load_selected_player_slot();
        return;
    case 4:
        process_download_entry();
        return;
    case 5:
        build_download_list();
        return;
    case 6:
        update_lobby_selection();
        return;
    case 7:
        quest_vm_load();
        return;
    case 8:
        load_selected_bin();
        return;
    case 9:
        poll_quest_download();
        return;
    case 15:
        open_confirm_window();
        return;
    case 10:
        handle_confirm_window();
        return;
    case 11:
        load_selected_slot();
        return;
    case 12:
        load_downloaded_quest();
        return;
    case 13:
        update_close();
        return;
    case 14:
        idle();
        return;
    case 16:
        close();
        return;
    case 18:
        close_and_destroy();
        return;
    case 17:
        invoke_callback_and_queue_destruction();
        return;
    case 20:
        wait_for_message();
    default:
        return;
    }
}

void TQuestListVM::init() {
    memset(entries, 0, sizeof(entries));
    scan_index = 4;
    entry_count = 0;
    scan_card_slot = 0;
    described_entry = 0;
    scan_card_error = 0;
    scan_download_error = 0;
    set_state(1);
}

void TQuestListVM::load_quest_vm() {
    if (tmp_buf_is_free()) {
        tmp_buffer = tmp_buf_use_req(tmp_buf_owner_name);
        decrypted_quest_buffer = tmp_buffer;
        decompression_capacity = 0x40000;
        set_state(2);
        display_message(get_message_text(63), 1);
    }
}

void TQuestListVM::scan_memcard_quest_files() {
    char file_name[13];
    s32 has_dat;
    while (scan_index < quest_file_index_limit) {
        memset(file_name, 0, sizeof(file_name));
        sprintf(file_name, quest_file_name_format, quest_file_prefix, scan_index + 1);
        switch (TAdPlayerLoadGC::find_card_file(scan_card_slot, file_name)) {
        case MEMCARD_RESULT_OK:
            has_dat = 1;
            break;
        case MEMCARD_RESULT_FILE_CORRUPT:
            has_dat = 0;
            scan_card_error = 1;
            break;
        case MEMCARD_RESULT_NO_CARD:
        case MEMCARD_RESULT_CORRUPT:
        case MEMCARD_RESULT_NO_FILE:
        case MEMCARD_RESULT_BUSY:
        default:
            has_dat = 0;
            break;
        }
        memset(file_name, 0, sizeof(file_name));
        sprintf(file_name, quest_file_name_format, quest_file_prefix, scan_index);
        switch (TAdPlayerLoadGC::find_card_file(scan_card_slot, file_name)) {
        case MEMCARD_RESULT_OK:
            if (has_dat == 0) {
                scan_card_error = 1;
                break;
            }
            strcpy(entries[entry_count].file_name, file_name);
            entries[entry_count].file_index = scan_index;
            entries[entry_count].card_slot = scan_card_slot;
            set_state(3);
            return;
        case MEMCARD_RESULT_FILE_CORRUPT:
            scan_card_error = 1;
            break;
        case MEMCARD_RESULT_NO_FILE:
            if (has_dat != 0) {
                scan_card_error = 1;
            }
            break;
        case MEMCARD_RESULT_NO_CARD:
        case MEMCARD_RESULT_CORRUPT:
        case MEMCARD_RESULT_BUSY:
        default:
            break;
        }
        scan_index += 2;
    }
    if (scan_card_slot < 7) {
        scan_card_slot++;
        scan_index = 0;
        return;
    }
    if (entry_count != 0) {
        if (scan_download_error != 0) {
            display_guild_message(27, 1);
            set_state_after_message(5);
            return;
        }
        if (scan_card_error != 0) {
            display_message(get_message_text(102), 1);
            set_state_after_message(5);
            return;
        }
        display_guild_message(25, 1);
        set_state(5);
        return;
    }
    if (scan_download_error != 0) {
        display_guild_message(27, 1);
        set_state(18);
        return;
    }
    if (scan_card_error != 0) {
        display_message(get_message_text(102), 1);
        set_state(18);
        return;
    }
    display_message(get_message_text(68), 1);
    set_state(18);
}

void TQuestListVM::load_selected_player_slot() {
    if (card_buffer != NULL) {
        if (poll_memcard_result(entries[entry_count].card_slot) == 0) {
            if (read_card_file(entries[entry_count].card_slot, entries[entry_count].file_name, card_buffer) == 0) {
                set_state(4);
                return;
            }
            scan_index += 2;
            set_state(2);
        }
    } else {
        set_state(18);
    }
}

void TQuestListVM::process_download_entry() {
    CardSaveDescriptor file;
    QuestBinHeader *header;

    if (poll_memcard_result(entries[entry_count].card_slot) == 0) {
        switch (verify_card_save_header(&file, card_buffer)) {
        case MEMCARD_RESULT_OK:
            seed_download_rng(get_download_seed());
            TQuestVmDownLoadServer::unshuffle_and_decrypt(file.data, file.size);
            if (TQuestVmDownLoadServer::verify_checksum(file.data, file.size) == 0) {
                scan_download_error = 1;
                scan_index += 2;
                set_state(2);
            } else if (decrypt_quest_data(file.data + 8, file.size - 8, decrypted_quest_buffer,
                                          decompression_capacity) != 0) {
                header = (QuestBinHeader *)decrypted_quest_buffer;
                if (is_downloadable_new_entry(header)) {
                    memcpy(entries[entry_count].title, header->name, sizeof(entries[entry_count].title));
                    memcpy(entries[entry_count].description, header->short_description,
                           sizeof(entries[entry_count].description));
                    entries[entry_count].episode = header->episode;
                    entry_count++;
                }
                scan_index += 2;
                set_state(2);
            } else {
                scan_download_error = 1;
                scan_index += 2;
                set_state(2);
            }
            break;
        case MEMCARD_RESULT_INCOMPATIBLE:
            scan_download_error = 1;
            scan_index += 2;
            set_state(2);
            break;
        case MEMCARD_RESULT_BAD_HEADER_CRC:
            scan_download_error = 1;
            scan_index += 2;
            set_state(2);
            break;
        }
    }
}

s32 TQuestListVM::is_downloadable_new_entry(QuestBinHeader *header) {
    s32 i;
    if (header->language == -1 || header->quest_number == -1) {
        return 0;
    }
    if (header->language != current_language) {
        return 0;
    }
    if (header->unk_11 != 0 && header->unk_11 != 2) {
        return 0;
    }
    for (i = 0; i < entry_count; i++) {
        if (strcmp(entries[i].title, header->name) == 0) {
            return 0;
        }
    }
    return 1;
}

void TQuestListVM::build_download_list() {
    s32 i;
    if (is_message_ready()) {
        if (list_window != NULL) {
            list_window->reset_list();
        } else {
            switch (current_language) {
            case LANGUAGE_JAPANESE:
                list_window = create_item_list_window(download_list_title_jp, 64, player->get_entity_id());
                break;
            case LANGUAGE_ENGLISH:
            case LANGUAGE_GERMAN:
            case LANGUAGE_FRENCH:
            case LANGUAGE_SPANISH:
            default:
                list_window = create_item_list_window(download_list_title, 64, player->get_entity_id());
                break;
            }
        }
        if (list_window != NULL) {
            for (i = 0; i < entry_count; i++) {
                switch (entries[i].episode) {
                case 0:
                    list_window->add_list_entry(23, entries[i].title, i);
                    break;
                case 1:
                    list_window->add_list_entry(49, entries[i].title, i);
                    break;
                default:
                    list_window->add_list_entry(23, entries[i].title, i);
                    break;
                }
            }
            list_window->calc_content_extent();
            set_state(6);
        }
        if (description_window == NULL) {
            WindowSize size = description_window_size;
            description_window = TWindowMessage::create(get_window_layout_position(45), size.dimensions, 1);
            description_window->append_line(entries[0].description, 0x80);
            described_entry = 0;
        }
    }
}

void TQuestListVM::update_lobby_selection() {
    s32 index;

    if (list_window != NULL && list_window->is_cancelled()) {
        set_state(16);
        return;
    }
    if (list_window != NULL && list_window->is_decided()) {
        resume_state = 10;
        set_state(8);
        return;
    }
    if (list_window != NULL && description_window != NULL) {
        index = list_window->get_cursor_value();
        if (index != described_entry) {
            description_window->append_line(entries[index].description, 0x80);
            described_entry = index;
            if (detail_window != NULL) {
                detail_window->close();
                detail_window = NULL;
            }
        }
    }
}

void TQuestListVM::quest_vm_load() {
    if (tmp_buf_is_free()) {
        tmp_buffer = tmp_buf_use_req(tmp_buf_owner_name);
        set_state(resume_state);
    }
}

void TQuestListVM::load_selected_bin() {
    s32 index;
    if (list_window != NULL && card_buffer != NULL) {
        index = list_window->get_cursor_value();
        if (poll_memcard_result(entries[index].card_slot) == 0) {
            if (read_card_file(entries[index].card_slot, entries[index].file_name, card_buffer) == 0) {
                set_state(9);
                return;
            }
            display_guild_message(25, 1);
            close_windows();
            set_state(5);
        }
    }
}

void TQuestListVM::poll_quest_download() {
    CardSaveDescriptor file;
    u32 size;
    if (list_window != NULL) {
        if (poll_memcard_result(entries[list_window->get_cursor_value()].card_slot) == 0) {
            switch (verify_card_save_header(&file, card_buffer)) {
            case MEMCARD_RESULT_OK:
                seed_download_rng(get_download_seed());
                TQuestVmDownLoadServer::unshuffle_and_decrypt(file.data, file.size);
                if (TQuestVmDownLoadServer::verify_checksum(file.data, file.size) == 0) {
                    scan_index += 2;
                    display_guild_message(26, 1);
                    set_state_after_message(5);
                    close_windows();
                } else {
                    size = decrypt_quest_data(file.data + 8, file.size - 8, decrypted_quest_buffer,
                                              decompression_capacity);
                    if (size != 0) {
                        quest_data_output_cursor = decrypted_quest_buffer + size;
                        quest_decrypt_result_size = decompression_capacity - size;
                        set_state(15);
                    } else {
                        display_guild_message(26, 1);
                        set_state_after_message(5);
                        close_windows();
                    }
                }
                break;
            case -0xDF:
                display_guild_message(26, 1);
                close_windows();
                set_state(5);
                break;
            case -0xE0:
                display_guild_message(26, 1);
                close_windows();
                set_state(5);
                break;
            }
        }
    }
}

void TQuestListVM::open_confirm_window() {
    if (detail_window == NULL) {
        WindowSize size = detail_window_size;
        detail_window =
            TWindowMessage::create(get_window_layout_position(46), size.dimensions, 1, player->get_entity_id());
        detail_window->append_line(((QuestBinHeader *)decrypted_quest_buffer)->long_description, 1);
        detail_window->set_depth(-13000.0f);
        if (TCameraCtrl::get_camera_id() >= 2) {
            detail_window->set_position_xy(0.75f, 0.75f);
        }
    }
    if (detail_window != NULL) {
        if (resume_state != 10) {
            set_state(resume_state);
            return;
        }
        confirm_window = create_yes_no_window(get_window_layout_position(43), player->get_entity_id(), NULL, NULL);
        confirm_window->set_position_xy(get_scale(), get_scale());
        display_guild_message(5, 1);
        set_state(resume_state);
    }
}

void TQuestListVM::handle_confirm_window() {
    if (confirm_window != NULL) {
        if (confirm_window->is_decided()) {
            switch (confirm_window->get_selected_value()) {
            case 0:
                confirm_window->close();
                confirm_window = NULL;
                set_state(11);
                return;
            case 1:
                confirm_window->close();
                confirm_window = NULL;
                if (detail_window != NULL) {
                    detail_window->close();
                    detail_window = NULL;
                }
                if (list_window != NULL) {
                    list_window->clear_decided();
                }
                decrypted_quest_buffer = tmp_buffer;
                decompression_capacity = 0x40000;
                display_guild_message(25, 1);
                close_windows();
                set_state(5);
                return;
            }
        }
        if (confirm_window->is_cancelled()) {
            confirm_window->close();
            confirm_window = NULL;
            if (detail_window != NULL) {
                detail_window->close();
                detail_window = NULL;
            }
            if (list_window != NULL) {
                list_window->clear_decided();
            }
            decrypted_quest_buffer = tmp_buffer;
            decompression_capacity = 0x40000;
            display_guild_message(25, 1);
            close_windows();
            set_state(5);
        }
    }
}

void TQuestListVM::load_selected_slot() {
    char file_name[13];
    s32 index;
    memset(file_name, 0, sizeof(file_name));
    if (list_window != NULL && card_buffer != NULL) {
        index = list_window->get_cursor_value();
        if (poll_memcard_result(entries[index].card_slot) == 0) {
            sprintf(file_name, quest_file_name_format, quest_file_prefix, entries[index].file_index + 1);
            if (read_card_file(entries[index].card_slot, file_name, card_buffer) == 0) {
                set_state(12);
                return;
            }
            display_guild_message(25, 1);
            close_windows();
            set_state(5);
        }
    }
}

void TQuestListVM::load_downloaded_quest() {
    CardSaveDescriptor file;
    u32 size;
    if (list_window != NULL) {
        if (poll_memcard_result(entries[list_window->get_cursor_value()].card_slot) == 0) {
            switch (verify_card_save_header(&file, card_buffer)) {
            case MEMCARD_RESULT_OK:
                seed_download_rng(get_download_seed());
                TQuestVmDownLoadServer::unshuffle_and_decrypt(file.data, file.size);
                if (TQuestVmDownLoadServer::verify_checksum(file.data, file.size) == 0) {
                    scan_index += 2;
                    display_guild_message(26, 1);
                    set_state_after_message(5);
                    close_windows();
                } else {
                    size = decrypt_quest_data(file.data + 8, file.size - 8, quest_data_output_cursor,
                                              quest_decrypt_result_size);
                    if (size != 0) {
                        quest_decrypt_result_size = size;
                        set_state(13);
                    } else {
                        display_guild_message(26, 1);
                        set_state_after_message(5);
                        close_windows();
                    }
                }
                break;
            case -0xDF:
                display_guild_message(26, 1);
                close_windows();
                set_state(5);
                break;
            case -0xE0:
                display_guild_message(26, 1);
                close_windows();
                set_state(5);
                break;
            }
        }
    }
}

void TQuestListVM::update_close() {
    if (list_window != NULL && list_window->is_cancelled()) {
        if (detail_window != NULL) {
            detail_window->close();
            detail_window = NULL;
        }
        if (list_window != NULL) {
            list_window->clear_decided();
            list_window->disable_cancel();
        }
        display_guild_message(25, 1);
        close_windows();
        set_state(5);
        return;
    }
    if (list_window != NULL && list_window->is_decided()) {
        set_state(17);
    }
}

void TQuestListVM::idle() {}

void TQuestListVM::close() {
    void (*callback)() = on_close;
    if (callback != NULL) {
        callback();
    }
    if (!tmp_buf_is_free()) {
        tmp_buf_release(tmp_buf_owner_name);
    }
    TQuestListVM::reset();
    queue_destruction();
}

void TQuestListVM::close_and_destroy() {
    void (*callback)() = on_error;
    if (callback != NULL) {
        callback();
    }
    if (!tmp_buf_is_free()) {
        tmp_buf_release(tmp_buf_owner_name);
    }
    queue_destruction();
}

void TQuestListVM::invoke_callback_and_queue_destruction() {
    void (*callback)() = on_finish;
    if (callback != NULL) {
        callback();
    }
    queue_destruction();
}

void TQuestListVM::wait_for_message() {
    if (is_message_ready()) {
        display_guild_message(25, 1);
        set_state(deferred_state);
    }
}

void TQuestListVM::load_vm() {
    if (!tmp_buf_is_free()) {
        tmp_buf_release(tmp_buf_owner_name);
    }
    evt2_random_enemies_mode = 0;
}

void TQuestListVM::set_enemy_mode_3(TObject *) {
    set_enemy_mode_flag();
    evt2_random_enemies_mode = 3;
    set_keyboard_input_flag();
}

void TQuestListVM::close_windows() {
    if (confirm_window != NULL) {
        confirm_window->close();
        confirm_window = NULL;
    }
    if (detail_window != NULL) {
        detail_window->close();
        detail_window = NULL;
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

s32 TQuestListVM::update_load_status() {
    s32 slot = 0;
    card_mask = 0;
    do {
        if (TAdPlayerLoadGC::probe_card_slot(slot) != 0) {
            card_mask = card_mask | (1 << slot);
        }
        slot += 1;
    } while (slot < 2);
    if (card_mask != prev_card_mask) {
        prev_card_mask = card_mask;
        return 1;
    }
    return 0;
}

void TQuestListVM::display_shop_message(s32 id, s32 flags) {
    if (owner != NULL) {
        owner->display_shop_message(id, flags);
    }
}

void TQuestListVM::display_message(const char *text, s32 flags) {
    if (owner != NULL) {
        owner->display_message(text, flags);
    }
}

void TQuestListVM::display_guild_message(s32 index, s32 flags) {
    if (owner != NULL) {
        owner->display_guild_message(index, flags);
    }
}

int TQuestListVM::is_message_ready() {
    if (owner != NULL) {
        if (!owner->is_message_ready()) {
            return 0;
        }
        return is_decide_pressed() ? 1 : 0;
    }
    return 1;
}

u32 TQuestListVM::get_download_seed() {
    u32 seed = TQuestVmDownLoadServer::get_serial_access();
    if (seed == 0) {
        seed = TQuestVmDownLoadServer::poll_serial_access();
    }
    return seed;
}

void TQuestListVM::set_state_after_message(s32 state) {
    set_state(20);
    deferred_state = state;
}

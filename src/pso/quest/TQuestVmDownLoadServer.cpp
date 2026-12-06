#include "pso/system/memory.h"
#include "pso/system/save/CardSaveFile.h"
#include "pso/system/save/CardFileInfo.h"
#define TOBJECT_OUT_OF_LINE_HELPERS
#include <stdio.h>
#include <string.h>
#include "pso/system/TMCFormatSequence.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/window/TWindowMessagePage.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/system/SubtractiveRng.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/network/protocol/packet_classes.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/quest/TQuestListVM.h"
#include "pso/system/task/TObject.h"

#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"
#include "pso/ui/frontend/CardFileAccess.h"
#include "pso/system/TextGroup.h"

// .rodata: window_size {444,84} (the layout position is the other argument), "TQuestVmDownLoadServer",
// window_size, "TMCFormatSequence", window_size, "%s%02d". The positions interleave with the class names,
// so they are function statics (emitted while parsing, like the class-name strings) rather than aggregate
// literals (emitted with the code, after them). The short strings "." "" "dat" "bin" "pvr" "gba" go to .sdata2.
#pragma dont_reuse_strings off

char quest_card_file_name[12] = "\xB8\xB4\xBD\xC4\xCC\xA7\xB2\xD9";
void reset_state_on_format_done(TMCFormatSequence *);
// This TU's .sbss (address order).
s32 quest_dat_download_complete;
s32 quest_bin_download_complete;
s32 quest_pvr_download_complete;
s32 quest_gba_download_complete;
char quest_download_kind; // the A6 download_kind: which files receive_file_chunk waits for
TWindowMessage *quest_download_window;
s32 quest_download_in_progress;
s32 quest_total_download_bytes;
s32 quest_received_file_bytes;
TQuestVmDownLoadServer *quest_vm_download_server_instance;

#include "pso/render/TDLGraph.h"
#include "pso/network/TLobby.h"
#include "pso/system/scene/TScene.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/object/TObjLuker.h"
#include "pso/ui/frontend/TAdMcSelectGC.h"
#include "pso/ui/frontend/TAdWarningBaseGC.h"
#include "pso/ui/window/TMessageWindowController.h"
#include <ginja/MemoryMove.h>
#include "pso/ui/window/TWindowMessagePage.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"

QuestDownloadRecord quest_download_file_state;
QuestDownloadRecord quest_download_file_slot;
QuestDownloadRecord quest_download_file_info;
QuestDownloadRecord quest_download_file_header;
SubtractiveRng quest_download_cipher_state;
__declspec(section ".data") u32 download_rng_seed_pair[2];
s32 calc_download_crc32(void *data, s32 size);

void TQuestVmDownLoadServer::reset_download_state() {
    quest_dat_download_complete = 0;
    quest_bin_download_complete = 0;
    quest_pvr_download_complete = 0;
    quest_gba_download_complete = 0;
    memset(&quest_download_file_state, 0, sizeof(quest_download_file_state));
    memset(&quest_download_file_slot, 0, sizeof(quest_download_file_slot));
    memset(&quest_download_file_info, 0, sizeof(quest_download_file_info));
    memset(&quest_download_file_header, 0, sizeof(quest_download_file_header));
    quest_download_in_progress = 0;
    quest_total_download_bytes = 0;
    quest_received_file_bytes = 0;
}

void TQuestVmDownLoadServer::free_download_buffers() {
    QuestDownloadRecord *s0;
    QuestDownloadRecord *s1;
    QuestDownloadRecord *s2;
    QuestDownloadRecord *s3;

    if (quest_download_window != NULL) {
        quest_download_window->close();
        quest_download_window = NULL;
    }
    s0 = &quest_download_file_state;
    if (s0->data != 0) {
        safe_free(s0->data);
        s0->data = 0;
    }
    s1 = &quest_download_file_slot;
    if (s1->data != 0) {
        safe_free(s1->data);
        s1->data = 0;
    }
    s2 = &quest_download_file_info;
    if (s2->data != 0) {
        safe_free(s2->data);
        s2->data = 0;
    }
    s3 = &quest_download_file_header;
    if (s3->data != 0) {
        safe_free(s3->data);
        s3->data = 0;
    }
    quest_download_in_progress = 0;
    quest_total_download_bytes = 0;
    quest_received_file_bytes = 0;
    TQuestVmDownLoadServer::reset_download();
}

void TQuestVmDownLoadServer::free_buffers() {
    QuestDownloadRecord *s;

    if (quest_download_window != NULL) {
        quest_download_window->close();
        quest_download_window = NULL;
    }
    s = &quest_download_file_state;
    if (s->data != 0) {
        safe_free(s->data);
        s->data = 0;
    }
    s = &quest_download_file_slot;
    if (s->data != 0) {
        safe_free(s->data);
        s->data = 0;
    }
    s = &quest_download_file_info;
    if (s->data != 0) {
        safe_free(s->data);
        s->data = 0;
    }
    s = &quest_download_file_header;
    if (s->data != 0) {
        safe_free(s->data);
        s->data = 0;
    }
    quest_dat_download_complete = 0;
    quest_bin_download_complete = 0;
    quest_pvr_download_complete = 0;
    quest_gba_download_complete = 0;
    memset(&quest_download_file_state, 0, sizeof(quest_download_file_state));
    memset(&quest_download_file_slot, 0, sizeof(quest_download_file_slot));
    memset(&quest_download_file_info, 0, sizeof(quest_download_file_info));
    memset(&quest_download_file_header, 0, sizeof(quest_download_file_header));
    quest_download_in_progress = 0;
    quest_total_download_bytes = 0;
    quest_received_file_bytes = 0;
    TQuestVmDownLoadServer::reset_download();
}

void TQuestVmDownLoadServer::begin_file_download(TRecvDownloadHead &download_head) {
    TRecvDownloadHead *head = &download_head;
    char buf[16];
    char *ext;
    QuestDownloadRecord *s;

    if (quest_download_window == NULL) {
        static const NJS_POINT2 window_size = { 444.0f, 84.0f };
        NJS_POINT2 pos = window_size;
        quest_download_window = (TWindowMessage *)TWindowMessagePage::set_text(get_window_layout_position(47), &pos, 1);
        quest_download_window->append_line(get_message_text(TEXT_GAME_MESSAGES_PLEASE_WAIT), 0x81);
        quest_download_window->complete_reveal();
        quest_total_download_bytes = 0;
        quest_received_file_bytes = 0;
    }
    if (head != NULL) {
        memset(buf, 0, sizeof(buf));
        strncpy(buf, head->filename, sizeof(buf));
        strtok(buf, ".");
        ext = strtok(NULL, "");
        quest_download_kind = head->download_kind;
        if (strncmp(ext, "dat", 4) == 0) {
            strncpy(quest_download_file_state.name, head->filename, sizeof(quest_download_file_state.name));
            // 34 bytes: the copy also takes the 2 bytes after the 32-byte path.
            strncpy(quest_download_file_state.title, head->path, 34);
            s = &quest_download_file_state;
            s->size = (s32)head->file_size + 8;
            s->data = (u8 *)alloc(s->size);
            memset(s->data, 0, s->size);
            quest_dat_download_complete = 0;
            quest_total_download_bytes += (s32)head->file_size;
        } else if (strncmp(ext, "bin", 4) == 0) {
            strncpy(quest_download_file_slot.name, head->filename, sizeof(quest_download_file_slot.name));
            // 34 bytes: the copy also takes the 2 bytes after the 32-byte path.
            strncpy(quest_download_file_slot.title, head->path, 34);
            s = &quest_download_file_slot;
            s->size = (s32)head->file_size + 8;
            s->data = (u8 *)alloc(s->size);
            memset(s->data, 0, s->size);
            quest_bin_download_complete = 0;
            quest_total_download_bytes += (s32)head->file_size;
            if (head->download_kind == QUEST_DOWNLOAD_KIND_QUEST) {
                TDLGraph::update_graph(quest_received_file_bytes, quest_total_download_bytes);
            }
        } else if (strncmp(ext, "pvr", 4) == 0) {
            strncpy(quest_download_file_info.name, head->filename, sizeof(quest_download_file_info.name));
            // 34 bytes: the copy also takes the 2 bytes after the 32-byte path.
            strncpy(quest_download_file_info.title, head->path, 34);
            quest_download_file_info.size = (s32)head->file_size;
            quest_download_file_info.data = (u8 *)alloc(quest_download_file_info.size);
            memset(quest_download_file_info.data, 0, (s32)head->file_size);
            quest_pvr_download_complete = 0;
            quest_total_download_bytes += (s32)head->file_size;
            if (head->download_kind == QUEST_DOWNLOAD_KIND_QUEST_WITH_IMAGE) {
                TDLGraph::update_graph(quest_received_file_bytes, quest_total_download_bytes);
            }
        } else if (strncmp(ext, "gba", 4) == 0) {
            strncpy(quest_download_file_header.name, head->filename, sizeof(quest_download_file_header.name));
            // 34 bytes: the copy also takes the 2 bytes after the 32-byte path.
            strncpy(quest_download_file_header.title, head->path, 34);
            quest_download_file_header.size = (s32)head->file_size;
            quest_download_file_header.data = (u8 *)alloc(quest_download_file_header.size);
            quest_gba_download_complete = 0;
            quest_total_download_bytes += (s32)head->file_size;
            TDLGraph::update_graph(quest_received_file_bytes, quest_total_download_bytes);
        }
    }
}

void TQuestVmDownLoadServer::receive_file_chunk(TRecvDownload &download) {
    TRecvDownload *chunk = &download;
    u8 *dst;
    s32 *flag;
    s32 v;

    if (chunk != NULL) {
        if (strncmp(quest_download_file_state.name, chunk->filename, sizeof(quest_download_file_state.name)) == 0) {
            flag = &quest_dat_download_complete;
            dst = quest_download_file_state.data + 8;
        } else if (strncmp(quest_download_file_slot.name, chunk->filename, sizeof(quest_download_file_slot.name)) ==
                   0) {
            flag = &quest_bin_download_complete;
            dst = quest_download_file_slot.data + 8;
        } else if (strncmp(quest_download_file_info.name, chunk->filename, sizeof(quest_download_file_info.name)) ==
                   0) {
            flag = &quest_pvr_download_complete;
            dst = quest_download_file_info.data;
        } else if (strncmp(quest_download_file_header.name, chunk->filename, sizeof(quest_download_file_header.name)) ==
                   0) {
            flag = &quest_gba_download_complete;
            dst = quest_download_file_header.data;
        } else {
            return;
        }
        memcpy(dst + (chunk->header.flags << 10), chunk->data, chunk->data_size);
        quest_received_file_bytes += chunk->data_size;
        TDLGraph::update_graph(quest_received_file_bytes, quest_total_download_bytes);
        if (chunk->data_size < 1024) {
            *flag = 1;
        }
    }
    switch (quest_download_kind) {
    case QUEST_DOWNLOAD_KIND_QUEST:
        if (quest_dat_download_complete != 0 && quest_bin_download_complete != 0) {
            if (quest_download_window != NULL) {
                quest_download_window->close();
                quest_download_window = NULL;
            }
            v = TQuestVmDownLoadServer::get_serial_access();
            if (v == 0) {
                v = TQuestVmDownLoadServer::poll_serial_access();
            }
            download_rng_seed_pair[1] = v;
            download_rng_seed_pair[0] = v;
            TQuestVmDownLoadServer::encrypt_download_data(quest_download_file_state.words(),
                                                          quest_download_file_state.size);
            TQuestVmDownLoadServer::encrypt_download_data(quest_download_file_slot.words(),
                                                          quest_download_file_slot.size);
            TQuestVmDownLoadServer::create();
        }
        break;
    case QUEST_DOWNLOAD_KIND_QUEST_WITH_IMAGE:
        if (quest_dat_download_complete != 0 && quest_bin_download_complete != 0 && quest_pvr_download_complete != 0) {
            if (quest_download_window != NULL) {
                quest_download_window->close();
                quest_download_window = NULL;
            }
            v = TQuestVmDownLoadServer::get_serial_access();
            if (v == 0) {
                v = TQuestVmDownLoadServer::poll_serial_access();
            }
            download_rng_seed_pair[1] = v;
            download_rng_seed_pair[0] = v;
            TQuestVmDownLoadServer::encrypt_download_data(quest_download_file_state.words(),
                                                          quest_download_file_state.size);
            TQuestVmDownLoadServer::encrypt_download_data(quest_download_file_slot.words(),
                                                          quest_download_file_slot.size);
            TQuestVmDownLoadServer::create();
        }
        break;
    case QUEST_DOWNLOAD_KIND_GBA_PROGRAM:
        if (quest_gba_download_complete != 0) {
            if (quest_download_window != NULL) {
                quest_download_window->close();
                quest_download_window = NULL;
            }
            TAdWarningBaseGC::create();
        }
        break;
    }
}

void TQuestVmDownLoadServer::encrypt_download_data(u32 *data, s32 size) {
    u32 *body;
    void *src;
    void *dst;
    body = data + 1;
    data[0] = quest_download_cipher_state.next();
    *body = 0;
    *body = calc_download_crc32(data, size);
    quest_download_cipher_state.set_seed(data[0]);
    quest_download_cipher_state.xor_buffer(body, (s32)((size - 4) & ~3));
    quest_download_cipher_state.set_seed(download_rng_seed_pair[0]);
    quest_download_cipher_state.apply_rng_cipher(data, size & ~3);
    src = alloc(size);
    dst = alloc(size);
    move_data(src, data, size);
    quest_download_cipher_state.set_seed(download_rng_seed_pair[1]);
    quest_download_cipher_state.make_shuffle();
    quest_download_cipher_state.permute_save_blocks((const u8 *)src, (u8 *)dst, (u32)size);
    move_data(data, dst, size);
    safe_free(dst);
    safe_free(src);
}

void TQuestVmDownLoadServer::unshuffle_and_decrypt(u8 *data, s32 size) {
    void *src;
    void *dst;
    u32 *words;
    src = alloc(size);
    dst = alloc(size);
    move_data((src), data, size);
    quest_download_cipher_state.set_seed(download_rng_seed_pair[1]);
    quest_download_cipher_state.make_shuffle();
    quest_download_cipher_state.unshuffle((const u8 *)src, (u8 *)dst, (u32)size);
    move_data(data, dst, size);
    safe_free(dst);
    safe_free(src);
    words = (u32 *)data;
    quest_download_cipher_state.set_seed(download_rng_seed_pair[0]);
    quest_download_cipher_state.apply_rng_cipher(words, size & ~3);
    quest_download_cipher_state.set_seed(words[0]);
    quest_download_cipher_state.xor_buffer(words + 1, (s32)((size - 4) & ~3));
}

s32 calc_download_crc32(void *data, s32 size) {
    u32 crc = -1;
    u32 i;
    for (i = 0; i < (u32)size; i++) {
        s32 j;
        crc ^= ((u8 *)data)[i];
        for (j = 0; j < 8; j++) {
            u32 bit0 = crc & 1;
            crc >>= 1;
            if (bit0 != 0) {
                crc ^= 0xEDB88320;
            }
        }
    }
    return crc ^ 0xFFFFFFFF;
}

s32 TQuestVmDownLoadServer::verify_checksum(const u8 *data, s32 size) {
    s32 crc;
    u32 *copy;
    s32 stored;
    copy = (u32 *)alloc(size);
    if (copy == 0) {
        return 0;
    }
    move_data(copy, data, size);
    // The word at +4 is the stored checksum: it must be zero while the CRC runs.
    stored = copy[1];
    copy[1] = 0;
    crc = calc_download_crc32(copy, size);
    safe_free(copy);
    return (u32)__cntlzw((u32)(crc - stored)) >> 5;
}

QuestDownloadRecord *get_quest_download_file_header(void) {
    return &quest_download_file_header;
}

const char *quest_download_server_class_name = "TQuestVmDownLoadServer";

TQuestVmDownLoadServer::TQuestVmDownLoadServer(TObject *parent) : TObject(parent) {
    m_name = quest_download_server_class_name;
    state = QUEST_DOWNLOAD_STATE_TALLY_FILE_BLOCKS;
    pad_22c = 0;
    total_blocks = 0;
    card_mask = 0;
    prev_card_mask = 0;
    memcard_slot = -1;
    save_image = NULL;
    memset(slot_file_name, 0, sizeof(slot_file_name));
    memset(state_file_name, 0, sizeof(state_file_name));
    icon_menu = NULL;
    status_window = NULL;
    message_window = 0;
    mc_select = NULL;
    quest_vm_download_server_instance = this;
    file_count = 2;
    quest_download_in_progress = 0;
}

TQuestVmDownLoadServer::~TQuestVmDownLoadServer() {
    if (save_image != NULL) {
        safe_free(save_image);
        save_image = NULL;
    }
    if (mc_select != NULL) {
        mc_select->queue_destruction();
        mc_select = NULL;
    }
    if (status_window != NULL) {
        status_window->close();
        status_window = NULL;
    }
    if (icon_menu != NULL) {
        icon_menu->close();
        icon_menu = NULL;
    }
    close_message();
    quest_vm_download_server_instance = 0;
    quest_download_in_progress = 0;
}

void TQuestVmDownLoadServer::run_task() {
    this->check_client_connections();
    switch (state) {
    case QUEST_DOWNLOAD_STATE_TALLY_FILE_BLOCKS:
        this->count_download_file_blocks();
        break;
    case QUEST_DOWNLOAD_STATE_CLOSE_WINDOW:
        this->close_window();
        break;
    case QUEST_DOWNLOAD_STATE_OPEN:
        this->open();
        break;
    case QUEST_DOWNLOAD_STATE_UPDATE_MC_SELECT_UNUSED:
        this->update_mc_select();
        break;
    case QUEST_DOWNLOAD_STATE_HANDLE_CONFIRM_INPUT:
        if (TLobby::connection_lost != 0) {
            if (status_window != NULL) {
                status_window->suspend_update();
            }
            if (mc_select != NULL) {
                mc_select->suspend_update();
            }
        } else {
            if (status_window != NULL) {
                status_window->clear_update_suspension();
            }
            if (mc_select != NULL) {
                mc_select->clear_update_suspension();
            }
            this->handle_confirm_input();
        }
        break;
    case QUEST_DOWNLOAD_STATE_CHECK_MEMCARD_SLOT:
        this->check_memcard_slot();
        break;
    case QUEST_DOWNLOAD_STATE_HANDLE_CONFIRM_WINDOW:
        this->handle_confirm_window();
        break;
    case QUEST_DOWNLOAD_STATE_FIND_FREE_FILE_NAMES:
        this->find_free_file_names();
        break;
    case QUEST_DOWNLOAD_STATE_BUILD_FILE_SLOT_IMAGE:
        this->build_file_slot_image();
        break;
    case QUEST_DOWNLOAD_STATE_LOAD_QUEST_DATA:
        this->load_quest_data();
        break;
    case QUEST_DOWNLOAD_STATE_ABORT_DOWNLOAD:
        this->abort_download();
        break;
    case QUEST_DOWNLOAD_STATE_WRITE_MEMCARD_FILE:
        this->write_memcard_file();
        break;
    case QUEST_DOWNLOAD_STATE_WRITE_QUEST_DATA_NAMED:
        this->write_quest_data_named();
        break;
    case QUEST_DOWNLOAD_STATE_FINISH_DOWNLOAD:
        this->finish_download();
        break;
    case QUEST_DOWNLOAD_STATE_BUILD_FILE_INFO_IMAGE:
        this->build_file_info_image();
        break;
    case QUEST_DOWNLOAD_STATE_WRITE_QUEST_DATA:
        this->write_quest_data();
        break;
    case QUEST_DOWNLOAD_STATE_CLOSE_DOWNLOAD:
        this->close_download();
        break;
    case QUEST_DOWNLOAD_STATE_HANDLE_DOWNLOAD_DONE_INPUT:
        this->handle_download_done_input();
        break;
    case QUEST_DOWNLOAD_STATE_CHECK_CANCEL_INPUT:
        this->check_cancel_input();
        break;
    case QUEST_DOWNLOAD_STATE_CLOSE:
        this->close();
        break;
    case QUEST_DOWNLOAD_STATE_HANDLE_STATUS_MESSAGE_INPUT:
        this->handle_status_message_input();
        break;
    case QUEST_DOWNLOAD_STATE_DESTROY:
        this->destroy();
        break;
    case QUEST_DOWNLOAD_STATE_CLOSE_MESSAGE:
        this->close_message();
        break;
    case QUEST_DOWNLOAD_STATE_CHECK_DISMISS_TO_CLOSE_INPUT:
        this->check_dismiss_to_close_input();
        break;
    }
}

void TQuestVmDownLoadServer::count_download_file_blocks() {
    QuestDownloadRecord *s;
    u32 n;

    this->total_blocks = 0;
    this->slot_file_blocks = 0;
    this->state_file_blocks = 0;
    this->info_file_blocks = 0;
    this->file_count = 0;
    s = &quest_download_file_state;
    if (s->size > 0) {
        n = (u32)card_blocks_for_size(1, 0, s->size);
        if (n != 0xFFFFFF00) {
            this->total_blocks += n;
            this->state_file_blocks = n;
            this->file_count += 1;
        } else {
            this->state = QUEST_DOWNLOAD_STATE_DESTROY;
            return;
        }
    }
    s = &quest_download_file_slot;
    if (s->size > 0) {
        n = (u32)card_blocks_for_size(1, 0, s->size);
        if (n != 0xFFFFFF00) {
            this->total_blocks += n;
            this->slot_file_blocks = n;
            this->file_count += 1;
        } else {
            this->state = QUEST_DOWNLOAD_STATE_DESTROY;
            return;
        }
    }
    s = &quest_download_file_info;
    if (s->size > 0) {
        n = (u32)card_blocks_for_size(1, 0, s->size);
        if (n != 0xFFFFFF00) {
            this->total_blocks += n;
            this->info_file_blocks = n;
            this->file_count += 1;
        } else {
            this->state = QUEST_DOWNLOAD_STATE_DESTROY;
            return;
        }
    }
    if (this->total_blocks > 0) {
        this->state = QUEST_DOWNLOAD_STATE_CLOSE_WINDOW;
        return;
    }
    this->state = QUEST_DOWNLOAD_STATE_DESTROY;
}

void TQuestVmDownLoadServer::close_window() {
    TWindowBase *window;
    this->state = QUEST_DOWNLOAD_STATE_OPEN;
    window = this->status_window;
    if (window != NULL) {
        window->close();
        this->status_window = 0U;
    }
    close_message();
    this->pad_22c = 0;
    if (this->mc_select != NULL) {
        TAdMcSelectGC::update_state();
    }
}

void TQuestVmDownLoadServer::update_mc_select() {
    if ((this->message_window == 0) || TMessageWindowController::is_ready()) {
        if (this->mc_select == NULL) {
            TScene::reset_counter();
            if (lobby_player_construction_window != NULL) {
                lobby_player_construction_window->disallow_rendering();
            }
            this->mc_select = TAdMcSelectGC::create(tl_03);
        }
        if (this->mc_select != NULL) {
            TAdMcSelectGC::select_if_mc_present();
        }
        if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B)) {
            TAdMcSelectGC::select_if_mc_present();
            show_status_message((get_message_text(TEXT_GAME_MESSAGES_HOW_TO_PLAY_DOWNLOADED_QUEST)), 1);
            this->state = QUEST_DOWNLOAD_STATE_CHECK_CANCEL_INPUT;
            return;
        }
        if (this->message_window == 0) {
            switch (this->status_message_index) {
            case 0:
                show_status_message((get_localized_text_entry(TEXT_GROUP_QUEST_DOWNLOAD_CARD,
                                                              TEXT_QUEST_DOWNLOAD_CARD_CARD_NOT_INSERTED)),
                                    1);
                return;
            case 1:
                show_status_message((get_message_text(TEXT_GAME_MESSAGES_DOWNLOAD_NO_FREE_SPACE)), 1);
                return;
            case 2:
                show_status_message((get_message_text(TEXT_GAME_MESSAGES_DOWNLOAD_NO_FREE_SPACE_2)), 1);
                return;
            case 3:
                show_status_message(
                    (get_localized_text_entry(TEXT_GROUP_QUEST_DOWNLOAD_CARD, TEXT_QUEST_DOWNLOAD_CARD_CARD_DAMAGED)),
                    1);
                return;
            case 4:
                show_status_message((get_localized_text_entry(TEXT_GROUP_QUEST_DOWNLOAD_CARD,
                                                              TEXT_QUEST_DOWNLOAD_CARD_CARD_NOT_COMPATIBLE)),
                                    1);
                return;
            case 5:
                show_status_message(
                    (get_localized_text_entry(TEXT_GROUP_QUEST_DOWNLOAD_CARD, TEXT_QUEST_DOWNLOAD_CARD_FORMAT_PROMPT)),
                    1);
                break;
            }
        }
    }
}

void TQuestVmDownLoadServer::open() {
    if (this->mc_select == NULL) {
        TScene::reset_counter();
        TObject *window = lobby_player_construction_window;
        if (window != NULL) {
            window->disallow_rendering();
        }
        this->mc_select = TAdMcSelectGC::create(tl_03);
    }
    this->state = QUEST_DOWNLOAD_STATE_HANDLE_CONFIRM_INPUT;
    show_status_message(
        get_localized_text_entry(TEXT_GROUP_QUEST_DOWNLOAD_CARD, TEXT_QUEST_DOWNLOAD_CARD_SELECT_MEMORY_CARD), 1);
}

void TQuestVmDownLoadServer::handle_confirm_input() {
    ControllerInputContext *context;
    context = &controller_input_state.controllers[0];
    if (test_pressed_buttons_packed(context, BUTTON_A)) {
        TAdMcSelectGC::select_if_mc_present();
        this->state = QUEST_DOWNLOAD_STATE_CHECK_MEMCARD_SLOT;
        return;
    }
    if (test_pressed_buttons_packed(context, BUTTON_B)) {
        TAdMcSelectGC::select_if_mc_present();
        this->show_status_message(get_message_text(TEXT_GAME_MESSAGES_HOW_TO_PLAY_DOWNLOADED_QUEST), 1);
        this->state = QUEST_DOWNLOAD_STATE_CHECK_CANCEL_INPUT;
    }
}

#pragma push
#pragma opt_propagation off

void TQuestVmDownLoadServer::check_memcard_slot() {
    s32 slot;
    s32 cap;
    TMCFormatSequence *seq;
    {
        s32 t = TAdMcSelectGC::get_selected_slot_index();
        slot = t;
    }
    if (TAdPlayerLoadGC::probe_card_slot(slot) != 0 && TAdPlayerLoadGC::probe_and_check_card(slot) != 0) {
        cap = TAdPlayerLoadGC::query_memcard_capacity(slot, 0);
        switch (cap) {
        case MEMCARD_RESULT_CORRUPT:
            seq = new TMCFormatSequence(this, slot);
            seq->done_callback = reset_state_on_format_done;
            seq->error_callback = TQuestVmDownLoadServer::reset_state_on_format_error;
            this->state = QUEST_DOWNLOAD_STATE_CLOSE_MESSAGE;
            break;
        case MEMCARD_RESULT_BUSY:
        case MEMCARD_RESULT_NO_CARD:
            return;
        default:
            if (cap < this->total_blocks) {
                show_status_message(get_message_text(TEXT_GAME_MESSAGES_DOWNLOAD_NO_FREE_SPACE), 1);
                this->state = QUEST_DOWNLOAD_STATE_HANDLE_STATUS_MESSAGE_INPUT;
                return;
            }
            if (get_memcard_free_files(slot) < this->file_count) {
                show_status_message(get_message_text(TEXT_GAME_MESSAGES_DOWNLOAD_NO_FREE_SPACE_2), 1);
                this->state = QUEST_DOWNLOAD_STATE_HANDLE_STATUS_MESSAGE_INPUT;
                return;
            }
            if (this->status_window != NULL) {
                ((TWindowBase *)this->status_window)->close();
                this->status_window = NULL;
            }
            this->status_window = (TWindowBase *)init_shop_judgment_window(get_window_layout_position(43));
            show_status_message(get_message_text(TEXT_GAME_MESSAGES_MEMORY_CARD_OK_PROMPT), 1);
            this->memcard_slot = slot;
            this->state = QUEST_DOWNLOAD_STATE_HANDLE_CONFIRM_WINDOW;
            return;
        }
    } else if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B)) {
        TAdMcSelectGC::update_state();
        show_status_message(
            get_localized_text_entry(TEXT_GROUP_QUEST_DOWNLOAD_CARD, TEXT_QUEST_DOWNLOAD_CARD_SELECT_MEMORY_CARD), 1);
        this->state = QUEST_DOWNLOAD_STATE_HANDLE_CONFIRM_INPUT;
    }
}

#pragma pop

void TQuestVmDownLoadServer::handle_confirm_window() {
    s32 selected_menu_value;

    if (this->status_window != NULL) {
        if (((TWindowMenu *)(this->status_window))->is_decided()) {
            selected_menu_value = ((TWindowMenu *)(this->status_window))->get_selected_value();
            if (selected_menu_value == 0) {
                if (this->status_window != NULL) {
                    ((TWindowBase *)this->status_window)->close();
                    this->status_window = 0U;
                }
                this->state = QUEST_DOWNLOAD_STATE_FIND_FREE_FILE_NAMES;
                return;
            }
            if (selected_menu_value == 1) {
                if (this->status_window != NULL) {
                    ((TWindowBase *)this->status_window)->close();
                    this->status_window = 0U;
                }
                if (this->icon_menu != NULL) {
                    ((TWindowMenuIconLine *)(this->icon_menu))->clear_decided();
                }
                TAdMcSelectGC::update_state();
                show_status_message(get_localized_text_entry(TEXT_GROUP_QUEST_DOWNLOAD_CARD,
                                                             TEXT_QUEST_DOWNLOAD_CARD_SELECT_MEMORY_CARD),
                                    1);
                this->state = QUEST_DOWNLOAD_STATE_HANDLE_CONFIRM_INPUT;
                return;
            }
        }
        if (((TWindowMenu *)(this->status_window))->is_cancelled()) {
            if (this->status_window != NULL) {
                ((TWindowBase *)this->status_window)->close();
                this->status_window = 0U;
            }
            if (this->icon_menu != NULL) {
                ((TWindowMenuIconLine *)(this->icon_menu))->clear_decided();
            }
            TAdMcSelectGC::update_state();
            show_status_message(
                get_localized_text_entry(TEXT_GROUP_QUEST_DOWNLOAD_CARD, TEXT_QUEST_DOWNLOAD_CARD_SELECT_MEMORY_CARD),
                1);
            this->state = QUEST_DOWNLOAD_STATE_HANDLE_CONFIRM_INPUT;
        }
    }
}

void TQuestVmDownLoadServer::find_free_file_names() {
    char buf[13];
    s32 i;
    memset(this->slot_file_name, 0, sizeof(this->slot_file_name));
    memset(this->state_file_name, 0, sizeof(this->state_file_name));
    for (i = quest_file_first_index; i < quest_file_index_limit; i += 2) {
        memset(buf, 0, sizeof(buf));
        sprintf(buf, "%s%02d", quest_file_prefix, i);
        if (TAdPlayerLoadGC::find_card_file(this->memcard_slot, buf) == (u32)MEMCARD_RESULT_NO_FILE) {
            sprintf(buf, "%s%02d", quest_file_prefix, i + 1);
            if (TAdPlayerLoadGC::find_card_file(this->memcard_slot, buf) == (u32)MEMCARD_RESULT_NO_FILE) {
                sprintf(this->slot_file_name, "%s%02d", quest_file_prefix, i);
                sprintf(this->state_file_name, "%s%02d", quest_file_prefix, i + 1);
                this->state = QUEST_DOWNLOAD_STATE_BUILD_FILE_SLOT_IMAGE;
                return;
            }
        }
    }
    this->state = QUEST_DOWNLOAD_STATE_CLOSE;
}

void TQuestVmDownLoadServer::build_file_slot_image() {
    CardSaveDescriptor req;
    s32 r;
    if (this->memcard_slot >= 0 && poll_memcard_result(this->memcard_slot) == 0) {
        if (this->slot_file_blocks > 0) {
            if (this->save_image != NULL) {
                safe_free(this->save_image);
                this->save_image = NULL;
            }
            this->save_image = alloc(this->slot_file_blocks << 13);
            if (this->save_image != NULL) {
                memset(&req, 0, sizeof(req));
                strncpy(req.filename, quest_card_file_name, sizeof(req.filename));
                strncpy(req.title, quest_download_file_slot.title, sizeof(req.title));
                memcpy(req.key, quest_memcard_key, sizeof(req.key));
                req.banner = memcard_default_banner;
                req.icon = memcard_default_icon;
                req.pad_4c = 1;
                req.pad_4e = 1;
                req.pad_50 = 0;
                req.omit_title_space = 1;
                req.data = quest_download_file_slot.data;
                req.size = quest_download_file_slot.size;
                set_card_banner_and_icon(&req, 3);
                r = TAdPlayerLoadGC::build_save_file_image(this->save_image, &req);
                release_card_banner_and_icon(&req);
                switch (r) {
                case -0x100:
                    this->state = QUEST_DOWNLOAD_STATE_CLOSE;
                    break;
                default:
                    if (r != this->slot_file_blocks) {
                        this->slot_file_blocks = r;
                    }
                    this->state = QUEST_DOWNLOAD_STATE_LOAD_QUEST_DATA;
                    break;
                }
            } else {
                this->state = QUEST_DOWNLOAD_STATE_CLOSE;
            }
        } else {
            this->state = QUEST_DOWNLOAD_STATE_CLOSE;
        }
    }
}

void TQuestVmDownLoadServer::load_quest_data() {
    TAdSinglePlyChrSelectGC::set_quest_download_server(this->memcard_slot);
    memcard_access_active = 1;
    if (write_card_file_protected(this->memcard_slot, this->slot_file_name, this->save_image,
                                  (s32)(this->slot_file_blocks)) == 0) {
        this->state = QUEST_DOWNLOAD_STATE_ABORT_DOWNLOAD;
        show_status_message(get_message_text(TEXT_GAME_MESSAGES_SAVING), 1);
        quest_download_in_progress = 1;
        return;
    }
    show_status_message(get_localized_text_entry(TEXT_GROUP_QUEST_DOWNLOAD_CARD, TEXT_QUEST_DOWNLOAD_CARD_CARD_DAMAGED),
                        1);
    this->state = QUEST_DOWNLOAD_STATE_CHECK_DISMISS_TO_CLOSE_INPUT;
    memcard_access_active = 0;
}

void TQuestVmDownLoadServer::abort_download() {
    if (poll_memcard_result(this->memcard_slot) == 0) {
        TAdSinglePlyChrSelectGC::reset_quest_id();
        if (this->save_image != NULL) {
            safe_free(this->save_image);
            this->save_image = 0U;
        }
        this->state = QUEST_DOWNLOAD_STATE_WRITE_MEMCARD_FILE;
        memcard_access_active = 0;
    }
}

void TQuestVmDownLoadServer::write_memcard_file() {
    CardSaveDescriptor req;
    s32 r;
    if (this->memcard_slot >= 0 && poll_memcard_result(this->memcard_slot) == 0) {
        if (this->state_file_blocks > 0) {
            if (this->save_image != NULL) {
                safe_free(this->save_image);
                this->save_image = NULL;
            }
            this->save_image = alloc(this->state_file_blocks << 13);
            if (this->save_image != NULL) {
                memset(&req, 0, sizeof(req));
                strncpy(req.filename, quest_card_file_name, sizeof(req.filename));
                strncpy(req.title, quest_download_file_state.title, sizeof(req.title));
                memcpy(req.key, quest_memcard_key, sizeof(req.key));
                req.banner = memcard_default_banner;
                req.icon = memcard_default_icon;
                req.pad_4c = 1;
                req.pad_4e = 1;
                req.pad_50 = 0;
                req.omit_title_space = 1;
                req.data = quest_download_file_state.data;
                req.size = quest_download_file_state.size;
                set_card_banner_and_icon(&req, 3);
                r = TAdPlayerLoadGC::build_save_file_image(this->save_image, &req);
                release_card_banner_and_icon(&req);
                switch (r) {
                case -0x100:
                    this->state = QUEST_DOWNLOAD_STATE_CLOSE;
                    break;
                default:
                    if (r != this->state_file_blocks) {
                        this->state_file_blocks = r;
                    }
                    this->state = QUEST_DOWNLOAD_STATE_WRITE_QUEST_DATA_NAMED;
                    break;
                }
            } else {
                this->state = QUEST_DOWNLOAD_STATE_CLOSE;
            }
        } else {
            this->state = QUEST_DOWNLOAD_STATE_CLOSE;
        }
    }
}

void TQuestVmDownLoadServer::write_quest_data_named() {
    TAdSinglePlyChrSelectGC::set_quest_download_server(this->memcard_slot);
    memcard_access_active = 1;
    if (write_card_file_protected(this->memcard_slot, this->state_file_name, this->save_image,
                                  this->state_file_blocks) == 0) {
        this->state = QUEST_DOWNLOAD_STATE_FINISH_DOWNLOAD;
        show_status_message(get_message_text(TEXT_GAME_MESSAGES_SAVING), 1);
        return;
    }
    show_status_message(get_localized_text_entry(TEXT_GROUP_QUEST_DOWNLOAD_CARD, TEXT_QUEST_DOWNLOAD_CARD_CARD_DAMAGED),
                        1);
    this->state = QUEST_DOWNLOAD_STATE_CHECK_DISMISS_TO_CLOSE_INPUT;
    memcard_access_active = 0;
}

void TQuestVmDownLoadServer::finish_download() {
    if (poll_memcard_result(this->memcard_slot) == 0) {
        TAdSinglePlyChrSelectGC::reset_quest_id();
        if (this->save_image != NULL) {
            safe_free(this->save_image);
            this->save_image = 0U;
        }
        if (this->icon_menu != NULL) {
            ((TWindowMenuIconLine *)(this->icon_menu))->clear_decided();
        }
        this->state = QUEST_DOWNLOAD_STATE_BUILD_FILE_INFO_IMAGE;
        memcard_access_active = 0;
    }
}

void TQuestVmDownLoadServer::build_file_info_image() {
    CardSaveDescriptor req;
    s32 r;
    if (quest_download_kind != QUEST_DOWNLOAD_KIND_QUEST_WITH_IMAGE) {
        this->show_status_message(get_message_text(TEXT_GAME_MESSAGES_DOWNLOAD_COMPLETE), 1);
        this->state = QUEST_DOWNLOAD_STATE_HANDLE_DOWNLOAD_DONE_INPUT;
        return;
    }
    if (this->memcard_slot >= 0 && quest_download_file_info.size > 0) {
        if (poll_memcard_result(this->memcard_slot) == 0) {
            if (this->info_file_blocks > 0) {
                if (this->save_image != NULL) {
                    safe_free(this->save_image);
                    this->save_image = NULL;
                }
                this->save_image = alloc(this->info_file_blocks << 13);
                if (this->save_image != NULL) {
                    memset(&req, 0, sizeof(req));
                    strncpy(req.filename, quest_card_file_name, sizeof(req.filename));
                    strncpy(req.title, quest_download_file_info.title, sizeof(req.title));
                    memcpy(req.key, quest_memcard_key, sizeof(req.key));
                    req.banner = memcard_default_banner;
                    req.icon = memcard_default_icon;
                    req.pad_4c = 1;
                    req.pad_4e = 1;
                    req.pad_50 = 0;
                    req.omit_title_space = 1;
                    req.data = quest_download_file_info.data;
                    req.size = quest_download_file_info.size;
                    set_card_banner_and_icon(&req, 3);
                    r = TAdPlayerLoadGC::build_save_file_image(this->save_image, &req);
                    release_card_banner_and_icon(&req);
                    switch (r) {
                    case -0x100:
                        this->state = QUEST_DOWNLOAD_STATE_CLOSE;
                        break;
                    default:
                        if (r != this->info_file_blocks) {
                            this->info_file_blocks = r;
                        }
                        this->state = QUEST_DOWNLOAD_STATE_WRITE_QUEST_DATA;
                        break;
                    }
                } else {
                    this->state = QUEST_DOWNLOAD_STATE_CLOSE;
                }
            } else {
                this->state = QUEST_DOWNLOAD_STATE_CLOSE;
            }
        }
    } else {
        this->state = QUEST_DOWNLOAD_STATE_CLOSE;
    }
}

void TQuestVmDownLoadServer::write_quest_data() {
    TAdSinglePlyChrSelectGC::set_quest_download_server(this->memcard_slot);
    memcard_access_active = 1;
    if (write_card_file_protected(this->memcard_slot, quest_file_99_name, this->save_image,
                                  (s32)(this->info_file_blocks)) == 0) {
        this->state = QUEST_DOWNLOAD_STATE_CLOSE_DOWNLOAD;
        show_status_message(get_message_text(TEXT_GAME_MESSAGES_SAVING), 1);
        return;
    }
    show_status_message(get_localized_text_entry(TEXT_GROUP_QUEST_DOWNLOAD_CARD, TEXT_QUEST_DOWNLOAD_CARD_CARD_DAMAGED),
                        1);
    this->state = QUEST_DOWNLOAD_STATE_CHECK_DISMISS_TO_CLOSE_INPUT;
    memcard_access_active = 0;
}

void TQuestVmDownLoadServer::close_download() {
    if (poll_memcard_result(this->memcard_slot) == 0) {
        TAdSinglePlyChrSelectGC::reset_quest_id();
        if (this->save_image != NULL) {
            safe_free(this->save_image);
            this->save_image = 0U;
        }
        if (this->icon_menu != NULL) {
            ((TWindowMenuIconLine *)(this->icon_menu))->clear_decided();
        }
        show_status_message((get_message_text(TEXT_GAME_MESSAGES_DOWNLOAD_COMPLETE)), 1);
        this->state = QUEST_DOWNLOAD_STATE_HANDLE_DOWNLOAD_DONE_INPUT;
        memcard_access_active = 0;
    }
}

void TQuestVmDownLoadServer::destroy() {
    TScene::set_ready();
    if (lobby_player_construction_window != NULL) {
        lobby_player_construction_window->allow_rendering();
    }
    TQuestVmDownLoadServer::free_buffers();
    queue_destruction();
}

void TQuestVmDownLoadServer::close() {
    if (this->save_image != NULL) {
        safe_free(this->save_image);
        this->save_image = 0U;
    }
    if (this->icon_menu != NULL) {
        ((TWindowMenuIconLine *)(this->icon_menu))->clear_decided();
    }
    TAdMcSelectGC::update_state();
    show_status_message(
        (get_localized_text_entry(TEXT_GROUP_QUEST_DOWNLOAD_CARD, TEXT_QUEST_DOWNLOAD_CARD_SELECT_MEMORY_CARD)), 1);
    this->state = QUEST_DOWNLOAD_STATE_HANDLE_CONFIRM_INPUT;
    quest_download_in_progress = 0;
}

void TQuestVmDownLoadServer::check_client_connections() {
    s32 state_now;
    s32 card_mask_now;
    s32 chan;

    state_now = this->state;
    if ((state_now == QUEST_DOWNLOAD_STATE_TALLY_FILE_BLOCKS) || (state_now == QUEST_DOWNLOAD_STATE_DESTROY) ||
        (state_now == QUEST_DOWNLOAD_STATE_CLOSE_MESSAGE)) {
        return;
    }
    {
        if (TLobby::connection_lost != 0) {
            if (this->mc_select != NULL) {
                ((TObject *)(this->mc_select))->suspend_update();
            }
        } else {
            if (this->mc_select != NULL) {
                ((TObject *)(this->mc_select))->clear_update_suspension();
            }
            chan = 0;
            this->card_mask = 0;
            do {
                if (TAdPlayerLoadGC::probe_card_slot(chan) != 0) {
                    this->card_mask = (s32)(this->card_mask | (1 << chan));
                }
                chan += 1;
            } while (chan < 8);
            card_mask_now = this->card_mask;
            if (card_mask_now != (s32)this->prev_card_mask) {
                this->prev_card_mask = card_mask_now;
                if (quest_download_in_progress != 0) {
                    quest_download_in_progress = 0;
                    show_status_message((get_message_text(TEXT_GAME_MESSAGES_SAVE_FAILED)), 1);
                    this->state = QUEST_DOWNLOAD_STATE_HANDLE_STATUS_MESSAGE_INPUT;
                } else {
                    this->state = QUEST_DOWNLOAD_STATE_CLOSE_WINDOW;
                }
            }
        }
    }
}

void TQuestVmDownLoadServer::show_status_message(const char *text, s32 flags) {
    if (this->message_window == NULL) {
        static const NJS_POINT2 window_size = { 444.0f, 84.0f };
        NJS_POINT2 sp = window_size;
        this->message_window = TMessageWindowController::create_window(get_window_layout_position(47), &sp);
    }
    TMessageWindowController::display_message(text, (s32)(flags | 0x80));
}

void TQuestVmDownLoadServer::close_message() {
    if (this->message_window != 0) {
        TMessageWindowController::close();
        this->message_window = 0;
    }
}

void TQuestVmDownLoadServer::handle_status_message_input() {
    ControllerInputContext *p;
    if (this->message_window == 0 || TMessageWindowController::is_ready()) {
        p = &controller_input_state.controllers[0];
        if (test_pressed_buttons_packed(p, BUTTON_A) || test_pressed_buttons_packed(p, BUTTON_B)) {
            TAdMcSelectGC::update_state();
            this->show_status_message(
                (get_localized_text_entry(TEXT_GROUP_QUEST_DOWNLOAD_CARD, TEXT_QUEST_DOWNLOAD_CARD_SELECT_MEMORY_CARD)),
                1);
            this->state = QUEST_DOWNLOAD_STATE_HANDLE_CONFIRM_INPUT;
        }
    }
}

void TQuestVmDownLoadServer::handle_download_done_input() {
    ControllerInputContext *context;
    context = &controller_input_state.controllers[0];
    quest_download_in_progress = 0;
    if (test_pressed_buttons_packed(context, BUTTON_A)) {
        TAdMcSelectGC::update_state();
        this->show_status_message(
            (get_localized_text_entry(TEXT_GROUP_QUEST_DOWNLOAD_CARD, TEXT_QUEST_DOWNLOAD_CARD_SELECT_MEMORY_CARD)), 1);
        this->state = QUEST_DOWNLOAD_STATE_HANDLE_CONFIRM_INPUT;
    }
    if (test_pressed_buttons_packed(context, BUTTON_B)) {
        TAdMcSelectGC::select_if_mc_present();
        this->show_status_message((get_message_text(TEXT_GAME_MESSAGES_HOW_TO_PLAY_DOWNLOADED_QUEST)), 1);
        this->state = QUEST_DOWNLOAD_STATE_CHECK_CANCEL_INPUT;
    }
}

void TQuestVmDownLoadServer::check_cancel_input() {
    ControllerInputContext *context;
    context = &controller_input_state.controllers[0];
    if (test_pressed_buttons_packed(context, BUTTON_A) || test_pressed_buttons_packed(context, BUTTON_B)) {
        TLobby::return_to_main_menu();
        this->state = QUEST_DOWNLOAD_STATE_DESTROY;
    }
}

void TQuestVmDownLoadServer::create() {
    if (quest_vm_download_server_instance == NULL) {
        new TQuestVmDownLoadServer(tl_00);
    }
}

s32 TQuestVmDownLoadServer::get_total_blocks() {
    if (quest_vm_download_server_instance != NULL) {
        return quest_vm_download_server_instance->total_blocks;
    }
    return 0;
}

void reset_state_on_format_done(TMCFormatSequence *) {
    if (quest_vm_download_server_instance != NULL) {
        quest_vm_download_server_instance->state = QUEST_DOWNLOAD_STATE_TALLY_FILE_BLOCKS;
    }
}

void TQuestVmDownLoadServer::reset_state_on_format_error(TMCFormatSequence *) {
    if (quest_vm_download_server_instance != NULL) {
        quest_vm_download_server_instance->state = QUEST_DOWNLOAD_STATE_TALLY_FILE_BLOCKS;
    }
}

void TQuestVmDownLoadServer::check_dismiss_to_close_input() {
    if (this->message_window == 0 || TMessageWindowController::is_ready()) {
        ControllerInputContext *p = &controller_input_state.controllers[0];
        if (test_pressed_buttons_packed(p, BUTTON_A) || test_pressed_buttons_packed(p, BUTTON_B)) {
            this->state = QUEST_DOWNLOAD_STATE_CLOSE;
        }
    }
}

const char *mc_format_sequence_class_name = "TMCFormatSequence";

TMCFormatSequence::TMCFormatSequence(TObject *parent, s32 card_slot) : TObject(parent) {
    this->m_name = mc_format_sequence_class_name;
    this->state = MC_FORMAT_STATE_OPEN_PROMPT;
    this->card_slot = card_slot;
    this->done_callback = NULL;
    this->error_callback = NULL;
    this->message_window = NULL;
    this->confirm_menu = NULL;
    this->message_group = TEXT_GROUP_GAME_MESSAGES;
    this->message_id = TEXT_GAME_MESSAGES_CARD_NEEDS_FORMAT;
}

TMCFormatSequence::~TMCFormatSequence() {
    if (confirm_menu != NULL) {
        confirm_menu->close();
        confirm_menu = NULL;
    }
    close_window();
}

void TMCFormatSequence::run_task() {
    switch (this->state) {
    case MC_FORMAT_STATE_OPEN_PROMPT:
        open_windows();
        return;
    case MC_FORMAT_STATE_CONFIRM:
        process_format_result();
        return;
    case MC_FORMAT_STATE_FORMATTING:
        check_memcard_load_result();
        return;
    case MC_FORMAT_STATE_ERROR_ACK:
        wait_confirm_and_finish();
        return;
    case MC_FORMAT_STATE_DONE_ACK:
        update_wait_confirm();
        return;
    }
}

void TMCFormatSequence::open_windows() {
    if (this->message_window == NULL) {
        static const NJS_POINT2 window_size = { 444.0f, 84.0f };
        NJS_POINT2 t = window_size;
        this->message_window =
            (TWindowMessagePage *)TWindowMessagePage::set_text(get_window_layout_position(47), &t, 1);
        show_message(get_localized_text_entry(this->message_group, this->message_id), 0);
    }
    if (this->confirm_menu == NULL) {
        this->confirm_menu = init_shop_judgment_window(get_window_layout_position(43));
    }
    this->state = MC_FORMAT_STATE_CONFIRM;
}

void TMCFormatSequence::process_format_result() {
    s32 selected_menu_value;

    if (TAdPlayerLoadGC::probe_card_slot(this->card_slot) == 0) {
        show_message((get_localized_text_entry(TEXT_GROUP_GAME_MESSAGES, TEXT_GAME_MESSAGES_FORMAT_FAILED)), 0);
        this->state = MC_FORMAT_STATE_ERROR_ACK;
        return;
    }
    if (TAdPlayerLoadGC::probe_and_check_card(this->card_slot) == 0) {
        show_message((get_localized_text_entry(TEXT_GROUP_GAME_MESSAGES, TEXT_GAME_MESSAGES_FORMAT_FAILED)), 0);
        this->state = MC_FORMAT_STATE_ERROR_ACK;
        return;
    }
    if ((u32)(TAdPlayerLoadGC::check_memcard_status(this->card_slot) + 0x10000) !=
        (u32)(MEMCARD_RESULT_CORRUPT + 0x10000)) {
        show_message((get_localized_text_entry(TEXT_GROUP_GAME_MESSAGES, TEXT_GAME_MESSAGES_FORMAT_FAILED)), 0);
        this->state = MC_FORMAT_STATE_ERROR_ACK;
        return;
    }
    if ((this->confirm_menu != NULL) && this->confirm_menu->is_decided()) {
        selected_menu_value = this->confirm_menu->get_selected_value();
        if (selected_menu_value == 0) {
            if (start_memcard_format(this->card_slot, 0, 0, 0, 0) == 0) {
                this->state = MC_FORMAT_STATE_FORMATTING;
            } else {
                show_message((get_localized_text_entry(TEXT_GROUP_GAME_MESSAGES, TEXT_GAME_MESSAGES_FORMAT_FAILED)), 0);
                this->state = MC_FORMAT_STATE_ERROR_ACK;
            }
        }
        if (selected_menu_value == 1) {
            close_window();
            this->state = MC_FORMAT_STATE_DONE_ACK;
        }
        this->confirm_menu->close();
        this->confirm_menu = NULL;
    }
    if ((this->confirm_menu != NULL) && this->confirm_menu->is_cancelled()) {
        this->state = MC_FORMAT_STATE_DONE_ACK;
        this->confirm_menu->close();
        this->confirm_menu = NULL;
        close_window();
    }
}

void TMCFormatSequence::check_memcard_load_result() {
    if (TAdPlayerLoadGC::probe_card_slot(this->card_slot) == 0) {
        show_message((get_localized_text_entry(TEXT_GROUP_GAME_MESSAGES, TEXT_GAME_MESSAGES_FORMAT_FAILED)), 0);
        this->state = MC_FORMAT_STATE_ERROR_ACK;
        return;
    }
    if (poll_memcard_result(this->card_slot) == 0) {
        show_message((get_localized_text_entry(TEXT_GROUP_GAME_MESSAGES, TEXT_GAME_MESSAGES_CARD_FORMATTED)), 0);
        this->state = MC_FORMAT_STATE_DONE_ACK;
    }
}

void TMCFormatSequence::update_wait_confirm() {
    TWindowMessagePage *window = this->message_window;
    if (window == NULL || (window->is_message_window_ready() &&
                           test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_A))) {
        if (this->done_callback != NULL) {
            this->done_callback(this);
            queue_destruction();
        }
    }
}

void TMCFormatSequence::wait_confirm_and_finish() {
    TWindowMessagePage *window = this->message_window;
    if (window == NULL || (window->is_message_window_ready() &&
                           test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_A))) {
        if (this->error_callback != NULL) {
            this->error_callback(this);
            queue_destruction();
        }
    }
}

void TMCFormatSequence::show_message(const char *text, s32 flags) {
    TWindowMessagePage *window = this->message_window;
    if (window != NULL) {
        window->append_line(text, flags | 0x81);
    }
}

void TMCFormatSequence::close_window() {
    if (this->message_window != NULL) {
        this->message_window->close();
        this->message_window = NULL;
    }
}

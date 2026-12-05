#pragma defer_codegen off
#include "pso/system/memory.h"
#include <ginja/GvmTextureArchive.h>
#include <cri/adx/Adxf.h>
#include "pso/system/ResourceFile.h"
#include "pso/ui/MenuText.h"
#include "types.h"
#include "pso/render/Draw2D.h"
#include "pso/system/prs.h"
#include <ginja/GinjaView.h>
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/network/TPlyJoinLobbyEntry.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/system/data/pso_date.h"
#include <ginja/ModelDrawContext.h>
#include "pso/render/render_util.h"
#include <ginja/gjSystem.h>

#include "pso/system/main_loop.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/TextureState.h>
#include <ginja/DiscDirectory.h>
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/charcreate/TObjCMHairMenu.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/item/TRelDataFile.h"
#include "pso/quest/TQuestListVM.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/system/TGStream.h"
#include "pso/system/byteswap.h"
#include "pso/system/scene/TScene.h"
#include "pso/system/scene/OnlineLobbyScene.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/GslArchiveStubs.h"
#include "pso/system/TLoadCtrl.h"
#include "pso/ui/LoadingInfoIcon.h"
#include "pso/system/ControllerInput.h"
#include <stdio.h>
#include <string.h>
#define PSO_SDK_COMPACT_MATH
#include <dolphin/dvd.h>
#undef PSO_SDK_COMPACT_MATH
#include "pso/render/GinjaTexture.h"
#include "pso/system/SubtractiveRng.h"
#include "pso/system/BmlResource.h"
#include "pso/system/scene/OfflineGameScene.h"
#include "AngleUnits.h"
#include "ArrayCount.h"

const char *empty_string = "";

// The parent of every loaded resource file (TRelDataFile): __sinit constructs it and
// registers its destructor, then gives disc_read_filename its empty name.
TRelDataFile resource_load_task_root;
char player_name_copy_buffer[16];

extern "C" {
const char *disc_read_filename = empty_string;
}

const char *get_player_name_copy_buffer(void) {
    return player_name_copy_buffer;
}

void copy_name(char *name) {
    strncpy(player_name_copy_buffer, name, sizeof(player_name_copy_buffer));
    if (strncmp(name, "..", 16) == 0) {
        clear_player_name_copy_buffer();
    }
    change_disc_directory(name);
}

void clear_player_name_copy_buffer(void) {
    memset(player_name_copy_buffer, 0, sizeof(player_name_copy_buffer));
}

AdxfHandle **lobby_checked_read_ptr_table[4] = { 0, 0, 0, 0 };
s32 lobby_checked_read_sector_counts[4] = { 0, 0, 0, 0 };
void *lobby_checked_read_buffers[4] = { 0, 0, 0, 0 };
u32 lbl_80499A30[4] = { 0, 0, 0, 0 };
u8 lobby_font_texture_loaded;
AdxfHandle **pending_file_read_handle_ref;
s32 pending_file_read_sector_count;
void *pending_file_read_destination;
s32 pending_file_read_flush_requested;
void (*main_phase_deferred_callback)();
s32 quest_download_server_ready;
u8 lobby_state_byte_flag;
u8 lobby_wait_ready_flag;
u8 area_transfer_pending_flag;
char load_file_prc_buffer_tag[] = "MallocLoadFilePrc";
// clang-format off
DiskErrorMsg disk_error_msg_table[5] = {
    { "An error has occurred.\nTurn the power off and refer to the Nintendo\nGameCube Instruction Booklet \nfor more information.", 80.0f, 230.0f },
    { "Please insert the PSO Episode 1 & 2 Plus Game Disc.", 80.0f, 230.0f },
    { "The Disc Cover is open. \nIf you want to continue the game,\nplease close the Disc Cover.", 80.0f, 230.0f },
    { "This is not the PSO Episode 1 & 2 Plus Game Disc.\nPlease insert the PSO Episode 1 & 2 Plus Game Disc.", 80.0f, 230.0f },
    { "The Game Disc could not be read.\nPlease read the Nintendo GameCube Instruction\nBooklet for more information.", 80.0f, 230.0f },
};
// clang-format on
// Shown instead of the cover-open message while online (MAIN_PHASE_ONLINE).
DiskErrorMsg disk_error_msg_last = { "Ths Disc Cover is open,\nconnection has been lost.", 130.0f, 240.0f };
// The font archive (PRS-compressed GVM), decompressed by load_font_texture.
u8 lobby_font_texture_prs_data[11072] ATTRIBUTE_ALIGN(32) = {
#include "assets/lobby_font_texture.inc"
};
// The five disk error message textures (er_mes01..05), loaded from the font archive.
NJS_TEXNAME er_mes_texnames[5] = {
    { "er_mes01", 0, 0 }, { "er_mes02", 0, 0 }, { "er_mes03", 0, 0 }, { "er_mes04", 0, 0 }, { "er_mes05", 0, 0 },
};
__declspec(section ".data") NJS_TEXLIST er_mes_texlist = { er_mes_texnames, 5 };

void reset_keyboard_state() {
    area_transfer_pending_flag = 0;
    clear_controller_reset_request();
}

void flag_pending_area_transfer(void) {
    if (main_phase_deferred_callback != NULL) {
        area_transfer_pending_flag = 1;
    }
}

s32 is_area_transfer_pending() {
    return area_transfer_pending_flag ? 1 : 0;
}

void TLobby::clear_callback_and_reset_keyboard() {
    TLobby::set_keyboard_mode(0);
    clear_controller_reset_request();
}

void apply_phase_keyboard_mode() {
    switch (get_main_phase()) {
    case MAIN_PHASE_ONLINE:
        if (is_quest_active()) {
            TLobby::set_keyboard_mode(init_chr_select);
        } else {
            TLobby::set_keyboard_mode(reset_to_chr_select);
        }
        break;
    case MAIN_PHASE_OFFLINE_GAME:
        if (is_quest_active()) {
            TLobby::set_keyboard_mode(shutdown_keyboard_control);
        } else {
            TLobby::set_keyboard_mode(reset_keyboard_input);
        }
        break;
    case MAIN_PHASE_LOGO:
    case MAIN_PHASE_TITLE:
        TLobby::set_keyboard_mode(reset_to_fallback_main_phase);
        break;
    default:
        TLobby::set_keyboard_mode(0);
        break;
    }
}

void reset_to_fallback_main_phase(void) {
    clear_controller_reset_request();
    switch_to_fallback_main_phase();
}

void invoke_callback() {
    if (main_phase_deferred_callback != NULL) {
        main_phase_deferred_callback();
    }
}

void TLobby::set_keyboard_mode(void (*callback)()) {
    main_phase_deferred_callback = callback;
}

void flush_pending() {
    void *destination;
    s32 count;
    if (pending_file_read_flush_requested != 0) {
        destination = pending_file_read_destination;
        pending_file_read_flush_requested = 0;
        if (destination != NULL) {
            count = pending_file_read_sector_count;
            if (count != 0) {
                ADXF_ReadNw(*pending_file_read_handle_ref, count, destination);
            }
        }
        flush_checked_reads();
    }
}

void flush_checked_reads() {
    s32 i;

    for (i = 0; i < ARRAY_COUNT(lobby_checked_read_ptr_table); i++) {
        if (lobby_checked_read_ptr_table[i] != NULL && lobby_checked_read_sector_counts[i] != 0 &&
            lobby_checked_read_buffers[i] != 0) {
            ADXF_ReadNw(*lobby_checked_read_ptr_table[i], lobby_checked_read_sector_counts[i],
                        lobby_checked_read_buffers[i]);
        }
    }
}

void reset_read_state() {
    (pending_file_read_handle_ref) = 0;
    pending_file_read_sector_count = 0;
    pending_file_read_destination = NULL;
}

void clear_player_slot_tables(s32 n) {
    s32 i;
    if (n == -1) {
        for (i = 0; i < ARRAY_COUNT(lobby_checked_read_ptr_table); i++) {
            lobby_checked_read_ptr_table[i] = 0;
            lobby_checked_read_sector_counts[i] = 0;
            lobby_checked_read_buffers[i] = 0;
            lbl_80499A30[i] = 0;
        }
        return;
    }
    lobby_checked_read_ptr_table[n] = 0;
    lobby_checked_read_sector_counts[n] = 0;
    lobby_checked_read_buffers[n] = 0;
    lbl_80499A30[n] = 0;
}

void set_entry_params(AdxfHandle **handle, s32 index, s32 sector_count, void *buffer) {
    lobby_checked_read_ptr_table[index] = handle;
    lobby_checked_read_sector_counts[index] = sector_count;
    lobby_checked_read_buffers[index] = buffer;
}

void set_read_params(AdxfHandle **handle_ref, int sector_count, void *destination) {
    pending_file_read_handle_ref = handle_ref;
    pending_file_read_sector_count = sector_count;
    pending_file_read_destination = destination;
}

void request_pending_file_read_flush(void) {
    pending_file_read_flush_requested = 1;
}

void draw_fullscreen_texture_quad(s32 texture) {
    f32 v[8];
    v[0] = 128.0f;
    v[1] = 48.0f;
    v[2] = 512.0f;
    v[3] = 432.0f;
    v[5] = v[4] = 0.0f;
    v[7] = v[6] = 1.0f;
    set_texture_list(&er_mes_texlist);
    begin_screen_draw(0);
    set_draw_texture_and_color(texture, -1);
    draw_textured_quad_at_depth(v, 0.5f);
    end_screen_draw();
}

void release_menu_font() {
    if (lobby_font_texture_loaded) {
        release_texture_list(&er_mes_texlist);
    }
    lobby_font_texture_loaded = 0;
}

void load_font_texture() {
    void *file = tmp_buf_use_req("FONT");
    if (file != 0) {
        s32 r;
        prs_decompress_buffer(lobby_font_texture_prs_data, file);
        r = load_gvm_texture_archive(file, &er_mes_texlist);
        tmp_buf_release("FONT");
        lobby_font_texture_loaded = 1;
        if (r == -1) {
            lobby_font_texture_loaded = 0;
        }
    }
}

void set_lobby_state_byte_flag(void) {
    lobby_state_byte_flag = 1;
}

void reset_state_byte() {
    if (lobby_wait_ready_flag == 0) {
        lobby_state_byte_flag = 0;
    }
}

void wait_ready_loop() {
    lobby_wait_ready_flag = 0;
    for (;;) {
        if (run_disk_error_check() == 1) {
            return;
        }
        if (get_main_phase() == MAIN_PHASE_ONLINE) {
            update_state_with_location();
        }
        TAdPlayerLoadGC::set_state(1);
        lobby_wait_ready_flag = 1;
        render_tick();
    }
}

#define show_disk_error_msg(arr, i) draw_menu_text(arr[i].x, arr[i].y, arr[i].str, 0x8FFFFFFF)

s32 run_disk_error_check() {
    NJS_POINT2 pos[4];
    NJS_POINT2COL d;
    NJS_COLOR colors[4];
    s32 status;
    NJS_POINT2COL *pd = &d;

    set_color_blending_mode(0, 8);
    set_color_blending_mode(1, 6);
    d.p = pos;
    d.col = colors;
    d.tex = NULL;
    d.num = 4;
    pd->p[0].x = 0.0f;
    pd->p[0].y = 0.0f;
    pd->col[0].color = -1;
    pd->p[1].x = 640.0f;
    pd->p[1].y = 0.0f;
    pd->col[1].color = -1;
    pd->p[2].x = 640.0f;
    pd->p[2].y = 480.0f;
    pd->col[2].color = -1;
    pd->p[3].x = 0.0f;
    pd->p[3].y = 480.0f;
    pd->col[3].color = -1;
    set_depth_buffer_settings_1();
    draw_polygon_2d(&d, 4, 0x12, -0.9f);
    status = DVDGetDriveStatus();
    TCameraCtrl::restore_full_screen_view();
    if (DVDCheckDisk() == 0 && (check_reset_button() != 0 || static_cast<s8>(poll_reset_request()) != 0)) {
        reset_system();
    }
    switch (status) {
    case DVD_STATE_FATAL_ERROR:
        begin_gx_frame();
        set_perspective_projection_from_fov(ANGLE_DEGREES(75), 1.1333334f, 1.0f, 21000.0f);
        if (lobby_font_texture_loaded != 0) {
            draw_fullscreen_texture_quad(0);
        } else {
            show_disk_error_msg(disk_error_msg_table, 0);
        }
        break;
    case DVD_STATE_BUSY:
        update_controller_input();
        if (pending_file_read_flush_requested != 0 &&
            (check_reset_button() != 0 || static_cast<s8>(poll_reset_request()) != 0)) {
            system_reset();
        }
        break;
    case DVD_STATE_NO_DISK:
        begin_gx_frame();
        set_perspective_projection_from_fov(ANGLE_DEGREES(75), 1.1333334f, 1.0f, 21000.0f);
        update_controller_input();
        if (lobby_font_texture_loaded != 0) {
            draw_fullscreen_texture_quad(1);
        } else {
            show_disk_error_msg(disk_error_msg_table, 1);
        }
        if (check_reset_button() != 0 || static_cast<s8>(poll_reset_request()) != 0) {
            system_reset();
        }
        break;
    case DVD_STATE_COVER_OPEN:
        begin_gx_frame();
        set_perspective_projection_from_fov(ANGLE_DEGREES(75), 1.1333334f, 1.0f, 21000.0f);
        update_controller_input();
        if (lobby_font_texture_loaded != 0) {
            draw_fullscreen_texture_quad(2);
        } else if (get_main_phase() == MAIN_PHASE_ONLINE) {
            draw_menu_text(disk_error_msg_last.x, disk_error_msg_last.y, disk_error_msg_last.str, 0x8FFFFFFF);
        } else {
            show_disk_error_msg(disk_error_msg_table, 2);
        }
        if (check_reset_button() != 0 || static_cast<s8>(poll_reset_request()) != 0) {
            system_reset();
        }
        break;
    case DVD_STATE_WRONG_DISK:
        begin_gx_frame();
        set_perspective_projection_from_fov(ANGLE_DEGREES(75), 1.1333334f, 1.0f, 21000.0f);
        update_controller_input();
        if (lobby_font_texture_loaded != 0) {
            draw_fullscreen_texture_quad(3);
        } else {
            show_disk_error_msg(disk_error_msg_table, 3);
        }
        if (check_reset_button() != 0 || static_cast<s8>(poll_reset_request()) != 0) {
            system_reset();
        } else {
            request_pending_file_read_flush();
        }
        break;
    case DVD_STATE_RETRY:
        begin_gx_frame();
        set_perspective_projection_from_fov(ANGLE_DEGREES(75), 1.1333334f, 1.0f, 21000.0f);
        if (lobby_font_texture_loaded != 0) {
            draw_fullscreen_texture_quad(4);
        } else {
            show_disk_error_msg(disk_error_msg_table, 4);
        }
        if (check_reset_button() != 0 || static_cast<s8>(poll_reset_request()) != 0) {
            system_reset();
        } else {
            request_pending_file_read_flush();
        }
        break;
    }
    restore_saved_depth_alpha_state();
    TCameraCtrl::restore_saved_view();
    if (status == 4 || status == 5 || status == 6 || status == -1 || status == 11) {
        return 0;
    }
    if (status == 0) {
        flush_pending();
    }
    return 1;
}

#undef pending_file_read_flush_requested

// The GSL archive close hook, the resource load tasks (TRelDataFile children of
// resource_load_task_root, one per relocatable data file), the quest and text archive
// decryption, the disc-file wrappers and run_frame.
void on_gsl_archive_close(char *filename, GslArchiveEntry *entries, s32 count) {
    gsl_archive_close_stub(gsl_archive_owner_stub(), entries, count);
}

TRelDataFile::~TRelDataFile() {}

void *relocate_rel_data(void *data, s32 size) {
    TRelDataFile file;

    if (size > 0) {
        file.data = (u8 *)data;
        file.size = size;
        return apply_rel_relocations(&file);
    }
    return NULL;
}

void *load_relocatable_file(const char *name, void *buffer) {
    TRelDataFile file;
    s32 size = read_disc_file(name, buffer);

    if (size > 0) {
        file.size = size;
        file.data = static_cast<u8 *>(buffer);
        return apply_rel_relocations(&file);
    }
    return NULL;
}

void free_data_file(void *p) {
    safe_free(p);
}

void *load_data_file(const char *path) {
    return load_disc_file(path);
}

void TLobby::free_nodes_with_id(const void *root) {
    TRelDataFile *file = (TRelDataFile *)resource_load_task_root.m_down;

    while (file != NULL) {
        if (file->root == root) {
            safe_free(file->data);
            delete file;
        }
        file = (TRelDataFile *)file->m_next;
    }
}

u32 decrypt_quest_data(void *src, s32 size, void *dst, u32 capacity) {
    QuestDownloadFile *file = (QuestDownloadFile *)src;
    u32 decompressed_size;
    u32 seed;

    decompressed_size = file->decompressed_size;
    seed = file->seed;
    bswap_32(&decompressed_size);
    bswap_32(&seed);
    if (decompressed_size > capacity) {
        return 0U;
    }
    SubtractiveRng rng;
    rng.set_seed(seed);
    rng.crypt_data_be((u32 *)file->data, size - 8);
    prs_decompress_buffer(file->data, dst);
    return decompressed_size;
}

u32 QuestDownloadFile::decrypt(s32 size, void *dst, u32 capacity) {
    u32 v0 = decompressed_size;
    s32 v4 = seed;

    if (v0 > capacity) {
        return 0U;
    }
    SubtractiveRng rng;
    rng.set_seed(v4);
    rng.xor_buffer(data, size - 8);
    prs_decompress_buffer(data, dst);
    return v0;
}

void *QuestDownloadFile::alloc_download_quest(s32 size, s32 *out_size) {
    s32 v0 = decompressed_size;
    s32 v4 = seed;
    void *ret;

    ret = alloc(v0);
    if (ret == NULL) {
        return NULL;
    }
    SubtractiveRng rng;
    rng.set_seed(v4);
    rng.xor_buffer(data, size - 8);
    prs_decompress_buffer(data, ret);
    if (out_size != NULL) {
        *out_size = v0;
    }
    return ret;
}

void *load_encrypted_text_archive(char *name, s32 *out_size) {
    s32 size;
    s32 h;
    QuestDownloadFile *buf;
    void *ret;
    s32 archive_size;

    size = get_resource_file_size(name);
    if (size <= 0) {
        return NULL;
    }
    if ((size <= 0x40000) && tmp_buf_is_free()) {
        buf = (QuestDownloadFile *)tmp_buf_use_req(load_file_prc_buffer_tag);
        read_disc_file(name, buf);
        ret = buf->alloc_download_quest(size, &archive_size);
        tmp_buf_release(load_file_prc_buffer_tag);
    } else {
        TGStream st(name, 1);
        buf = (QuestDownloadFile *)alloc(2048);
        st.read_sectors_sync(1, buf);
        archive_size = buf->decompressed_size;
        h = buf->seed;
        safe_free(buf);
        ret = alloc(archive_size);
        buf = (QuestDownloadFile *)load_disc_file(name);
        SubtractiveRng rng;
        rng.set_seed(h);
        rng.xor_buffer((u32 *)buf->data, size - 8);
        prs_decompress_buffer(buf->data, ret);
        safe_free(buf);
    }
    if (out_size != NULL) {
        *out_size = archive_size;
    }
    return ret;
}

void **load_text_resource_pair(const char *name) {
    s32 size;
    char path[64];
    u8 *data;
    RelFileTrailer *relocs;
    void **root;

    sprintf(path, "%s.pr2", name);
    data = (u8 *)load_encrypted_text_archive(path, &size);
    sprintf(path, "%s.pr3", name);
    relocs = (RelFileTrailer *)load_encrypted_text_archive(path, &size);
    // size is the .pr3's now: the object keeps it as the .pr2 data's size.
    root = (void **)alloc_named_object(name, data, size, relocs);
    safe_free(relocs);
    return root;
}

void *load_encrypted_archive_data(const char *name) {
    s32 size;
    u8 *data = (u8 *)load_encrypted_text_archive((char *)name, &size);

    return load_rel_data_file(name, data, size);
}

void *alloc_named_object(const char *name, u8 *data, s32 size, RelFileTrailer *relocs) {
    TRelDataFile *file = new TRelDataFile(&resource_load_task_root);

    memset(file->name, 0, sizeof(file->name));
    strncpy(file->name, name, sizeof(file->name) - 1);
    file->m_name = file->name;
    file->data = data;
    file->size = size;
    return apply_pointer_relocations(file, relocs);
}

void *load_rel_data_file(const char *name, u8 *data, s32 size) {
    TRelDataFile *file = new TRelDataFile(&resource_load_task_root);

    memset(file->name, 0, sizeof(file->name));
    strncpy(file->name, name, sizeof(file->name) - 1);
    file->m_name = file->name;
    file->data = data;
    file->size = size;
    return apply_rel_relocations(file);
}

void *create_named_object(const char *name) {
    s32 size = get_resource_file_size(name);
    TRelDataFile *file;

    if (size > 0) {
        file = new TRelDataFile(&resource_load_task_root);
        memset(file->name, 0, sizeof(file->name));
        strncpy(file->name, name, sizeof(file->name) - 1);
        file->m_name = file->name;
        file->data = load_disc_file(name);
        file->size = size;
        return apply_rel_relocations(file);
    }
    return NULL;
}

void clear_resource_load_tasks(void) {
    resource_load_task_root.delete_children();
}

void *apply_pointer_relocations(TRelDataFile *file, RelFileTrailer *relocs) {
    u32 i;
    u32 n = relocs->reloc_count;
    u16 *offsets = (u16 *)(relocs + 1);
    u32 *p = (u32 *)file->data;

    for (i = 0; i < n; i++) {
        p += *offsets++;
        *(uaddr *)p += (uaddr)file->data;
    }
    file->root = (void *)(relocs->root_offset + (uaddr)file->data);
    return file->root;
}

void *apply_rel_relocations(TRelDataFile *file) {
    u16 *offsets;
    u8 *cur;
    RelFileTrailer *trailer;
    u8 *data;

    data = file->data;
    trailer = (RelFileTrailer *)(data + file->size) - 1;
    offsets = (u16 *)(trailer->reloc_offset + (uaddr)data);
    cur = data;
    u32 n = trailer->reloc_count;
    u32 i;
    for (i = 0; i < n; i++) {
        cur += *offsets++ * 4;
        *(uaddr *)cur += (uaddr)file->data;
    }
    file->root = (void *)(trailer->root_offset + (uaddr)file->data);
    return file->root;
}

TRelDataFile::TRelDataFile(TObject *parent) : TObject(parent) {}

TRelDataFile::TRelDataFile() : TObject(NULL) {}

s32 is_ready() {
    wait_ready_loop();
    if (memcard_access_active != 0) {
        return 0;
    }
    if (quest_download_in_progress != 0) {
        return 0;
    }
    return quest_download_server_ready ? 1 : 0;
}

u8 *load_disc_file(const char *filename) {
    disc_read_filename = filename;
    return TGStream::load_file(filename);
}

s32 read_disc_file_sectors(const char *filename, void *destination) {
    disc_read_filename = filename;
    return TGStream::gsSctLoadFile(filename, (u8 *)destination);
}

s32 get_resource_file_size(const char *filename) {
    return TGStream::get_resource_file_size(filename);
}

s32 get_disc_file_size(const char *filename) {
    AdxfHandle *handle = ADXF_Open(filename, 0);
    if (handle == NULL) {
        return -1;
    }
    s32 size = ADXF_GetFsizeByte(handle);
    ADXF_Close(handle);
    return size;
}

s32 read_disc_file(const char *filename, void *destination) {
    disc_read_filename = filename;
    return TGStream::read_whole_file(filename, (u8 *)destination);
}

void run_frame() {
    TObject *fade_task;

    begin_gx_frame();
    set_lobby_state_byte_flag();
    tl_su->run_tasks();
    tl_camera->run_tasks();
    tl_07->run_tasks();
    tl_particle->run_tasks();
    fade_task = get_load_fade_task();
    if (fade_task != NULL && fade_task->all_parents_unqueued_for_destruction()) {
        tl_fade->run_tasks();
    }
    set_depth_buffer_settings_1();
    tl_su->render_nodes();
    tl_07->render_nodes();
    tl_particle->render_nodes();
    fade_task = get_load_fade_task();
    if (fade_task != NULL && fade_task->all_parents_unqueued_for_destruction()) {
        tl_fade->render_nodes();
    }
    tl_su->debug_render();
    tl_su->debug_update();
    if (is_ready() != 0) {
        system_reset();
        lobby_frame_stub();
    }
    restore_saved_depth_alpha_state();
    if (static_cast<s8>(poll_reset_request()) != 0) {
        flag_pending_area_transfer();
    }
    draw_loading_compass();
    render_tick();
}

void TAdPlayerLoadGC::set_state(int state) {
    TAdPlayerLoadGC::load_state = state;
}

TObject *get_load_fade_task(void) {
    return (TObject *)load_ctrl_fade_task;
}

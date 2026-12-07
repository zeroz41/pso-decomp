#include <string.h>
#include <ginja/GvmTextureArchive.h>
#include <cri/adx/Adxf.h>
#include "pso/item/TItemTexLoad.h"
#include "pso/system/BmlAccessors.h"
#include "pso/player/PrsTextureLoad.h"
#include "pso/network/TLobby.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/item/TItemData.h"
#include "pso/system/prs.h"
#include "pso/render/ScreenSpriteDraw.h"
#include "pso/item/ItemType.h"

const char item_kt_archive_filename[] = "ItemKT.afs";
const char TItemTexLoad_class_name[] = "TItemTexLoad";
const char *TItemTexLoad_name = TItemTexLoad_class_name;
void *item_texture_afs_work_buffer;

// A copy of the archive's name.
enum ItemTextureFilenameSize { ITEM_TEXTURE_FILENAME_SIZE = 28 };

char *item_texture_filename_buffer;

void load_item_kt_afs(void) {
    // The partition record of ItemKT.afs, an archive of 379 files.
    item_texture_afs_work_buffer = ::operator new[](ADXF_CALC_PTINFO_SIZE(379));
    item_texture_filename_buffer = new char[ITEM_TEXTURE_FILENAME_SIZE];
    strncpy(item_texture_filename_buffer, item_kt_archive_filename, ITEM_TEXTURE_FILENAME_SIZE);
    open_afs_file_wait_render(184, item_kt_archive_filename, item_texture_afs_work_buffer, 0);
}

void TItemTexLoad::free_textures() {
    delete[] item_texture_filename_buffer;
    item_texture_filename_buffer = 0;
    ::operator delete[](item_texture_afs_work_buffer);
    item_texture_afs_work_buffer = 0;
}

TItemTexLoad *TItemTexLoad::create(TObject *parent) {
    return new TItemTexLoad(parent);
}

TItemTexLoad::TItemTexLoad(TObject *parent) : TObject(parent) {
    m_name = TItemTexLoad_name;
    bind_texture_name_table(&m_texture_list, &m_texture_entry, (uaddr)item_texture_filename_buffer, 1);
    m_texture_entry.attr = 0;
    m_texture_list.nbTexture = 1;
    m_texture_index = -1;
    m_state = ITEM_TEX_LOAD_IDLE;
    m_archive_buffer = ::operator new[](0x4800);
}

TItemTexLoad::~TItemTexLoad() {
    unload_texture();
    ::operator delete[](m_archive_buffer);
    m_archive_buffer = nullptr;
}

void TItemTexLoad::run_task() {
    if (m_state == ITEM_TEX_LOAD_READING) {
        switch (ADXF_GetStat(m_archive_handle)) {
        case 3:
            ADXF_Close(m_archive_handle);
            if (tmp_buf_is_free())
                load_texture_archive();
            else
                m_state = ITEM_TEX_LOAD_WAIT_TMP_BUF;
            break;
        case 1:
        case 4: {
            s32 v = m_texture_index;
            unload_texture();
            load_texture(v);
            break;
        }
        }
    } else if (m_state == ITEM_TEX_LOAD_WAIT_TMP_BUF) {
        if (tmp_buf_is_free())
            load_texture_archive();
    }
}

NJS_TEXLIST *TItemTexLoad::ready_texture_list() {
    if (m_state == ITEM_TEX_LOAD_READY)
        return &m_texture_list;
    return NULL;
}

s32 TItemTexLoad::load_item_icon(TItemData *item) {
    const ItemPmtHeader *rec;
    s32 id;
    if (item != NULL) {
        rec = (const ItemPmtHeader *)lookup_item_pmt_record(item->data1.data_u8);
        id = rec->id;
        if (rec != NULL) {
            switch (item->data1.data_u8[0]) {
            case ITEM_TYPE_WEAPON:
                if (id >= 0x94 && id < 0x20E)
                    return load_texture(id - 0x94);
                return load_texture(378);
            case ITEM_TYPE_ARMOR:
                break;
            case ITEM_TYPE_MAG:
                if (item->data1.data_u8[1] < MAG_ID_COUNT)
                    return load_texture(item->data1.data_u8[1] + 302);
                return load_texture(302);
            }
        }
    }
    return 0;
}

s32 TItemTexLoad::load_texture(s32 index) {
    if ((index >= 0) && (index < 379) && (m_archive_buffer != NULL)) {
        if (index == m_texture_index)
            return 1;
        unload_texture();
        m_texture_index = index;
        m_archive_handle = ADXF_OpenAfs(184, m_texture_index);
        if (m_archive_handle == NULL) {
            unload_texture();
            return 0;
        }
        m_state = ITEM_TEX_LOAD_READING;
        {
            s32 r = ADXF_GetFsizeSct(m_archive_handle);
            if (r < 0) {
                unload_texture();
                return 0;
            }
            ADXF_ReadNw(m_archive_handle, r, m_archive_buffer);
        }
        return 1;
    }
    return 0;
}

void TItemTexLoad::unload_texture() {
    if (m_state == ITEM_TEX_LOAD_READY)
        free_texture_if_valid(&m_texture_list);
    if (m_state == ITEM_TEX_LOAD_READING)
        ADXF_Close(m_archive_handle);
    m_state = ITEM_TEX_LOAD_IDLE;
    m_texture_index = -1;
}

void TItemTexLoad::load_texture_archive() {
    char t[12] = "ItemTexLoad";
    u8 *r = tmp_buf_use_req(t);
    if (r != NULL) {
        prs_decompress_alloc(m_archive_buffer, r, 0x40000);
        load_gvm_texture_archive(r, &m_texture_list);
        tmp_buf_release(t);
        m_state = ITEM_TEX_LOAD_READY;
    } else {
        unload_texture();
    }
}

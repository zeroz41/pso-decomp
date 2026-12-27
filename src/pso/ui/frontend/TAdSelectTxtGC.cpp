#include "types.h"
#include "pso/ui/frontend/TAdSelectTxtGC.h"
#include "pso/ui/frontend/TAdSelectTxtSubGC.h"
#include "pso/player/PrsTextureLoad.h"
#include "pso/network/TLobby.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/vector.h"
#include "pso/render/GinjaTexture.h"
#include "pso/player/TPlyDispData.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "ArrayCount.h"
#include "pso/ui/Language.h"

// The select screen's text textures, English set then Japanese set. inferred: names from the f256_selectgamen_*
// texture files they list; load_select_gamen_texture picks a set by current_language (0 = Japanese).
static NJS_TEXNAME select_gamen_eng_texture_names[2] = {
    { "f256_selectgamen_a_eng", 0, 0 },
    { "f256_selectgamen_b_eng", 0, 0 },
};
static NJS_TEXLIST select_gamen_eng_texture_list = { select_gamen_eng_texture_names, 2 };
static NJS_TEXNAME select_gamen_texture_names[2] = {
    { "f256_selectgamen_a", 0, 0 },
    { "f256_selectgamen_b", 0, 0 },
};
static NJS_TEXLIST select_gamen_texture_list = { select_gamen_texture_names, 2 };
// inferred: same <Class>__class_name pattern as the other frontend tasks
const char *TAdSelectTxtGC::class_name = "TAdSelectTxtGC";

NJS_TEXLIST *ad_select_text_texture_handle;

void load_select_gamen_texture() {
    update_menu_cursor();
    const char *texture_files[5] = { "f256_selectgamen_a", "f256_selectgamen_a_eng", "f256_selectgamen_a_eng",
                                     "f256_selectgamen_a_eng", "f256_selectgamen_a_eng" };
    NJS_TEXLIST *texture_lists[5] = { &select_gamen_texture_list, &select_gamen_eng_texture_list,
                                      &select_gamen_eng_texture_list, &select_gamen_eng_texture_list,
                                      &select_gamen_eng_texture_list };
    NJS_TEXLIST *list = texture_lists[current_language];
    ad_select_text_texture_handle = list;
    load_streamed_prs_texture(texture_files[current_language], list);
}

void free_select_gamen_texture() {
    if (ad_select_text_texture_handle != NULL) {
        release_texture_list(ad_select_text_texture_handle);
        ad_select_text_texture_handle = NULL;
    }
}

TAdSelectTxtGC::TAdSelectTxtGC(TObject *parent, TAdSelectTxtLayout *layout, s32 value) : TObject(parent) {
    this->m_name = class_name;
    this->init_slot_entries(layout, value);
}

void TAdSelectTxtGC::init_slot_entries(TAdSelectTxtLayout *layout, s32 value) {
    s32 i;
    spawn_count = -1;
    for (i = 0; i < ARRAY_COUNT(entries); i++) {
        entries[i].value = value;
        entries[i].index = i;
        copy_vec2(entries[i].position, layout->position);
        entries[i].text_id = layout->text_id;
        lines[i] = NULL;
    }
}

TAdSelectTxtGC::~TAdSelectTxtGC() {}

void TAdSelectTxtGC::run_task() {
    spawn_count += 1;
    if (spawn_count % 3 == 0 && spawn_count / 3 < 8) {
        lines[spawn_count / 3] = new TAdSelectTxtSubGC(this, &entries[spawn_count / 3]);
    }
}

void TAdSelectTxtGC::reset_slots(TAdSelectTxtLayout *layout, s32 value) {
    s32 i;
    for (i = 0; i < 7; i++) {
        if (lines[i] != NULL) {
            lines[i]->queue_destruction();
            lines[i] = NULL;
        }
    }
    init_slot_entries(layout, value);
}

void TAdSelectTxtGC::render() {}

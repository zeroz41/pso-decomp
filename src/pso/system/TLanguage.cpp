#include "pso/system/memory.h"
#include <ginja/GinjaTextureHeader.h>
#include "types.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/system/TLanguage.h"
#include "pso/network/TLobby.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/Language.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/render/GinjaTexture.h"
#include <ginja/GinjaMaterialState.h>
#include "pso/render/psoLoadTexture.h"
#include "pso/system/BmlResource.h"

void **TLanguage::text_resource;
char ***text_language_group_table;
NJS_TEXLIST *localized_alphabet_list;
language current_language;
u8 *soft_keyboard_layouts;

void update_keyboard_menu() {
    update_menu_cursor();
    TLanguage::load_text_resources(current_language);
    TLanguage::load_fonts(current_language);
}

void free_keyboard_soft_resources() {
    TLanguage::free_alphabet_textures();
    TLanguage::free_text_resources();
}

const char *get_localized_text_entry(s32 group, s32 id) {
    return text_language_group_table[group][id];
}

void update_menu_cursor() {
    SystemSaveData *global_state;

    global_state = TAdSinglePlyChrSelectGC::get_global_state();
    if (global_state == NULL) {
        current_language = (language)TLanguage::get_default_language();
        return;
    }
    if (global_state->language >= LANGUAGE_COUNT) {
        global_state->language = LANGUAGE_ENGLISH;
    }
    current_language = (language)global_state->language;
}

s8 TLanguage::get_default_language() {
    return LANGUAGE_ENGLISH;
}

s32 TLanguage::set_language(s8 language) {
    SystemSaveData *save_payload;

    if ((s32)current_language == language) {
        return 0;
    }

    free_alphabet_textures();
    free_text_resources();

    save_payload = TAdSinglePlyChrSelectGC::get_global_state();
    if (save_payload != NULL) {
        save_payload->language = language;
    }

    current_language = (enum language)(s8)language;
    load_text_resources((s8)current_language);
    load_fonts(current_language);

    return 1;
}

void TLanguage::load_text_resources(s32 language) {
    switch (language) {
    case LANGUAGE_JAPANESE:
        text_resource = load_text_resource_pair("TextJapanese");
        break;
    case LANGUAGE_GERMAN:
        text_resource = load_text_resource_pair("TextGerman");
        break;
    case LANGUAGE_FRENCH:
        text_resource = load_text_resource_pair("TextFrench");
        break;
    case LANGUAGE_SPANISH:
        text_resource = load_text_resource_pair("TextSpanish");
        break;
    default:
        text_resource = load_text_resource_pair("TextEnglish");
        break;
    }
    soft_keyboard_layouts = (u8 *)text_resource[0];
    text_language_group_table = (char ***)text_resource[1];
}

void TLanguage::load_fonts(s32 language) {
    GvplPalette palette;
    palette.data = tmp_buf_use_req(class_name);
    load_palette_tlut("f256_alphabet.gvp", &palette, 72);
    tmp_buf_release(class_name);

    switch (language) {
    case LANGUAGE_JAPANESE:
        load_palette_tlut("f256_symbolsetumei_jpn.gvp", &palette, 73);
        load_palette_tlut("f128_keyjpn.gvp", &palette, 2);
        load_palette_tlut("f064_wordmojitex_jpn.gvp", &palette, 3);
        decode_font_data("b256_menutext01_j.gvp", &palette, 0x4B, 0x4C);
        localized_alphabet_list = LoadPvmFileTls("TextureJapanese.gvm");
        break;

    case LANGUAGE_GERMAN:
        load_palette_tlut("f256_symbolsetumei_ger.gvp", &palette, 73);
        load_palette_tlut("f128_keyeng.gvp", &palette, 2);
        load_palette_tlut("f064_wordmojitex_ger.gvp", &palette, 3);
        decode_font_data("b256_menutext01_e.gvp", &palette, 0x4B, 0x4C);
        localized_alphabet_list = LoadPvmFileTls("TextureGerman.gvm");
        break;

    case LANGUAGE_FRENCH:
        load_palette_tlut("f256_symbolsetumei_fre.gvp", &palette, 73);
        load_palette_tlut("f128_keyeng.gvp", &palette, 2);
        load_palette_tlut("f064_wordmojitex_fre.gvp", &palette, 3);
        decode_font_data("b256_menutext01_e.gvp", &palette, 0x4B, 0x4C);
        localized_alphabet_list = LoadPvmFileTls("TextureFrench.gvm");
        break;

    case LANGUAGE_SPANISH:
        load_palette_tlut("f256_symbolsetumei_spa.gvp", &palette, 73);
        load_palette_tlut("f128_keyeng.gvp", &palette, 2);
        load_palette_tlut("f064_wordmojitex_spa.gvp", &palette, 3);
        decode_font_data("b256_menutext01_e.gvp", &palette, 0x4B, 0x4C);
        localized_alphabet_list = LoadPvmFileTls("TextureSpanish.gvm");
        break;

    default:
        load_palette_tlut("f256_symbolsetumei_eng.gvp", &palette, 73);
        load_palette_tlut("f128_keyeng.gvp", &palette, 2);
        load_palette_tlut("f064_wordmojitex_eng.gvp", &palette, 3);
        decode_font_data("b256_menutext01_e.gvp", &palette, 0x4B, 0x4C);
        localized_alphabet_list = LoadPvmFileTls("TextureEnglish.gvm");
        break;
    }

    TWindowSubStatusDisp::begin_render();

    set_context_texture_palette_bank(LANGUAGE_JAPANESE, 72);
    set_context_texture_palette_bank(LANGUAGE_GERMAN, 75);
    set_context_texture_palette_bank(LANGUAGE_ENGLISH, 73);
    set_context_texture_palette_bank(LANGUAGE_FRENCH, 2);
    set_context_texture_palette_bank(LANGUAGE_SPANISH, 3);
}

const char TLanguage::class_name[] = "TLanguage";

void TLanguage::free_text_resources() {
    free_resource_files_with_root(text_resource);
    soft_keyboard_layouts = NULL;
    text_language_group_table = 0;
    text_resource = NULL;
}

void TLanguage::free_alphabet_textures() {
    if (localized_alphabet_list != NULL) {
        if (localized_alphabet_list->textures->texture != NULL) {
            release_texture_list(localized_alphabet_list);
        }
        safe_free(localized_alphabet_list);
        localized_alphabet_list = NULL;
    }
}

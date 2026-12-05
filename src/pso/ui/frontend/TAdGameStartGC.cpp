#include "pso/network/protocol/protocol_types.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/network/TGameProtocol.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/frontend/TAdGameStartGC.h"
#include "pso/system/byteswap.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include <ginja/ModelDrawContext.h>
#include <ginja/GinjaMaterialState.h>
#include "pso/object/ending/TObjOnlineEndingHexLine.h"
#include "pso/system/ControllerInput.h"
#include "pso/render/GinjaTexture.h"
#include "pso/player/PrsTextureLoad.h"

#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/vector.h"
#include "pso/math/TMath.h"
#include "pso/ui/frontend/TAdGameStartShadowGC.h"
#include "pso/ui/frontend/TAdGameStartBackGC.h"
#include "pso/ui/frontend/TAdGameStartLineGC.h"
#include "pso/ui/frontend/TAdGameStartShineGC.h"
#include <ginja/ScreenQuadDraw.h>
#include "ArrayCount.h"
#include "pso/system/ControllerInputState.h"

extern const char *ad_game_start_name_ptr[2];
extern const unsigned char multiplay_texture_name[];
__declspec(section ".data") extern NJS_TEXLIST texture_f512_multiplay_descriptor;

void register_texture_f512_multiplay(void) {
    multiplay_texture_f512_handle = &texture_f512_multiplay_descriptor;
    load_streamed_prs_texture((const char *)multiplay_texture_name, &texture_f512_multiplay_descriptor);
}

void release_texture_f512_multiplay() {
    if (multiplay_texture_f512_handle != NULL) {
        release_texture_list(multiplay_texture_f512_handle);
        multiplay_texture_f512_handle = NULL;
    }
}

TAdGameStartGC::TAdGameStartGC(TObject *parent) : TObject(parent) {
    s32 i;
    m_name = ad_game_start_name_ptr[0];
    m_frame = -1;
    m_active = 0;
    m_shadow = NULL;
    m_back = NULL;
    m_line = NULL;
    m_shine = NULL;
    for (i = 0; i < ARRAY_COUNT(m_letters); i++) {
        m_letters[i].cell = i;
        m_letters[i].x = 94.0f;
        m_letters[i].y = 196.0f;
        m_letters[i].color = -1;
        m_letter_tasks[i] = NULL;
    }
}

TAdGameStartGC::~TAdGameStartGC() {}

void TAdGameStartGC::run_task() {
    ControllerInputContext *pad;
    if (m_active != 0) {
        m_frame++;
        if (m_frame < ARRAY_COUNT(m_letter_tasks)) {
            m_letter_tasks[m_frame] = new TAdGameStartSubGC(this, &m_letters[m_frame]);
        }
        if (m_frame > 60) {
            destroy_windows();
            return;
        }
        pad = &controller_physical_port_bank.controllers[TAdMultiPlyChrSelectGC::get_clamped_cursor()];
        if (test_pressed_buttons_packed(pad, BUTTON_A)) {
            destroy_windows();
        }
        if (test_pressed_buttons_packed(pad, BUTTON_B)) {
            destroy_windows();
        }
        if (test_pressed_buttons_packed(pad, BUTTON_START)) {
            destroy_windows();
        }
        if (test_buttons_press_or_repeat_color(pad, BUTTON_UP, 6, 1)) {
            destroy_windows();
        }
        if (test_buttons_press_or_repeat_color(pad, BUTTON_DOWN, 6, 1)) {
            destroy_windows();
        }
        if (test_buttons_press_or_repeat_color(pad, BUTTON_LEFT, 6, 1)) {
            destroy_windows();
        }
        if (test_buttons_press_or_repeat_color(pad, BUTTON_RIGHT, 6, 1)) {
            destroy_windows();
        }
    }
}

void TAdGameStartGC::create_effects() {
    m_active = 1;
    if (m_shadow != NULL) {
        m_shadow->queue_destruction();
        m_shadow = NULL;
    }
    if (m_back != NULL) {
        m_back->queue_destruction();
        m_back = NULL;
    }
    if (m_line != NULL) {
        m_line->queue_destruction();
        m_line = NULL;
    }
    if (m_shine != NULL) {
        m_shine->queue_destruction();
        m_shine = NULL;
    }
    m_shadow = new TAdGameStartShadowGC(this);
    m_back = new TAdGameStartBackGC(this);
    m_line = new TAdGameStartLineGC(this);
    m_shine = new TAdGameStartShineGC(this);
}

void TAdGameStartGC::destroy_windows() {
    u32 i;
    if (m_shadow != NULL) {
        m_shadow->queue_destruction();
        m_shadow = NULL;
    }
    if (m_back != NULL) {
        m_back->queue_destruction();
        m_back = NULL;
    }
    if (m_line != NULL) {
        m_line->queue_destruction();
        m_line = NULL;
    }
    if (m_shine != NULL) {
        m_shine->queue_destruction();
        m_shine = NULL;
    }
    for (i = 0; i < ARRAY_COUNT(m_letter_tasks); i++) {
        if (m_letter_tasks[i] != NULL) {
            m_letter_tasks[i]->queue_destruction();
            m_letter_tasks[i] = NULL;
        }
    }
    m_active = 0;
    m_frame = -1;
}

void TAdGameStartGC::render() {}

void TAdGameStartGC::init_6x92(G_SetEndingHexLineParam_6x92 *p) {
    p->header.subcommand = SUBCMD_6x92_SET_ENDING_HEX_LINE_PARAM;
    p->header.size = 3;
}

void TAdGameStartGC::send_6x92(G_SetEndingHexLineParam_6x92 *cmd) {
    bswap_6x92(cmd);
    send_subcommand((u8 *)cmd);
}

void TAdGameStartGC::bswap_6x92(G_SetEndingHexLineParam_6x92 *cmd) {
    ((G_ClientIDHeader *)&cmd->header)->bswap();
    bswap_32(&cmd->client_id);
    bswap_32((u32 *)&cmd->value);
}

__declspec(section ".rodata") extern const unsigned char multiplay_texture_name[] = "f512_multiplay";
__declspec(section ".rodata") extern const char TAdGameStartGC_class_name_string[] = "TAdGameStartGC";
NJS_TEXNAME texture_f512_multiplay_texnames[1] = { { (char *)multiplay_texture_name, 0, { 0 } } };
__declspec(section ".data") NJS_TEXLIST texture_f512_multiplay_descriptor = { texture_f512_multiplay_texnames, 1 };
const char *ad_game_start_name_ptr[2] = { TAdGameStartGC_class_name_string, 0 };

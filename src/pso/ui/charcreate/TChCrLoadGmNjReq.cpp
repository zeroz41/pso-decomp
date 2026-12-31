#include "pso/system/BmlResource.h"
#include "pso/ui/charcreate/TChCrLoadGmNjReq.h"
#include "pso/ui/charcreate/CharacterLoadBuffer.h"
#include "pso/system/BmlAccessors.h"
#include "pso/system/BmlResource.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/network/TLobby.h"
#include <string.h>

#include "types.h"

const char *TChCrLoadGmNjReq::class_name = "TChCrLoadGmNjReq";

s32 chr_select_slot_state;

s32 TChCrLoadGmNjReq::try_acquire_slot() {
    if ((chr_select_slot_state < 0) || (chr_select_slot_state > 1)) {
        return 0;
    }
    if (slot_claimed != 0) {
        return 0;
    }
    if (chr_select_slot_state >= 1) {
        return 0;
    }
    chr_select_slot_state += 1;
    slot_claimed = 1;
    return 1;
}

void TChCrLoadGmNjReq::release_slot() {
    if (chr_select_slot_state < 0 || chr_select_slot_state > 1)
        return;
    if (slot_claimed == 0)
        return;
    chr_select_slot_state--;
    slot_claimed = 0;
}

TChCrLoadGmNjReq *create_ch_cr_load_gm_nj_req(TObject *parent, TChCrLoadGmNjReqArgs *args) {
    return new TChCrLoadGmNjReq(parent, args);
}

TChCrLoadGmNjReq::TChCrLoadGmNjReq(TObject *parent, TChCrLoadGmNjReqArgs *args) : TObject(parent) {
    m_name = class_name;
    load_slot = args->load_slot;
    completion_flags = args->completion_flags;
    model_out = args->model_out;
    completion_mask = args->completion_mask;
    strncpy(name, args->name, sizeof(name));
    model_ids[0] = name;
    model_ids[1] = NULL;
    loaded_bml = 0;
    slot_claimed = 0;
    lifetime_remaining = 5370;
    state = STATE_START_LOAD;
}

TChCrLoadGmNjReq::~TChCrLoadGmNjReq() {
    release_slot();
    if (loaded_bml != nullptr) {
        delete loaded_bml;
    }
}

void TChCrLoadGmNjReq::run_task() {
    s32 timer = lifetime_remaining - 1;
    lifetime_remaining = timer;
    if (timer < 0) {
        queue_destruction();
        return;
    }
    switch (state) {
    case STATE_START_LOAD:
        start_character_load_task();
        return;
    case STATE_LOADING:
        update_model_load();
        return;
    }
}

void TChCrLoadGmNjReq::start_character_load_task() {
    BmlResource *request;

    if (tmp_buf_is_free() && (this->try_acquire_slot() != 0)) {
        request = static_cast<BmlResource *>(::operator new(sizeof(BmlResource)));
        if (request != NULL) {
            request = init_bin_model_request(request, 6, model_ids, &model_ids[1], NULL, NULL,
                                             get_character_load_buffer(load_slot));
        }
        loaded_bml = request;
        if (request != NULL) {
            load_timer = 300;
            state = STATE_LOADING;
        }
    }
}

void TChCrLoadGmNjReq::update_model_load() {
    s32 timer = load_timer - 1;
    NJS_OBJECT *bml_model;
    BmlResource *request;
    load_timer = timer;
    if (timer < 0) {
        if (loaded_bml != NULL) {
            delete loaded_bml;
        } else {
            return;
        }
        request = static_cast<BmlResource *>(::operator new(sizeof(BmlResource)));
        if (request != NULL) {
            request = init_bin_model_request(request, 6, model_ids, &model_ids[1], NULL, NULL,
                                             get_character_load_buffer(load_slot));
        }
        loaded_bml = request;
        if (request != NULL) {
            load_timer = 300;
        }
    } else if (is_bml_loaded(loaded_bml)) {
        bml_model = get_bml_model(loaded_bml, 0);
        *model_out = bml_model;
        if (bml_model != NULL) {
            advance_character_load_buffer(load_slot, loaded_bml->get_arena_offset());
            delete loaded_bml;
            loaded_bml = NULL;
            release_slot();
            *completion_flags &= ~completion_mask;
            queue_destruction();
        }
    }
}

#include <dolphin/gx.h>
#include "pso/effect/TEffIndirectFrameSet.h"

#include "pso/effect/TEffIndirectCtrl.h"
#include <ginja/GinjaMaterial.h>

#include "pso/system/task/TObject.h"

TEffIndirectFrameSet::TEffIndirectFrameSet(s32 kind, s32 sampler, TObject *parent) : TObject(parent) {
    this->kind = kind;
    this->sampler = sampler;
    register_indirect_effect_ctrl(kind);
}

TEffIndirectFrameSet::~TEffIndirectFrameSet() {}

void TEffIndirectFrameSet::enable_indirect_tev(s32, s16 kind) {
    if (kind < 0) {
        kind = this->kind;
    }
    play_particle_at_active_slot((u8)kind, (u8)sampler, 0, 0, 0, 1);
}

void TEffIndirectFrameSet::disable_indirect_tev() {
    GXSetTevDirect(GX_TEVSTAGE1);
    GXSetNumIndStages(0);
    set_ginja_post_texgen_count(0);
}

void request_indirect_effect(s32 kind) {
    register_indirect_effect_ctrl(kind);
}

void play_indirect_effect_recipe(u8 kind, u16 sampler, s32 second_stage) {
    play_particle_at_active_slot(kind, sampler, 0, 0, 0, second_stage);
}

void reset_indirect_tev(s32 second_stage) {
    if (second_stage != 0) {
        GXSetTevDirect(GX_TEVSTAGE1);
    } else {
        GXSetTevDirect(GX_TEVSTAGE0);
    }
    GXSetNumIndStages(0);
    set_ginja_post_texgen_count(0);
}

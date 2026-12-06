#include "types.h"
#include "pso/ui/frontend/TAdLoadQuestPrtTxtGC.h"
#include "pso/ui/frontend/TAdLoadQuestGC.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/ui/hud/TNowLoading.h"
#include "pso/system/task/TObject.h"
#include "ArrayCount.h"
#include "fused.h"

TAdLoadQuestPrtTxtGC *quest_load_prt_txt_by_slot[QUEST_LOAD_TEXT_COUNT] = { NULL, NULL, NULL };
const char *TAdLoadQuestPrtTxtGC::name = "TAdLoadQuestPrtTxtGC";

TAdLoadQuestPrtTxtGC *TAdLoadQuestGC::get_or_create_prt_txt(int slot) {
    if (quest_load_prt_txt_by_slot[slot] == NULL) {
        quest_load_prt_txt_by_slot[slot] = new TAdLoadQuestPrtTxtGC(this, slot);
    }
    return quest_load_prt_txt_by_slot[slot];
}

// Lays the loading-text particles out for this slot: a column, two rows or a 4x8 grid.
#pragma push
#pragma fp_contract on

TAdLoadQuestPrtTxtGC::TAdLoadQuestPrtTxtGC(TObject *parent, s32 slot) : TObject(parent) {
    s32 i;
    s32 j;
    m_name = TAdLoadQuestPrtTxtGC::name;
    this->slot = slot;
    timer = 0;
    for (i = 0; i < ARRAY_COUNT(particles); i++) {
        particles[i] = NULL;
    }
    switch (this->slot) {
    case QUEST_LOAD_TEXT_LEFT_COLUMN:
        particle_count = 22;
        for (i = 0; i < particle_count; i++) {
            particle_pos[i].x = 8.0f;
            particle_pos[i].y = FUSED_MUL_ADD(16.0f, i, 72.0f);
            particle_pos[i].z = 0.002020202f;
            particles[i] = (TParticleCtrl *)create_particle_controller(&particle_pos[i], 15, 1);
            if (particles[i] != NULL) {
                particles[i]->set_flags(0xC0);
                particles[i]->enable();
            }
        }
        break;
    case QUEST_LOAD_TEXT_TOP_AND_BOTTOM_ROWS:
        particle_count = 19;
        for (i = 0; i < particle_count; i++) {
            f32 x = i > 9 ? 462.0f : 50.0f;
            f32 y = i > 9 ? 445.0f : 35.0f;
            s32 column = i > 9 ? i - 9 : i;
            particle_pos[i].x = __fmadds(16.0f, column, x);
            particle_pos[i].y = y;
            particle_pos[i].z = 0.0022222223f;
            particles[i] = (TParticleCtrl *)create_particle_controller(&particle_pos[i], 8, 1);
            if (particles[i] != NULL) {
                particles[i]->set_flags(0xC0);
            }
        }
        break;
    case QUEST_LOAD_TEXT_RIGHT_GRID:
        particle_count = 32;
        for (i = 0; i < 8; i++) {
            f32 y = FUSED_MUL_ADD(40.0f, i, 99.0f);
            for (j = 0; j < 4; j++) {
                s32 n = i * 4 + j;
                particle_pos[n].x = __fmadds(16.0f, j, 555.0f);
                particle_pos[n].y = y;
                particle_pos[n].z = 0.1f;
                particles[n] = (TParticleCtrl *)create_particle_controller(&particle_pos[n], 8, 1);
                // The original tests particles[i] here, not the particle just created.
                if (particles[i] != NULL) {
                    particles[i]->set_flags(0xC0);
                }
            }
        }
        break;
    }
}

#pragma pop

TAdLoadQuestPrtTxtGC::~TAdLoadQuestPrtTxtGC() {
    s32 i;
    if (quest_load_prt_txt_by_slot[slot] != NULL) {
        quest_load_prt_txt_by_slot[slot] = NULL;
    }
    for (i = 0; i < particle_count; i++) {
        if (particles[i] != NULL) {
            particles[i]->queue_destruction();
            particles[i] = NULL;
        }
    }
}

void TAdLoadQuestPrtTxtGC::run_task() {
    s32 i;
    switch (slot) {
    case QUEST_LOAD_TEXT_LEFT_COLUMN:
        timer++;
        if (timer > 240) {
            timer = 0;
        }
        for (i = 0; i < particle_count; i++) {
            if (timer > i * 20 && timer < i * 20 + 40) {
                if (particles[i] != NULL) {
                    (particles[i])->clear_active_flag();
                    particle_pos[i].x += 15.6f;
                    (particles[i])->set_position(&particle_pos[i]);
                }
            } else {
                if (particles[i] != NULL) {
                    (particles[i])->enable();
                    particle_pos[i].x = 0.0f;
                    (particles[i])->set_position(&particle_pos[i]);
                }
            }
        }
        break;
    case QUEST_LOAD_TEXT_TOP_AND_BOTTOM_ROWS:
        break;
    case QUEST_LOAD_TEXT_RIGHT_GRID:
        break;
    }
}

void TAdLoadQuestPrtTxtGC::render() {}

#include "types.h"
#include "pso/render/TEffParticleModelListCtrl.h"
#include "ArrayCount.h"

// Own TU: the .data vtable starts 8-aligned after TAdEnterPasswordGC's vtable and its 4-byte pad,
// the .sbss instance pointer starts 8-aligned after TAdEnterPasswordGC's PMF guard, and every function of this unit
// works on this object.

TEffParticleModelListCtrl *TEffParticleModelListCtrl::instance;

s32 TEffParticleModelListCtrl::is_rendering() {
    return rendering;
}

void clear_particle_model_list_on_floor_load(void) {
    TEffParticleModelListCtrl::instance = NULL;
}

void clear_particle_model_list_on_floor_free(void) {
    TEffParticleModelListCtrl::instance = NULL;
}

TEffParticleModelListCtrl::TEffParticleModelListCtrl(TObject *parent) : TObject(parent) {
    s32 i;
    queued_count = 0;
    instance = this;
    for (i = 0; i < ARRAY_COUNT(queued); i++) {
        queued[i] = NULL;
    }
    rendering = 0;
}

TEffParticleModelListCtrl::~TEffParticleModelListCtrl() {
    instance = NULL;
}

void TEffParticleModelListCtrl::render() {
    rendering = 1;
    render_queued();
    rendering = 0;
    clear_queue();
}

s32 TEffParticleModelListCtrl::enqueue_in_instance(TObject *object) {
    if (instance != NULL) {
        if (instance->is_rendering()) {
            return 0;
        }
        instance->enqueue(object);
        return 1;
    }
    return 0;
}

void TEffParticleModelListCtrl::enqueue(TObject *object) {
    if (queued_count < ARRAY_COUNT(queued)) {
        queued[queued_count] = object;
        queued_count++;
    }
}

void TEffParticleModelListCtrl::render_queued() {
    s32 i;
    for (i = 0; i < queued_count; i++) {
        if (queued[i] != NULL && queued[i]->all_parents_unqueued_for_destruction()) {
            queued[i]->render();
        }
    }
}

void TEffParticleModelListCtrl::clear_queue() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(queued); i++) {
        queued[i] = NULL;
    }
    queued_count = 0;
}

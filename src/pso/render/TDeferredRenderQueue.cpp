#include "types.h"
#include "pso/render/TDeferredRenderQueue.h"
#include "ArrayCount.h"

// Own TU: the .data vtable starts 8-aligned after TAdEnterPasswordGC's vtable and its 4-byte pad,
// the .sbss instance pointer starts 8-aligned after TAdEnterPasswordGC's PMF guard, and every function of this unit
// works on this object.

TDeferredRenderQueue *TDeferredRenderQueue::instance;

s32 TDeferredRenderQueue::is_rendering() {
    return rendering;
}

void clear_deferred_render_queue_on_floor_load(void) {
    TDeferredRenderQueue::instance = NULL;
}

void clear_deferred_render_queue_on_floor_free(void) {
    TDeferredRenderQueue::instance = NULL;
}

TDeferredRenderQueue::TDeferredRenderQueue(TObject *parent) : TObject(parent) {
    s32 i;
    queued_count = 0;
    instance = this;
    for (i = 0; i < ARRAY_COUNT(queued); i++) {
        queued[i] = NULL;
    }
    rendering = 0;
}

TDeferredRenderQueue::~TDeferredRenderQueue() {
    instance = NULL;
}

void TDeferredRenderQueue::render() {
    rendering = 1;
    render_queued();
    rendering = 0;
    clear_queue();
}

s32 TDeferredRenderQueue::enqueue_in_instance(TObject *object) {
    if (TDeferredRenderQueue::instance != NULL) {
        if (TDeferredRenderQueue::instance->is_rendering()) {
            return 0;
        }
        TDeferredRenderQueue::instance->enqueue(object);
        return 1;
    }
    return 0;
}

void TDeferredRenderQueue::enqueue(TObject *object) {
    if (queued_count < ARRAY_COUNT(queued)) {
        queued[queued_count] = object;
        queued_count++;
    }
}

void TDeferredRenderQueue::render_queued() {
    s32 i;
    for (i = 0; i < queued_count; i++) {
        if (queued[i] != NULL && queued[i]->all_parents_unqueued_for_destruction()) {
            queued[i]->render();
        }
    }
}

void TDeferredRenderQueue::clear_queue() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(queued); i++) {
        queued[i] = NULL;
    }
    queued_count = 0;
}

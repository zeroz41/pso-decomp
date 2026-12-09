#include "types.h"
#include "pso/object/container/TObjContainerIdoBase.h"
#include "pso/object/container/TObjContainerIdo.h"

void TCustomObjBase::draw_model() {}

void TCustomObjBase::render() {
    if (update_object_view_visibility(view_far_depth, view_radius) != 0) {
        draw_model();
    }
}

void TCustomObjBase::run_task() {
    update_state();
}

void TCustomObjBase::update_state() {}

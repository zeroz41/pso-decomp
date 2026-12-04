#include "types.h"
#include "pso/player/TObjPlayerSet.h"

#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"

const char *TObjPlayerSet::class_name = "TObjPlayerSet";

#pragma push
#pragma opt_common_subs off

TObjPlayerSet::TObjPlayerSet(TObject *parent, ObjectSetData *set_data) : TObjBase(parent) {
    m_name = class_name;
    apply_object_set_data(set_data);
    if (scale.x < 0.0f) {
        scale.x = 0.0f;
    }
    if ((s32) set_params[0] < 0) {
        set_params[0] = 0;
    }
    disallow_rendering();
}
#pragma pop

TObjPlayerSet::~TObjPlayerSet() {

}

void *TObjPlayerSet::create(ObjectSetData *set_data) {
    return new TObjPlayerSet(tl_06, set_data);
}
void TObjPlayerSet::run_task() {  }

void TObjPlayerSet::render() {  }

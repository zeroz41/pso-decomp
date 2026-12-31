#include "types.h"
#include "pso/item/drop/TItemDropSub.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"

const f32 item_drop_u32_scale = 4294967296.0f;
const f32 item_drop_one = 1.0f;
const u8 item_unidentified_flag = 0x80;
const f32 item_drop_rand_reciprocal = (1.0f / 32768.0f);

TItemDropSub *TItemDropSub::instance;

const char *item_drop_sub_class_name = "TItemDropSub";

void TItemDropSub::create_instance(s32 area) {
    if (instance == NULL) {
        new TItemDropSub(tl_05);
    }
    if (instance != NULL) {
        instance->box_drop_area = area;
    }
}

TItemDropSub::TItemDropSub(TObject *parent) : TObject(parent) {
    m_name = item_drop_sub_class_name;
    instance = this;
    box_drop_area = 10;
}

TItemDropSub::~TItemDropSub() {
    instance = NULL;
}

s32 TItemDropSub::get_box_drop_area() {
    if (instance != NULL) {
        return instance->box_drop_area;
    }
    return 10;
}

#include "pso/ui/window/TWindowCost.h"
#include "types.h"

const char *TWindowCost::class_name = "TWindowCost";

TWindowCost::TWindowCost(const NJS_POINT2 *position, s32 client, const char *text)
    : TWindowMeseta(position, client, text) {
    m_name = TWindowCost::class_name;
    set_cost(0);
}

TWindowCost::~TWindowCost() {}

void TWindowCost::run_task() {
    update_window();
    update_window_entry_list(&entry_list);
}

void TWindowCost::set_cost(s32 cost) {
    set_value(cost);
}

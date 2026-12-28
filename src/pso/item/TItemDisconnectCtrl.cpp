#include "pso/item/TItemDisconnectCtrl.h"
#include "pso/map/FloorArea.h"
#include "pso/network/TLobby.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/task/TMainTask.h"

const char *TItemDisconnectCtrl::name = "TItemDisconnectCtrl";

s32 item_desync_detected;

void init_item_drop_globals() {
    item_desync_detected = 0;
}

void unload_item_drop_globals() {}

TItemDisconnectCtrl::TItemDisconnectCtrl() : TObject(tl_05) {
    m_name = name;
    disallow_rendering();
}

TItemDisconnectCtrl::~TItemDisconnectCtrl() {}

void TItemDisconnectCtrl::run_task() {
    if (get_current_floor_area() != AREA_LOBBY && item_desync_detected != 0) {
        TLobby::disconnect_protocol();
        queue_destruction();
    }
}

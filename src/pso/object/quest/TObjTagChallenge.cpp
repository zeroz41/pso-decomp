#include "pso/object/quest/TObjTagChallenge.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TObjNewFloorWin.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/TWindowCtrlMain.h"

#include "types.h"

const char *tag_challenge_class_name = "TObjTagChallenge";

TObjTagChallenge *create_obj_tag_challenge(TObject *tag_challenge) {
    return new TObjTagChallenge(tag_challenge);
}

TObjTagChallenge::TObjTagChallenge(TObject *parent) : TObject(parent) {
    m_name = tag_challenge_class_name;
}

TObjTagChallenge::~TObjTagChallenge() {}

void TObjTagChallenge::run_task() {
    if (has_window_task_root()) {
        TWindowCtrl::close_active_window();
        close_current_window();
        TWindowCtrl::open_challenge_area_window();
        queue_destruction();
    }
}

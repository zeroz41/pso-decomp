#include "types.h"
#include "pso/player/TPlayerBattleCtrl.h"
#include "pso/player/TBgmVolOfs.h"
#include "pso/network/TLobby.h"
#include "pso/player/TPlayerBattleCtrl4P.h"
#include "pso/player/TBgmVolOfs.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/audio/SoundRequests.h"
#include "pso/system/GameModeQueries.h"

TBgmVolOfs *bgm_volume_offset_task;

TBgmVolOfs::TBgmVolOfs(TObject *parent, s32 gain, s32 duration) : TObject(parent) {
    countdown = duration;
    gain_offset = gain;
    set_and_notify(gain);
}

void TBgmVolOfs::run_task() {
    if (--countdown <= 0) {
        set_and_notify(0);
        queue_destruction();
        return;
    }
    if (countdown <= 15) {
        set_and_notify((s32)((0.06666667f * (f32)countdown) * (f32)gain_offset));
    }
}

TBgmVolOfs::~TBgmVolOfs() {
    bgm_volume_offset_task = NULL;
}

void start_bgm_volume_offset(s32 gain, s32 duration) {
    if (bgm_volume_offset_task != NULL) {
        bgm_volume_offset_task->countdown = duration;
        bgm_volume_offset_task->gain_offset = gain;
        set_and_notify(gain);
        return;
    }
    bgm_volume_offset_task = new TBgmVolOfs(tl_00, gain, duration);
}

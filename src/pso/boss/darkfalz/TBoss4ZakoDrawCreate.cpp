#include "types.h"
#include "pso/boss/darkfalz/TBoss4ZakoDrawCreate.h"
#include "pso/network/TLobby.h"
#include "pso/boss/darkfalz/TBoss4ZakoDraw.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include "pso/system/scene/TScene.h"

TBoss4ZakoDraw *create_boss4_zako_draw(TObject *parent) {
    return new TBoss4ZakoDraw(parent);
}

int get_ult_map_flag() {
    return ult_map_flag;
}

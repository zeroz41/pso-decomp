#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/weapon/TItemWpnChainSaw.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TMainTask.h"

TItemWpnChainSaw::~TItemWpnChainSaw() {}

TItem *TItemWpnChainSaw::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnChainSaw(tl_05, item);
    }
    return NULL;
}

TItemWpnChainSaw::TItemWpnChainSaw(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    uv_scroll = 35;
}

void TItemWpnChainSaw::update_weapon() {
    NJS_OBJECT *model;

    model = item_model;
    if (model != NULL) {
        scroll_item_model_uvs(model->child, uv_scroll, 0, 0);
    }
}

void TItemWpnChainSaw::emit_marker_effects() {
    Vec pos;

    get_joint_position(2, &pos);
    pos.y -= 15.0f;
    spawn_particle_effect(&pos, 466);
}

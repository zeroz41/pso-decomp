#include "pso/boss/galgryphon/TObjBoss5Common.h"
#include "pso/system/BmlResource.h"
#include "pso/boss/galgryphon/TObjBoss5FloorGrass.h"

#include "types.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixStack.h>
#include "pso/player/PhotonBlastResults.h"
#include "pso/system/NinjaTypes.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/boss/galgryphon/TObjBoss5Ctrl.h"

const char *TObjBoss5FloorGrass::name = "TObjBoss5FloorGrass";

TObjBoss5FloorGrass *TObjBoss5FloorGrass::create() {
    return new TObjBoss5FloorGrass(tl_02);
}

TObjBoss5FloorGrass::TObjBoss5FloorGrass(TObject *parent) : TObject(parent) {
    m_name = name;
}

TObjBoss5FloorGrass::~TObjBoss5FloorGrass() {}

void TObjBoss5FloorGrass::run_task() {}

void TObjBoss5FloorGrass::render() {
    if (!is_any_teammate_in_state()) {
        push_matrix();
        set_texture_list(TObjBoss5Common::texture_list);
        draw_ginja_object(TObjBoss5Common::model_archive->models[7].model);
        pop_matrix();
    }
}

void clear_chain_flags(NJS_OBJECT *root, NJS_OBJECT *target) {
    if (root == NULL) {
        return;
    }
    root->evalflags &= ~NJD_EVAL_BREAK;
    for (NJS_OBJECT *node = root->child; node != NULL; node = node->sibling) {
        node->evalflags &= ~NJD_EVAL_BREAK;
        if (node->child == NULL) {
            node->child = target;
        }
    }
}

void clear_child_target_refs(NJS_OBJECT *root, NJS_OBJECT *target) {
    if (root == NULL) {
        return;
    }
    for (NJS_OBJECT *node = root->child; node != NULL; node = node->sibling) {
        if (node->child == target) {
            node->child = NULL;
        }
    }
}

void break_floor_grass_in_range(TObject *floor_grass, const Vec *pos, const DragonAttackParams *params) {
    NJS_OBJECT *root = TObjBoss5Common::model_archive->models[7].model;
    f32 range_squared = calc_sq_offset(params, 15.0f);
    for (NJS_OBJECT *node = root->child; node != NULL; node = node->sibling) {
        if (!(node->evalflags & NJD_EVAL_BREAK) && is_within_xz_distance(pos, node, range_squared)) {
            node->evalflags |= NJD_EVAL_BREAK;
        }
    }
}

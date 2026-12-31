#include "pso/system/BmlResource.h"
#include <ginja/MatrixStack.h>
#include "pso/system/BmlAccessors.h"
#include "pso/system/NinjaTypes.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include <ginja/DebugFont.h>
#include <ginja/MatrixReflect.h>
#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/enemy/epsilon/TObjEneEpsilon.h"
#include "pso/effect/TBreakUpMdl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/render/AltModel.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/epsilon/TObjEneEpsilonGuard.h"
#include "pso/enemy/epsilon/TObjEneEpsilonBody.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/system/BmlResourceDescriptor.h"

#include <stddef.h>
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/network/TLobby.h"
#include "pso/item/TItem.h"
#include "pso/enemy/BattleParamTables.h"

Vec epsilon_zero_vector;
ChunkMaterial *epsilon_guard_part_materials[9];
BmlResource *epsilon_bml_resource;
TBreakUpMdlInfo *epsilon_body_breakup_model;
TBreakUpMdlInfo *epsilon_guard_breakup_model;

const char *bm_ene_epsilon_model_names[8] = {
    "re6_b_bcbody.nj", "re6_b_bal_body.nj", "re6_b_claw_body.nj", "bc1_bc_body.nj",
    "bc2_body.nj",     "re6_hahen1.nj",     "re6_b1_hahen2.nj",   NULL,
};
const char *bm_ene_epsilon_motion_names[5] = {
    "body_wait_re6_b_bcbody.njm",
    "bal_wait_re6_b_bal_body.njm",
    "claw_wait_re6_b_claw_body.njm",
    "bc_rot_bc1_bc_body.njm",
    NULL,
};
BmlResourceDescriptor epsilon_guard_resource_descriptor = { "bm_ene_epsilon.bml", bm_ene_epsilon_model_names,
                                                            bm_ene_epsilon_motion_names, 7, 4 };
TObjMotionAction epsilon_action_table[1] = { { MOTION_MODE_LOOP, 0, 0, 0.3f, 0 } };

const char *epsilon_class_name = "TObjEneEpsilon";

TObjEneEpsilon::TObjEneEpsilon(TObject *parent) : TObjEneDD_ST(parent) {
    m_name = epsilon_class_name;
    add_machine_attribute();
}

TObjEneEpsilon::~TObjEneEpsilon() {}

void TObjEneEpsilon::load_assets() {
    epsilon_zero_vector.x = 0.0f;
    epsilon_zero_vector.y = 0.0f;
    epsilon_zero_vector.z = 0.0f;
    epsilon_bml_resource = new BmlResource(1, &epsilon_guard_resource_descriptor, 0, 0, NULL);
    epsilon_body_breakup_model = new TBreakUpMdlInfo(get_bml_model(epsilon_bml_resource, 5));
    epsilon_guard_breakup_model = new TBreakUpMdlInfo(get_bml_model(epsilon_bml_resource, 6));
    epsilon_body_stats_params = get_battle_stats_params(35);
    epsilon_body_attack_params = get_battle_attack_params(35);
    epsilon_body_resistance_params = get_battle_resistance_params(35);
    epsilon_body_battle_movement_params = (EpsilonBodyMovementParams *)get_battle_movement_params(35);
    epsilon_guard_stats_params = get_battle_stats_params(36);
    epsilon_guard_attack_params = get_battle_attack_params(36);
    epsilon_guard_resistance_params = get_battle_resistance_params(36);
    epsilon_guard_movement_params = (TObjEneEpsilonGuardParams *)get_battle_movement_params(36);
    epsilon_guard_part_materials[0] =
        (ChunkMaterial *)get_bml_model(epsilon_bml_resource, 0)->child->chunk_model->polygon_list;
    epsilon_guard_part_materials[1] =
        (ChunkMaterial *)get_bml_model(epsilon_bml_resource, 0)
            ->child->sibling->child->child->sibling->child->child->sibling->sibling->child->chunk_model->polygon_list;
    epsilon_guard_part_materials[2] = (ChunkMaterial *)get_bml_model(epsilon_bml_resource, 0)
                                          ->child->sibling->child->child->sibling->child->child->sibling->sibling
                                          ->sibling->child->chunk_model->polygon_list;
    epsilon_guard_part_materials[3] = (ChunkMaterial *)get_bml_model(epsilon_bml_resource, 0)
                                          ->child->sibling->child->child->sibling->child->child->sibling->sibling
                                          ->sibling->sibling->child->chunk_model->polygon_list;
    epsilon_guard_part_materials[4] = (ChunkMaterial *)get_bml_model(epsilon_bml_resource, 0)
                                          ->child->sibling->child->child->sibling->child->child->sibling->sibling
                                          ->sibling->sibling->sibling->child->chunk_model->polygon_list;
    epsilon_guard_part_materials[5] =
        (ChunkMaterial *)get_bml_model(epsilon_bml_resource, 1)->child->chunk_model->polygon_list;
    epsilon_guard_part_materials[6] =
        (ChunkMaterial *)get_bml_model(epsilon_bml_resource, 2)->child->chunk_model->polygon_list;
    epsilon_guard_part_materials[8] =
        (ChunkMaterial *)get_bml_model(epsilon_bml_resource, 3)->chunk_model->polygon_list;
    epsilon_guard_part_materials[7] =
        (ChunkMaterial *)get_bml_model(epsilon_bml_resource, 4)->chunk_model->polygon_list;
    init_alt_model();
    {
        NpcAnimationBinding binding = { NULL, epsilon_action_table, 0, 0, 1 };
        binding.motions = epsilon_bml_resource->motions;
        TObjNpcEnemy::register_animated_chunk(0x4E, epsilon_bml_resource->models->model,
                                              epsilon_bml_resource->models->texlist, &binding, 5.0f, 15.0f);
    }
}

void TObjEneEpsilon::free_shared_resources() {
    if (epsilon_body_breakup_model != NULL) {
        delete epsilon_body_breakup_model;
        epsilon_body_breakup_model = NULL;
    }
    if (epsilon_guard_breakup_model != NULL) {
        delete epsilon_guard_breakup_model;
        epsilon_guard_breakup_model = NULL;
    }
    if (epsilon_bml_resource != NULL) {
        delete epsilon_bml_resource;
        epsilon_bml_resource = NULL;
    }
}

void TObjEneEpsilonGuard::calc_joint_position(Vec *out, s32 joint) {
    Vec origin = { 0.0f, 0.0f, 0.0f };
    push_matrix_from(&identity_matrix);
    post_translate_matrix(&position.x);
    rotate_matrix_y(NULL, rotation.y);
    calc_joint_matrices(frame);
    pop_matrix();
    push_matrix_from(anim_model_matrix_array[joint]);
    matrix_mult_vec(NULL, &origin, out);
    pop_matrix();
}

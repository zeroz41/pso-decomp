#include "pso/object/base/TObjAction.h"
#include "pso/technique/TTecZonde.h"
#include "pso/system/memory.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/system/BmlResource.h"
#include <ginja/MatrixStack.h>
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/technique/TTecCtrl.h"
#include <ginja/GinjaMaterialState.h>
#include "pso/technique/TechniqueParams.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/technique/TechniqueBoost.h"
#include "pso/technique/TTecBomb.h"
#include "pso/object/ambient/TObjLight.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/object/TTecLight.h"
#include "pso/player/TObjPlayer.h"
#include "pso/map/FloorArea.h"
#include "pso/ui/hud/TLockOnCursor.h"
#include "pso/object/base/AttackKind.h"
#include "pso/technique/TTecAnti.h"
#include "pso/technique/TTecBarta.h"
#include "pso/technique/TTecFoie.h"
#include "pso/technique/TTecGiBarta.h"
#include "pso/technique/TTecGiFoie.h"
#include "pso/technique/TTecGiZonde.h"
#include "pso/technique/TTecGrants.h"
#include "pso/technique/TTecLuker.h"
#include "pso/technique/TTecMegid.h"
#include "pso/technique/TTecRaBarta.h"
#include "pso/technique/TTecRaFoie.h"
#include "pso/technique/TTecRaZonde.h"
#include "pso/technique/TTecReverser.h"
#include "pso/technique/TTecSifta.h"
#include "pso/technique/TTecZondeEff.h"
#include "pso/technique/TTecJelin.h"
#include "pso/technique/TTecZarua.h"
#include <ginja/MatrixStack.h>
#include "pso/system/vector.h"
#include "pso/technique/TTecDeband.h"
#include "pso/ui/hud/TMainCursor.h"
#include "pso/technique/TTecResta.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/TargetCursorList.h"
#include "pso/technique/TTecFireStoreEff.h"
#include "pso/technique/TTecIceStoreEff.h"
#include "pso/technique/TTecThunderStoreEff.h"
#include "pso/technique/TTecLightStoreEff.h"
#include "pso/technique/TTecOtherStoreEff.h"
#include "pso/technique/TTecDarkStoreEff.h"
#include <ginja/DebugFont.h>
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/render/GinjaTexture.h"
#include "pso/player/PrsTextureLoad.h"
#include "pso/technique/TechniqueRingwaveList.h"
#include "pso/network/client_id.h"
#include <ginja/gjSystem.h>
#include "pso/technique/TechniqueId.h"
#include "pso/object/base/EntityId.h"
#include "AngleUnits.h"
#include "ArrayCount.h"
#include "fused.h"
#include "pso/ui/hud/TMainCursorHelpers.h"
#include "pso/system/scene/OfflineGameScene.h"

TechniqueParams calculated_technique_params;
// Per player: the technique boosts of the equipped weapon and shield.
TechniqueBoostTable technique_boost_tables[4];
TechniqueBoostTable lbl_8051607C[4];

// The technique effects' models and motions, and the archive that holds them.
const char *bm_technic_model_names[13] = { "eff_f_bartaturara.gj",
                                           "eff_f_gibarta_01.gj",
                                           "eff_f_gibartalv1.gj",
                                           "eff_f_gibartalv4.gj",
                                           "eff_f_gibartalv6.gj",
                                           "eff_f_ice_piece.gj",
                                           "eff_f_rabarta.gj",
                                           "eff_f_rabarta_02.gj",
                                           "eff_f_rabarta_03.gj",
                                           "eff_f_rafoie_shushku.gj",
                                           "eff_f_ringwave.gj",
                                           "eff_rafoie.gj",
                                           NULL };
const char *bm_technic_motion_names[6] = { "eff_f_bartaturara.njm", "eff_f_gibarta_01.njm", "eff_f_rabarta.njm",
                                           "eff_f_rabarta_02.njm",  "eff_f_rabarta_03.njm", NULL };
BmlResourceDescriptor technique_resource_descriptor = { "bm_technic.bml", bm_technic_model_names,
                                                        bm_technic_motion_names, 12, 5 };
// Per technique id (0-18): the base parameters calc_technique_parameters scales by level.
TechniqueParams technique_param_table[TECHNIQUE_COUNT] = {
    { 110.0f, 3.0f, 100.0f, 0.0f, 5, 5, 40, ATTACK_KIND_FIRE, ANGLE_DEGREES(30), ANGLE_DEGREES(40), 15, 1, 130, 50, 10,
      20, 30 },
    { 260.0f, 8.0f, 50.0f, 0.0f, 20, 7, 100, ATTACK_KIND_FIRE, ANGLE_DEGREES(360), 0, 20, 10, 70, 26, 5, 25, 0 },
    { 350.0f, 0.0f, 100.0f, 10.0f, 30, 13, 133, ATTACK_KIND_FIRE, ANGLE_DEGREES(40), 0, 25, 10, 25, 22, 10, 28, 40 },
    { 50.0f, 3.0f, 90.0f, 0.0f, 4, 5, 35, ATTACK_KIND_ICE, ANGLE_DEGREES(50), 0, 15, 1, 120, 50, 30, 25, 50 },
    { 230.0f, 0.0f, 100.0f, 0.0f, 25, 7, 100, ATTACK_KIND_ICE, ANGLE_DEGREES(110), 0, 40, 10, 50, 24, 10, 24, 120 },
    { 400.0f, 0.0f, 40.0f, 0.0f, 35, 13, 106, ATTACK_KIND_ICE, ANGLE_DEGREES(360), 0, 25, 10, 20, 19, 2, 30, 0 },
    { 80.0f, 0.0f, 110.0f, 10.0f, 6, 5, 44, ATTACK_KIND_THUNDER, ANGLE_DEGREES(180), ANGLE_DEGREES(90), 15, 1, 110, 50,
      10, 24, 0 },
    { 200.0f, 0.0f, 80.0f, 0.0f, 25, 7, 100, ATTACK_KIND_THUNDER, ANGLE_DEGREES(90), ANGLE_DEGREES(90), 20, 10, 60, 22,
      20, 25, 0 },
    { 450.0f, 0.0f, 50.0f, 0.0f, 35, 13, 134, ATTACK_KIND_THUNDER, ANGLE_DEGREES(360), ANGLE_DEGREES(90), 25, 10, 30,
      16, 20, 30, 0 },
    { 1180.0f, 0.0f, 150.0f, 10.0f, 45, 15, 160, ATTACK_KIND_THUNDER, ANGLE_DEGREES(180), ANGLE_DEGREES(90), 35, 1, 110,
      75, 30, 30, 0 },
    { 0.0f, 0.0f, 60.0f, 0.0f, 10, 5, 60, ATTACK_KIND_DEBAND, ANGLE_DEGREES(180), ANGLE_DEGREES(90), 30, 10, 100, 1, 25,
      17, 0 },
    { 0.0f, 0.0f, 50.0f, 0.0f, 10, 5, 60, ATTACK_KIND_JELLEN, ANGLE_DEGREES(180), ANGLE_DEGREES(90), 15, 10, 50, 1, 4,
      28, 0 },
    { 0.0f, 0.0f, 50.0f, 0.0f, 10, 5, 60, ATTACK_KIND_ZALURE, ANGLE_DEGREES(180), ANGLE_DEGREES(90), 15, 10, 50, 1, 4,
      28, 0 },
    { 0.0f, 0.0f, 60.0f, 0.0f, 10, 5, 60, ATTACK_KIND_SHIFTA, ANGLE_DEGREES(180), ANGLE_DEGREES(90), 30, 10, 100, 1, 25,
      28, 0 },
    { 0.0f, 0.0f, 10.0f, 0.0f, 10, 20, 150, ATTACK_KIND_RYUKER, 0, 0, 20, 0, 50, 0, 0, 0, 0 },
    { 50.0f, 0.0f, 60.0f, 0.0f, 15, 7, 50, ATTACK_KIND_HEAL, 0, 0, 20, 10, 120, 5, 25, 30, 0 },
    { 0.0f, 0.0f, 60.0f, 0.0f, 10, 7, 85, ATTACK_KIND_ANTI, 0, 0, 20, 10, 50, 0, 25, 26, 0 },
    { 0.0f, 0.0f, 100.0f, 0.0f, 20, 10, 150, ATTACK_KIND_REVIVE, 0, 0, 30, 1, 0, 0, 0, 0, 0 },
    { 27.0f, 2.0f, 100.0f, 0.0f, 30, 15, 160, ATTACK_KIND_DARK, ANGLE_DEGREES(40), ANGLE_DEGREES(40), 35, 1, 105, 3, 20,
      28, 10 },
};
const char *TTecCtrl::class_name = "TTecCtrl";

TechniqueLinearPower tech_high_level_linear_power_table[TECHNIQUE_COUNT] = {
    { -85, 65 }, { 30, 42 },  { 370, 21 },  { -125, 63 }, { 0, 40 }, { 470, 15 }, { 5, 55 },
    { -30, 38 }, { 550, 9 },  { 1400, 60 }, { 10, 1 },    { 10, 1 }, { 10, 1 },   { 10, 1 },
    { 0, 0 },    { -20, 10 }, { 0, 0 },     { 0, 0 },     { 42, 2 },
};
TechniqueCostScale technique_scale_table[TECHNIQUE_COUNT] = {
    { 0.8f, 3.0f }, { 0.8f, 2.0f }, { 0.6f, 2.0f },  { 0.8f, 3.0f },  { 0.6f, 2.0f }, { 0.4f, 2.0f }, { 0.5f, 4.0f },
    { 0.4f, 2.0f }, { 0.4f, 2.0f }, { 0.1f, 2.0f },  { 1.0f, 5.0f },  { 1.0f, 5.0f }, { 1.0f, 5.0f }, { 1.0f, 5.0f },
    { 1.0f, 1.0f }, { 0.1f, 5.0f }, { 1.0f, 10.0f }, { 1.0f, 30.0f }, { 0.3f, 5.0f },
};

s8 lbl_805D63A8;
BmlResource *technique_effect_bml;
NJS_TEXLIST *technique_texture_list;

#define ONE_SLOT()                                                                                                     \
    if (c->target_records.get_record(0)->get_entity_id() != NO_ENTITY_ID) {                                            \
        slots->set_target(0, c->target_records.get_record(0)->get_entity_id(),                                         \
                          c->target_records.get_record(0)->get_part());                                                \
        slots->set_tech_level(1);                                                                                      \
    }

#define COLLECT_TARGETS()                                                                                              \
    list.count = 0;                                                                                                    \
    for (i = 0; i < n; i++) {                                                                                          \
        if (targets == NULL || targets->entity_id == NO_ENTITY_ID) {                                                   \
            break;                                                                                                     \
        }                                                                                                              \
        list.records[i].id = targets->entity_id;                                                                       \
        list.records[i].flag = targets->index;                                                                         \
        targets++;                                                                                                     \
    }                                                                                                                  \
    list.count = n;
#define AIM_AT_TARGET()                                                                                                \
    if (targets->entity_id == NO_ENTITY_ID) {                                                                          \
        return;                                                                                                        \
    }                                                                                                                  \
    ent = find_entity_by_id(targets->entity_id);                                                                       \
    if (ent == NULL) {                                                                                                 \
        return;                                                                                                        \
    }                                                                                                                  \
    if (ent->bodies == NULL) {                                                                                         \
        return;                                                                                                        \
    }                                                                                                                  \
    VecCopy(&aim, &ent->bodies[targets->index].center);

void load_technique_resources(void) {
    technique_effect_bml = new BmlResource(1, &technique_resource_descriptor, 0, 0, NULL);
    technique_texture_list = LoadPvmFileTls("technic.gvm");
    bind_gvm_texture_list("technic_pt", &technique_ringwave_texture_list);
    TTecZondeEff::init_resources();
}

void free_technique_resources(void) {
    clear_zonde_beam_vertex_pointer();
    if (technique_ringwave_texture_list.textures->texture != NULL) {
        release_texture_list(&technique_ringwave_texture_list);
    }
    if (technique_texture_list != NULL) {
        if (technique_texture_list->textures->texture != NULL) {
            release_texture_list(technique_texture_list);
        }
        safe_free(technique_texture_list);
        technique_texture_list = NULL;
    }
    if (technique_effect_bml != NULL) {
        delete technique_effect_bml;
    }
    technique_effect_bml = NULL;
}

TTecCtrl::TTecCtrl(TObject *parent) : TObject(parent) {
    m_name = class_name;
    pad_1C = 0;
}

TTecCtrl::~TTecCtrl() {}

void TTecCtrl::run_task() {
    lbl_805D63A8 = 0;
    reset_telepipe_visit_counts();
}

TechniqueParams *get_technique_base_params(int kind) {
    return &technique_param_table[kind];
}

s32 clamp_nonnegative_int(s32 x) {
    if (x <= 0) {
        x = 0;
    }
    return x;
}

#pragma fp_contract on

TechniqueParams *calc_technique_parameters(int technique, s32 level, u16 client) {
    s32 capped = 15;
    s32 speed;
    if (level < 15) {
        capped = level;
    }
    if (level < 0) {
        level = 0;
    }
    if (level > 29) {
        level = 29;
    }
    calculated_technique_params = technique_param_table[technique];
    if (technique != TECHNIQUE_REVERSER && technique != TECHNIQUE_RYUKER) {
        FUSED_ADD_TO(calculated_technique_params.tp_cost, level,
                     (calculated_technique_params.tp_cost_percent / 100.0f));
    }
    switch (technique) {
    case TECHNIQUE_FOIE:
        calculated_technique_params.range += calculated_technique_params.range_step * clamp_nonnegative_int(level - 4);
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 10) * 5;
        calculated_technique_params.angle = DEGREES_TO_ANGLE * (calculated_technique_params.angle +
                                                                calculated_technique_params.angle_step * (level / 5));
        break;
    case TECHNIQUE_GIFOIE:
        calculated_technique_params.range += calculated_technique_params.range_step * clamp_nonnegative_int(level - 4);
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration = 40;
        break;
    case TECHNIQUE_RAFOIE:
        calculated_technique_params.range += calculated_technique_params.range_step * (level / 5);
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 5) * 5;
        calculated_technique_params.angle = DEGREES_TO_ANGLE * (calculated_technique_params.angle +
                                                                calculated_technique_params.angle_step * (level / 5));
        break;
    case TECHNIQUE_BARTA:
        calculated_technique_params.range += calculated_technique_params.range_step * (level / 5);
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 10) * 5;
        calculated_technique_params.angle = DEGREES_TO_ANGLE * (calculated_technique_params.angle +
                                                                calculated_technique_params.angle_step * (level / 5));
        calculated_technique_params.angle = DEGREES_TO_ANGLE * (calculated_technique_params.angle +
                                                                calculated_technique_params.angle_step * (level / 5));
        break;
    case TECHNIQUE_GIBARTA:
        calculated_technique_params.range += calculated_technique_params.range_step * (level / 5);
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 5) * 5;
        calculated_technique_params.angle = DEGREES_TO_ANGLE * (calculated_technique_params.angle +
                                                                calculated_technique_params.angle_step * (level / 5));
        break;
    case TECHNIQUE_RABARTA:
        calculated_technique_params.range += calculated_technique_params.range_step * clamp_nonnegative_int(level - 4);
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 5) * 5;
        break;
    case TECHNIQUE_ZONDE:
        calculated_technique_params.range += calculated_technique_params.range_step * clamp_nonnegative_int(level - 4);
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 10) * 5;
        break;
    case TECHNIQUE_GIZONDE:
        calculated_technique_params.range += calculated_technique_params.range_step * (level / 5);
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 5) * 5;
        break;
    case TECHNIQUE_RAZONDE:
        calculated_technique_params.range += calculated_technique_params.range_step * (level / 5);
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 5) * 5;
        break;
    case TECHNIQUE_GRANTS:
        calculated_technique_params.range += calculated_technique_params.range_step * (level / 5);
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 5) * 5;
        break;
    case TECHNIQUE_DEBAND:
        calculated_technique_params.range =
            calculated_technique_params.range * (1.0f + calc_technique_boost(TECHNIQUE_DEBAND, client));
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 5) * 5;
        if (level <= 1) {
            calculated_technique_params.max_targets = 0;
        }
        break;
    case TECHNIQUE_JELLEN:
        calculated_technique_params.range += calculated_technique_params.range_step * clamp_nonnegative_int(level - 4);
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 10) * 5;
        break;
    case TECHNIQUE_ZALURE:
        calculated_technique_params.range += calculated_technique_params.range_step * clamp_nonnegative_int(level - 4);
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 10) * 5;
        break;
    case TECHNIQUE_SHIFTA:
        calculated_technique_params.range =
            calculated_technique_params.range * (1.0f + calc_technique_boost(TECHNIQUE_SHIFTA, client));
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 5) * 5;
        if (level <= 1) {
            calculated_technique_params.max_targets = 0;
        }
        break;
    case TECHNIQUE_RESTA:
        calculated_technique_params.range =
            calculated_technique_params.range * (1.0f + calc_technique_boost(TECHNIQUE_RESTA, client));
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 5) * 5;
        if (level <= 1) {
            calculated_technique_params.max_targets = 0;
        }
        break;
    case TECHNIQUE_ANTI:
        calculated_technique_params.range =
            calculated_technique_params.range * (1.0f + calc_technique_boost(TECHNIQUE_ANTI, client));
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 5) * 5;
        if (level < 1) {
            calculated_technique_params.max_targets = 0;
        }
        break;
    case TECHNIQUE_MEGID:
        calculated_technique_params.range += calculated_technique_params.range_step * (level / 5);
        if (is_technique_ready()) {
            calculated_technique_params.tp_cost =
                calculated_technique_params.tp_cost * technique_scale_table[technique].tp_cost;
        }
        speed = clamp_nonnegative_int(calculated_technique_params.charge_speed - clamp_nonnegative_int(level - 4));
        calculated_technique_params.charge_speed = speed;
        calculated_technique_params.mental += calculated_technique_params.mental_per_level * level;
        calculated_technique_params.duration -= (capped / 5) * 5;
        calculated_technique_params.angle = DEGREES_TO_ANGLE * (calculated_technique_params.angle +
                                                                calculated_technique_params.angle_step * (level / 5));
        break;
    }
    if (calculated_technique_params.duration <= 0) {
        calculated_technique_params.duration = 10;
    }
    if (calculated_technique_params.charge_speed <= 0) {
        calculated_technique_params.charge_speed = 0;
    }
    return &calculated_technique_params;
}

#pragma fp_contract reset

void TTecCtrl::render() {}

void launch_technique(int tech, s32 level, TObjPlayer *pl) {
    Vec aim;
    Vec hand;
    Vec ofs;
    TargetCursorList list;
    PlayerTechniqueState *td;
    s32 n;
    PhotonBlastTarget *targets;
    s32 i;
    TObjColli *ent;
    ofs.x = 0.0f;
    ofs.y = 0.0f;
    ofs.z = 100.0f;
    if (pl == NULL) {
        return;
    }
    if (get_current_floor_area() == AREA_PIONEER2_EP1 || get_current_floor_area() == AREA_PIONEER2_EP2 ||
        get_current_floor_area() == AREA_LOBBY) {
        switch (tech) {
        case TECHNIQUE_FOIE:
        case TECHNIQUE_GIFOIE:
        case TECHNIQUE_RAFOIE:
        case TECHNIQUE_BARTA:
        case TECHNIQUE_GIBARTA:
        case TECHNIQUE_RABARTA:
        case TECHNIQUE_ZONDE:
        case TECHNIQUE_GIZONDE:
        case TECHNIQUE_RAZONDE:
        case TECHNIQUE_GRANTS:
        case TECHNIQUE_MEGID:
            return;
        }
    }
    td = &pl->technique_state;
    targets = pl->technique_state.get_technique_data();
    if (targets == NULL) {
        return;
    }
    n = td->get_section_clamped();
    push_matrix_from(identity_matrix);
    rotate_matrix_y(0, pl->rotation.y);
    matrix_mult_vec(0, &ofs, &ofs);
    pop_matrices(1);
    ofs.x += pl->position.x;
    ofs.y += pl->position.y;
    ofs.z += pl->position.z;
    pl->get_hand_joint_position(&hand);
    switch (tech) {
    case TECHNIQUE_FOIE:
        if (n != 0) {
            AIM_AT_TARGET()
            TTecFoie::create_ex(pl, &hand, &aim, td->get_cast_technique_level(TECHNIQUE_FOIE));
        } else {
            TTecFoie::create(pl, &hand, pl->rotation.y, td->get_cast_technique_level(TECHNIQUE_FOIE));
        }
        break;
    case TECHNIQUE_GIFOIE:
        TTecGiFoie::create(pl, &hand, td->get_cast_technique_level(TECHNIQUE_GIFOIE));
        break;
    case TECHNIQUE_RAFOIE:
        COLLECT_TARGETS()
        if (n == 0) {
            return;
        }
        TTecRaFoie::create_ex(pl, &hand, &list, td->get_cast_technique_level(TECHNIQUE_RAFOIE));
        break;
    case TECHNIQUE_BARTA:
        if (n != 0) {
            AIM_AT_TARGET()
            TTecBarta::create(pl, &pl->position, &aim, td->get_cast_technique_level(TECHNIQUE_BARTA));
        } else {
            TTecBarta::create_ex(pl, &pl->position, pl->rotation.y, td->get_cast_technique_level(TECHNIQUE_BARTA));
        }
        break;
    case TECHNIQUE_GIBARTA:
        if (n != 0) {
            AIM_AT_TARGET()
            TTecGiBarta::create(pl, &hand, &aim, td->get_cast_technique_level(TECHNIQUE_GIBARTA));
        } else {
            TTecGiBarta::create_ex(pl, &hand, pl->rotation.y, td->get_cast_technique_level(TECHNIQUE_GIBARTA));
        }
        break;
    case TECHNIQUE_RABARTA:
        TTecRaBarta::create(pl, &hand, td->get_cast_technique_level(TECHNIQUE_RABARTA));
        break;
    case TECHNIQUE_ZONDE:
        COLLECT_TARGETS()
        if (n == 0) {
            return;
        }
        TTecZonde::create(pl, &hand, &list, td->get_cast_technique_level(TECHNIQUE_ZONDE));
        break;
    case TECHNIQUE_GIZONDE:
        COLLECT_TARGETS()
        if (n == 0) {
            return;
        }
        TTecGiZonde::create(pl, &hand, &list, td->get_cast_technique_level(TECHNIQUE_GIZONDE));
        break;
    case TECHNIQUE_RAZONDE:
        TTecRaZonde::create(pl, &hand, td->get_cast_technique_level(TECHNIQUE_RAZONDE));
        break;
    case TECHNIQUE_GRANTS:
        COLLECT_TARGETS()
        if (n == 0) {
            return;
        }
        TTecGrants::create(pl, &hand, &list, td->get_cast_technique_level(TECHNIQUE_GRANTS));
        break;
    case TECHNIQUE_DEBAND:
        COLLECT_TARGETS()
        TTecDeband::create(pl, &hand, &list, td->get_cast_technique_level(TECHNIQUE_DEBAND));
        break;
    case TECHNIQUE_JELLEN:
        COLLECT_TARGETS()
        TTecJelin::create(pl, &hand, &list, td->get_cast_technique_level(TECHNIQUE_JELLEN));
        break;
    case TECHNIQUE_ZALURE:
        COLLECT_TARGETS()
        TTecZarua::create_instance(pl, &hand, &list, td->get_cast_technique_level(TECHNIQUE_ZALURE));
        break;
    case TECHNIQUE_SHIFTA:
        COLLECT_TARGETS()
        TTecSifta::create_instance(pl, &hand, &list, td->get_cast_technique_level(TECHNIQUE_SHIFTA));
        break;
    case TECHNIQUE_RYUKER:
        if (is_split_screen()) {
            TTecLuker::create(pl, &hand, &ofs, 0);
        } else if (local_client_id == pl->get_entity_id()) {
            TTecLuker::create(pl, &hand, &ofs, 0);
        }
        break;
    case TECHNIQUE_RESTA:
        COLLECT_TARGETS()
        TTecResta::create(pl, &hand, &list, td->get_cast_technique_level(TECHNIQUE_RESTA));
        break;
    case TECHNIQUE_ANTI:
        COLLECT_TARGETS()
        TTecAnti::create(pl, &hand, &list, td->get_cast_technique_level(TECHNIQUE_ANTI));
        break;
    case TECHNIQUE_REVERSER:
        COLLECT_TARGETS()
        if (n == 0) {
            return;
        }
        TTecReverser::create(pl, &hand, &list, td->get_cast_technique_level(TECHNIQUE_REVERSER));
        break;
    case TECHNIQUE_MEGID:
        if (n != 0) {
            AIM_AT_TARGET()
            TTecMegid::create(pl, &hand, &aim, td->get_cast_technique_level(TECHNIQUE_MEGID));
        } else {
            TTecMegid::create_ex(pl, &hand, pl->rotation.y, td->get_cast_technique_level(TECHNIQUE_MEGID));
        }
        break;
    }
}

void capture_technique_targets(int kind, TObjPlayer *owner) {
    LockOnActionSlot *c;
    PlayerTechniqueState *slots;
    if (owner == NULL) {
        return;
    }
    if (owner->lock_on_cursor == NULL) {
        return;
    }
    slots = &owner->technique_state;
    if (slots == NULL) {
        return;
    }
    owner->technique_state.reset_slots();
    c = owner->lock_on_cursor->find_by_palette_tag(ACTION_PALETTE_MODE_TECHNIQUE, kind);
    if (c == NULL) {
        return;
    }
    switch (kind) {
    case TECHNIQUE_FOIE:
        ONE_SLOT();
        break;
    case TECHNIQUE_RAFOIE:
        ONE_SLOT();
        break;
    case TECHNIQUE_BARTA:
        ONE_SLOT();
        break;
    case TECHNIQUE_GIBARTA:
        ONE_SLOT();
        break;
    case TECHNIQUE_ZONDE:
        ONE_SLOT();
        break;
    case TECHNIQUE_GIZONDE: {
        int n = 0;
        int i;
        for (i = 0; i < c->target_records.get_count(); i++) {
            if (c->target_records.get_record(n)->get_entity_id() != NO_ENTITY_ID) {
                slots->set_target(n, c->target_records.get_record(n)->get_entity_id(),
                                  c->target_records.get_record(n)->get_part());
                n++;
            }
        }
        slots->set_tech_level(n);
        break;
    }
    case TECHNIQUE_GRANTS:
        ONE_SLOT();
        break;
    case TECHNIQUE_DEBAND:
    case TECHNIQUE_JELLEN:
    case TECHNIQUE_ZALURE:
    case TECHNIQUE_SHIFTA:
    case TECHNIQUE_RESTA:
    case TECHNIQUE_ANTI: {
        int i;
        int n = 0;
        for (i = 0; i < c->target_records.get_count(); i++) {
            slots->set_target(n, c->target_records.get_record(n)->get_entity_id(),
                              c->target_records.get_record(n)->get_part());
            n++;
        }
        slots->set_tech_level(n);
        break;
    }
    case TECHNIQUE_REVERSER:
        ONE_SLOT();
        break;
    case TECHNIQUE_MEGID:
        ONE_SLOT();
        break;
    }
}

// One technique's charge light: colour A, R, G, B, shining down; INIT builds its
// charge effect when the caster is played here.
#define CHARGE_LIGHT(A, R, G, B, INIT)                                                                                 \
    {                                                                                                                  \
        NJS_ARGB c = { A, R, G, B };                                                                                   \
        Vec v = { 0.0f, -1.0f, 0.0f };                                                                                 \
        new TTecLight(0.1f, 0.35f, scene_light_state.intensity, &c, &v, base, (TObjBase *)owner, tl_07);               \
        if (((TObjAction *)owner)->is_locally_controlled()) {                                                          \
            new INIT((TObjPlayer *)owner, tl_07);                                                                      \
        }                                                                                                              \
    }

void create_technique_charge_light(u32 kind, void *owner) {
    TechniqueParams *p = get_technique_base_params(kind);
    s32 base = p->charge_speed + p->duration + 50;
    switch (kind) {
    case TECHNIQUE_GIFOIE:
        CHARGE_LIGHT(1.0f, 1.0f, 0.5f, 0.0f, TTecFireStoreEff)
        break;
    case TECHNIQUE_FOIE:
    case TECHNIQUE_RAFOIE:
        CHARGE_LIGHT(1.0f, 1.0f, 0.5f, 0.0f, TTecFireStoreEff)
        break;
    case TECHNIQUE_BARTA:
    case TECHNIQUE_GIBARTA:
        CHARGE_LIGHT(1.0f, 1.0f, 1.0f, 1.0f, TTecIceStoreEff)
        break;
    case TECHNIQUE_RABARTA:
        CHARGE_LIGHT(1.0f, 0.3f, 0.7f, 1.0f, TTecIceStoreEff)
        break;
    case TECHNIQUE_ZONDE:
    case TECHNIQUE_GIZONDE:
    case TECHNIQUE_RAZONDE:
        CHARGE_LIGHT(1.0f, 1.0f, 1.0f, 0.3f, TTecThunderStoreEff)
        break;
    case TECHNIQUE_GRANTS:
    case TECHNIQUE_RESTA:
    case TECHNIQUE_ANTI:
    case TECHNIQUE_REVERSER:
        CHARGE_LIGHT(1.0f, 1.0f, 1.0f, 1.0f, TTecLightStoreEff)
        break;
    case TECHNIQUE_DEBAND:
    case TECHNIQUE_JELLEN:
    case TECHNIQUE_ZALURE:
    case TECHNIQUE_RYUKER:
        CHARGE_LIGHT(1.0f, 0.3f, 0.9f, 1.0f, TTecOtherStoreEff)
        break;
    case TECHNIQUE_SHIFTA:
        CHARGE_LIGHT(1.0f, 0.9f, 0.3f, 1.0f, TTecOtherStoreEff)
        break;
    case TECHNIQUE_MEGID:
        CHARGE_LIGHT(1.0f, 0.6f, 0.2f, 0.7f, TTecDarkStoreEff)
        break;
    }
}

s32 get_technique_level_tier(s32 level) {
    switch (level / 5) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return 4;
    case 5:
        return 5;
    default:
        return 0;
    }
}

void set_technique_boost(TechniqueBoost *boost, u16 client, s32 index) {
    if (client < ARRAY_COUNT(technique_boost_tables)) {
        technique_boost_tables[client].set(index, boost);
    }
}

f32 calc_technique_boost(s32 technique, u16 actor) {
    f32 sum;
    TObjPlayer *player;
    s32 i;

    sum = 0.0f;
    if (actor >= ARRAY_COUNT(technique_boost_tables)) {
        return sum;
    }
    for (i = 0; i < ARRAY_COUNT(technique_boost_tables[actor].boosts); i++) {
        if (technique == technique_boost_tables[actor].boosts[i].technique) {
            sum += technique_boost_tables[actor].boosts[i].amount;
        }
    }
    player = get_player_by_client_id(actor);
    if (player != NULL) {
        sum += player->get_battle_value(actor, technique);
    }
    return sum;
}

u32 get_technique_caster_flags(s32 technique, u16 actor) {
    u32 flags;
    TObjPlayer *player;
    s32 i;

    flags = 0;
    if (actor >= ARRAY_COUNT(technique_boost_tables)) {
        return 0;
    }
    for (i = 0; i < ARRAY_COUNT(technique_boost_tables[actor].boosts); i++) {
        player = get_player_by_client_id(actor);
        if (player != NULL) {
            flags += player->get_battle_value(actor, technique);
            switch (technique) {
            case TECHNIQUE_MEGID:
                if (player->get_battle_value(actor, technique) == 1.0f) {
                    flags |= 1;
                }
                break;
            }
        }
        if (technique == technique_boost_tables[actor].boosts[i].technique) {
            flags |= technique_boost_tables[actor].boosts[i].flags;
        }
    }
    return flags;
}

s32 TTecCtrl::classify_distance_band(s32 technique, s32 level, u16 slot) {
    f32 boost;

    calc_technique_parameters(technique, level, slot);
    if ((level == 0) || (level == 1)) {
        return 0;
    }
    boost = calc_technique_boost(technique, slot);
    if (boost < 1.0f) {
        return 1;
    }
    if (boost < 2.0f) {
        return 2;
    }
    return 3;
}

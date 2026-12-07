#include "pso/system/BmlAccessors.h"
#include "types.h"
#include "pso/enemy/balclaw/TObjEneBalClawClaw.h"
#include "pso/render/NinjaUtil.h"
#include "pso/render/GinjaUvScroll.h"
#include "pso/network/TLobby.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/BmlResource.h"
#include <ginja/AngleLookup.h>
#include "pso/player/LocalClientId.h"
#include "pso/enemy/BattleParamTables.h"
#include "ArrayCount.h"

static const char balclaw_body_model[] = "re6_b_bal_body.nj";
static const char balclaw_bcbody_model[] = "re6_b_bcbody.nj";
static const char balclaw_claw_body_model[] = "re6_b_claw_body.nj";
static const char balclaw_bal_attack_motion[] = "balattack_re6_b_bal_body.njm";
static const char balclaw_bal_comb_motion[] = "balcomb_re6_b_bal_body.njm";
static const char balclaw_bal_damage_motion[] = "baldamage_re6_b_bal_body.njm";
static const char balclaw_bal_die_motion[] = "baldie_re6_b_bal_body.njm";
static const char balclaw_bal_shout_motion[] = "balshout_re6_b_bal_body.njm";
static const char balclaw_bal_wait_motion[] = "balwait_re6_b_bal_body.njm";
static const char balclaw_bc_attack_motion[] = "bcattack_re6_b_bcbody.njm";
static const char balclaw_bc_damage_motion[] = "bcdamage_re6_b_bcbody.njm";
static const char balclaw_bc_die_motion[] = "bcdie_re6_b_bcbody.njm";
static const char balclaw_bc_wait_motion[] = "bcwait_re6_b_bcbody.njm";
static const char balclaw_cl_attack_motion[] = "clattack_re6_b_claw_body.njm";
static const char balclaw_cl_damage_motion[] = "cldamage_re6_b_claw_body.njm";
static const char balclaw_cl_die_motion[] = "cldie_re6_b_claw_body.njm";
static const char balclaw_cl_lturn_motion[] = "cllturn_re6_b_claw_body.njm";
static const char balclaw_cl_rturn_motion[] = "clrturn_re6_b_claw_body.njm";
static const char balclaw_cl_wait_motion[] = "clwait_re6_b_claw_body.njm";
static const char balclaw_bml[] = "bm_ene_balclaw.bml";
static const char balclaw_class_name_text[] = "TObjEneBalClaw";

static const char *balclaw_model_names[] = {
    balclaw_body_model,
    balclaw_bcbody_model,
    balclaw_claw_body_model,
    NULL,
};
static const char *balclaw_motion_names[] = {
    balclaw_bal_attack_motion,
    balclaw_bal_comb_motion,
    balclaw_bal_damage_motion,
    balclaw_bal_die_motion,
    balclaw_bal_shout_motion,
    balclaw_bal_wait_motion,
    balclaw_bc_attack_motion,
    balclaw_bc_damage_motion,
    balclaw_bc_die_motion,
    balclaw_bc_wait_motion,
    balclaw_cl_attack_motion,
    balclaw_cl_damage_motion,
    balclaw_cl_die_motion,
    balclaw_cl_lturn_motion,
    balclaw_cl_rturn_motion,
    balclaw_cl_wait_motion,
    NULL,
};
static BmlResourceDescriptor balclaw_resource_descriptor = {
    balclaw_bml, balclaw_model_names, balclaw_motion_names, 3, 16,
};
s32 balclaw_motion_model_index[16] = { 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2 };
static BalClawPartEntry balclaw_parts[7] = {
    { NULL, 0, 1, 8, 0, 1, 0 },    { NULL, 1, 1, 8, 0, 2, 0 },    { NULL, 1, 0x1D, 8, 0, 2, 0 },
    { NULL, 1, 0x27, 8, 0, 2, 0 }, { NULL, 1, 0x31, 8, 0, 2, 0 }, { NULL, 1, 0x3B, 8, 0, 2, 0 },
    { NULL, 2, 1, 8, 0, 1, 0 },
};
static s32 balclaw_part_base[4] = { 0x1C, 0x26, 0x30, 0x3A };
const char *balclaw_class_name = balclaw_class_name_text;
// inferred: per arm, the visible model nodes (NULL-terminated), filled by the loader
NJS_OBJECT *balclaw_arm_part_models[4][11];

BmlResource *balclaw_bml_resource;
s32 balclaw_last_shared_update_frame;

void TObjEneBalClaw::clear_attack_flag() {
    behavior_flags &= ~0x10000;
}

s32 TObjEneBalClaw::is_target_in_attack_range() {
    return 0;
}

void TObjEneBalClaw::run_move_action() {}

void TObjEneBalClaw::run_miss_reaction() {}

TObjEneBalClaw::TObjEneBalClaw(TObject *parent) : TObjEnemyCustom(parent) {
    m_name = balclaw_class_name;
    add_target_attributes(TARGET_ATTRIBUTE_DARK);
    actorFlags |= ACTOR_FLAG_UNTARGETABLE;
    wobble_angle = 0;
    wobble_offset = 0.0f;
    clear_attack_flag();
    behavior_flags |= 0x20000;
}

TObjEneBalClaw::~TObjEneBalClaw() {}

void TObjEneBalClaw::load_resources() {
    BalClawPartEntry *e;
    NJS_OBJECT *part;
    NJS_OBJECT *model;
    s32 k;
    s32 base;
    s32 count;
    BmlResource *p = new BmlResource(1, &balclaw_resource_descriptor, 0, 0, NULL);
    s32 j;
    s32 m;
    s32 n;
    balclaw_bml_resource = p;
    model = p->models[1].model;
    for (k = 0; k < ARRAY_COUNT(balclaw_part_base); k++) {
        base = balclaw_part_base[k];
        count = 0;
        for (j = 0; j < 10; j++) {
            part = find_model_node(model, base + j);
            if (part != NULL && !(part->evalflags & NJD_EVAL_HIDE)) {
                balclaw_arm_part_models[k][count] = part;
                count++;
            }
        }
        balclaw_arm_part_models[k][count] = NULL;
    }
    for (m = 0; m < ARRAY_COUNT(balclaw_parts); m++) {
        e = &balclaw_parts[m];
        e->plist = find_model_node(get_bml_model(balclaw_bml_resource, e->model_index), e->part_index)
                       ->chunk_model->polygon_list;
    }
    for (n = 0; n < 2; n++) {
        balclaw_body_stats_params[n] = get_battle_stats_params(31);
        balclaw_body_attack_params[n] = get_battle_attack_params(31);
        balclaw_body_resistance_params[n] = get_battle_resistance_params(31);
        balclaw_body_movement_params[n] = (BalClawBehaviorParams *)get_battle_movement_params(31);
    }
    for (n = 0; n < 1; n++) {
        balclaw_claw_stats_params[n] = get_battle_stats_params(32);
        balclaw_claw_attack_params[n] = get_battle_attack_params(32);
        balclaw_claw_resistance_params[n] = get_battle_resistance_params(32);
        balclaw_claw_movement_params[n] = (BalClawBehaviorParams *)get_battle_movement_params(32);
    }
}

void TObjEneBalClaw::free_resources() {
    if (balclaw_bml_resource != NULL) {
        delete balclaw_bml_resource;
        balclaw_bml_resource = NULL;
    }
}

void TObjEneBalClaw::run_hit_reaction() {
    set_state(MODE_DAMAGE);
    behavior_flags |= 1;
}

void TObjEneBalClaw::update_claw_angle() {
    f32 height;
    f32 low;

    if (!(actorFlags & ACTOR_FLAG_DEAD)) {
        bodies->flags &= ~(COLLISION_BODY_LOW | COLLISION_BODY_HIGH);
        if (behavior_flags & 0x10000) {
            if (hover_height < hover_height_max) {
                hover_height += 1.0f;
                return;
            }
            hover_height = hover_height_max;
            bodies->flags |= COLLISION_BODY_HIGH;
            return;
        }
        height = hover_height;
        low = hover_height_min;
        if (height > low) {
            hover_height = height - 1.0f;
            return;
        }
        hover_height = low;
        bodies->flags |= COLLISION_BODY_LOW;
    }
}

void TObjEneBalClaw::update_wobble() {
    if (behavior_flags & 0x20000) {
        wobble_angle += 0x200;
        wobble_offset = 5.0f * sin_table_lookup(wobble_angle);
        return;
    }
    wobble_offset = (wobble_offset - 0.2f > 0.0f) ? wobble_offset - 0.2f : 0.0f;
}

void TObjEneBalClaw::render_scaled(s32 shadow) {
    f32 a;
    f32 t;
    if (!(actorFlags & ACTOR_FLAG_DEAD) && shadow != 0) {
        a = hover_height_min;
        t = 1.0f - (0.5f * ((hover_height + wobble_offset) - a)) * (1.0f / (hover_height_max - a));
        Vec v = { 0.0f, 0.0f, 0.0f };
        v.x = t;
        v.y = t;
        v.z = t;
        draw_ground_shadow(&v, 0);
    }
}

void TObjEneBalClaw::scroll_part_uvs() {
    s32 i;
    if (balclaw_last_shared_update_frame != actor_frame_tick) {
        balclaw_last_shared_update_frame = actor_frame_tick;
        for (i = 0; i < ARRAY_COUNT(balclaw_parts); i++) {
            BalClawPartEntry *e = &balclaw_parts[i];
            scroll_chunk_plist_uvs(e->plist, e->uv_scroll_u, e->uv_scroll_v, e->texture_id);
        }
    }
}

#include "pso/enemy/berura/BeruraData.h"
#include "pso/system/memory.h"
#include "pso/render/StripBufferPair.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/system/memory.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "types.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/npc/NpcAnimationBinding.h"
#include "pso/system/AreaSound.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/system/GameModeQueries.h"
#include "pso/system/SoundEffect.h"
#include <ginja/ChunkModelDraw.h>
#include <ginja/MatrixStack.h>
#include "pso/enemy/berura/TObjEneRe7Berura.h"
#include "AngleUnits.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/AngleLookup.h>
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/NinjaTypes.h"
#include <ginja/ChunkModelNodeCallback.h>
#include "pso/boss/volopt/EnemyEffectHelpers.h"
#include "pso/system/vector.h"
#include "pso/animation/SampledMotionPoints.h"
#include "pso/math/FloatRounding.h"
#include "pso/effect/TAttackTrace.h"
#include "pso/enemy/berura/TObjEneRe7BeruraPunch.h"
#include <ginja/MotionContext.h>
#include "pso/render/NinjaUtil.h"
#include "pso/boss/volopt/TBoss3Volopt.h"
#include "pso/network/TLobby.h"
#include "pso/enemy/deldepth/DelDepthData.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/audio/SoundRequests.h"
#include <ginja/MatrixVector.h>
#include "pso/map/CsnQuery.h"
#include <ginja/MatrixReflect.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixOps.h>
#include <ginja/DebugFont.h>
#include "pso/render/model_render_state.h"
#include "pso/render/render_util.h"
#include "pso/boss/derolle/TObjBoss2Tunnel_Snapshot.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/render/StripBufferPair.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/TDeadSpot.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/system/task/TMainTask.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/enemy/EnemyStateEvent.h"
#include "pso/enemy/EnemyRtIndex.h"
extern "C" {
player_stats *re7_berura_stat_handle_table[1];
ActorParamBlock *re7_berura_shared_object_handles[1];
void *re7_berura_handler_table_a[1];
BmlResource *re7_berura_shared_resource;
s32 re7_berura_demo_state;
// the render flags demo_frame_callback/advance_state save while one node draws with 0x8000 cleared (name inferred)
s32 berura_node_saved_render_flags;
Vec *re7_berura_demo_camera_ptr;
s32 berura_demo_flag;
s32 re7_berura_demo_flag;
MaterialShadeFade *re7_berura_demo_target;
u8 *re7_berura_static_buffer;
s32 *berura_node_matrix_ptr_a;
s16 *berura_node_matrix_ptr_b;
StripBufferPair *belra_uv_animation_buffer;
s32 berura_attack_node_range_start;
s32 berura_attack_node_range_end;
GC_Mtx *re7_berura_node_matrix_cursor;
Vec *berura_attack_node_vec_ptr;
SampledMotionPoints *belra_trail_buffer;
extern TObjMotionAction re7_berura_animation_definitions[];
}

extern AttackParams *re7_berura_attack_stat_handles[];

extern const NpcAnimationBinding ene_re7_berura_attack_def;
// The lobby table ids load_static_resources registers: base stats
// (register_boss), resistances (register_object), lobby parameters
// (dispatch_shared_handler_a); see TObjEneDD::reset_hp. Names inferred.
const s32 berura_base_stat_ids[1] = { 14 };
const s32 berura_resist_stat_ids[1] = { 14 };
const s32 berura_lobby_param_ids[1] = { 14 };

EnemyMoveParams berura_init_params = { 225.0f, 0.0f, 0x600, { 0, 0, 0, 0 } };

// the collision body init_enemy hands init_model (name inferred)
CollisionBody berura_collision_body = {
    { 0.0f, 0.0f, 0.0f },
    8.0f,
    0.0f,
    COLLISION_SHAPE_SPHERE,
    COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY,
    { 0.0f, 0.0f, 0.0f },
    0.0f,
};

const char *bm_ene_re7_berura_model_names[2] = {
    "re7_b_bell_body.nj",
    NULL,
};

const char *bm_ene_re7_berura_motion_names[9] = {
    "attack_re7_b_body.njm",  "damege_re7_b_body.njm", "die_re7_b_body.njm",
    "lattack_re7_b_body.njm", "memai_re7_b_body.njm",  "rattack_re7_b_body.njm",
    "wait_re7_b_body.njm",    "walk_re7_b_body.njm",   NULL,
};

BmlResourceDescriptor ene_berura_bml_descriptor = {
    "bm_ene_re7_berura.bml", bm_ene_re7_berura_model_names, bm_ene_re7_berura_motion_names, 1, 8,
};

// inferred: .sdata pointer to the "TObjEneRe7Berura" class-name string, stored in m_name by the constructor
const char *re7_berura_name = "TObjEneRe7Berura";

TObjMotionAction re7_berura_animation_definitions[8] = {
    { MOTION_MODE_LOOP, 0, 6, 0.8f, 0 },  { MOTION_MODE_LOOP, 0, 7, 0.8f, 0 },  { MOTION_MODE_ONCE, 0, 0, 0.8f, 0 },
    { MOTION_MODE_CHAIN, 0, 3, 0.8f, 0 }, { MOTION_MODE_CHAIN, 0, 5, 0.8f, 0 }, { MOTION_MODE_LOOP, 0, 4, 0.8f, 0 },
    { MOTION_MODE_ONCE, 0, 1, 0.8f, 0 },  { MOTION_MODE_ONCE, 0, 2, 0.8f, 0 },
};

const NpcAnimationBinding ene_re7_berura_attack_def = { NULL, re7_berura_animation_definitions, 0, 1, 9 };

// the scale render hands draw_ground_shadow (name inferred)
extern const Vec berura_shadow_scale = { 2.0f, 1.0f, 2.0f };

f32 re7_berura_zero_vector[3]; // zeroed by the resource loader, never read
AttackParams *re7_berura_attack_stat_handles[2];
TObjEneRe7BeruraPart re7_berura_detached_part_states[2];

void TObjEneRe7BeruraPart::hide() {
    first_object->evalflags |= NJD_EVAL_HIDE;
    last_object->evalflags |= NJD_EVAL_HIDE;
}

void TObjEneRe7BeruraPart::show() {
    first_object->evalflags &= ~NJD_EVAL_HIDE;
    last_object->evalflags &= ~NJD_EVAL_HIDE;
}

void TObjEneRe7Berura::load_static_resources() {
    s32 pair[4];
    Vec vecs[4];
    BmlResource *r;
    NJS_OBJECT *m;
    u8 *buf;
    s32 i;
    void *p;
    if (TObjEneDD::check_v2_mode()) {
        r = load_enemy_bml_resource_named(&ene_berura_bml_descriptor, "bm_ene_re7_berura_a.bml");
    } else {
        r = load_enemy_bml_resource(&ene_berura_bml_descriptor);
    }
    re7_berura_shared_resource = r;
    re7_berura_zero_vector[0] = 0.0f;
    re7_berura_zero_vector[1] = 0.0f;
    re7_berura_zero_vector[2] = 0.0f;
    re7_berura_demo_state = 0;
    berura_node_saved_render_flags = 0;
    re7_berura_demo_camera_ptr = 0;
    berura_demo_flag = 0;
    re7_berura_demo_flag = 0;
    re7_berura_demo_target = 0;
    m = r->models->model;
    buf = new u8[1632];
    re7_berura_static_buffer = buf;
    re7_berura_detached_part_states[0].node_matrices = reinterpret_cast<GC_Mtx *>(buf);
    re7_berura_detached_part_states[1].node_matrices = reinterpret_cast<GC_Mtx *>(buf) + 17;
    re7_berura_detached_part_states[0].first_node = 33;
    re7_berura_detached_part_states[0].last_node = 49;
    re7_berura_detached_part_states[1].first_node = 56;
    re7_berura_detached_part_states[1].last_node = 72;
    re7_berura_detached_part_states[0].action = 3;
    re7_berura_detached_part_states[0].emit_end_frame = 20.0f;
    re7_berura_detached_part_states[0].launch_frame = 30.0f;
    re7_berura_detached_part_states[1].action = 4;
    re7_berura_detached_part_states[1].emit_end_frame = 19.0f;
    re7_berura_detached_part_states[1].launch_frame = 29.0f;
    for (i = 0; i < 2; i++) {
        TObjEneRe7BeruraPart *e = &re7_berura_detached_part_states[i];
        NJS_MOTION *ent =
            re7_berura_shared_resource->motions[re7_berura_animation_definitions[e->action].motion].motion;
        set_motion_packed_rotation();
        bind_motion_context(ent, e->launch_frame);
        TObjEneRe7Berura::capture_arm_matrices(m, e);
        clear_motion_packed_rotation();
        e->first_object = find_model_node(m, e->first_node);
        e->last_object = find_model_node(m, e->last_node);
        e->object.evalflags = NJD_EVAL_UNIT_POS | NJD_EVAL_UNIT_ANG | NJD_EVAL_UNIT_SCL;
        e->object.model = e->first_object->model;
        e->object.pos[0] = 0.0f;
        e->object.pos[1] = 0.0f;
        e->object.pos[2] = 0.0f;
        e->object.ang[0] = 0;
        e->object.ang[1] = 0;
        e->object.ang[2] = 0;
        e->object.scl[0] = 1.0f;
        e->object.scl[1] = 1.0f;
        e->object.scl[2] = 1.0f;
        e->object.child = e->first_object->child;
        e->object.sibling = 0;
    }
    berura_node_matrix_ptr_a = (s32 *)(find_model_node(m, 2)->chunk_model->polygon_list + 4);
    berura_node_matrix_ptr_b = find_model_node(m, 1)->chunk_model->polygon_list + 4;
    belra_uv_animation_buffer = new StripBufferPair(re7_berura_shared_resource->models->model, 2);
    SampledMotionPoints *sampled = new SampledMotionPoints(4, 14.0f, 17.0f, 0.8f);
    belra_trail_buffer = sampled;
    pair[0] = 46;
    pair[1] = 46;
    pair[2] = 69;
    pair[3] = 69;
    for (i = 0; i < ARRAY_COUNT(vecs); i++) {
        vecs[i].x = 0.0f;
        vecs[i].y = 0.0f;
        vecs[i].z = 0.0f;
    }
    vecs[0].x = 10.0f;
    vecs[2].x = 10.0f;
    sampled->sample(
        (NJS_OBJECT *)re7_berura_shared_resource->models->model,
        (NJS_MOTION *)re7_berura_shared_resource->motions[re7_berura_animation_definitions[2].motion].motion, pair,
        vecs);
    for (i = 0; i < 1; i++) {
        re7_berura_stat_handle_table[i] = register_boss(berura_base_stat_ids[i]);
    }
    for (s32 j = 0; j < 2; j++) {
        re7_berura_attack_stat_handles[j] = dispatch_shared_handler_b(berura_attack_stat_ids[j]);
    }
    for (i = 0; i < 1; i++) {
        re7_berura_shared_object_handles[i] = register_object(berura_resist_stat_ids[i]);
    }
    for (i = 0; i < 1; i++) {
        re7_berura_handler_table_a[i] = dispatch_shared_handler_a(berura_lobby_param_ids[i]);
    }
    {
        NpcAnimationBinding atk = ene_re7_berura_attack_def;
        atk.motions = re7_berura_shared_resource->motions;
        TObjNpcEnemy::register_animated_chunk(0x15, re7_berura_shared_resource->models->model,
                                              re7_berura_shared_resource->models->texlist, &atk, 8.0f, 0.0f);
    }
}

void *TObjEneRe7Berura::create(EnemyPlacement *set_data) {
    return new TObjEneRe7Berura(tl_04, set_data);
}

void TObjEneRe7Berura::destroy_children() {
    if (belra_trail_buffer != NULL) {
        delete belra_trail_buffer;
        belra_trail_buffer = NULL;
    }
    if (belra_uv_animation_buffer != NULL) {
        delete belra_uv_animation_buffer;
        belra_uv_animation_buffer = NULL;
    }
    if (re7_berura_static_buffer != NULL) {
        delete[] re7_berura_static_buffer;
        re7_berura_static_buffer = NULL;
    }
    if (re7_berura_shared_resource != NULL) {
        delete re7_berura_shared_resource;
        re7_berura_shared_resource = NULL;
    }
}

TObjEneRe7Berura::TObjEneRe7Berura(TObject *parent, EnemyPlacement *set_data) : TObjEneDD_ST(parent) {
    m_name = re7_berura_name;
    invoke_initialization_hook(set_data);
    apply_parameters();
    init_enemy();
}

void TObjEneRe7Berura::init_enemy() {
    s32 i;
    s32 j;
    init_position_vectors();
    model = re7_berura_shared_resource->models->model;
    texlist = re7_berura_shared_resource->models->texlist;
    init_model(&berura_collision_body, 1);
    set_action_table(re7_berura_animation_definitions);
    set_motion_list(re7_berura_shared_resource->motions);
    requested_action = 0;
    set_animation(requested_action);
    set_requested_action(requested_action);
    reset_hp(re7_berura_stat_handle_table[re7_berura_base_stat_rows[0]],
             re7_berura_attack_stat_handles[re7_berura_attack_stat_rows[0]],
             re7_berura_shared_object_handles[re7_berura_resist_stat_rows[0]]);
    add_dark_attribute();
    movementParameters = &berura_init_params;
    initialize_enemy_state(RT_INDEX_DARK_BELRA);
    wall_reach = 10.0f;
    enemy_init_acquire_period(60);
    enemy_init_validate_period(60);
    status_flags = 0;
    node2_color = -1;
    node1_color = 0xFF000000;
    texture_scroll_speed = 0;
    texture_scroll = 0;
    dizzy_level = 1;
    body_fade.reset_color();
    current_arm = 1;
    punch = spawn_punch();
    arm_fade.reset_color();
    if (TObjEneDD::check_v2_mode()) {
        arm_fade.set_rate_from_divisor(10);
    }
    for (i = 0; i < 2; i++) {
        arm_flags[i] = 0;
        VecCopy(&hand_positions[i], &position);
        hand_emitters[i] = 0;
    }
    attack_trails[0] = TAttackTraceStrip::create(0xFF00FF00, 0xA0703030);
    attack_trails[1] = TAttackTraceStrip::create(0xFF00FF00, 0xA0703030);
    for (j = 0; j < ARRAY_COUNT(camera_fades); j++) {
        camera_fades[j].activate_and_dispatch();
    }
    turn_limit = 0;
    turn_total = 0;
    step = 0;
    counter = 0;
    target_angle = 0;
    mode_turn_limit = 0;
    accum = 0.0f;
    emit_end_frame = 0.0f;
    walk_dir.x = 0.0f;
    walk_dir.y = 0.0f;
    walk_dir.z = 0.0f;
    set_intangible();
    mode = BERURA_STATE_INIT;
    dispatch_action(mode, ENEMY_STATE_ENTER);
}

TObjEneRe7Berura::~TObjEneRe7Berura() {
    s32 i;
    destroy_parts();
    for (i = 0; i < 2; i++) {
        if (attack_trails[i] != 0) {
            delete attack_trails[i];
            attack_trails[i] = 0;
        }
    }
    if (punch != 0) {
        punch->queue_destruction();
        punch = 0;
    }
    free_collision_body_parts(this);
}

void TObjEneRe7Berura::run_task() {
    if (check_demo_mode()) {
        run_demo_task();
        return;
    }
    if (update_status_effects() != 4) {
        update_action_state();
        texture_scroll = texture_scroll + texture_scroll_speed;
        texture_scroll = (u8)texture_scroll;
    }
    update_collision_center();
    submit_default_cursor_candidate();
    render_minimap_dot();
}

void TObjEneRe7Berura::refresh_target() {}

void TObjEneRe7Berura::run_death_reaction() {
    if (mode != BERURA_STATE_DEATH) {
        transition_enemy_state(BERURA_STATE_DEATH);
    }
}

void TObjEneRe7Berura::run_hit_reaction() {
    if ((status_flags & BERURA_NO_FLINCH) || ((s32)(referenceHp - hp) < (s32)((s16)hpmax / 5))) {
        clear_attack_receipts();
        return;
    }
    if ((s16)mode != BERURA_STATE_DAMAGE) {
        transition_enemy_state(BERURA_STATE_DAMAGE);
    }
}

void TObjEneRe7Berura::run_miss_reaction() {}

void TObjEneRe7Berura::update_collision_center() {
    body_center.x = position.x;
    body_center.y = 20.0f + position.y;
    body_center.z = position.z;
    VecCopy(&center, &body_center);
}

void TObjEneRe7Berura::update_body_colliders() {
    bodies->offset.y = body_center.y - position.y;
}

void TObjEneRe7Berura::apply_parameters() {}

s32 TObjEneRe7Berura::acquire_target_in_view() {
    Vec v;
    s32 n;
    TObjPlayer *p;
    u16 id;
    s32 i;
    f32 c;
    f32 s;
    f32 limit;
    f32 d;
    f32 best;
    best = 0.0f;
    id = NO_ENTITY_ID;
    limit = cos_table_lookup(ANGLE_DEGREES(15));
    s = sin_table_lookup(rotation.y);
    c = cos_table_lookup(rotation.y);
    n = TLobby::get_game_mode();
    for (i = 0; i < n; i++) {
        p = TObjPlayer::get_player_data(i);
        if (p->is_alive()) {
            VecCopy(&v, &p->position);
            subtract_vector(&v, &body_center);
            v.y = 0.0f;
            d = normalize_vector_xz((&v));
            if (d < 400.0f && d > best && __fmadds(s, v.x, c * v.z) > limit &&
                csnLookAt(&body_center, &p->body_center) == 0) {
                id = p->get_entity_id();
                best = d;
            }
        }
    }
    if (id != NO_ENTITY_ID) {
        enemy_set_target_id(id);
        return 1;
    }
    return 0;
}

s32 TObjEneRe7Berura::is_arm_ready() {
    return !(arm_flags[current_arm] & BERURA_ARM_FLYING);
}

s32 TObjEneRe7Berura::collect_node_matrices(NJS_OBJECT *obj, s32 idx) {
    Mtx34 m;
    u32 flags;
    do {
        push_matrix();
        compose_motion_node_matrix(obj);
        flags = obj->evalflags;
        if (idx == berura_attack_node_range_start) {
            berura_attack_node_vec_ptr->x = 0.0f;
            berura_attack_node_vec_ptr->y = 0.0f;
            berura_attack_node_vec_ptr->z = 0.0f;
            matrix_mult_vec(NULL, berura_attack_node_vec_ptr, berura_attack_node_vec_ptr);
            berura_attack_node_vec_ptr->y += -4.0f;
            berura_attack_node_vec_ptr->z += 20.0f;
            get_current_matrix(&m);
            push_matrix_from(identity_matrix);
            translate_matrix(0, -berura_attack_node_vec_ptr->x, -berura_attack_node_vec_ptr->y,
                             -berura_attack_node_vec_ptr->z);
            ::concat_matrix(NULL, m);
            get_current_matrix(&m);
            pop_matrix();
            ::copy_matrix(NULL, m);
        }
        if (idx >= berura_attack_node_range_start && idx <= berura_attack_node_range_end) {
            get_current_matrix(re7_berura_node_matrix_cursor++);
        }
        idx++;
        if (!(flags & NJD_EVAL_BREAK)) {
            idx = TObjEneRe7Berura::collect_node_matrices(obj->child, idx);
        }
        pop_matrix();
        obj = obj->sibling;
    } while (obj != NULL);
    return idx;
}

void TObjEneRe7Berura::capture_arm_matrices(NJS_OBJECT *root, TObjEneRe7BeruraPart *arm) {
    re7_berura_node_matrix_cursor = arm->node_matrices;
    berura_attack_node_range_start = arm->first_node;
    berura_attack_node_range_end = arm->last_node;
    berura_attack_node_vec_ptr = &arm->launch_offset;
    push_matrix_from(identity_matrix);
    collect_node_matrices(root, 0);
    pop_matrix();
}

void TObjEneRe7Berura::draw_node_tree(NJS_OBJECT *obj) {
    u32 flags;
    GC_Mtx *matrix;

    do {
        push_matrix();
        matrix = re7_berura_node_matrix_cursor;
        re7_berura_node_matrix_cursor = matrix + 1;
        ::concat_matrix(NULL, *matrix);
        flags = obj->evalflags;
        if (!(flags & NJD_EVAL_HIDE)) {
            draw_chunk_model(obj->model);
        }
        pop_matrix();
        if (!(flags & NJD_EVAL_BREAK)) {
            draw_node_tree(obj->child);
        }
        obj = obj->sibling;
    } while (obj != NULL);
}

void TObjEneRe7Berura::draw_saved_node_tree(NJS_OBJECT *obj, GC_Mtx *matrices) {
    re7_berura_node_matrix_cursor = matrices;
    draw_node_tree(obj);
}

void TObjEneRe7Berura::draw_arm(s32 arm) {
    TObjEneRe7BeruraPart *part;

    set_texture_list(re7_berura_shared_resource->models->texlist);
    part = &re7_berura_detached_part_states[arm];
    draw_saved_node_tree(&part->object, part->node_matrices);
}

s32 TObjEneRe7Berura::get_turn_limit() {
    return this->dizzy_level << 15;
}

void TObjEneRe7Berura::reset_turn_total() {
    this->turn_limit = get_turn_limit();
    this->turn_total = 0;
}

s32 TObjEneRe7Berura::step_toward_target(s32 angle, s32 max_step) {
    s32 total_pos;
    s32 total_neg;
    s32 diff;
    s32 reached;

    reached = 0;
    diff = angle_diff_s16(this->rotation.y, angle);
    if (diff > max_step) {
        this->rotation.y += max_step;
        total_pos = this->turn_total;
        if (total_pos < 0) {
            this->turn_total = 0;
        } else {
            this->turn_total = total_pos + max_step;
        }
    } else if (diff < -max_step) {
        this->rotation.y -= max_step;
        total_neg = this->turn_total;
        if (total_neg > 0) {
            this->turn_total = 0;
        } else {
            this->turn_total = total_neg - max_step;
        }
    } else {
        this->rotation.y = angle;
        reached = 1;
    }
    return reached;
}

s32 TObjEneRe7Berura::is_over_limit() {
    int over;
    s32 total;
    s32 limit;

    total = this->turn_total;
    over = 0;
    limit = this->turn_limit;
    if ((total >= limit) || (total <= -limit)) {
        over = 1;
    }
    return (u8)over;
}

s32 TObjEneRe7Berura::get_dizzy_duration() {
    return dizzy_level * 150;
}

void TObjEneRe7Berura::clear_arm_flying() {
    arm_flags[current_arm] &= ~BERURA_ARM_FLYING;
}

void TObjEneRe7Berura::destroy_parts() {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (hand_emitters[i] != 0) {
            hand_emitters[i]->queue_destruction();
            hand_emitters[i] = 0;
        }
    }
}

void TObjEneRe7Berura::reload_stats_from_tables() {
    this->reload_stats_keep_hp_tp(re7_berura_stat_handle_table[re7_berura_base_stat_rows[1]],
                                  re7_berura_attack_stat_handles[re7_berura_attack_stat_rows[1]],
                                  re7_berura_shared_object_handles[re7_berura_resist_stat_rows[1]]);
}

void TObjEneRe7Berura::reload_base_stats() {
    reload_stats_keep_hp_tp(re7_berura_stat_handle_table[re7_berura_base_stat_rows[0]],
                            re7_berura_attack_stat_handles[re7_berura_attack_stat_rows[0]],
                            re7_berura_shared_object_handles[re7_berura_resist_stat_rows[0]]);
}

void TObjEneRe7Berura::play_band_sound() {
    if (is_passing_frame(4.0f) || is_passing_frame(20.0f)) {
        play_sound_effect(remap_sound_for_area(0x4003BC1F), &position, 0, 0);
    }
}

s32 TObjEneRe7Berura::check_death_trigger() {
    if (is_confused()) {
        transition_enemy_state((s16)BERURA_STATE_CONFUSED);
        return 1;
    }
    return 0;
}

void TObjEneRe7Berura::dispatch_action(u32 state, s32 reason) {
    switch (state) {
    case BERURA_STATE_INIT:
        handle_message_transition(reason);
        return;
    case BERURA_STATE_FADE_IN:
        state_attack(reason);
        return;
    case BERURA_STATE_EMERGE:
        update_emerge_state(reason);
        return;
    case BERURA_STATE_HIDDEN:
        update_hidden_state(reason);
        return;
    case BERURA_STATE_NO_TARGET:
        handle_state(reason);
        return;
    case BERURA_STATE_WALK:
        update_walk_state(reason);
        return;
    case BERURA_STATE_PUNCH:
        update_punch_state(reason);
        return;
    case BERURA_STATE_MELEE:
        update_melee_state(reason);
        return;
    case BERURA_STATE_DIZZY:
        run_flash_warning_state(reason);
        return;
    case BERURA_STATE_CONFUSED:
        state_patrol(reason);
        return;
    case BERURA_STATE_DAMAGE:
        update_damage_state(reason);
        return;
    case BERURA_STATE_DEATH:
        update_death_state(reason);
    default:
        return;
    }
}

void TObjEneRe7Berura::handle_message_transition(s32 msg) {
    switch (msg) {
    case ENEMY_STATE_UPDATE:
        return;
    case ENEMY_STATE_DECIDE:
        transition_enemy_state((s16)BERURA_STATE_FADE_IN);
        break;
    }
}

void TObjEneRe7Berura::state_attack(s32 reason) {
    s32 flags;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        set_intangible();
        flags = status_flags;
        status_flags = flags & ~(BERURA_HIDDEN | BERURA_NO_FLINCH);
        status_flags = status_flags | BERURA_BODY_FADE;
        this->set_next_mode(BERURA_STATE_EMERGE);
        body_fade.start_fade_in();
        play_area_se_with_particle(&position);
        reset_turn_total();
        return;
    case ENEMY_STATE_DECIDE:
        if (body_fade.advance_toward_max() != 0) {
            transition_enemy_state((s16)BERURA_STATE_EMERGE);
        }
        return;
    case ENEMY_STATE_UPDATE:
        update_ground_contact();
        update_body_colliders();
        return;
    case ENEMY_STATE_LEAVE:
        status_flags &= ~BERURA_BODY_FADE;
        break;
    }
}

void TObjEneRe7Berura::update_emerge_state(s32 reason) {
    s32 fade_bits;
    s32 fade_bits_2;
    s32 alpha;
    s32 grey;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        set_intangible();
        status_flags &= ~(BERURA_HIDDEN | BERURA_BODY_FADE | BERURA_NO_FLINCH);
        set_next_mode(BERURA_STATE_WALK);
        node2_color = 0xFFFFFFU;
        node1_color = 0xFF000000;
        texture_scroll_speed = 0;
        step = BERURA_EMERGE_STEP_WAIT_FOR_TARGET;
        accum = 0.0f;
        counter = 0;
        break;
    case ENEMY_STATE_DECIDE:
        if (((counter & 7) == 7) && (check_death_trigger() == 0)) {
            transition_enemy_state(BERURA_STATE_WALK);
        }
        break;
    case ENEMY_STATE_UPDATE:
        switch (step) {
        case BERURA_EMERGE_STEP_WAIT_FOR_TARGET:
            if (update_linked_position(400.0f) != 0) {
                step = BERURA_EMERGE_STEP_FADE_IN;
                enemy_copy_target_destination();
                update_velocity();
            }
            break;
        case BERURA_EMERGE_STEP_FADE_IN:
            fade_bits = counter;
            if (!(fade_bits & 1)) {
                alpha = node2_color >> 24U;
                alpha += 0x20;
                if (alpha >= 0xFF) {
                    counter = fade_bits | 1;
                    alpha = 0xFF;
                }
                node2_color = (alpha << 24) | (node2_color & 0xFFFFFF);
            }
            if (!(counter & 2)) {
                accum += 0.5f;
                texture_scroll_speed = floor_to_float(accum);
                if (texture_scroll_speed >= 12) {
                    counter = counter | 2;
                    texture_scroll_speed = 12;
                }
            }
            fade_bits_2 = counter;
            if (!(fade_bits_2 & 4)) {
                grey = node1_color & 0xFF;
                grey += 32;
                if (grey >= 0xFF) {
                    counter = fade_bits_2 | 4;
                    grey = 0xFF;
                }
                node1_color = grey | ((grey << 16) | 0xFF000000 | (grey << 8));
            }
            play_persistent_sound(remap_sound_for_area(0x4003C61E), this, &position, 0, 0);
            play_effect_if_v2(-0x100);
            break;
        }
        update_ground_contact();
        check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        node2_color = -1;
        texture_scroll_speed = 12;
        clear_intangible();
        break;
    }
}

void TObjEneRe7Berura::update_hidden_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        set_intangible();
        status_flags &= ~(BERURA_BODY_FADE | BERURA_NO_FLINCH);
        status_flags |= BERURA_HIDDEN;
        set_next_mode(BERURA_STATE_HIDDEN);
        VecCopy(&position, &home_position);
        VecCopy(&prev_position, &position);
        VecCopy(&body_center, &position);
        node2_color = -1;
        node1_color = 0xFF000000;
        dizzy_level = 1;
        body_fade.reset_color();
        current_arm = 1;
        reset_turn_total();
        return;
    case ENEMY_STATE_DECIDE:
        if (update_linked_position(400.0f) != 0) {
            transition_enemy_state(BERURA_STATE_FADE_IN);
        }
    case ENEMY_STATE_LEAVE:
    case ENEMY_STATE_UPDATE:
        return;
    }
}

void TObjEneRe7Berura::handle_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 0;
        set_intangible();
        status_flags &= ~(BERURA_HIDDEN | BERURA_BODY_FADE | BERURA_NO_FLINCH);
        set_next_mode(BERURA_STATE_NO_TARGET);
        step = BERURA_NO_TARGET_STEP_WAIT_FOR_TARGET;
        counter = 0;
        return;
    case ENEMY_STATE_DECIDE:
        if (check_death_trigger() == 0) {
            if (step == BERURA_NO_TARGET_STEP_TARGET_FOUND) {
                transition_enemy_state(BERURA_STATE_WALK);
            } else if (step == BERURA_NO_TARGET_STEP_FADED_OUT) {
                transition_enemy_state(BERURA_STATE_HIDDEN);
            }
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (step) {
        case BERURA_NO_TARGET_STEP_WAIT_FOR_TARGET:
            if (update_linked_position(400.0f) != 0) {
                enemy_copy_target_destination();
                update_velocity();
                step = BERURA_NO_TARGET_STEP_TARGET_FOUND;
            } else {
                counter = counter + 1;
                if (counter > 60) {
                    counter = 0;
                    step = BERURA_NO_TARGET_STEP_FADE_OUT;
                    body_fade.reset_color();
                    status_flags |= BERURA_BODY_FADE;
                }
            }
            break;
        case BERURA_NO_TARGET_STEP_FADE_OUT:
            if (body_fade.decay_value_toward_floor() != 0) {
                step = BERURA_NO_TARGET_STEP_FADED_OUT;
            }
            break;
        }
        update_ground_contact();
        check_collisions();
        break;
    }
}

void TObjEneRe7Berura::update_walk_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        clear_intangible();
        status_flags &= ~(BERURA_HIDDEN | BERURA_BODY_FADE | BERURA_NO_FLINCH);
        set_next_mode(BERURA_STATE_WALK);
        step = 0;
        target_angle = 0;
        counter = BERURA_WALK_STEP_PICK_DIRECTION;
        accum = 0.0f;
        walk_dir.x = 0.0f;
        walk_dir.y = 0.0f;
        walk_dir.z = 0.0f;
        return;
    case ENEMY_STATE_DECIDE:
        if (check_death_trigger() == 0) {
            if (current_target == NULL) {
                transition_enemy_state(BERURA_STATE_NO_TARGET);
            } else if (destination_distance <= 30.0f) {
                transition_enemy_state(BERURA_STATE_MELEE);
            } else if (counter == BERURA_WALK_STEP_TARGET_IN_VIEW) {
                transition_enemy_state(BERURA_STATE_PUNCH);
            } else if (is_over_limit()) {
                transition_enemy_state(BERURA_STATE_DIZZY);
            }
        }
        break;
    case ENEMY_STATE_LEAVE:
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        play_band_sound();
        if (update_linked_position(400.0f) != 0) {
            enemy_copy_target_destination();
            update_velocity();
        }
        switch (counter) {
        case BERURA_WALK_STEP_PICK_DIRECTION:
            if (enemy_has_live_target() != 0) {
                target_angle =
                    (s32)(u16)(s32)(RADIANS_TO_ANGLE * atan2_float(destination_direction.x, destination_direction.z));
            } else {
                target_angle = rotation.y;
            }
            counter = BERURA_WALK_STEP_TURN;
        case BERURA_WALK_STEP_TURN:
            if (step_toward_target(target_angle, 0x100) != 0) {
                counter = BERURA_WALK_STEP_WALK;
                walk_dir.x = sin_table_lookup(rotation.y);
                walk_dir.z = cos_table_lookup(rotation.y);
                reset_turn_total();
            }
            update_ground_contact();
            break;
        case BERURA_WALK_STEP_WALK:
            if (TObjEneDD::check_v2_mode()) {
                if (acquire_target_in_view() != 0) {
                    enemy_copy_target_destination();
                    update_velocity();
                    counter = BERURA_WALK_STEP_TARGET_IN_VIEW;
                } else {
                    if (enemy_has_live_target() != 0) {
                        target_angle = (s32)(u16)(s32)(RADIANS_TO_ANGLE *
                                                       atan2_float(destination_direction.x, destination_direction.z));
                    } else {
                        target_angle = rotation.y;
                    }
                    step_toward_target(target_angle, 0x100);
                }
            } else {
                accum += 0.28f;
                if (accum >= 20.0f) {
                    accum = 0.0f;
                    step = step + 1;
                    if ((step >= 2) && (destination_distance > 80.0f) && is_arm_ready() &&
                        (acquire_target_in_view() != 0)) {
                        step = 0;
                        enemy_copy_target_destination();
                        update_velocity();
                        counter = BERURA_WALK_STEP_TARGET_IN_VIEW;
                    } else {
                        counter = BERURA_WALK_STEP_PICK_DIRECTION;
                    }
                }
                move_clamped_on_ground(walk_dir.x, walk_dir.z, 0.28f);
            }
            break;
        }
        check_collisions();
        break;
    }
}

void TObjEneRe7Berura::update_punch_state(s32 reason) {
    Vec v;
    TObjEneRe7BeruraPart *t;
    s32 ok;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        clear_intangible();
        status_flags &= ~(BERURA_HIDDEN | BERURA_BODY_FADE);
        status_flags |= BERURA_NO_FLINCH;
        set_next_mode(BERURA_STATE_PUNCH);
        t = &re7_berura_detached_part_states[current_arm];
        requested_action = t->action;
        accum = t->launch_frame;
        emit_end_frame = t->emit_end_frame;
        step = BERURA_PUNCH_STEP_WIND_UP;
        for (s32 i = 0; i < 2; i++) {
            hand_emitters[i] = 0;
        }
        if (TObjEneDD::check_v2_mode()) {
            re7_berura_animation_definitions[4].speed = 2.0f;
            re7_berura_animation_definitions[3].speed = 2.0f;
        } else {
            re7_berura_animation_definitions[4].speed = 0.8f;
            re7_berura_animation_definitions[3].speed = 0.8f;
        }
        play_sound_effect(remap_sound_for_area(0x4003BC20), &position, 0, 0);
        play_effect_if_v2(-0x100);
        break;
    case ENEMY_STATE_DECIDE:
        if (step == BERURA_PUNCH_STEP_DONE && check_death_trigger() == 0) {
            transition_enemy_state(BERURA_STATE_WALK);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (step) {
        case BERURA_PUNCH_STEP_WIND_UP:
            ok = 1;
            for (s32 i = 0; i < 2; i++) {
                if (hand_emitters[i] == 0) {
                    hand_emitters[i] = create_particle_emitter(&body_center, 220);
                    if (hand_emitters[i] != 0) {
                        hand_emitters[i]->enable();
                    } else {
                        for (s32 j = 0; j < i; j++) {
                            hand_emitters[j]->enable();
                        }
                        ok = 0;
                        break;
                    }
                }
            }
            if (ok != 0) {
                if (frame < emit_end_frame && frame >= accum) {
                    for (s32 i = 0; i < 2; i++) {
                        hand_emitters[i]->enable();
                    }
                } else {
                    for (s32 i = 0; i < 2; i++) {
                        hand_emitters[i]->set_position(&hand_positions[i]);
                    }
                }
            }
            if (is_passing_frame(accum)) {
                arm_flags[current_arm] |= (BERURA_ARM_DETACHED | BERURA_ARM_FLYING);
                arm_fade.reset_obstruction_fade();
                VecCopy(&v, &re7_berura_detached_part_states[current_arm].launch_offset);
                rotate_xz_pair_by_angle(&v.x, &v.z, rotation.y);
                vec3_add_to(&v, &position);
                punch->launch(current_arm, &v, &destination);
                step = BERURA_PUNCH_STEP_FLIGHT;
                destroy_parts();
                play_sound_effect(remap_sound_for_area(0x4003A321), &position, 0, 0);
                play_effect_if_v2(-0x100);
            }
            break;
        case BERURA_PUNCH_STEP_FLIGHT:
            if (!(arm_flags[current_arm] & BERURA_ARM_FLYING)) {
                step = BERURA_PUNCH_STEP_REGROW;
                arm_flags[current_arm] |= BERURA_ARM_REGROWING;
                arm_flags[current_arm] &= ~BERURA_ARM_DETACHED;
            }
            break;
        case BERURA_PUNCH_STEP_REGROW:
            if (arm_fade.advance_toward_max() != 0) {
                arm_flags[current_arm] &= ~BERURA_ARM_REGROWING;
                if (current_arm == 0) {
                    current_arm = 1;
                } else {
                    current_arm = 0;
                }
                step = BERURA_PUNCH_STEP_DONE;
            }
            break;
        }
        update_ground_contact();
        check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        arm_fade.reset_color();
        arm_flags[current_arm] &= ~(BERURA_ARM_DETACHED | BERURA_ARM_FLYING | BERURA_ARM_REGROWING);
        destroy_parts();
        break;
    }
}

void TObjEneRe7Berura::update_melee_state(s32 reason) {
    Vec trail_points[4];
    s32 i;
    Vec *entry;

    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        clear_intangible();
        status_flags &= ~(BERURA_HIDDEN | BERURA_BODY_FADE | BERURA_NO_FLINCH);
        set_next_mode(BERURA_STATE_MELEE);
        step = BERURA_MELEE_STEP_TURN;
        counter = 0;
        target_angle = 0;
        mode_turn_limit = get_turn_limit();
        return;
    case ENEMY_STATE_DECIDE:
        if (step != BERURA_MELEE_STEP_TURN) {
        case ENEMY_STATE_LEAVE:
            return;
        }
        if (check_death_trigger() == 0) {
            if (current_target == NULL) {
                transition_enemy_state(BERURA_STATE_NO_TARGET);
            } else if (destination_distance >= 30.0f) {
                transition_enemy_state(BERURA_STATE_WALK);
            } else if (is_over_limit()) {
                transition_enemy_state(BERURA_STATE_DIZZY);
            }
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        switch (step) {
        case BERURA_MELEE_STEP_TURN:
            if (enemy_validate_retained_target() != 0) {
                enemy_copy_target_destination();
                update_velocity();
                if (step_toward_target(
                        (s32)(RADIANS_TO_ANGLE * atan2_float(destination_direction.x, destination_direction.z)),
                        0x100) != 0) {
                    step = BERURA_MELEE_STEP_STRIKE;
                    requested_action = 2;
                    reset_turn_total();
                    for (i = 0; i < 2; i++) {
                        attack_trails[i]->clear_segments();
                    }
                }
                play_band_sound();
            }
            break;
        case BERURA_MELEE_STEP_STRIKE:
            if (is_passing_frame(12.0f)) {
                play_sound_effect(remap_sound_for_area(0x4003AD22), &position, 0, 0);
            }
            if (is_passing_frame(16.0f) && (enemy_check_target_valid() != 0)) {
                if (current_target->select_melee_contact_body(this, 1.0f) != 0) {
                    if (current_target->receive_physical_attack(this, 1.0f) > 0.0f) {
                        if (TObjEneDD::check_v2_mode()) {
                            if (random_ratio() <= 0.1f) {
                                TObjEneDD::inflict_paralysis(this, current_target);
                            }
                        } else if (random_ratio() <= 0.3333f) {
                            TObjEneDD::inflict_paralysis(this, current_target);
                        }
                    }
                    current_target->apply_knockback_from_attacker(this, 5.0f);
                }
            }
            entry = belra_trail_buffer->lookup(frame);
            if (entry != NULL) {
                push_matrix();
                set_matrix_identity(NULL);
                post_translate_matrix(&position.x);
                rotate_matrix_y(NULL, rotation.y);
                matrix_mult_vec_array(NULL, entry, trail_points, 4);
                pop_matrix();
                attack_trails[0]->add_segment(&trail_points[0], &trail_points[1]);
                attack_trails[1]->add_segment(&trail_points[2], &trail_points[3]);
            }
            if (test_motion_held()) {
                step = BERURA_MELEE_STEP_REST;
                counter = 0;
                requested_action = 0;
            }
            break;
        case BERURA_MELEE_STEP_REST:
            counter = counter + 1;
            if (counter >= 50) {
                step = BERURA_MELEE_STEP_TURN;
                requested_action = 1;
            }
            break;
        }
        update_ground_contact();
        check_collisions();
        break;
    }
}

#pragma push
#pragma opt_propagation off

void TObjEneRe7Berura::run_flash_warning_state(s32 reason) {
    s32 t;
    s32 v;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 5;
        clear_intangible();
        status_flags &= ~(BERURA_HIDDEN | BERURA_BODY_FADE);
        status_flags |= BERURA_NO_FLINCH;
        set_next_mode(BERURA_STATE_WALK);
        step = 0;
        counter = get_dizzy_duration();
        texture_scroll_speed = 0;
        target_angle = 0x300;
        break;
    case ENEMY_STATE_DECIDE:
        if (step >= counter) {
            transition_enemy_state(BERURA_STATE_WALK);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        step = step + 1;
        t = target_angle;
        if (t > 0) {
            target_angle = t - 0xB;
            v = (target_angle > 0x100) ? 0x100 : target_angle;
            if (turn_total > 0) {
                rotation.y += v;
            } else {
                rotation.y -= v;
            }
        }
        if ((step & 0x1F) < 0x10) {
            node1_color = 0xFF303030;
        } else {
            node1_color = -1;
        }
        update_ground_contact();
        check_collisions();
        set_sound_pitch_request(play_persistent_sound(remap_sound_for_area(0x4003C61E), this, &position, 0, 0), 0x400,
                                0);
        break;
    case ENEMY_STATE_LEAVE:
        status_flags &= ~BERURA_NO_FLINCH;
        dizzy_level = dizzy_level + 1;
        node1_color = -1;
        texture_scroll_speed = 12;
        reset_turn_total();
        break;
    }
}

#pragma pop

void TObjEneRe7Berura::state_patrol(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 1;
        clear_intangible();
        status_flags = status_flags & ~(BERURA_HIDDEN | BERURA_BODY_FADE);
        status_flags = status_flags | BERURA_NO_FLINCH;
        set_next_mode(BERURA_STATE_CONFUSED);
        step = 0;
        target_angle = rotation.y + 0x3800;
        break;
    case ENEMY_STATE_DECIDE:
        if (rotation.y >= target_angle) {
            transition_enemy_state(BERURA_STATE_PUNCH);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        if (!is_motion_blending()) {
            play_speed = 1.6f;
        }
        rotation.y = rotation.y + 0x280;
        update_ground_contact();
        check_collisions();
        break;
    case ENEMY_STATE_LEAVE:
        status_flags = status_flags & ~BERURA_NO_FLINCH;
        break;
    }
}

void TObjEneRe7Berura::update_damage_state(s32 reason) {
    Vec v;
    f32 speed;
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 6;
        clear_intangible();
        status_flags &= ~(BERURA_HIDDEN | BERURA_BODY_FADE | BERURA_NO_FLINCH);
        advance_animation();
        play_sound_effect(remap_sound_for_area(0x4003A826), &position, 0, 0);
        set_active();
        break;
    case ENEMY_STATE_DECIDE:
        if (test_motion_held()) {
            transition_enemy_state(next_mode);
        }
        break;
    case ENEMY_STATE_UPDATE:
        advance_animation();
        VecCopy(&v, &velocity);
        speed = normalize_vector_xz(&v);
        move_clamped_on_ground(v.x, v.z, speed);
        velocity.x *= 0.8f;
        velocity.z *= 0.8f;
        break;
    case ENEMY_STATE_LEAVE:
        clear_attack_receipts();
        clear_active_flags();
        break;
    }
}

void TObjEneRe7Berura::update_death_state(s32 reason) {
    switch (reason) {
    case ENEMY_STATE_ENTER:
        requested_action = 7;
        clear_intangible();
        status_flags &= ~(BERURA_HIDDEN | BERURA_BODY_FADE | BERURA_NO_FLINCH);
        advance_animation();
        refresh_and_send_entity_flags();
        punch->deactivate();
        accum = texture_scroll_speed;
        counter = BERURA_DEATH_STEP_FADE_OUT;
        step = 0;
        create_particle_emitter_pair(&body_center);
        body_fade.start_fade_out();
        status_flags |= BERURA_BODY_FADE;
        play_sound_effect(remap_sound_for_area(0x4003AD25), &position, 0, 0);
        break;
    case ENEMY_STATE_UPDATE:
        switch (counter) {
        case BERURA_DEATH_STEP_FADE_OUT: {
            advance_animation();
            if (body_fade.decay_value_toward_floor() != 0) {
                counter = BERURA_DEATH_STEP_DONE;
                status_flags |= BERURA_HIDDEN;
                spawn_dead_spot_kind0_scale15(&position, 0);
                queue_destruction();
            }
        } break;
        }
        break;
    case ENEMY_STATE_DECIDE:
        break;
    case ENEMY_STATE_LEAVE:
        break;
    }
}

void TObjEneRe7Berura::demo_frame_callback(NJS_OBJECT *) {
    switch (re7_berura_demo_state) {
    case 2:
        berura_node_saved_render_flags = model_render_flags;
        model_render_flags &= 0xFFFF7FFF;
        break;
    case 3:
        model_render_flags = berura_node_saved_render_flags;
        break;
    case 76:
    case 80:
        forward_transform_to_view(re7_berura_demo_camera_ptr, re7_berura_demo_camera_ptr);
        re7_berura_demo_camera_ptr++;
        break;
    case 33:
        if (berura_demo_flag != 0) {
            re7_berura_demo_target->set_flags_and_apply_damage_color();
        }
        break;
    case 56:
        if (re7_berura_demo_flag != 0) {
            re7_berura_demo_target->set_flags_and_apply_damage_color();
        }
        break;
    case 50:
        if (berura_demo_flag != 0) {
            re7_berura_demo_target->clear_flag_and_notify();
        }
        break;
    case 73:
        if (re7_berura_demo_flag != 0) {
            re7_berura_demo_target->clear_flag_and_notify();
        }
        break;
    }
    re7_berura_demo_state += 1;
}

void TObjEneRe7Berura::advance_state(NJS_OBJECT *) {
    switch (re7_berura_demo_state) {
    case 25:
        berura_node_saved_render_flags = model_render_flags;
        model_render_flags &= 0xFFFF7FFF;
        break;
    case 26:
        model_render_flags = berura_node_saved_render_flags;
        break;
    }
    re7_berura_demo_state += 1;
}

void TObjEneRe7Berura::render() {
    RenderFadeState *fade;
    s32 visible;
    s32 cam;
    s32 i;
    s32 draw_arms;
    s32 draw_body;
    s32 arm;
    s32 hand;
    if (check_demo_mode()) {
        render_demo();
        return;
    }
    cam = 0;
    if (is_split_screen()) {
        cam = TCameraCtrl::get_camera_mode();
    }
    if (status_flags & BERURA_HIDDEN) {
        visible = 0;
    } else if (is_online()) {
        visible = classify_actor_view_detail(view_detail_near_depth, view_detail_far_depth, 15.0f);
    } else if (update_object_view_visibility(400.0f, 15.0f) != 0) {
        visible = 1;
    } else {
        visible = 0;
    }
    if (visible != 0) {
        if (mode != BERURA_STATE_DEATH) {
            Vec v = berura_shadow_scale;
            draw_ground_shadow(&v, 0);
        }
        update_secondary_light();
        saved_model_render_flags = model_render_flags;
        TObjEneDD::enable_model_depth_write();
        model_render_flags &= ~0x810;
        toggle_particle_effect();
        for (i = 0; i < 2; i++) {
            if (arm_flags[i] & BERURA_ARM_DETACHED) {
                re7_berura_detached_part_states[i].hide();
            }
        }
        *berura_node_matrix_ptr_a = node2_color;
        berura_node_matrix_ptr_b[0] = node1_color;
        berura_node_matrix_ptr_b[1] = node1_color >> 16;
        belra_uv_animation_buffer->scroll_uvs(texture_scroll, 0);
        fade = &camera_fades[cam];
        fade->update();
        cam = fade->updateFromCamera(&body_center);
        set_texture_list(texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        if (mode == BERURA_STATE_PUNCH) {
            re7_berura_demo_state = 0;
            berura_node_saved_render_flags = 0;
            re7_berura_demo_camera_ptr = hand_positions;
            hand_positions[0].x = 15.0f;
            hand_positions[0].y = 0.0f;
            hand_positions[0].z = 10.0f;
            hand_positions[1].x = 15.0f;
            hand_positions[1].y = 0.0f;
            hand_positions[1].z = -10.0f;
            berura_demo_flag = (arm_flags[0] >> 2) & 1;
            re7_berura_demo_flag = (arm_flags[1] >> 2) & 1;
            re7_berura_demo_target = &arm_fade;
            if (cam != 0) {
                re7_berura_demo_flag = 0;
                berura_demo_flag = 0;
                fade->set_flags_and_apply_damage_color();
                draw_arms = 1;
                if (defer_render() != 0) {
                    draw_arms = 0;
                }
                if (draw_arms != 0) {
                    set_chunk_model_node_callback(TObjEneRe7Berura::demo_frame_callback);
                    draw();
                    set_chunk_model_node_callback(0);
                }
                fade->clear_flag_and_notify();
            } else {
                set_chunk_model_node_callback(TObjEneRe7Berura::demo_frame_callback);
                if (visible == 1) {
                    draw();
                } else {
                    draw_motion_model();
                }
                set_chunk_model_node_callback(0);
            }
        } else {
            re7_berura_demo_state = 0;
            berura_node_saved_render_flags = 0;
            if (status_flags & BERURA_BODY_FADE) {
                if (body_fade.has_visible_opacity()) {
                    body_fade.set_flags_and_apply_damage_color();
                    draw_body = 1;
                    if (defer_render() != 0) {
                        draw_body = 0;
                    }
                    if (draw_body != 0) {
                        set_chunk_model_node_callback(TObjEneRe7Berura::advance_state);
                        draw();
                        set_chunk_model_node_callback(0);
                    }
                    body_fade.clear_flag_and_notify();
                }
            } else if (cam != 0) {
                fade->set_flags_and_apply_damage_color();
                set_chunk_model_node_callback(TObjEneRe7Berura::advance_state);
                draw();
                set_chunk_model_node_callback(0);
                fade->clear_flag_and_notify();
            } else if (visible == 1) {
                draw();
            } else {
                draw_motion_model();
            }
        }
        pop_matrix();
        update_primary_light();
        for (arm = 0; arm < 2; arm++) {
            if (arm_flags[arm] & BERURA_ARM_DETACHED) {
                re7_berura_detached_part_states[arm].show();
            }
        }
        end_effect_render();
        model_render_flags = saved_model_render_flags;
        return;
    }
    if (mode == BERURA_STATE_PUNCH) {
        for (hand = 0; hand < 2; hand++) {
            VecCopy(&hand_positions[hand], &position);
        }
    }
}

void TObjEneRe7Berura::run_demo_task() {
    if (get_target_info() != 0) {
        apply_parameters();
    }
}

void TObjEneRe7Berura::render_demo() {
    s32 idx;
    NJS_MOTION *mot;
    f32 frame;

    get_target_info();
    if (update_object_view_visibility(400.0f, 15.0f) != 0) {
        if (mode != BERURA_STATE_DEATH) {
            Vec v = { 2.0f, 1.0f, 2.0f };
            draw_ground_shadow(&v, 0);
        }
        toggle_particle_effect();
        set_texture_list(texlist);
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        idx = (s32)parameters[0];
        if (idx < 0) {
            idx = 0;
        } else if (idx >= 8) {
            idx = 7;
        }
        mot = motion_list[action_table[idx].motion].motion;
        frame = parameters[1];
        if (frame < 0.0f) {
            frame = 0.0f;
        } else if (frame > (mot->nbFrame - 1)) {
            frame = (f32)mot->nbFrame;
        }
        set_motion_packed_rotation();
        draw_model_motion(model, mot, frame);
        clear_motion_packed_rotation();
        pop_matrix();
        end_effect_render();
    }
}

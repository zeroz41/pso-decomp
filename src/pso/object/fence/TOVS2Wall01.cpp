#include "pso/system/BmlAccessors.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/system/task/TObject.h"
#include "pso/object/fence/TOBarrierEnergy01.h"
#include "pso/render/RenderFadeState.h"
#include "pso/network/TLobby.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/TObjChara.h"
#include "pso/object/fence/TOVS2Wall01.h"
#include "pso/object/fence/TOVS2WallResources.h"

#include "pso/ui/hud/TRaderMapCore.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/TOVS2Wreck06.h"
#include "pso/object/TOVS2Wreck05.h"
#include "pso/object/TOVS2Wreck04.h"
#include "pso/object/TOVS2Wreck03.h"
#include "pso/object/TOVS2Wreck02.h"
#include "pso/object/TOVS2Wreck01.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/GinjaModel.h>
#include "pso/render/model_render_state.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixStack.h>
#include "pso/object/TOVS2.h"
#include "pso/network/TGameProtocol.h"
#include "pso/system/byteswap.h"
#include "pso/npc/TObjNpcEnemy.h"
#include "pso/map/TObjMapCsn.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/object/base/TObjMapObject.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/BmlResource.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/object/TObjChip.h"
#include "pso/system/task/TMainTask.h"

#include "pso/system/SoundEffect.h"
#include "pso/object/fence/WallHitPacket.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerCommands.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#include "pso/object/base/EntityId.h"

const char *bm_o_vs2_motion_names[1] = { NULL };

const char *bm_o_vs2_model_names[17] = { "fe_obj_o_vs2gareki01.gj",
                                         "fe_obj_o_vs2gareki02.gj",
                                         "fe_obj_o_vs2gareki03.gj",
                                         "fe_obj_o_vs2gareki04.gj",
                                         "fe_obj_o_vs2gareki05.gj",
                                         "fe_obj_o_vs2gareki06.gj",
                                         "kakusi_hahen27.gj",
                                         "kakusi_hahen01.gj",
                                         "kakusi_hahen02.gj",
                                         "kakusi_hahen03.gj",
                                         "kakusi_hahen04.gj",
                                         "kakusi_hahen05.gj",
                                         "kakusi_hahen06.gj",
                                         "kakusi_hahen07.gj",
                                         "kakusi_hahen08.gj",
                                         "kakusi_hahen09.gj",
                                         NULL };
BmlResourceDescriptor bm_o_vs2_resource_descriptor = { "bm_o_vs2.bml", bm_o_vs2_model_names, bm_o_vs2_motion_names, 16,
                                                       0 };

const char *vs2_class_name = "TOVS2";
const char *vs2_wreck01_class_name = "TOVS2Wreck01";
const char *vs2_wreck02_class_name = "TOVS2Wreck02";
const char *vs2_wreck03_class_name = "TOVS2Wreck03";
const char *vs2_wreck04_class_name = "TOVS2Wreck04";
const char *vs2_wreck05_class_name = "TOVS2Wreck05";
const char *vs2_wreck06_class_name = "TOVS2Wreck06";
const char *vs2_wall01_class_name = "TOVS2Wall01";

extern const TObjChipParams vs2_wall_debris_desc = {
    0.25f, 0.07f, 0.26f, { 0.0f, 0.0f, 0.0f }, { 5.0f, 7.5f, 5.0f }, { 0x400, 0x100, 0x400 }, 1, 20, 0.0f, 0.6f,
    0,     0,     0x14,
};

// One body per wreck model (TOVS2::TOVS2 takes entry `index`), the last one the wall's.
// clang-format off
CollisionBody ovs2wall01_collision_parts[7] = {
    { { 0.0f, 0.0f, 0.0f }, 20.0f, 30.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT | COLLISION_BODY_THIN_BOX, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 15.0f, 15.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT | COLLISION_BODY_THIN_BOX, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 12.0f, 12.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT | COLLISION_BODY_THIN_BOX, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 12.0f, 12.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT | COLLISION_BODY_THIN_BOX, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 12.0f, 27.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT | COLLISION_BODY_THIN_BOX, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 0.0f, 0.0f }, 10.0f, 10.0f, COLLISION_SHAPE_SPHERE, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_OBJECT | COLLISION_BODY_THIN_BOX, { 0.0f, 0.0f, 0.0f }, 0.0f },
    { { 0.0f, 20.0f, 0.0f }, 10.0f, 20.0f, COLLISION_SHAPE_BOX, COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_ENEMY | COLLISION_BODY_OBJECT | COLLISION_BODY_INTERACT, { 0.0f, 0.0f, 0.0f }, 0.0f },
};
// clang-format on

BmlResource *vs2_wall01_bml_resource;

extern "C" void vs2_wall_run_task_stub(void *);

WallHitPacket *WallHitPacket::init() {
    init_collision_subcommand_header(this);
    update_reason = WALL_HIT_DAMAGED;
    remaining_hits = 0;
    header.subcommand = SUBCMD_6x86_HIT_DESTRUCTIBLE_OBJECT;
    header.size = 4;
    return this;
}

void WallHitPacket::send() {
    byteswap();
    send_subcommand(this);
}

void WallHitPacket::byteswap() {
    G_UpdateObjectState_6x0B::bswap();
    bswap_16(&update_reason);
    bswap_16(&remaining_hits);
}

s32 TOVS2Wall01::remaining_hits() {
    return (s32)hits_left;
}

void TOVS2Wall01::set_remaining_hits(s32 count) {
    hits_left = count;
}

void TOVS2Wall01::apply_knockback_from_attacker(TObjBase *, f32) {}

f32 TOVS2Wall01::receive_weapon_special_attack(TObjChara *attacker, CollisionBody *) {
    return take_hit(attacker);
}

f32 TOVS2Wall01::receive_direct_attack(TObjBase *attacker, DirectAttackPayload, CollisionBody *, s32, s32) {
    return take_hit(attacker);
}

f32 TOVS2Wall01::receive_physical_attack(TObjChara *attacker, f32) {
    return take_hit(attacker);
}

int TOVS2Wall01::calc_distance_accuracy_penalty(TObjChara *, CollisionBody *, const Vec *, float) {
    return 1;
}

s32 TOVS2Wall01::select_melee_contact_body(TObjChara *, f32) {
    return 1;
}

s32 TOVS2Wall01::roll_physical_accuracy(TObjChara *, s32, f32) {
    return 1;
}

s32 TOVS2Wall01::try_start_action(TObjChara *, s32, f32) {
    return 1;
}

TOVS2::TOVS2(ObjectSetData *set_data, s32 index) : TObjMapObject((TObject *)tl_05) {
    m_name = vs2_class_name;
    apply_object_set_data(set_data);
    model = get_bml_model(vs2_wall01_bml_resource, index);
    model_radius = 50.0f + model->chunk_model->r;
    texlist = get_bml_texlist(vs2_wall01_bml_resource, index);
    init_collision_body_parts(this, &ovs2wall01_collision_parts[index], 1);
    register_object_by_id();
    map_collision = static_cast<TObjMapCsn *>(TObjMapCsn::create(set_data));
    visible = 1;
}

TOVS2::~TOVS2() {
    if (map_collision != NULL) {
        map_collision->queue_destruction();
        map_collision = NULL;
    }
    unregister_object_by_id();
    free_collision_body_parts(this);
}

void TOVS2Wall01::load_resources() {
    BmlResource *resource;
    resource = new BmlResource(1, &bm_o_vs2_resource_descriptor, 0, 0, NULL);
    vs2_wall01_bml_resource = resource;
    TObjNpcEnemy::register_ginja(0x3A, get_bml_model(vs2_wall01_bml_resource, 5), get_bml_texlist(resource, 5), 10.0f,
                                 0.0f);
}

void TOVS2Wall01::release_model() {
    if (vs2_wall01_bml_resource != NULL) {
        delete vs2_wall01_bml_resource;
        vs2_wall01_bml_resource = NULL;
    }
}

void TOVS2::render() {
    this->visible = this->update_object_view_visibility(this->view_range, this->model_radius);
    if ((s32)this->visible == 1) {
        push_matrix();
        post_translate_matrix(&this->position.x);
        rotate_matrix_y(0, this->rotation.y);
        set_texture_list(this->texlist);
        draw_ginja_object(this->model);
        pop_matrix();
    }
}

TOVS2Wreck01::TOVS2Wreck01(ObjectSetData *set_data) : TOVS2(set_data, 0) {
    m_name = vs2_wreck01_class_name;
}

TOVS2Wreck01::~TOVS2Wreck01() {}

TObjBase *TOVS2Wreck01::create(ObjectSetData *set_data) {
    return new TOVS2Wreck01(set_data);
}

TOVS2Wreck02::TOVS2Wreck02(ObjectSetData *set_data) : TOVS2(set_data, 1) {
    m_name = vs2_wreck02_class_name;
}

TOVS2Wreck02::~TOVS2Wreck02() {}

TObjBase *TOVS2Wreck02::create(ObjectSetData *set_data) {
    return new TOVS2Wreck02(set_data);
}

TOVS2Wreck03::TOVS2Wreck03(ObjectSetData *set_data) : TOVS2(set_data, 2) {
    m_name = vs2_wreck03_class_name;
}

TOVS2Wreck03::~TOVS2Wreck03() {}

TObjBase *TOVS2Wreck03::create(ObjectSetData *set_data) {
    return new TOVS2Wreck03(set_data);
}

TOVS2Wreck04::TOVS2Wreck04(ObjectSetData *set_data) : TOVS2(set_data, 3) {
    m_name = vs2_wreck04_class_name;
}

TOVS2Wreck04::~TOVS2Wreck04() {}

TObjBase *TOVS2Wreck04::create(ObjectSetData *set_data) {
    return new TOVS2Wreck04(set_data);
}

TOVS2Wreck05::TOVS2Wreck05(ObjectSetData *set_data) : TOVS2(set_data, 4) {
    m_name = vs2_wreck05_class_name;
}

TOVS2Wreck05::~TOVS2Wreck05() {}

TObjBase *TOVS2Wreck05::create(ObjectSetData *set_data) {
    return new TOVS2Wreck05(set_data);
}

TOVS2Wreck06::TOVS2Wreck06(ObjectSetData *set_data) : TOVS2(set_data, 5) {
    m_name = vs2_wreck06_class_name;
}

TOVS2Wreck06::~TOVS2Wreck06() {}

TObjBase *TOVS2Wreck06::create(ObjectSetData *set_data) {
    return new TOVS2Wreck06(set_data);
}

#pragma push
#pragma opt_common_subs off

TOVS2Wall01::TOVS2Wall01(ObjectSetData *set_data) : TObjChara((TObject *)tl_05) {
    s32 initial_hits;
    m_name = vs2_wall01_class_name;
    apply_object_set_data(set_data);
    calc_attach_pos();
    set_actor_flags(ACTOR_FLAG_ENEMY | ACTOR_FLAG_OBJECT);
    model = get_bml_model(vs2_wall01_bml_resource, 6);
    texlist = get_bml_texlist(vs2_wall01_bml_resource, 6);
    init_collision_body_parts(this, &ovs2wall01_collision_parts[6], 1);
    set_indexed_flags(0, COLLISION_BODY_NO_LOCK_ON);
    register_object_by_id();
    mode = MODE_INTACT;
    view_range = 800.0f;
    model_radius = 50.0f + model->chunk_model->r;
    initial_hits = set_params[0];
    hits_left = initial_hits + 256;
    fade.activate_and_dispatch();
    in_view = 1;
}

#pragma pop

TOVS2Wall01::~TOVS2Wall01() {
    unregister_object_by_id();
    free_collision_body_parts(this);
}

TObjBase *TOVS2Wall01::create(ObjectSetData *set_data) {
    return new TOVS2Wall01(set_data);
}

void TOVS2Wall01::render() {
    s32 fading;
    fade.update();
    this->in_view = this->update_object_view_visibility(view_range, model_radius);
    if ((s32)this->in_view == 1) {
        if (is_split_screen_active() == 1) {
            fading = 0;
        } else {
            fading = fade.updateFromCamera(&position);
        }
        if (fading != 0) {
            saved_model_render_flags = model_render_flags;
            saved_chunk_polygon_flags_and_mask = chunk_polygon_flags_and_mask;
            saved_chunk_polygon_flags_or_mask = chunk_polygon_flags_or_mask;
            fade.set_flags_and_apply_damage_color();
        }
        push_matrix();
        post_translate_matrix(&this->position.x);
        rotate_matrix_y(0, this->rotation.y);
        set_texture_list(this->texlist);
        draw_ginja_object(this->model);
        pop_matrix();
        if (fading != 0) {
            fade.clear_flag_and_notify();
            chunk_polygon_flags_and_mask = saved_chunk_polygon_flags_and_mask;
            chunk_polygon_flags_or_mask = saved_chunk_polygon_flags_or_mask;
            model_render_flags = saved_model_render_flags;
        }
    }
}

void TOVS2Wall01::run_task() {
    if (check_demo_mode() == 1) {
        vs2_wall_run_task_stub((u8 *)this);
        return;
    }
    switch (this->mode) {
    default:
        this->mode = MODE_INTACT;
    case MODE_INTACT:
        interact_player_neg1();
        return;
    case MODE_BROKEN:
        release();
        return;
    }
}

void TOVS2Wall01::interact_player_neg1() {
    submit_cursor_candidate(this, -1);
}

void TOVS2Wall01::release() {
    set_flag8();
    queue_destruction();
}

f32 TOVS2Wall01::take_hit(TObjBase *attacker) {
    TObjPlayer *player = NULL;

    attacker->get_entity_id();
    if (attacker->get_entity_id() < 4U) {
        player = (TObjPlayer *)attacker;
    }
    if ((player != NULL) && (player->is_locally_controlled() == 1)) {
        hits_left--;
        if ((s32)hits_left <= 0) {
            hits_left = 0;
            save_and_send_state(WALL_HIT_BROKEN);
        } else {
            save_and_send_state(WALL_HIT_DAMAGED);
        }
        spawn_particle_effect(&position, 464);
        spawn_particle_effect(&position, 1);
    }
    return 0.0f;
}

void TOVS2Wall01::break_wall() {
    s32 index;

    clear_player_status_flag(0, COLLISION_BODY_ENABLED);
    index = 7;
    do {
        spawn_debris(index);
        index += 1;
    } while (index <= 15);
    spawn_particle_effect(&position, 69);
    spawn_particle_effect(&position, 70);
    play_sound_effect(0x4004BC05, &position, 0, 0);
}

#pragma push
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

// Throws the wall's debris chips (models 7-15 of bm_o_vs2.bml, one per call).
void TOVS2Wall01::spawn_debris(s32 index) {
    TObjChipParams params = vs2_wall_debris_desc;

    params.pos.x = body_center.x;
    params.pos.y = body_center.y;
    params.pos.z = body_center.z;
    params.floor_y = position.y;
    params.model = get_bml_model(vs2_wall01_bml_resource, index);
    params.textures = get_bml_texlist(vs2_wall01_bml_resource, index);
    new TObjChip(tl_05, &params);
}

void TOVS2Wall01::apply_saved_state(QuestObjectEntry *state, s32 live) {
    s32 mode;

    if (state != NULL) {
        this->mode = state->flags;
    }
    mode = this->mode;
    if (mode != MODE_BROKEN) {
        if ((mode >= 1) || (mode < 0)) {
            this->mode = MODE_INTACT;
        }
    } else {
        this->hits_left = 0;
        if (live != 0) {
            break_wall();
        }
    }
}

#pragma pop

void TOVS2Wall01::save_and_send_state(u16 update_reason) {
    QuestObjectEntry state;
    WallHitPacket pkt;
    s16 v = mode;
    WallSetEntry *entry;
    if (update_reason == WALL_HIT_BROKEN) {
        v = MODE_BROKEN;
    }
    if (set_entry != NULL && access_object_saved_state(&state, 1) != 0) {
        state.flags = v;
        access_object_saved_state(&state, 0);
        entry = (WallSetEntry *)set_entry;
        pkt.init();
        pkt.header.entity_id = entity_id;
        pkt.flags = state.flags;
        pkt.object_index = entry->set_index;
        pkt.update_reason = update_reason;
        pkt.remaining_hits = hits_left;
        pkt.send();
    }
}

void handle_6x86_hit_destructible_object(game_subcommand *subcommand) {
    WallHitPacket *wall_hit_packet = static_cast<WallHitPacket *>(subcommand);
    QuestObjectEntry saved_state;
    TOVS2Wall01 *o;
    u16 id;
    if (wall_hit_packet == NULL) {
        return;
    }
    wall_hit_packet->byteswap();
    id = wall_hit_packet->header.entity_id;
    if (id == NO_ENTITY_ID) {
        return;
    }
    if (id < FIRST_OBJECT_ID) {
        return;
    }
    o = (TOVS2Wall01 *)find_entity_by_id(id);
    if (o != NULL) {
        if (!o->check_value_equals(vs2_wall01_class_name)) {
            return;
        }
        switch (wall_hit_packet->update_reason) {
        case WALL_HIT_DAMAGED:
            switch (o->mode) {
            case TOVS2Wall01::MODE_BROKEN:
                break;
            default:
                o->mode = TOVS2Wall01::MODE_INTACT;
            case TOVS2Wall01::MODE_INTACT:
                if (wall_hit_packet->remaining_hits < o->remaining_hits()) {
                    o->set_remaining_hits(wall_hit_packet->remaining_hits);
                }
                break;
            }
            break;
        case WALL_HIT_BROKEN:
            o->mode = TOVS2Wall01::MODE_BROKEN;
            o->break_wall();
            break;
        }
        o->access_object_saved_state(&saved_state, 1);
        saved_state.flags = o->mode;
        o->access_object_saved_state(&saved_state, 0);
        o->apply_saved_state(&saved_state, 0);
    } else {
        QuestObjectEntry entry = quest_object_entries[wall_hit_packet->object_index];
        if (entry.flags != 1) {
            entry.flags = wall_hit_packet->flags;
            set_quest_object_entry(wall_hit_packet->object_index, &entry);
        }
    }
}

extern "C" {

void vs2_wall_run_task_stub(void *) {}
}

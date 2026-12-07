#include "types.h"
#include <string.h>
#include "pso/npc/TObjNpcEnemy.h"
#include <ginja/ChunkModelDraw.h>
#include "pso/boss/volopt/TBoss3VoloptHiraisin.h"
#include <ginja/MatrixVector.h>
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include <ginja/ProjectedStripDraw.h>
#include "pso/object/base/TObjChara.h"
#include "pso/enemy/TObjEnemy.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/render/render_util.h"
#include "pso/system/task/TObject.h"
#include <ginja/MatrixStack.h>
#include "pso/enemy/stelth/TObjEneMe3Stelth.h"
#include "pso/network/TLobby.h"
#include "pso/npc/TObjNpcBase.h"
#include "pso/object/TObjControl.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/DebugFont.h>
#include <ginja/MatrixReflect.h>
#include "pso/object/base/ActorCollision.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/GinjaTextureMatrices.h>
#include "ArrayCount.h"

CollisionBody TObjNpcEnemy::collision_body_parts = { { 0.0f, 7.5f, 0.0f }, 7.0f, 0.0f, 0, 0x30203,
                                                     { 0.0f, 0.0f, 0.0f }, 0.0f };
const char *TObjNpcEnemy::name = "TObjNpcEnemy";

void *TObjNpcEnemy::create(EnemyPlacement *set_data) {
    TObjControl *control = new TObjControl(tl_04);
    return new TObjNpcEnemy(control, set_data);
}

TObjNpcEnemy::TObjNpcEnemy(TObject *parent, EnemyPlacement *set_data) : TObjNpcBase(parent) {
    m_name = name;
    apply_set_data(set_data);
    init_position_vectors();
    apply_set_params(0, 1);
    movementParameters = &npc_movement_parameters;
    set_motion_params(&npc_default_battle_stats);
    init_collision_body_parts(this, &collision_body_parts, 1);
    register_object_by_id();
    update_prev_position();
    copy_position();
    set_npc_data(get_entry_by_index((s16)rotation.x));
}

TObjNpcEnemy::~TObjNpcEnemy() {}

void TObjNpcEnemy::render() {
    TObjNpcEnemyEntry *entry;

    if ((this->entry != NULL) && (this->update_object_view_visibility(this->view_distance, this->view_radius) != 0) &&
        ((s32)this->visible == 1)) {
        select_actor_lighting(this);
        if (is_not_jungle_grass()) {
            model_render_flags |= 1;
        }
        set_texture_list(reinterpret_cast<NJS_TEXLIST *>(this->texlist));
        push_matrix_from(0);
        translate_matrix_vec3(0, ((u8 *)&this->position));
        entry = this->entry;
        translate_matrix(0, 0.0f, entry->y_offset, 0.0f);
        rotate_matrix_y(0, this->rotation.y);
        update_state();
        pop_matrix();
        if (is_not_jungle_grass()) {
            model_render_flags &= ~1;
        }
        restore_scene_lighting();
        draw_ground_shadow(0, 0);
    }
}

void TObjNpcEnemy::update_state() {
    TObjNpcEnemyEntry *entry = this->entry;

    switch (entry->kind) {
    case TObjNpcEnemyEntry::KIND_CHUNK:
        set_motion_packed_rotation();
        draw_chunk_object(this->model);
        set_default_alpha_blend();
        clear_motion_packed_rotation();
        return;
    case TObjNpcEnemyEntry::KIND_ANIMATED_CHUNK:
        draw();
        return;
    case TObjNpcEnemyEntry::KIND_GINJA:
        set_motion_packed_rotation();
        draw_ginja_object(this->model);
        set_default_alpha_blend();
        clear_motion_packed_rotation();
        return;
    case TObjNpcEnemyEntry::KIND_ANIMATED_GINJA:
        draw_ginja_motion_model();
    case TObjNpcEnemyEntry::KIND_EMPTY:
        return;
    }
}

void TObjNpcEnemy::draw_debug_info() {
    TObjNpcEnemyEntry *p;
    TObjNpcBase::draw_debug_info();
    set_debug_text_color(0xFF00FF);
    debug_printf_at(0x130018, "<- ENEMY NUMBER");
    debug_printf_at(0x13001A, "<- MOTION TEST");
    set_debug_text_color(0xF0F0F0FF);
    p = TObjNpcEnemy::get_entry_by_index((s16)this->rotation.x);
    if (p != this->entry) {
        set_npc_data(p);
    }
    p = this->entry;
    if (p == NULL) {
        set_debug_text_color(0xFF0000FF);
        debug_printf_at(0x240018, "ERROR");
        set_debug_text_color(0xF0F0F0FF);
        return;
    }
    switch (p->kind) {
    case TObjNpcEnemyEntry::KIND_CHUNK:
    case TObjNpcEnemyEntry::KIND_GINJA:
    case TObjNpcEnemyEntry::KIND_EMPTY:
        break;
    case TObjNpcEnemyEntry::KIND_ANIMATED_CHUNK:
    case TObjNpcEnemyEntry::KIND_ANIMATED_GINJA:
        if (p->animation.debug_action_limit <= this->rotation.z || this->rotation.z < 0) {
            set_debug_text_color(0xFF0000FF);
            debug_printf_at(0x24001A, "ERROR");
            set_debug_text_color(0xF0F0F0FF);
            this->requested_action = 0;
        } else {
            this->requested_action = this->rotation.z;
        }
        advance_animation();
        break;
    }
}

void TObjNpcEnemy::set_npc_data(TObjNpcEnemyEntry *data) {
    TObjNpcEnemyEntry *entry;

    this->entry = data;
    entry = this->entry;
    if (entry == NULL) {
        this->model = 0;
        this->texlist = 0;
        this->requested_action = 0;
        this->bodies->radius = 0.0f;
        return;
    }
    this->model = entry->model;
    this->texlist = this->entry->texlist;
    this->requested_action = entry->animation.default_action;
    switch (this->entry->kind) {
    case TObjNpcEnemyEntry::KIND_CHUNK:
    case TObjNpcEnemyEntry::KIND_GINJA:
    case TObjNpcEnemyEntry::KIND_EMPTY:
        break;
    case TObjNpcEnemyEntry::KIND_ANIMATED_CHUNK:
    case TObjNpcEnemyEntry::KIND_ANIMATED_GINJA:
        init_motion(entry->animation.actions, entry->animation.motions, requested_action);
        break;
    }
    this->bodies->radius = this->entry->radius;
}

void TObjNpcEnemy::request_action(s32) {
    TObjNpcEnemyEntry *entry = this->entry;
    if ((s16)this->mode != MODE_WANDERING) {
        this->requested_action = entry->animation.default_action;
        return;
    }
    this->requested_action = entry->animation.mode2_action;
}

s32 TObjNpcEnemy::is_not_jungle_grass() {
    return (this->entry->id != 0x3F) ? 1 : 0;
}

void TObjNpcEnemy::reset_all_anim_fields() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(entry_table); i++) {
        entry_table[i].reset();
    }
}

TObjNpcEnemyEntry *TObjNpcEnemy::insert_slot_by_id(s16 id) {
    s32 i;
    TObjNpcEnemyEntry *e;
    for (i = 0; i < ARRAY_COUNT(entry_table); i++) {
        e = &entry_table[i];
        if (e->id == 0) {
            return e;
        }
        if (e->id >= id) {
            if (e->id == id) {
                return NULL;
            }
            break;
        }
    }
    if (i >= ARRAY_COUNT(entry_table)) {
        return NULL;
    }
    if (entry_table[ARRAY_COUNT(entry_table) - 1].id != 0) {
        return NULL;
    }
    if (i < ARRAY_COUNT(entry_table) - 1) {
        memmove(e + 1, e, (ARRAY_COUNT(entry_table) - 1 - i) * sizeof(TObjNpcEnemyEntry));
    }
    e->reset();
    return e;
}

TObjNpcEnemyEntry *TObjNpcEnemy::get_entry_by_index(s16 index) {
    TObjNpcEnemyEntry *entry;
    if (index < 0) {
        return NULL;
    }
    if (index >= ARRAY_COUNT(entry_table)) {
        return NULL;
    }
    entry = &entry_table[index];
    if (entry->id == 0) {
        return NULL;
    }
    return entry;
}

void TObjNpcEnemy::register_chunk(s16 id, NJS_OBJECT *model, NJS_TEXLIST *texlist, f32 radius, f32 y_offset) {
    TObjNpcEnemyEntry *entry = insert_slot_by_id(id);
    if (entry != NULL) {
        entry->id = id;
        entry->kind = TObjNpcEnemyEntry::KIND_CHUNK;
        entry->y_offset = y_offset;
        entry->model = model;
        entry->texlist = texlist;
        entry->radius = radius;
        entry->animation.motions = 0;
        entry->animation.actions = 0;
        entry->animation.default_action = 0;
        entry->animation.mode2_action = 0;
        entry->animation.debug_action_limit = 0;
    }
}

void TObjNpcEnemy::register_animated_chunk(s16 id, NJS_OBJECT *model, NJS_TEXLIST *texlist,
                                           const NpcAnimationBinding *animation, f32 radius, f32 y_offset) {
    TObjNpcEnemyEntry *entry = insert_slot_by_id(id);
    if (entry != NULL) {
        entry->id = id;
        entry->kind = TObjNpcEnemyEntry::KIND_ANIMATED_CHUNK;
        entry->y_offset = y_offset;
        entry->model = model;
        entry->texlist = texlist;
        entry->radius = radius;
        entry->animation = *animation;
    }
}

void TObjNpcEnemy::register_ginja(s16 id, NJS_OBJECT *model, NJS_TEXLIST *texlist, f32 radius, f32 y_offset) {
    TObjNpcEnemyEntry *entry = insert_slot_by_id(id);
    if (entry != NULL) {
        entry->id = id;
        entry->kind = TObjNpcEnemyEntry::KIND_GINJA;
        entry->y_offset = y_offset;
        entry->model = model;
        entry->texlist = texlist;
        entry->radius = radius;
        entry->animation.motions = 0;
        entry->animation.actions = 0;
        entry->animation.default_action = 0;
        entry->animation.mode2_action = 0;
        entry->animation.debug_action_limit = 0;
    }
}

#pragma push
#pragma scheduling off

NpcAnimationBinding &NpcAnimationBinding::operator=(const NpcAnimationBinding &other) {
    motions = other.motions;
    actions = other.actions;
    default_action = other.default_action;
    mode2_action = other.mode2_action;
    debug_action_limit = other.debug_action_limit;
    return *this;
}

#pragma pop

void TObjNpcEnemy::register_animated_ginja(s16 id, NJS_OBJECT *model, NJS_TEXLIST *texlist,
                                           const NpcAnimationBinding *animation, f32 radius, f32 y_offset) {
    TObjNpcEnemyEntry *entry = insert_slot_by_id(id);
    if (entry != NULL) {
        entry->id = id;
        entry->kind = TObjNpcEnemyEntry::KIND_ANIMATED_GINJA;
        entry->y_offset = y_offset;
        entry->model = model;
        entry->texlist = texlist;
        entry->radius = radius;
        entry->animation = *animation;
    }
}

void TObjNpcEnemyEntry::reset() {
    id = 0;
    kind = KIND_EMPTY;
    y_offset = 0.0f;
    model = 0;
    texlist = 0;
    radius = 0.0f;
    animation.motions = NULL;
    animation.actions = NULL;
    animation.default_action = 0;
    animation.mode2_action = 0;
    animation.debug_action_limit = 0;
}

TObjNpcEnemyEntry TObjNpcEnemy::entry_table[16];

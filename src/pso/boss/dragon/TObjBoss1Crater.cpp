#include "pso/system/EnemyBmlResource.h"
#include "types.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/dragon/TObjBoss1Crater.h"
#include "pso/boss/goldragon/AreaAttackHistory.h"
#include "pso/enemy/AttackTargetHistory.h"
#include "pso/system/vector.h"
#include "pso/enemy/AreaAttackContact.h"
#include "pso/boss/DragonAttackParams.h"
#include "pso/object/base/TAttackCollider.h"
#include "pso/system/task/TObject.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/network/TLobby.h"
#include "pso/boss/dragon/ObjBoss1CommonResource.h"
#include "pso/system/BmlResource.h"
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include <stdlib.h>
#include <ginja/ProjectedStripDraw.h>
#include <ginja/MatrixStack.h>
#include "pso/boss/dragon/TBoss1Dragon.h"
#include "pso/object/base/TObjChara.h"
#include <ginja/MatrixStack.h>
#include "pso/render/model_render_state.h"
#include "pso/render/psoLoadTexture.h"
#include "ArrayCount.h"
#include "pso/object/base/AttackKind.h"
#include "pso/object/base/ActorStatusFlags.h"

BmlResource *dragon_ground_resource;
NJS_TEXLIST *dragon_common_texture_list;
s32 TObjBoss1Crater::instance_count;

// The crater's hit: kind and power (run_task replaces both), the body radius the ctor gives it, and the
// recoil pair run_task passes to call_vt13_with_default.

extern const DragonAttackParams boss1_crater_attack_params = { ATTACK_KIND_FIRE, 50.0f, 20.0f, { 0.0f, 1 } };
const char *TObjBoss1Crater::name = "TObjBoss1Crater";

TObjBoss1Crater *TObjBoss1Crater::instance_list[20];

void attack_target_list_remove(PointerBuffer *buffer, s32 index) {
    if (index >= 0 && index < buffer->count) {
        buffer->count--;
        buffer->entries[index] = buffer->entries[buffer->count];
        buffer->entries[buffer->count] = buffer->empty;
    }
}

s32 attack_target_list_count(PointerBuffer *buffer) {
    return buffer->count;
}

void clear_boss1_crater_instances(void) {
    s32 i;
    TObjBoss1Crater::instance_count = 0;
    for (i = 0; i < ARRAY_COUNT(TObjBoss1Crater::instance_list); i++) {
        TObjBoss1Crater::instance_list[i] = 0;
    }
}

void TObjBoss1Crater::free_resources() {}

f32 calc_nearest_crater_distance(Vec *position) {
    f32 best;
    s32 i;
    f32 x;
    f32 z;
    f32 d;
    f32 dx;
    f32 dz;
    best = 100000000.0f;
    if (TObjBoss1Crater::instance_count == 0) {
        return 0.0f;
    }
    x = position->x;
    z = position->z;
    for (i = 0; i < TObjBoss1Crater::instance_count; i++) {
        TObjBoss1Crater *crater = TObjBoss1Crater::instance_list[i];
        dx = crater->position.x - x;
        dz = crater->position.z - z;
        d = __fmadds(dx, dx, dz * dz);
        if (d < best) {
            best = d;
        }
    }
    return newton_sqrtf(best);
}

TObjBoss1Crater *TObjBoss1Crater::create(TObject *parent, Vec *pos) {
    TObjBase *dragon;
    if (!is_count_below_limit()) {
        return NULL;
    }
    dragon = TBoss1Dragon::get_instance();
    if (dragon == NULL) {
        return NULL;
    }
    return new TObjBoss1Crater(parent, dragon, pos);
}

s32 TObjBoss1Crater::is_count_below_limit() {
    return TObjBoss1Crater::instance_count < 20;
}

TObjBoss1Crater::TObjBoss1Crater(TObject *parent, TObjBase *owner, Vec *pos) : TAttackCollider(parent, owner) {
    f32 r;
    s32 i;
    r = boss1_crater_attack_params.radius;
    m_name = TObjBoss1Crater::name;
    bodies->radius = r;
    VecCopy(&position, pos);
    rotation.y = (s32)(65536.0f * ((1.0f / 32768.0f) * (f32)rand()));
    emitter = create_particle_emitter(&position, 64);
    attack_history = new AreaAttackHistory(4);
    for (i = 0; i < ARRAY_COUNT(hit_timers); i++) {
        hit_timers[i] = 0;
    }
    if (TObjBoss1Crater::instance_count < ARRAY_COUNT(TObjBoss1Crater::instance_list)) {
        TObjBoss1Crater::instance_list[TObjBoss1Crater::instance_count++] = this;
    }
    switch (TBoss1Dragon::isV2Mode()) {
    case 0:
        attack_kind = ATTACK_KIND_FIRE;
        break;
    case 1:
        attack_kind = ATTACK_KIND_ICE_NO_FREEZE;
        break;
    }
}

TObjBoss1Crater::~TObjBoss1Crater() {
    if (this->attack_history != NULL) {
        delete this->attack_history;
        this->attack_history = 0;
    }
    if (emitter != NULL) {
        emitter->queue_destruction();
        emitter = NULL;
    }
}

void TObjBoss1Crater::area_attack_receive_direct(TObjChara *chara, const f32 *, DirectAttackPayload *attack) {
    s32 off;
    s32 i;
    CollisionBody *body;
    off = 0;
    for (i = 0; i < chara->body_count; i++) {
        body = (CollisionBody *)((u8 *)chara->bodies + off);
        if (body->flags & COLLISION_BODY_HIT) {
            DirectAttackPayload payload = *attack;
            chara->receive_direct_attack(owner, payload, body, -1, -1);
            if (attack_kind == ATTACK_KIND_ICE_NO_FREEZE && !(chara->actorFlags & ACTOR_STATUS_FREEZE)) {
                apply_dragon_hit_ailment(chara);
            }
            return;
        }
        off += sizeof(CollisionBody);
    }
}

void TObjBoss1Crater::run_task() {
    s32 n;
    if (owner == 0) {
        return;
    }
    if (!((TObject *)owner)->all_parents_unqueued_for_destruction()) {
        owner = 0;
        return;
    }
    {
        DragonAttackParams params = boss1_crater_attack_params;
        params.attack.power = ((TBoss1Dragon *)owner)->get_crater_attack_power();
        params.attack.kind = attack_kind;
        n = attack_target_list_count(attack_history);
        if (call_vt13_with_default(&boss1_crater_attack_params.contact, &params.attack, attack_history) != 0) {
            s32 m = attack_target_list_count(attack_history);
            for (s32 j = n; j < m; j++) {
                hit_timers[j] = 60;
            }
        }
    }
    {
        n = attack_target_list_count(attack_history);
        for (s32 i = 0; i < n; i++) {
            if (hit_timers[i] <= 0) {
                attack_target_list_remove(attack_history, i);
                hit_timers[i] = hit_timers[n - 1];
                hit_timers[n - 1] = 0;
                i--;
                n--;
            } else {
                hit_timers[i]--;
            }
        }
    }
}

void TObjBoss1Crater::render() {
    push_matrix();
    set_texture_list(dragon_common_texture_list);
    post_translate_matrix(&position.x);
    rotate_matrix_y(0, rotation.y);
    model_render_flags |= 0x01000000;
    draw_chunk_object(dragon_ground_resource->models[0].model);
    model_render_flags &= 0xFEFFFFFF;
    pop_matrix();
}

void load_dragon_ground_assets(void) {
    switch (TBoss1Dragon::isV2Mode()) {
    case 0:
        dragon_ground_resource = load_enemy_bml_resource(&dragon_ground_resource_descriptor);
        dragon_common_texture_list = LoadPvmFileTls(dragon_common_texture_filename);
        break;
    case 1:
        dragon_ground_resource =
            load_enemy_bml_resource_named(&dragon_ground_resource_descriptor, dragon_common_alternate_bml_filename);
        dragon_common_texture_list = LoadPvmFileTls(dragon_common_alternate_texture_filename);
        break;
    }
}

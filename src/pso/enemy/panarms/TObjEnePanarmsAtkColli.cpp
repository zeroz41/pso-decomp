#include "pso/system/ModelNodePositionCapture.h"
#include <ginja/ChunkModelNodeCallback.h>
#include "pso/camera/TCameraCtrl.h"
#include "pso/enemy/EnemyTargeting.h"
#include "types.h"
#include "pso/enemy/panarms/TObjEnePanarmsAtkColli.h"
#include "pso/system/vector.h"
#include "pso/enemy/shinowa/TObjEneMe3ShinowaMirage.h"
#include "pso/enemy/lappy/TObjEneLappy.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/network/TLobby.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/task/TObject.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixStack.h>
#include "pso/object/TObjControl.h"
#include <ginja/MatrixVector.h>
#include <ginja/MatrixTransforms.h>
#include "pso/system/SoundEffect.h"
#include <ginja/MatrixOps.h>
#include "pso/render/render_util.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/object/base/EntityId.h"
#include "pso/enemy/EnemyRtIndex.h"

ModelNodePositionCaptureState model_node_position_capture_state;

void ModelNodePositionCapture::clear() {
    set_chunk_model_node_callback(0);
}

void ModelNodePositionCapture::capture_node(NJS_OBJECT *) {
    const ModelNodePositionEntry *entry = model_node_position_capture_state.entries;
    Vec *position = model_node_position_capture_state.positions;
    s32 index;
    while ((index = entry->node_index) != -1) {
        if (index == model_node_position_capture_state.node_index) {
            TCameraCtrl::transform_to_view(&entry->offset, position);
        }
        entry++;
        position++;
    }
    model_node_position_capture_state.node_index++;
}

void ModelNodePositionCapture::install() {
    model_node_position_capture_state.node_index = 0;
    model_node_position_capture_state.entries = entries;
    model_node_position_capture_state.positions = positions;
    set_chunk_model_node_callback(capture_node);
}

s32 ModelNodePositionCapture::is_valid(const ModelNodePositionEntry *entries) {
    const ModelNodePositionEntry *entry = entries;
    s32 count;
    if (entry == 0) {
        return 0;
    }
    for (count = 0; entry->node_index != -1; count++, entry++) {
        if (count >= 64) {
            return 0;
        }
    }
    return 1;
}

void ModelNodePositionCapture::destroy(ModelNodePositionCapture *capture) {
    delete capture;
}

ModelNodePositionCapture *ModelNodePositionCapture::create(const ModelNodePositionEntry *entries, Vec *positions) {
    if (is_valid(entries)) {
        return new ModelNodePositionCapture(entries, positions);
    }
    return 0;
}

ModelNodePositionCapture::~ModelNodePositionCapture() {}

// Stored in the object name field by the constructor.
const char *TObjEnePanarmsAtkColli_class_name = "TObjEnePanarmsAtkColli";

s32 panarms_atk_colli_type_index_table[2] = { 1, 2 };
Vec panarms_atk_zero_vec = { 0.0f, 0.0f, 0.0f };

extern "C" {
__declspec(section ".rodata") DirectAttackPayload panarms_atk_colli_player_attack[] = { 0 };
__declspec(section ".rodata") DirectAttackPayload panarms_atk_colli_enemy_attack[] = { 0 };
}

ModelNodePositionCapture::ModelNodePositionCapture(const ModelNodePositionEntry *entries, Vec *positions) {
    this->entries = entries;
    this->positions = positions;
    const ModelNodePositionEntry *entry = this->entries;
    Vec *point = this->positions;
    while (entry->node_index != -1) {
        VecCopy(point, &panarms_atk_zero_vec);
        entry++;
        point++;
    }
}

// Moves the volume to point for one nearest-enemy search and hits what it
// finds there, unless that is the Panarms that spawned it.
void TObjEnePanarmsAtkColli::hit_enemy_near(Vec *point) {
    Vec saved = position;
    s32 id;
    TObjAction *enemy;
    VecCopy(&position, point);
    if ((id = find_nearest_hittable_enemy(NULL, radius)) != NO_ENTITY_ID) {
        if ((enemy = get_enemy_entity(id)) != NULL && enemy != m_up) {
            hit_enemy(enemy);
        }
    }
    VecCopy(&position, &saved);
}

void TObjEnePanarmsAtkColli::hit_enemy(TObjAction *enemy) {
    DirectAttackPayload attack = panarms_atk_colli_enemy_attack[0];
    attack.power = attack_power;
    if (last_hit_enemy != enemy) {
        f32 damage = enemy->receive_direct_attack((TObjBase *)m_up, attack, NULL, -1, -1);
        if (damage != 0.0f) {
            enemy->apply_knockback_from_attacker(this, damage);
        }
        last_hit_enemy = enemy;
    }
}

void TObjEnePanarmsAtkColli::hit_player(TObjAction *player) {
    DirectAttackPayload attack = panarms_atk_colli_player_attack[0];
    attack.power = attack_power;
    if (last_hit_player != player) {
        f32 damage = player->receive_direct_attack((TObjBase *)m_up, attack, NULL, -1, -1);
        if (damage != 0.0f) {
            player->apply_knockback_from_attacker(this, damage);
        }
        last_hit_player = player;
    }
}

void TObjEnePanarmsAtkColli::sweep_segment_collisions() {
    Vec step;
    f32 len;
    f32 lim;
    f32 dist;
    s32 i;
    TObjPlayer *player;

    lim = radius * radius;
    VecCopy(&step, &prev_position);
    subtract_vector(&step, &position);
    len = vector_length(&step);
    if (len == 0.0f) {
        step.x = 1.0f;
    }
    normalize_vector(&step);
    step.x *= radius;
    step.z *= radius;
    for (i = 0; i < registered_player_count; i++) {
        player = TObjPlayer::get_player_data(i);
        if (player != NULL && !(player->actorFlags & (ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN))) {
            Vec point = position;
            for (dist = 0.0f; dist < len;) {
                if (!(horizontal_distance_squared(&point, &player->body_center) > lim)) {
                    hit_player(player);
                    break;
                }
                dist += radius;
                vec3_add_to(&point, &step);
            }
        }
    }
    {
        Vec point = position;
        f32 dist2;
        for (dist2 = 0.0f; dist2 < len;) {
            hit_enemy_near(&point);
            dist2 += radius;
            vec3_add_to(&point, &step);
        }
    }
}

void TObjEnePanarmsAtkColli::check_radius_collisions() {
    s32 i;
    TObjPlayer *player;
    f32 lim = radius * radius;
    for (i = 0; i < registered_player_count; i++) {
        player = TObjPlayer::get_player_data(i);
        if (player != NULL && !(player->actorFlags & (ACTOR_FLAG_HIT | ACTOR_FLAG_DEAD | ACTOR_FLAG_HIDDEN)) &&
            !(horizontal_distance_squared(&position, &player->body_center) > lim)) {
            hit_player(player);
        }
    }
    hit_enemy_near(&position);
}

void TObjEnePanarmsAtkColli::run_task() {
    if (--lifetime < 0) {
        queue_destruction();
        return;
    }
    VecCopy(&prev_position, &position);
    vec3_add_to(&position, &velocity);
    radius += radius_growth;
    switch (type) {
    case 0:
        check_radius_collisions();
        return;
    case 1:
        play_persistent_sound(remap_sound_for_area(0x4003BA2A), this, &position, 0, 0);
        sweep_segment_collisions();
        return;
    }
}

TObjEnePanarmsAtkColli *TObjEnePanarmsAtkColli::create(TObject *parent, Vec *position, Vec *velocity, s32 type) {
    return new TObjEnePanarmsAtkColli(parent, position, velocity, type);
}

TObjEnePanarmsAtkColli::~TObjEnePanarmsAtkColli() {}

// Speeds of the beam_down (type 1) and beam_up (type 0) colliders.
extern const f32 panarms_beam_down_speed = 10.0f;
extern const f32 panarms_beam_up_speed = 2.8f;

TObjEnePanarmsAtkColli::TObjEnePanarmsAtkColli(TObject *parent, Vec *position, Vec *velocity, s32 type)
    : TObjEnemy(parent) {
    f32 speed;
    m_name = TObjEnePanarmsAtkColli_class_name;
    VecCopy(&this->position, position);
    VecCopy(&this->velocity, velocity);
    this->type = type;
    last_hit_player = NULL;
    last_hit_enemy = NULL;
    set_param(RT_INDEX_PAN_ARMS);
    attack_power = ((f32 *)get_battle_movement_params(49))[panarms_atk_colli_type_index_table[this->type]];
    if (attack_power < 0.0f) {
        attack_power = 0.0f;
    }
    this->velocity.y = 0.0f;
    if (vector_length(&this->velocity) == 0.0f) {
        this->velocity.x = 1.0f;
    }
    normalize_vector(&this->velocity);
    switch (this->type) {
    case 0: {
        play_sound_effect(remap_sound_for_area(0x4003BC2B), &this->position, 0, 0);
        radius = 5.0f;
        radius_growth = 1.0416666f;
        lifetime = 12;
        const f32 &up_speed = panarms_beam_up_speed;
        speed = up_speed;
        break;
    }
    case 1: {
        radius = 5.0f;
        radius_growth = 0.0f;
        lifetime = 12;
        const f32 &down_speed = panarms_beam_down_speed;
        speed = down_speed;
        break;
    }
    }
    this->velocity.x *= speed;
    this->velocity.z *= speed;
}

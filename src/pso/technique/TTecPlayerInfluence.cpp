#include "pso/effect/particle/ParticleFactory.h"
#include "pso/render/render_util.h"
#include "pso/system/NinjaTypes.h"
#include "types.h"
#include "ArrayCount.h"
#include "pso/object/base/AttackKind.h"
#include "pso/technique/TTecPlayerInfluence.h"
#include "pso/system/vector.h"
#include "pso/technique/TTecRaBarta.h"

#include <stddef.h>

#include "pso/technique/TTecAnti.h"
#include "pso/technique/TTecRaFoie.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/technique/TTecCtrl.h"
#include "pso/player/PlayerSlots.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/object/base/EntityId.h"
#include "pso/technique/TechniqueId.h"

const char *TTecPlayerInfluence::class_name = "TTecPlayerInfluence";

void TTecPlayerInfluence::apply_to_player(TObjPlayer *) {}

TTecPlayerInfluence::TTecPlayerInfluence(TObjBase *owner, Vec *pos, s32 level) : TEffect() {
    m_name = class_name;
    sourceId = NO_ENTITY_ID;
    VecCopy(&position, pos);
    if (level < 0) {
        this->level = 0;
    } else if (level >= 30) {
        this->level = 30;
    } else {
        this->level = level;
    }
    band = get_technique_level_tier(this->level);
    speed = 3.0f;
    lifetime = 90.0f;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    source = owner;
    color.a = 0.2f;
    color.r = 1.0f;
    color.g = 1.0f;
    color.b = 1.0f;
    pad_A0 = 0;
    collisionBody.offset.x = 0.0f;
    collisionBody.offset.y = 0.0f;
    collisionBody.offset.z = 0.0f;
    collisionBody.radius = 10.0f;
    collisionBody.half_width = 1.0f;
    collisionBody.shape = COLLISION_SHAPE_SPHERE;
    collisionBody.flags = COLLISION_BODY_ENABLED | COLLISION_BODY_LOW | COLLISION_BODY_HIGH |
                          COLLISION_BODY_NO_RESPONSE_PLAYER | COLLISION_BODY_ATTACK;
    target = new TObjColli(this);
    if (target != NULL) {
        target->init_collision_body_parts(&collisionBody, 1);
    }
    show_effects = 1;
    if (source != NULL && source->get_entity_id() < 4 && (source->actorFlags & ACTOR_FLAG_HIDDEN)) {
        show_effects = 0;
    }
}

TTecPlayerInfluence::~TTecPlayerInfluence() {
    if (target != NULL) {
        target->free_collision_body_parts();
    }
}

void TTecPlayerInfluence::run_task() {
    sync_collision_radius();
    this->tick_lifetime();
}

void TTecPlayerInfluence::sync_collision_radius() {
    collisionBody.radius = scale.x;
}

void TTecPlayerInfluence::tick_lifetime() {
    age++;
    if ((f32)age > lifetime) {
        queue_destruction();
    }
}

void TTecPlayerInfluence::render() {
    Vec target = { 50.0f, 50.0f, 50.0f };
    approach_vector_in_place(&scale, &target, 2.7f);
    debug_draw_sphere(&position, &color, scale.x);
}

void TTecPlayerInfluence::deliver_technique_to_party_targets() {
    TechniqueContactList *list;
    s32 i;
    if (target == NULL) {
        queue_destruction();
        return;
    }
    if (source->get_entity_id() < 4) {
        list = gather_contacts_for_self(source);
    } else {
        list = find_support_technique_contact_for_target(source);
    }
    for (i = 0; i < list->count; i++) {
        if (TObjColli::is_valid_and_active(list->actors[i])) {
            apply_to_player((TObjPlayer *)list->actors[i]);
        }
    }
}

const s32 support_tec_range_effect_id_table[4] = { 493, 505, 506, 507 };

void TTecPlayerInfluence::spawn_support_tec_range_effect() {
    s16 kind;
    Vec pos;
    s32 i;
    u32 distanceBand;
    TObjPlayer *player;
    s32 j;
    s32 k;
    if (show_effects == 0) {
        return;
    }
    if (sourceId >= 4) {
        return;
    }
    player = get_player_by_client_id(sourceId);
    if (player == NULL) {
        return;
    }
    {
        VecCopy(&pos, &player->position);
        switch (params.effect_kind) {
        case ATTACK_KIND_REVIVE:
#ifndef __MWERKS__
            kind = TECHNIQUE_REVERSER; // the game leaves kind unset here
#endif
            break;
        case ATTACK_KIND_HEAL:
            kind = TECHNIQUE_RESTA;
            break;
        case ATTACK_KIND_ANTI:
            kind = TECHNIQUE_ANTI;
            break;
        case ATTACK_KIND_SHIFTA:
            kind = TECHNIQUE_SHIFTA;
            break;
        case ATTACK_KIND_DEBAND:
            kind = TECHNIQUE_DEBAND;
            break;
        }
        distanceBand = TTecCtrl::classify_distance_band(kind, level, sourceId);
        {
            SupportEffectParticles fx = { { NULL, NULL, NULL } };
            fx.w[0] = spawn_particle_effect(&pos, support_tec_range_effect_id_table[distanceBand]);
            if (distanceBand == 3) {
                fx.w[1] = spawn_particle_effect(&pos, 498);
                fx.w[2] = spawn_particle_effect(&pos, 413);
            }
            switch (kind) {
            case TECHNIQUE_RYUKER:
                break;
            case TECHNIQUE_ANTI:
                for (i = 0; i < ARRAY_COUNT(fx.w); i++) {
                    if (fx.w[i] != NULL) {
                        fx.w[i]->set_tint_color(0xFF4DFF99);
                    }
                }
                break;
            case TECHNIQUE_SHIFTA:
                for (j = 0; j < ARRAY_COUNT(fx.w); j++) {
                    if (fx.w[j] != NULL) {
                        fx.w[j]->set_tint_color(0xFFFF9999);
                    }
                }
                break;
            case TECHNIQUE_DEBAND:
                for (k = 0; k < ARRAY_COUNT(fx.w); k++) {
                    if (fx.w[k] != NULL) {
                        fx.w[k]->set_tint_color(0xFF337FFF);
                    }
                }
                break;
            }
        }
    }
}

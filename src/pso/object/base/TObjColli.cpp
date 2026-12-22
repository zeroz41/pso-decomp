#include "pso/object/base/CollisionActorLookup.h"
#include "pso/object/TObjRoomId.h"
#include "pso/object/base/HitEligibility.h"
#include "pso/system/memory.h"
#include "pso/object/trap/TOTrapAncient02R.h"
#include "pso/object/base/CollisionBodySet.h"
#include "pso/map/CsnGroundQuery.h"
#include "types.h"
#include <string.h>
#include "pso/map/CsnGroundCandidates.h"
#include "pso/system/data/FlagWord.h"
#include "pso/object/base/TObjAction.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"
#include <ginja/BoxCollision.h>
#include "pso/enemy/dd/TObjEneDD_Damage.h"
#include "pso/object/base/TObjMotion.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixTransforms.h>
#include "pso/math/ScratchVectors.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/object/base/TObjBase.h"
#include "pso/system/vector.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/render/render_util.h"
#include "pso/network/TProtocol.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/system/task/TObject.h"
#include "pso/network/TLobby.h"
#include "pso/network/UpdateObjectStateCmd.h"
#include <ginja/MatrixReflect.h>
#include "pso/player/PlayerSlots.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/map/FloorPopulation.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "pso/map/TSetManager.h"
#include "ArrayCount.h"
#include "pso/object/base/TObjColli.h"

s32 entity_table_count;
s32 registered_player_count;
s32 registered_enemy_count;
s32 registered_object_count;
int player_unique_pair_entry_count;

s32 TObjColli::access_object_saved_state(QuestObjectEntry *saved_state, s16 load) {
    s16 index;
    FloorObjectSetRow *entry = (FloorObjectSetRow *)set_entry;
    if (entry == NULL) {
        return 0;
    }
    index = entry->placement.set_index;
    if (index < 0 || index > SET_OBJECT_ROW_COUNT - 1) {
        return 0;
    }
    if (load == 0) {
        quest_object_entries[index].copy_from(saved_state);
    }
    if (load == 1) {
        saved_state->copy_from(&quest_object_entries[index]);
    }
    return 1;
}

CursorAction::CursorAction() {
    kind = CURSOR_ACTION_NONE;
}

void TObjColli::clear_hit_receive_state() {
    hit_receive_state = 0;
}

TObjColli::TObjColli(TObject *parent) : TObjBase(parent) {
    ground_cache = NULL;
    body_count = 0;
    bodies = NULL;
    interactor = NO_ENTITY_ID;
    body_flags = NULL;
    clear_hit_receive_state();
}

TObjColli::~TObjColli() {
    body_count = 0;
    bodies = NULL;
}

void init_entity_tables() {
    entity_table_count = 0;
    registered_player_count = 0;
    registered_enemy_count = 0;
    registered_object_count = 0;
    clear_entity_table();
    clear_hit_actors();
}

void clear_entity_tables(void) {
    clear_entity_table();
    clear_hit_actors();
}

void TObjColli::reset_motion_fields() {
    if (ground_cache != NULL) {
        ground_cache->clear();
    }
}

s32 TObjColli::project_actor_to_ground(Vec *pos, Vec *normal) {
    Vec origin;
    CsnHit *hit;
    u16 id_kind;
    CsnGroundCandidates *cache;
    s32 mask;
    VecCopy(&origin, pos);
    origin.y += 10.0f;
    id_kind = get_entity_id_kind(entity_id);
    mask = 0x15;
    if (id_kind == FIRST_PLAYER_ID) {
        mask = 0x55;
    }
    cache = ground_cache;
    if (cache != NULL) {
        hit = csnVectorUnder(&origin, cache->groups, mask);
    } else {
        hit = csnVecterUnder(&origin, mask);
    }
    if (hit == NULL) {
        return 0;
    }
    VecCopy(pos, &hit->contact->point);
    if (normal != NULL) {
        VecCopy(normal, &hit->contact->normal);
    }
    return 1;
}

CollisionBody *TObjColli::init_collision_body_parts(const CollisionBody *bodies, s32 count) {
    s32 n;
    s32 i;
    if (this->bodies == NULL) {
        body_count = count;
        this->bodies = new CollisionBody[body_count];
        for (i = 0; i < body_count; i++) {
            copy_collision_body(&this->bodies[i], bodies++);
        }
        refresh_collision_body_centers(this);
    }
    if (body_flags == NULL) {
        n = body_count;
        body_flags = new FlagWord[n];
    }
    return this->bodies;
}

void TObjColli::free_collision_body_parts() {
    if (body_flags != NULL) {
        delete[] body_flags;
        body_flags = NULL;
    }
    if (bodies != NULL) {
        delete[] bodies;
        bodies = NULL;
    }
}

void *TObjColli::set_collision_body(CollisionBody *body) {
    body_count = 1;
    bodies = body;
    body_flags = &own_body_flags;
    refresh_collision_body_centers(this);
    return bodies;
}

void TObjColli::clear_collision_bodies() {
    body_flags = NULL;
    bodies = NULL;
}

void TObjColli::update_collisions() {
    check_player_collisions();
    check_enemy_body_collisions();
}

void TObjColli::check_player_collisions() {
    TObjPlayer *player;
    s32 j;
    CollisionBody *contact;
    CollisionBody *body = bodies;
    if (body != NULL) {
        body->flags &= ~(COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_BLOCKED_BY_PLAYER);
        for (j = 0; j < registered_player_count; j++) {
            player = TObjPlayer::get_player_data(j);
            if (player != NULL && player->entity_id < FIRST_ENEMY_ID) {
                contact = find_actor_body_contact(player, 10000.0f);
                if (contact != NULL) {
                    bodies->flags |= COLLISION_BODY_TOUCHES_PLAYER;
                    if (!check_body_flag_pair(bodies->flags, contact->flags) &&
                        respond_to_body_contact(player, contact) != 0) {
                        bodies->flags |= COLLISION_BODY_BLOCKED_BY_PLAYER;
                    }
                }
            }
        }
        if (!(bodies->flags & (COLLISION_BODY_TOUCHES_PLAYER | COLLISION_BODY_BLOCKED_BY_PLAYER))) {
            refresh_collision_body_centers(this);
        }
    }
}

void TObjColli::check_enemy_body_collisions() {
    TObjPlayer *other;
    s32 i;
    CollisionBody *contact;
    if (bodies != NULL) {
        bodies->flags &= ~(COLLISION_BODY_TOUCHES_ENEMY | COLLISION_BODY_BLOCKED_BY_ENEMY);
        for (i = registered_player_count; i < registered_player_count + registered_enemy_count; i++) {
            other = TObjPlayer::get_player_data(i);
            if (other != NULL) {
                if (room == other->room || entity_id < FIRST_ENEMY_ID) {
                    contact = find_actor_body_contact(other, 10000.0f);
                    if (contact != NULL) {
                        bodies->flags |= COLLISION_BODY_TOUCHES_ENEMY;
                        if (!check_body_flag_pair(bodies->flags, contact->flags) &&
                            respond_to_body_contact(other, contact) != 0) {
                            bodies->flags |= COLLISION_BODY_BLOCKED_BY_ENEMY;
                        }
                    }
                }
            }
        }
    }
}

void TObjColli::update_object_contact_flags() {
    TObjPlayer *object;
    s32 j;
    CollisionBody *contact;
    CollisionBody *body = bodies;
    if (body != NULL) {
        body->flags &= ~(COLLISION_BODY_TOUCHES_OBJECT | COLLISION_BODY_BLOCKED_BY_OBJECT);
        for (j = registered_player_count + registered_enemy_count; j < entity_table_count; j++) {
            object = TObjPlayer::get_player_data(j);
            if (object != NULL) {
                contact = find_actor_body_contact(object, 10000.0f);
                if (contact != NULL && !check_body_flag_pair(bodies->flags, contact->flags) &&
                    respond_to_body_contact(object, contact) != 0) {
                    bodies->flags |= COLLISION_BODY_TOUCHES_OBJECT | COLLISION_BODY_BLOCKED_BY_OBJECT;
                }
            }
        }
    }
}

CollisionBody *TObjColli::check_actor_body_contact(TObjColli *target, f32 range) {
    CollisionBodySet a;
    CollisionBodySet b;
    CollisionBody *hit;

    if (target != this && target != NULL && !(actorFlags & ACTOR_FLAG_DEAD) &&
        !(target->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_ITEM))) {
        if (range * range < horizontal_distance_squared(&position, &target->position)) {
            return NULL;
        }
        if (bodies != NULL && target->bodies != NULL) {
            a.colliders = bodies;
            a.count = body_count;
            VecCopy(&a.position, &position);
            a.facing = rotation.y;
            b.colliders = target->bodies;
            b.count = target->body_count;
            VecCopy(&b.position, &target->position);
            b.facing = target->rotation.y;
            hit = refresh_actor_body_spheres(a, b);
            if (hit != NULL) {
                add_hit_actor(target);
                hit->flags |= COLLISION_BODY_HIT;
                return hit;
            }
        }
    }
    return NULL;
}

void TObjEneDD_Damage::update_body_contact_flag(f32 range) {
    CollisionBody *body = bodies;
    if (body) {
        body->flags &= ~COLLISION_BODY_TOUCHES_PLAYER;
        for (s32 i = 0; i < registered_player_count; i++) {
            TObjColli *actor = entity_table[i];
            if (actor && check_actor_body_contact(actor, range)) {
                bodies->flags |= COLLISION_BODY_TOUCHES_PLAYER;
            }
        }
    }
}

void TObjColli::mark_enemy_body_contacts() {
    TObjColli *actor;
    s32 i;
    CollisionBody *body = bodies;
    if (body != NULL) {
        body->flags &= ~COLLISION_BODY_TOUCHES_ENEMY;
        for (i = 0; i < entity_table_count; i++) {
            actor = entity_table[i];
            if (actor == NULL) {
                break;
            }
            u16 actor_id = actor->get_entity_id();
            if (actor_id >= FIRST_ENEMY_ID && actor_id < FIRST_OBJECT_ID &&
                check_actor_body_contact(actor, 100.0f) != NULL) {
                bodies->flags |= COLLISION_BODY_TOUCHES_ENEMY;
            }
        }
    }
}

CollisionBody *TObjColli::find_actor_body_contact(TObjColli *target, f32 limit) {
    CollisionBodySet source, destination;
    CollisionBody *result;
    if (target != this && target != NULL && !(actorFlags & ACTOR_FLAG_DEAD) &&
        !(target->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_ITEM))) {
        if (limit < horizontal_distance_squared(&position, &target->position)) {
            return NULL;
        }
        CollisionBody *data = bodies;
        if (data != NULL && target->bodies != NULL) {
            source.colliders = data;
            source.count = body_count;
            VecCopy(&source.position, &position);
            source.facing = rotation.y;
            destination.colliders = target->bodies;
            destination.count = target->body_count;
            VecCopy(&destination.position, &target->position);
            destination.facing = target->rotation.y;
            result = refresh_actor_body_spheres(source, destination);
            if (result != NULL) {
                add_hit_actor(target);
                return result;
            }
        }
    }
    return NULL;
}

CollisionBody *refresh_actor_body_spheres(CollisionBodySet source_set, CollisionBodySet destination_set) {
    CollisionBox boxAA, boxBB, boxAB, boxBA;
    Vec worldA, worldB, offsetA, offsetB;
    CollisionSphere sphereAB, sphereBA, sphereAA, sphereBB;
    CollisionBody *source;
    CollisionBody *destination;
    s32 facingA, facingB, countA, countB;
    s32 flags;
    s32 i, j;
    countA = source_set.count;
    countB = destination_set.count;
    for (i = 0; i < countA; ++i) {
        source = &source_set.colliders[i];
        flags = source->flags;
        VecCopy(&worldA, &source_set.position);
        VecCopy(&offsetA, &source->offset);
        facingA = source_set.facing;
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, facingA);
        rotate_vector_by_current_matrix(&offsetA, &offsetA);
        pop_matrix();
        vec3_add_to(&worldA, &offsetA);
        VecCopy(&source->center, &worldA);
        VecCopy(&worldA, &source_set.position);
        for (j = 0; j < countB; ++j) {
            destination = &destination_set.colliders[j];
            if (check_body_flags(flags, destination->flags)) {
                VecCopy(&worldB, &destination_set.position);
                VecCopy(&offsetB, &destination->offset);
                facingB = destination_set.facing;
                push_matrix_from(identity_matrix);
                rotate_matrix_y(0, facingB);
                rotate_vector_by_current_matrix(&offsetB, &offsetB);
                pop_matrix();
                vec3_add_to(&worldB, &offsetB);
                VecCopy(&destination->center, &worldB);
                VecCopy(&worldB, &destination_set.position);
                switch (source->shape) {
                case COLLISION_SHAPE_BOX:
                    switch (destination->shape) {
                    case COLLISION_SHAPE_BOX:
                        build_collision_box_corners(worldA, facingA, source, &boxAA);
                        build_collision_box_corners(worldB, facingB, destination, &boxBB);
                        if (test_box_overlap(boxAA.corners, boxBB.corners))
                            return destination;
                        break;
                    case COLLISION_SHAPE_SPHERE:
                    default:
                        build_collision_box_corners(worldA, facingA, source, &boxAB);
                        test_collider_sphere_overlap_xz(worldB, destination, &sphereAB);
                        if (test_box_sphere_contact(boxAB.corners, &sphereAB))
                            return destination;
                        break;
                    }
                    break;
                case COLLISION_SHAPE_SPHERE:
                default:
                    switch (destination->shape) {
                    case COLLISION_SHAPE_BOX:
                        test_collider_sphere_overlap_xz(worldA, source, &sphereBA);
                        build_collision_box_corners(worldB, facingB, destination, &boxBA);
                        if (test_box_sphere_contact(boxBA.corners, &sphereBA))
                            return destination;
                        break;
                    case COLLISION_SHAPE_SPHERE:
                    default:
                        test_collider_sphere_overlap_xz(worldA, source, &sphereAA);
                        test_collider_sphere_overlap_xz(worldB, destination, &sphereBB);
                        if (spheres_overlap(&sphereAA, &sphereBB))
                            return destination;
                        break;
                    }
                    break;
                }
            }
        }
    }
    return NULL;
}

s32 test_player_body_overlap_at(TObjMapWarp *, TObjColli *player, const Vec *pos) {
    CollisionBodySet source;
    CollisionBodySet destination;
    s32 i;
    TObjColli *other;
    CollisionBody *body;

    if (player != NULL && (body = player->bodies) != NULL) {
        source.colliders = body;
        source.count = player->body_count;
        VecCopy(&source.position, pos);
        source.facing = player->rotation.y;
        for (i = 0; i < entity_table_count; i++) {
            other = TObjPlayer::get_player_data(i);
            if (other != NULL && other != player && (body = other->bodies) != NULL) {
                destination.colliders = body;
                destination.count = other->body_count;
                VecCopy(&destination.position, &other->position);
                destination.facing = other->rotation.y;
                if (refresh_actor_body_spheres(source, destination) != NULL) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 test_player_overlap_with_players(TObjColli *, TObjColli *source, Vec *pos, CollisionBody *out) {
    CollisionBodySet a;
    CollisionBodySet b;
    s32 i;
    TObjColli *other;
    CollisionBody *hit;

    if (source != NULL && source->bodies != NULL) {
        a.colliders = source->bodies;
        a.count = source->body_count;
        VecCopy(&a.position, pos);
        a.facing = source->rotation.y;
        for (i = registered_player_count; i < entity_table_count; i++) {
            other = TObjPlayer::get_player_data(i);
            if (other != NULL && other != source && !other->test_actor_flags(ACTOR_FLAG_DEAD | ACTOR_FLAG_ITEM) &&
                other->bodies != NULL && horizontal_distance_squared(&source->position, &other->position) < 10000.0f) {
                b.colliders = other->bodies;
                b.count = other->body_count;
                VecCopy(&b.position, &other->position);
                b.facing = other->rotation.y;
                hit = refresh_actor_body_spheres(a, b);
                if (hit != NULL) {
                    if (out != NULL) {
                        copy_collision_body(out, hit);
                    }
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 check_body_flags(s32 flags, s32 other_flags) {
    s32 shared;

    shared = flags & other_flags;
    if (!(shared & COLLISION_BODY_ENABLED)) {
        return 0;
    }
    if (!(shared & (COLLISION_BODY_LOW | COLLISION_BODY_HIGH))) {
        return 0;
    }
    if (((flags & COLLISION_BODY_IGNORE_PLAYER) && (other_flags & COLLISION_BODY_PLAYER)) ||
        ((other_flags & COLLISION_BODY_IGNORE_PLAYER) && (flags & COLLISION_BODY_PLAYER))) {
        return 0;
    }
    if (((flags & COLLISION_BODY_IGNORE_NPC) && (other_flags & COLLISION_BODY_NPC)) ||
        ((other_flags & COLLISION_BODY_IGNORE_NPC) && (flags & COLLISION_BODY_NPC))) {
        return 0;
    }
    if (((flags & COLLISION_BODY_IGNORE_ENEMY) && (other_flags & COLLISION_BODY_ENEMY)) ||
        ((other_flags & COLLISION_BODY_IGNORE_ENEMY) && (flags & COLLISION_BODY_ENEMY))) {
        return 0;
    }
    if (((flags & COLLISION_BODY_IGNORE_OBJECT) && (other_flags & COLLISION_BODY_OBJECT)) ||
        ((other_flags & COLLISION_BODY_IGNORE_OBJECT) && (flags & COLLISION_BODY_OBJECT))) {
        return 0;
    }
    if (((flags & COLLISION_BODY_IGNORE_ATTACK) && (other_flags & COLLISION_BODY_ATTACK)) ||
        ((other_flags & COLLISION_BODY_IGNORE_ATTACK) && (flags & COLLISION_BODY_ATTACK))) {
        return 0;
    }
    return 1;
}

s32 check_body_flag_pair(s32 flags, s32 other_flags) {
    if (((flags & COLLISION_BODY_PLAYER) && (other_flags & COLLISION_BODY_NO_RESPONSE_PLAYER)) ||
        ((flags & COLLISION_BODY_NO_RESPONSE_PLAYER) && (other_flags & COLLISION_BODY_PLAYER))) {
        return 1;
    }
    if (((flags & COLLISION_BODY_NPC) && (other_flags & COLLISION_BODY_NO_RESPONSE_NPC)) ||
        ((flags & COLLISION_BODY_NO_RESPONSE_NPC) && (other_flags & COLLISION_BODY_NPC))) {
        return 1;
    }
    if (((flags & COLLISION_BODY_ENEMY) && (other_flags & COLLISION_BODY_NO_RESPONSE_ENEMY)) ||
        ((flags & COLLISION_BODY_NO_RESPONSE_ENEMY) && (other_flags & COLLISION_BODY_ENEMY))) {
        return 1;
    }
    if (((flags & COLLISION_BODY_OBJECT) && (other_flags & COLLISION_BODY_NO_RESPONSE_OBJECT)) ||
        ((flags & COLLISION_BODY_NO_RESPONSE_OBJECT) && (other_flags & COLLISION_BODY_OBJECT))) {
        return 1;
    }
    if (((flags & COLLISION_BODY_ATTACK) && (other_flags & COLLISION_BODY_NO_RESPONSE_ATTACK)) ||
        ((flags & COLLISION_BODY_NO_RESPONSE_ATTACK) && (other_flags & COLLISION_BODY_ATTACK))) {
        return 1;
    }
    return 0;
}

s32 TObjColli::respond_to_body_contact(TObjColli *other, CollisionBody *contact) {
    if (other != NULL && contact != NULL) {
        switch (contact->shape) {
        case COLLISION_SHAPE_SPHERE:
            return resolve_actor_sphere_contact(this, other, contact);
        default:
            return resolve_player_box_contact(this, other, contact);
        }
    }
    return 0;
}

// Turns the step v by yaw and moves the actor there when the ground under
// that point is found.
#define TRY_STEP(yaw)                                                                                                  \
    push_matrix_from(identity_matrix);                                                                                 \
    rotate_matrix_y(0, (yaw));                                                                                         \
    rotate_vector_by_current_matrix(&v, &v);                                                                           \
    pop_matrix();                                                                                                      \
    vec3_add_to(&v, &actor->position);                                                                                 \
    if (actor->project_actor_to_ground(&v, NULL) != 0) {                                                               \
        VecCopy(&actor->position, &v);                                                                                 \
        moved = 1;                                                                                                     \
    }

s32 resolve_player_box_contact(TObjColli *actor, TObjColli *other, CollisionBody *contact) {
    Vec radial;
    Vec v;
    s32 moved;
    if (other == NULL || contact == NULL) {
        return 0;
    }
    VecCopy(&radial, &actor->prev_position);
    subtract_vector(&radial, &contact->center);
    if (enable_v2_features != 0 && actor->entity_id < FIRST_ENEMY_ID) {
        f32 hw = contact->half_width;
        f32 hd = contact->radius;
        f32 xl;
        f32 zl;
        f32 xx;
        f32 zz;
        f32 dx;
        f32 dz;
        moved = 0;
        xl = __fmadds(hw, hw, actor->get_collision_body_radius(0));
        zl = __fmadds(hd, hd, actor->get_collision_body_radius(0));
        VecCopy(&scratch_vec, &radial);
        push_matrix_from(identity_matrix);
        rotate_matrix_y(0, -other->rotation.y);
        rotate_vector_by_current_matrix(&scratch_vec, &scratch_vec);
        pop_matrix();
        xx = scratch_vec.x * scratch_vec.x;
        zz = scratch_vec.z * scratch_vec.z;
        dx = xl - xx;
        dz = zl - zz;
        if (xx + zz < 1e-5f) {
            v.x = 0.0f;
            v.y = 0.0f;
            v.z = 0.1f;
            TRY_STEP(actor->rotation.y);
        } else if (contact->flags & 0x20000000) {
            v.x = v.y = v.z = 0.0f;
            if (hd < hw) {
                if (0.0f < scratch_vec.z) {
                    v.z = 0.1f;
                } else {
                    v.z = -0.1f;
                }
            } else {
                if (0.0f < scratch_vec.x) {
                    v.x = 0.1f;
                } else {
                    v.x = -0.1f;
                }
            }
            TRY_STEP(other->rotation.y);
        } else if (dx < dz) {
            v.x = scratch_vec.x < 0.0f ? -0.1f : 0.1f;
            v.z = v.y = 0.0f;
            TRY_STEP(other->rotation.y);
            v.x = 0.0f;
            v.y = 0.0f;
            if (scratch_vec.z < 0.0f) {
                v.z = -0.010000001f;
            } else {
                v.z = 0.010000001f;
            }
            TRY_STEP(other->rotation.y);
        } else {
            v.x = 0.0f;
            v.y = 0.0f;
            if (scratch_vec.z < 0.0f) {
                v.z = -0.1f;
            } else {
                v.z = 0.1f;
            }
            TRY_STEP(other->rotation.y);
            v.x = scratch_vec.x < 0.0f ? -0.010000001f : 0.010000001f;
            v.z = v.y = 0.0f;
            TRY_STEP(other->rotation.y);
        }
        if (moved != 0) {
            return moved;
        }
    }
    if (angle_difference_abs((s32)(RADIANS_TO_ANGLE * atan2_float(radial.x, radial.z)), actor->rotation.y) < 0x3000) {
        return 0;
    }
    if (actor->project_actor_to_ground(&actor->prev_position, NULL) != 0) {
        VecCopy(&actor->position, &actor->prev_position);
        return 1;
    }
    return 1;
}

#undef TRY_STEP

s32 resolve_actor_sphere_contact(TObjColli *actor, TObjColli *, CollisionBody *contact) {
    Vec displacement;
    f32 tangent_scale;
    s32 turn;
    u16 angle;
    if (horizontal_distance_squared(&actor->position, &actor->prev_position) < 9.9999994e-11f) {
        return 0;
    }
    VecCopy(&displacement, &contact->center);
    subtract_vector(&displacement, &actor->prev_position);
    angle = angle_diff_s16(RADIANS_TO_ANGLE * atan2_float(displacement.x, displacement.z), actor->rotation.y);
    if ((s32)angle < ANGLE_DEGREES(90)) {
        tangent_scale = 0.25f;
        turn = ANGLE_DEGREES(90);
    } else {
        turn = ANGLE_DEGREES(270);
        if ((s32)angle < ANGLE_DEGREES(270)) {
            return 0;
        }
        tangent_scale = 0.25f;
    }
    if (actor->entity_id >= FIRST_ENEMY_ID) {
        push_matrix_from(&identity_matrix);
        rotate_matrix_y(0, turn);
        rotate_vector_by_current_matrix(&displacement, &displacement);
        pop_matrix();
        if (1e-5f < ((displacement.x * displacement.x) + (displacement.z * displacement.z))) {
            displacement.y = 0.0f;
            normalize_vector(&displacement);
            displacement.x = (displacement.x * tangent_scale);
            displacement.z *= tangent_scale;
            vec3_add_to(&displacement, &actor->prev_position);
            if (actor->project_actor_to_ground(&displacement, NULL) != 0) {
                VecCopy(&actor->position, &displacement);
                return 1;
            }
        }
    }
    if (actor->project_actor_to_ground(&actor->prev_position, NULL) != 0) {
        VecCopy(&actor->position, &actor->prev_position);
        return 1;
    }
    return 0;
}

void copy_collision_sphere(CollisionSphere *dst, CollisionSphere *src) {
    *dst = *src;
}

s32 test_collider_sphere_overlap_xz(Vec, CollisionBody *body, CollisionSphere *out) {
    CollisionSphere sphere;
    VecCopy(&sphere.center, &body->center);
    sphere.center.y = 0.0f;
    sphere.radius = body->radius;
    if (out != NULL) {
        copy_collision_sphere(out, &sphere);
        return 1;
    }
    return 0;
}

CollisionBox *copy_collision_box(CollisionBox *dst, const CollisionBox *src) {
    *dst = *src;
    return dst;
}

s32 build_collision_box_corners(Vec origin, s32 facing, CollisionBody *body, CollisionBox *out) {
    Vec pos;
    CollisionBox box;
    s32 i;
    f32 y, nx, nz, ny, x, z;
    VecCopy(&pos, &body->center);
    y = 50.0f;
    pos.y = 0.0f;
    ny = -y;
    x = body->half_width;
    z = body->radius;
    nx = -x;
    nz = -z;
    box.corners[0].x = nx;
    box.corners[0].y = y;
    box.corners[0].z = z;
    box.corners[1].x = nx;
    box.corners[1].y = y;
    box.corners[1].z = nz;
    box.corners[2].x = x;
    box.corners[2].y = y;
    box.corners[2].z = nz;
    box.corners[3].x = x;
    box.corners[3].y = y;
    box.corners[3].z = z;
    box.corners[4].x = nx;
    box.corners[4].y = ny;
    box.corners[4].z = z;
    box.corners[5].x = nx;
    box.corners[5].y = ny;
    box.corners[5].z = nz;
    box.corners[6].x = x;
    box.corners[6].y = ny;
    box.corners[6].z = nz;
    box.corners[7].x = x;
    box.corners[7].y = ny;
    box.corners[7].z = z;
    push_matrix_from(identity_matrix);
    rotate_matrix_y(0, facing);
    for (i = 0; i < ARRAY_COUNT(box.corners); i++) {
        rotate_vector_by_current_matrix(&box.corners[i], &box.corners[i]);
        vec3_add_to(&box.corners[i], &pos);
    }
    pop_matrix();
    if (out != NULL) {
        copy_collision_box(out, &box);
        return 1;
    }
    return 0;
}

void refresh_collision_body_centers(TObjColli *obj) {
    Vec center;
    s32 n;
    s32 i;
    if (obj == NULL) {
        return;
    }
    if (obj->bodies == NULL) {
        return;
    }
    if (!obj->all_parents_unqueued_for_destruction()) {
        return;
    }
    n = obj->body_count;
    push_matrix_from(identity_matrix);
    rotate_matrix_y(0, obj->rotation.y);
    for (i = 0; i < n; i++) {
        VecCopy(&center, &obj->bodies[i].offset);
        rotate_vector_by_current_matrix(&center, &center);
        vec3_add_to(&center, &obj->position);
        VecCopy(&obj->bodies[i].center, &center);
    }
    pop_matrix();
}

int set_hit_actor_slot(int slot, TObjColli *actor) {
    hit_actor_table[slot] = actor;
    return slot;
}

s32 add_hit_actor(TObjColli *actor) {
    s32 slot;
    TObjColli *hit_actor;

    for (slot = 0;;) {
        hit_actor = TObjPlayer::get_hit_actor(slot);
        if (hit_actor == actor) {
            return slot;
        }
        if (hit_actor == NULL) {
            return set_hit_actor_slot(slot, actor);
        }
        slot += 1;
        if (slot >= 16) {
            return -1;
        }
    }
}

void clear_hit_actors() {
    int i;
    for (i = 0; i < 16; i++) {
        set_hit_actor_slot(i, NULL);
    }
}

void TObjColli::collision_update_stub() {}

TObjColli *find_entity_by_id(u16 id) {
    s32 lo;
    s32 mid;
    s32 hi;
    TObjColli *entity;
    if (id == NO_ENTITY_ID) {
        return NULL;
    }
    if (id < CLIENT_SLOT_COUNT) {
        return get_player_by_client_id(id);
    }
    lo = 0;
    hi = entity_table_count - 1;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        if (entity_table[mid]->entity_id < id) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    entity = entity_table[lo];
    if (entity != NULL && entity->entity_id == id) {
        return entity;
    }
    return NULL;
}

u16 TObjColli::register_entity_by_id() {
    u16 id;
    s32 lo;
    s32 mid;
    s32 hi;
    u16 actor_id;

    id = entity_id;
    if (id == NO_ENTITY_ID) {
        return id;
    }
    hi = entity_table_count - 1;
    if (hi > -1 && id < entity_table[hi]->entity_id) {
        lo = 0;
        while (lo < hi) {
            mid = (lo + hi) / 2;
            if (entity_table[mid]->entity_id < id) {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        if (id == entity_table[lo]->entity_id) {
            return id;
        }
        memcpy(&entity_table[lo + 1], &entity_table[lo], (entity_table_count - lo) * sizeof(*entity_table));
    } else {
        lo = entity_table_count;
    }
    entity_table[lo] = this;
    entity_table_count++;
    actor_id = get_entity_id();
    if (actor_id < FIRST_ENEMY_ID) {
        registered_player_count++;
    } else if (actor_id < FIRST_OBJECT_ID) {
        registered_enemy_count++;
    } else {
        registered_object_count++;
    }
    return id;
}

void TObjColli::register_object_by_id() {
    get_or_assign_entity_id(0);
    register_entity_by_id();
}

s32 TObjColli::unregister_object_by_id() {
    s32 mid;
    s32 lo = 0;
    s32 hi;
    s32 count;
    u16 id = entity_id;
    count = entity_table_count;
    hi = count - 1;
    while (lo < hi) {
        mid = (lo + hi) / 2;
        if (entity_table[mid]->entity_id < id) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    if (entity_table[lo] == this) {
        memcpy(&entity_table[lo], &entity_table[lo + 1], (count - (lo + 1)) * sizeof(*entity_table));
        entity_table_count--;
        u16 own_id = get_entity_id();
        if (own_id < FIRST_ENEMY_ID) {
            registered_player_count--;
        } else if (own_id < FIRST_OBJECT_ID) {
            registered_enemy_count--;
        } else {
            registered_object_count--;
        }
        entity_table[entity_table_count] = NULL;
        return id;
    }
    return 0xFFFF;
}

void clear_entity_table() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(entity_table); i++) {
        entity_table[i] = NULL;
    }
    entity_table_count = 0;
}

void TObjColli::send_object_state_update(QuestObjectEntry *source) {
    QuestObjectEntry state;
    FloorObjectSetRow *entry;
    if (source != NULL) {
        state.copy_from(source);
    } else {
        access_object_saved_state(&state, 1);
    }
    entry = (FloorObjectSetRow *)set_entry;
    if (entry != NULL) {
        G_UpdateObjectState_6x0B packet;
        packet.init();
        packet.header.entity_id = entity_id;
        packet.flags = state.flags;
        packet.object_index = entry->placement.set_index;
        packet.send();
    }
}

void handle_6x0B_update_object_state(game_subcommand *subcommand) {
    G_UpdateObjectState_6x0B *packet = static_cast<G_UpdateObjectState_6x0B *>(subcommand);
    QuestObjectEntry state;
    TObjColli *object;
    bswap_object_state(packet);
    object = find_entity_by_id(packet->header.entity_id);
    if (object != NULL) {
        object->access_object_saved_state(&state, 1);
        state.flags = packet->flags;
        object->access_object_saved_state(&state, 0);
        object->apply_saved_state(&state, 1);
    } else {
        QuestObjectEntry fallback = quest_object_entries[packet->object_index];
        fallback.flags = packet->flags;
        set_quest_object_entry(packet->object_index, &fallback);
    }
}

TObjAction *resolve_hittable_target(u16 actor_id, s16 collider) {
    TObjColli *target = find_entity_by_id(actor_id);
    if (target == NULL) {
        return NULL;
    }
    if (!target->all_parents_unqueued_for_destruction() ||
        target->test_actor_flags(ACTOR_FLAG_DEAD | ACTOR_FLAG_UNTARGETABLE | ACTOR_FLAG_INVULNERABLE)) {
        return NULL;
    }
    if (!target->test_collision_body_flags(collider, COLLISION_BODY_ENABLED)) {
        return NULL;
    }
    if (obj_is_hit_receivable(target) == 0) {
        return NULL;
    }
    return static_cast<TObjAction *>(target);
}

f32 TObjColli::get_collision_body_radius(s32 body) {
    if (bodies != NULL) {
        return bodies[body].radius;
    }
    return 0.0f;
}

s32 TObjColli::test_collision_body_flags(s32 body, s32 flags) {
    CollisionBody *list = bodies;
    if (list != NULL) {
        return (u8)((flags & list[body].flags) != 0);
    }
    return 0;
}

void TObjColli::set_collision_body_flags(s32 body, s32 flags) {
    CollisionBody *list = bodies;
    if (list != NULL) {
        list[body].flags |= flags;
    }
}

void TObjColli::clear_collision_body_flags(s32 body, u32 flags) {
    CollisionBody *list = bodies;
    if (list != NULL) {
        list[body].flags &= ~flags;
    }
}

void reset_global_table(void) {
    memset(player_unique_pair_entries, 0, sizeof(player_unique_pair_entries));
    player_unique_pair_entry_count = 0;
}

void add_unique_pair_entry(TObjColli *target, s32 body) {
    ActorBodyHit *p;
    s32 i;
    if ((u32)player_unique_pair_entry_count < 16) {
        p = player_unique_pair_entries;
        for (i = 0; i != player_unique_pair_entry_count; i++, p++) {
            if (p->target == target && p->body == body) {
                return;
            }
        }
        p->target = target;
        p->body = body;
        player_unique_pair_entry_count++;
    }
}

// Places the set's bodies at its position and records (in the unique pair
// table) every body of the `count` registered actors from table slot `start`
// that one of them touches.
void collect_body_contacts(CollisionBodySet *set, s32 start, s32 count) {
    CollisionBody *body;
    s32 n;
    int facing;
    f32 s;
    f32 c;
    int flags;
    s32 shape;
    TObjColli **entry;
    s32 i;
    TObjColli *actor;
    CollisionBody *other_body;
    int other_facing;
    s32 other_count;
    s32 j;
    CollisionBody *hit;

    if (set == NULL || set->colliders == NULL || set->count <= 0) {
        return;
    }
    body = set->colliders;
    n = set->count;
    facing = set->facing;
    Vec pos = set->position;
    s = sin_table_lookup(facing);
    c = cos_table_lookup(facing);
    for (; n != 0; n--, body++) {
        CollisionBox box;
        CollisionSphere sphere;
        flags = body->flags;
        shape = body->shape;
        body->center.x = __fmadds(body->offset.x, s, pos.x);
        body->center.y = pos.y + body->offset.y;
        body->center.z = __fmadds(body->offset.z, c, pos.z);
        if (body->shape == COLLISION_SHAPE_BOX) {
            build_collision_box_corners(pos, facing, body, &box);
        } else {
            sphere.center.x = body->center.x;
            sphere.center.y = 0.0f;
            sphere.center.z = body->center.z;
            sphere.radius = body->radius;
        }
        entry = &entity_table[start];
        for (i = count; i != 0; i--) {
            actor = *entry++;
            if (actor != NULL && !(actor->actorFlags & (ACTOR_FLAG_DEAD | ACTOR_FLAG_ITEM)) && actor->bodies != NULL &&
                horizontal_distance_squared(&pos, &actor->position) < 40000.0f) {
                Vec other_pos = actor->position;
                other_body = actor->bodies;
                other_facing = actor->rotation.y;
                other_count = actor->body_count;
                push_matrix_from(identity_matrix);
                rotate_matrix_y(0, other_facing);
                for (j = 0; j != other_count; j++, other_body++) {
                    CollisionBox other_box;
                    Vec offset;
                    CollisionSphere other_sphere;
                    hit = NULL;
                    if (check_body_flags(flags, other_body->flags)) {
                        rotate_vector_by_current_matrix(&other_body->offset, &offset);
                        other_body->center.x = other_pos.x + offset.x;
                        other_body->center.y = other_pos.y + offset.y;
                        other_body->center.z = other_pos.z + offset.z;
                        if (other_body->shape == COLLISION_SHAPE_BOX) {
                            build_collision_box_corners(other_pos, other_facing, other_body, &other_box);
                            if (shape == 1) {
                                if (test_box_overlap(box.corners, other_box.corners)) {
                                    hit = other_body;
                                }
                            } else if (test_box_sphere_contact(other_box.corners, &sphere)) {
                                hit = other_body;
                            }
                        } else {
                            other_sphere.center.x = other_body->center.x;
                            other_sphere.center.y = 0.0f;
                            other_sphere.center.z = other_body->center.z;
                            other_sphere.radius = other_body->radius;
                            if (shape == 1) {
                                if (test_box_sphere_contact(box.corners, &other_sphere)) {
                                    hit = other_body;
                                }
                            } else if (spheres_overlap(&sphere, &other_sphere)) {
                                hit = other_body;
                            }
                        }
                    }
                    if (hit != NULL) {
                        add_unique_pair_entry(actor, j);
                    }
                }
                pop_matrix();
            }
        }
    }
}

void collect_object_body_contacts(CollisionBodySet *set) {
    collect_body_contacts(set, registered_player_count + registered_enemy_count, registered_object_count);
}

void collect_enemy_body_contacts(CollisionBodySet *set) {
    collect_body_contacts(set, registered_player_count, registered_enemy_count);
}

void collect_player_body_contacts(CollisionBodySet *set) {
    collect_body_contacts(set, 0, registered_player_count);
}

TObjColli *entity_table[396];
TObjColli *hit_actor_table[16];
ActorBodyHit player_unique_pair_entries[16];

s32 TObjColli::is_body_flag_valid(s32 index, u16 client) {
    if (body_flags == NULL) {
        return 0;
    }
    if (client >= (u32)CLIENT_SLOT_COUNT) {
        return 0;
    }
    return index < body_count;
}

void TObjColli::set_body_flag(s32 index, u16 client) {
    if (is_body_flag_valid(index, client)) {
        body_flags[index].set(1 << client);
    }
}

void TObjColli::clear_body_flag(s32 index, u16 client) {
    if (is_body_flag_valid(index, client)) {
        body_flags[index].clear(1 << client);
    }
}

s32 TObjColli::test_body_flag(s32 index, u16 client) {
    if (is_body_flag_valid(index, client)) {
        return body_flags[index].test_flags_any(1 << client);
    }
    return 0;
}

void set_bodies_collision_flag(CollisionBody *arr, s32 n);

void TObjColli::enable_all_bodies() {
    set_bodies_collision_flag(bodies, body_count);
}

void clear_bodies_collision_flag(CollisionBody *arr, s32 n);

void TObjColli::disable_all_bodies() {
    clear_bodies_collision_flag(bodies, body_count);
}

void set_bodies_collision_flag(CollisionBody *arr, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        arr->flags |= 1;
        arr++;
    }
}

void clear_bodies_collision_flag(CollisionBody *arr, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        arr->flags &= ~1;
        arr++;
    }
}

void TObjColli::set_collision_body_team1(CollisionBody *body_list, s32 index) {
    if (body_list != NULL) {
        body_list[index].flags |= COLLISION_BODY_TEAM1;
    }
}

void TObjColli::set_collision_body_team0(CollisionBody *body_list, s32 index) {
    if (body_list != NULL) {
        body_list[index].flags |= COLLISION_BODY_TEAM0;
    }
}

void load_main_cursor_resources() {}

void free_main_cursor_resources() {}

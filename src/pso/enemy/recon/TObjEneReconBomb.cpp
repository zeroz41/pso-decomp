#include "pso/system/BmlAccessors.h"
#include "pso/enemy/EnemyTargeting.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/enemy/recon/TObjEneReconBomb.h"
#include "pso/system/vector.h"
#include <ginja/MatrixStack.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/player/PlayerSlots.h"
#include "pso/render/render_util.h"
#include <ginja/MatrixTransforms.h>
#include "pso/render/BlobShadow.h"
#include "pso/render/render_util.h"
#include <ginja/DebugFont.h>
#include <ginja/MatrixStack.h>
#include <ginja/ProjectedStripDraw.h>
#include "pso/object/base/TObjChara.h"
#include "pso/enemy/recon/TObjEneRecobox.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/system/SoundEffect.h"
#include "pso/player/PlayerCommands.h"
#include <ginja/AngleLookup.h>
#include "pso/enemy/recon/TObjEneRecon.h"
#include "pso/system/task/TObject.h"
#include "pso/map/CsnQuery.h"
#include <ginja/MatrixOps.h>
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/object/base/TObjBase.h"
#include "AngleUnits.h"
#include "pso/object/base/EntityId.h"
#include "pso/object/base/AttackKind.h"

extern "C" {
BmlResource *recon_bomb_bml_resource;
}

extern const char *recon_bomb_name;

const char *recon_bomb_name = "TObjEneReconBomb";

void TObjEneReconBomb::load_resources() {
    recon_bomb_bml_resource = TObjEneRecobox::get_bml_resource();
}

TObjEneReconBomb *TObjEneReconBomb::create(TObject *parent, TObjEneRecon *recon, const Vec *pos) {
    return new TObjEneReconBomb(parent, recon, pos);
}

void TObjEneReconBomb::release_resources() {}

TObjEneReconBomb::TObjEneReconBomb(TObject *parent, TObjEneRecon *recon, const Vec *pos) : TObjChara(parent) {
    f32 s;
    f32 c;

    m_name = recon_bomb_name;
    owner = recon;
    owner_id = owner->get_entity_id();
    blast_radius = owner->get_bomb_radius();
    blast_power = owner->get_bomb_power();
    launch_speed = owner->get_bomb_speed();
    lifetime = owner->calc_scaled_value();
    rotation.y = ((TObjBase *)m_up)->rotation.y;
    VecCopy(&position, pos);
    s = sin_table_lookup(rotation.y);
    c = cos_table_lookup(rotation.y);
    velocity.x = launch_speed * s;
    velocity.y = 0.0f;
    velocity.z = launch_speed * c;
    age = 0;
    state = RECON_BOMB_STATE_FALLING;
}

TObjEneReconBomb::~TObjEneReconBomb() {}

extern "C" {

void TObjEneReconBomb::run_task() {
    Vec pos;
    s32 i;
    TObjPlayer *pl;
    if (owner == 0) {
        queue_destruction();
        return;
    }
    if (++age > lifetime || owner->is_dead()) {
        state = RECON_BOMB_STATE_BLAST;
    }
    switch (state) {
    case RECON_BOMB_STATE_FALLING:
    case RECON_BOMB_STATE_BOUNCING: {
        velocity.x *= 0.95f;
        velocity.y += -0.1f;
        velocity.z *= 0.95f;
        VecCopy(&pos, &position);
        vec3_add_to(&pos, &velocity);
        Vec g = pos;
        if (project_actor_to_ground(this, &g, &ground_normal) != 0) {
            ground_y = g.y;
            if (pos.y <= g.y) {
                pos.y = ground_y;
                if (state == RECON_BOMB_STATE_FALLING) {
                    velocity.y *= -0.5f;
                    state = RECON_BOMB_STATE_BOUNCING;
                } else {
                    state = RECON_BOMB_STATE_RESTING;
                }
            } else if (csnVector(&position, &pos, 0x100) != 0) {
                VecCopy(&pos, &position);
                state = RECON_BOMB_STATE_BLAST;
            }
        } else {
            state = RECON_BOMB_STATE_BLAST;
        }
        VecCopy(&position, &pos);
        break;
    }
    case RECON_BOMB_STATE_RESTING:
        if (has_player_nearby() != 0) {
            state = RECON_BOMB_STATE_BLAST;
        }
        break;
    case RECON_BOMB_STATE_BLAST:
    default:
        play_sound_effect(TObjEneRecobox::remap_area_sound_id(0x4003A80B), &position, 0, 0);
        spawn_particle_effect_with_flags(&position, 69, PARTICLE_FLAG_ANY_DISTANCE);
        spawn_particle_effect_with_flags(&position, 70, PARTICLE_FLAG_ANY_DISTANCE);
        for (i = 0; i < entity_table_count; i++) {
            pl = TObjPlayer::get_player_data(i);
            if (TObjCollidable::is_valid_and_active(pl) && pl != 0 && pl->get_entity_id() < FIRST_ENEMY_ID &&
                !pl->is_actor_dead()) {
                if (horizontal_distance_squared(&pl->body_center, &body_center) <= blast_radius * blast_radius) {
                    DirectAttackPayload attack;
                    attack.kind = ATTACK_KIND_PHYSICAL;
                    attack.power = blast_power;
                    pl->apply_knockback_from_attacker(owner, pl->receive_direct_attack(owner, attack, NULL, -1, -1));
                }
            }
        }
        queue_destruction();
        break;
    }
}

void TObjEneReconBomb::render() {
    struct {
        f32 x, y, z;
    } sc;

    s32 rot_a;
    s32 rot_b;
    f32 height;
    NJS_OBJECT *bml_model;
    NJS_TEXLIST *texlist;
    if (recon_bomb_bml_resource == NULL) {
        queue_destruction();
        return;
    }
    bml_model = get_bml_model(recon_bomb_bml_resource, 2);
    texlist = get_bml_texlist(recon_bomb_bml_resource, 2);
    push_matrix();
    translate_matrix(0, position.x, 2.0f + position.y, position.z);
    rotate_matrix_zyx(0, rotation.x, rotation.y, rotation.z);
    set_texture_list(texlist);
    draw_chunk_object(bml_model);
    pop_matrix();
    push_matrix();
    translate_matrix(0, position.x, 0.1f + ground_y, position.z);
    direction_to_rotation_xz((u8 *)&ground_normal, &rot_a, &rot_b);
    rotate_matrix_z(0, rot_b);
    rotate_matrix_x(0, rot_a + ANGLE_DEGREES(90));
    height = position.y - ground_y;
    if (height > 40.0f) {
        height = 40.0f;
    } else if (height < 0.0f) {
        height = 0.0f;
    }
    sc.x = sc.y = __fmadds(0.65f, 1.0f - (height / 40.0f), 0.1f);
    sc.z = 1.0f;
    scale_current_matrix(&sc.x);
    draw_blob_shadow(0);
    pop_matrix();
}

// 1 once the nearest visible player within 25 stands (xz) within 1 + its first body's radius of the bomb.
s32 TObjEneReconBomb::has_player_nearby() {
    s32 near = 0;
    TObjPlayer *player;
    VecCopy(&body_center, &position);
    u16 id = find_nearest_visible_player(this, NULL, 25.0f);
    if (id != NO_ENTITY_ID) {
        player = get_player_by_client_id(id);
        if (player != 0) {
            if (!(horizontal_distance_squared(&body_center, &player->body_center) >
                  (1.0f + player->bodies->radius) * (1.0f + player->bodies->radius))) {
                near = 1;
            }
        }
    }
    return near;
}
}

#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/switch/TOSwitchAttackSub.h"
#include "types.h"
#include "pso/system/vector.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/switch/TOSwitchAttack.h"
#include "pso/player/PlayerCommands.h"
#include "pso/system/task/TObject.h"
#include "pso/object/switch/TSwitch.h"
#include "pso/network/client_id.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/render/render_util.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/TLevelSelect.h"
#include "AngleUnits.h"
#include "ArrayCount.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/network/TLobby.h"
#include "pso/system/SoundEffect.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/AttackKind.h"

const char *switch_attack_name = "TOSwitchAttack";
const char *switch_attack_sub_name = "TOSwitchAttackSub";
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

TOSwitchAttack::TOSwitchAttack(TObject *parent, ObjectSetData *set_data) : TObjBase(parent) {
    m_name = switch_attack_name;
    apply_object_set_data(set_data);
    init_params();
    trigger_state = 0;
    effect_timer = 0;
}

TOSwitchAttack::~TOSwitchAttack() {}

void TOSwitchAttack::load_resources() {}

void TOSwitchAttack::free_resources() {}

TObjBase *TOSwitchAttack::create(ObjectSetData *set_data) {
    return new TOSwitchAttack(tl_05, set_data);
}

#pragma push
#pragma opt_lifetimes off

void TOSwitchAttack::run_task() {
    u8 busy;
    s32 ok;
    u8 r;
    TObjCollidable *q;
    s32 n;
    s32 i;
    TObjChara *p;
    s32 end;
    CollisionBody *rec;
    if (effect_timer > 0) {
        effect_timer--;
    }
    busy = 0;
    if (repeatable == 0 && fired == 1) {
        busy = 1;
    }
    if (busy) {
        return;
    }
    ok = 1;
    if (stop_switch <= 256 && is_current_floor_switch_set(stop_switch) == 1) {
        ok = 0;
        trigger_state = 0;
    }
    if (ok != 1) {
        return;
    }
    if (trigger_switch > 256) {
        return;
    }
    r = is_current_floor_switch_set(trigger_switch);
    if (r == 1 && trigger_state == 0) {
        n = TLobby::get_game_mode();
        for (i = 0; i != n; i++) {
            p = resolve_hittable_target(i, 0);
            if (p != NULL) {
                if (((TObjPlayer *)p)->get_floor() == get_current_floor() &&
                    horizontal_distance_squared(&p->position, &position) < range_sq) {
                    DirectAttackPayload b;
                    b.kind = ATTACK_KIND_PHYSICAL;
                    b.power = damage;
                    p->receive_direct_attack(this, b, NULL, -1, -1);
                }
            }
        }
        end = n + TObjEneDD::get_enemy_count();
        for (i = n; i != end; i++) {
            q = find_entity_by_id(i);
            if (q != NULL) {
                s32 k;
                rec = q->bodies;
                for (k = 0; k != q->body_count; k++, rec++) {
                    if (horizontal_distance_squared(&rec->center, &position) < range_sq) {
                        TObjChara *p2 = resolve_hittable_target(i, k);
                        if (p2 != NULL) {
                            DirectAttackPayload b;
                            b.kind = ATTACK_KIND_PHYSICAL;
                            b.power = damage;
                            p2->receive_direct_attack(this, b, NULL, -1, -1);
                        }
                    }
                }
            }
        }
        switch (effect_type) {
        case 0:
            spawn_particle_effect_with_flags(&position, 69, PARTICLE_FLAG_ANY_DISTANCE);
            spawn_particle_effect_with_flags(&position, 393, PARTICLE_FLAG_ANY_DISTANCE);
            TCameraCtrl::set_shake_preset(CAMERA_SHAKE_QUAKE);
            play_sound_effect(0x4001C112, &position, 0, 0);
            break;
        case 1:
            TCameraCtrl::set_shake_preset(CAMERA_SHAKE_QUAKE);
            break;
        case 2:
            if (effect_timer == 0) {
                Vec v = position;
                v.y += 10.0f;
                spawn_particle_effect_with_flags(&v, 422, PARTICLE_FLAG_ANY_DISTANCE);
                spawn_particle_effect_with_flags(&v, 423, PARTICLE_FLAG_ANY_DISTANCE);
                effect_timer = 60;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
            if (m_down == 0) {
                create_sub(stop_switch, trigger_switch, effect_type - 3, size);
            }
            break;
        }
        fired = 1;
    }
    trigger_state = r;
}

#pragma pop

void TOSwitchAttack::render() {}

void TOSwitchAttack::init_params() {
    f32 x;

    this->effect_type = (u8)this->rotation.x;
    x = this->scale.x;
    this->range_sq = (f32)(x * x);
    this->damage = (f32)(this->scale.y * (2.0f * (game_difficulty_selection + 1)));
    this->size = (f32)this->scale.z;
    if ((u8)this->effect_type >= 21U) {
        this->effect_type = 0U;
    }
    this->fired = 0;
    this->trigger_switch = (u16)this->set_params[0];
    if ((u16)this->trigger_switch >= 256U) {
        this->trigger_switch = 0xFFFFU;
    }
    this->stop_switch = (u16)this->set_params[1];
    if ((u16)this->stop_switch >= 256U) {
        this->stop_switch = 0xFFFFU;
    }
    this->repeatable = (u16)this->set_params[2];
    if ((u16)this->repeatable > 1U) {
        this->repeatable = 1U;
    }
}

void TOSwitchAttack::create_sub(s32 stop_switch, s32 required_switch, s32 type, f32 scale) {
    new TOSwitchAttackSub(this, stop_switch, required_switch, (u32)type, scale);
}

TOSwitchAttackSub::TOSwitchAttackSub(TObject *parent, s32 stop_switch, s32 required_switch, u32 type, f32 scale)
    : TObject(parent) {
    Angle3 rotation;
    m_name = switch_attack_sub_name;
    disallow_rendering();
    stopSwitchId = stop_switch;
    requiredSwitchId = required_switch;
    particle = 0;
    VecCopy(&position, &((TOSwitchAttack *)parent)->position);
    // Particle effect id and roll per sub type; the roll is the third angle
    // of the rotation spawn_particle_effect_with_rotation reads.
    s32 effect_ids[18] = { 132, 149, 175, 196, 207, 223, 225, 371, 430, 34, 69, 232, 332, 333, 412, 200, 244, 452 };
    s32 rotation_z[18] = { ANGLE_DEGREES(180), 0, ANGLE_DEGREES(180), ANGLE_DEGREES(180) };
    if (type < ARRAY_COUNT(rotation_z)) {
        rotation.y = 0;
        rotation.x = 0;
        rotation.z = rotation_z[type];
        particle = spawn_particle_effect_with_rotation(&position, &rotation, effect_ids[type], 0x40);
        if (particle != 0) {
            if ((s32)type == 10) {
                particle->set_scale(1.25f * scale, 1.25f * scale);
            } else {
                particle->set_scale(scale, scale);
            }
        }
    }
}

TOSwitchAttackSub::~TOSwitchAttackSub() {
    if (particle != nullptr)
        ((TObject *)particle)->queue_destruction();
}

void TOSwitchAttackSub::run_task() {
    f32 playerDistance;
    TObjPlayer *player;
    if (is_current_floor_switch_set(stopSwitchId) == 1) {
        queue_destruction();
        return;
    }
    if (!is_current_floor_switch_set(requiredSwitchId)) {
        queue_destruction();
        return;
    }
    if (particle != 0 && (player = get_player_by_client_id(local_client_id)) != 0 && camera_ctrl_instance != NULL) {
        playerDistance = horizontal_distance_squared(&player->position, &camera_ctrl_instance->pos);
        if (2.0f * horizontal_distance_squared(&position, &camera_ctrl_instance->pos) < playerDistance) {
            particle->enable();
            return;
        }
        particle->clear_active_flag();
    }
}

#include "types.h"
#include "pso/technique/TTecSEStop.h"
#include "pso/technique/TTecSE.h"
#include "pso/system/SoundEffect.h"
#include "pso/audio/SoundRequests.h"
#include "pso/system/NinjaTypes.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/effect/TEffect.h"
#include "pso/object/TTecLight.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/system/vector.h"
#include "pso/object/ambient/TObjLight.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/technique/TTecLuker.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/technique/TTecShoot.h"
#include "pso/technique/TTecBomb.h"
#include "pso/technique/TTecPlayerInfluence.h"
#include "pso/technique/TechniqueContact.h"
#include "pso/player/TObjPlayer.h"
#include "pso/network/TLobby.h"
#include "pso/map/FloorArea.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/task/TObject.h"
#include <ginja/MatrixStack.h>
#include "pso/render/render_util.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include <ginja/MatrixVector.h>
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/object/base/TObjAction.h"
#include "ArrayCount.h"

static const f32 actor_light_one[1] = { 1.0f };
static const f32 actor_light_zero[1] = { 0.0f };

Vec *TTecShoot::get_pos_ptr() {
    return &previous;
}

void resetTechniqueContactQuery() {
    for (s32 i = 0; i < ARRAY_COUNT(technique_contact_query_results.actors); ++i) {
        technique_contact_query_results.actors[i] = 0;
        technique_contact_query_results.bodies[i] = 0;
    }
    technique_contact_query_results.count = 0;
}

TechniqueContactList *TTecShoot::query_technique_player_contacts(TObjBase *source) {
    Vec pos;
    Vec d;
    f32 range;
    Vec *prev;
    TObjColli *e;
    TObjPlayer *pd;
    s32 i;
    s32 n;
    CollisionBody *c;
    s32 j;
    if (get_current_floor_area() == AREA_DARK_FALZ) {
        range = 62500.0f;
    } else {
        range = 10000.0f;
    }
    VecCopy(&pos, &position);
    resetTechniqueContactQuery();
    if (collidable == 0) {
        return &technique_contact_query_results;
    }
    prev = get_pos_ptr();
    d.x = pos.x - prev->x;
    d.y = pos.y - prev->y;
    d.z = pos.z - prev->z;
    {
        f32 len = vector_length(&d);
        collidable->bodies->half_width = halfWidth;
        collidable->bodies->radius = 0.5 * len;
    }
    pos.x = 0.5f * (pos.x + prev->x);
    pos.y = 0.5f * (pos.y + prev->y);
    pos.z = 0.5f * (pos.z + prev->z);
    VecCopy(&collidable->position, &pos);
    copy_xyz(&collidable->rotation, angles);
    if (source->get_entity_id() < 4) {
        n = get_entity_table_count();
        for (i = 0; i < n; i++) {
            pd = TObjPlayer::get_player_data(i);
            if (pd == 0)
                continue;
            if (pd->get_entity_id() == source->get_entity_id())
                continue;
            c = collidable->find_actor_body_contact(pd, range);
            if (c != 0 && ((pd->actorFlags & ACTOR_FLAG_ENEMY) || (pd->actorFlags & ACTOR_FLAG_PLAYER)) &&
                ((c->flags & 1) || !(c->flags & 0x02000000))) {
                technique_contact_query_results.bodies[technique_contact_query_results.count] = c;
                technique_contact_query_results.actors[technique_contact_query_results.count] = pd;
                if (++technique_contact_query_results.count >= 16) {
                    technique_contact_query_results.count = 15;
                    break;
                }
            }
        }
    } else {
        for (j = 0; j < 4; j++) {
            e = find_entity_by_id(j);
            if (e == 0)
                continue;
            if (e->get_entity_id() == source->get_entity_id())
                continue;
            c = collidable->find_actor_body_contact(e, 10000.0f);
            if (c != 0 && (e->actorFlags & ACTOR_FLAG_PLAYER)) {
                technique_contact_query_results.bodies[technique_contact_query_results.count] = c;
                technique_contact_query_results.actors[technique_contact_query_results.count] = e;
                if (++technique_contact_query_results.count >= 16) {
                    technique_contact_query_results.count = 15;
                    break;
                }
            }
        }
    }
    return &technique_contact_query_results;
}

TechniqueContactList *TTecShoot::query_technique_enemy_contacts(TObjBase *source) {
    Vec pos;
    Vec d;
    f32 range;
    Vec *prev;
    TObjPlayer *pd;
    s32 i;
    CollisionBody *c;
    if (get_current_floor_area() == AREA_DARK_FALZ) {
        range = 62500.0f;
    } else {
        range = 10000.0f;
    }
    VecCopy(&pos, &position);
    resetTechniqueContactQuery();
    if (collidable == 0) {
        return &technique_contact_query_results;
    }
    prev = get_pos_ptr();
    d.x = pos.x - prev->x;
    d.y = pos.y - prev->y;
    d.z = pos.z - prev->z;
    {
        f32 len = vector_length(&d);
        collidable->bodies->half_width = halfWidth;
        collidable->bodies->radius = 0.5f * len;
    }
    pos.x = 0.5f * (pos.x + prev->x);
    pos.y = 0.5f * (pos.y + prev->y);
    pos.z = 0.5f * (pos.z + prev->z);
    VecCopy(&collidable->position, &pos);
    copy_xyz(&collidable->rotation, angles);
    for (i = get_registered_player_count(); i < get_entity_table_count(); i++) {
        pd = TObjPlayer::get_player_data(i);
        if (pd == 0)
            continue;
        if (pd->actorFlags & ACTOR_FLAG_ENEMY) {
            if (pd->get_entity_id() == source->get_entity_id())
                continue;
            c = collidable->find_actor_body_contact(pd, range);
            if (c != 0 && ((c->flags & 1) || !(c->flags & 0x02000000))) {
                technique_contact_query_results.bodies[technique_contact_query_results.count] = c;
                technique_contact_query_results.actors[technique_contact_query_results.count] = pd;
                if (++technique_contact_query_results.count >= 16) {
                    technique_contact_query_results.count = 15;
                    break;
                }
            }
        } else if ((pd->actorFlags & ACTOR_FLAG_OBJECT) && !(pd->actorFlags & ACTOR_FLAG_ITEM)) {
            if (collidable->find_actor_body_contact(pd, 10000.0f) != 0) {
                return 0;
            }
        }
    }
    return &technique_contact_query_results;
}

TechniqueContactList *TTecPlayerInfluence::gather_contacts_for_self(TObjBase *player) {
    return gather_player_contacts(target, &collisionBody, player);
}

TechniqueContactList *TTecPlayerInfluence::find_support_technique_contact_for_target(TObjBase *player) {
    return find_support_technique_contact(target, &collisionBody, player);
}

TechniqueContactList *TTecBomb::collect_body_contacts_for_target(TObjBase *player) {
    return collect_body_contacts(collidable, &collisionBody, player);
}

TechniqueContactList technique_contact_query_results;

void resetTechniqueContactQuery();

TechniqueContactList *TTecBomb::find_area_contact(TObjBase *player) {
    return find_area_technique_contact(collidable, &collisionBody, player);
}

TechniqueContactList *TTecBomb::collect_body_contacts(TObjColli *target, CollisionBody *body, TObjBase *player) {
    Vec pos;
    TObjColli *e;
    TObjPlayer *pd;
    s32 i;
    s32 n;
    s32 ok;
    CollisionBody *c;
    s32 j;
    VecCopy(&pos, &position);
    resetTechniqueContactQuery();
    if (target == NULL) {
        return &technique_contact_query_results;
    }
    VecCopy(&target->position, &pos);
    if (player->get_entity_id() < 4) {
        n = get_entity_table_count();
        for (i = 0; i < n; i++) {
            pd = TObjPlayer::get_player_data(i);
            if (pd != 0 && pd->get_entity_id() != player->get_entity_id()) {
                ok = 1;
                if (pd->get_entity_id() < 4) {
                    if (((TObjPlayer *)player)->get_floor() == pd->get_floor()) {
                        ok = 1;
                    } else {
                        ok = 0;
                    }
                }
                if (ok != 0 && ((pd->actorFlags & ACTOR_FLAG_ENEMY) || (pd->actorFlags & ACTOR_FLAG_PLAYER))) {
                    c = target->find_actor_body_contact(pd, 10000.0f);
                    if (c != 0 && ((c->flags & 1) || !(c->flags & 0x02000000))) {
                        technique_contact_query_results.bodies[technique_contact_query_results.count] = c;
                        technique_contact_query_results.actors[technique_contact_query_results.count] = pd;
                        if (++technique_contact_query_results.count >= 16) {
                            technique_contact_query_results.count = 15;
                            break;
                        }
                    }
                }
            }
        }
    } else {
        for (j = 0; j < 4; j++) {
            e = find_entity_by_id(j);
            if (e != 0 && e->get_entity_id() != player->get_entity_id() && (e->actorFlags & ACTOR_FLAG_PLAYER)) {
                c = target->find_actor_body_contact(e, 10000.0f);
                if (c != 0) {
                    technique_contact_query_results.bodies[technique_contact_query_results.count] = c;
                    technique_contact_query_results.actors[technique_contact_query_results.count] = e;
                    if (++technique_contact_query_results.count >= 16) {
                        technique_contact_query_results.count = 15;
                        break;
                    }
                }
            }
        }
    }
    return &technique_contact_query_results;
}

TechniqueContactList *TTecBomb::find_area_technique_contact(TObjColli *target, CollisionBody *body, TObjBase *player) {
    Vec pos;
    f32 range;
    TObjPlayer *pd;
    s32 i;
    CollisionBody *c;
    if (get_current_floor_area() == AREA_DARK_FALZ) {
        range = 62500.0f;
    } else {
        range = 62500.0f;
    }
    VecCopy(&pos, &this->position);
    resetTechniqueContactQuery();
    if (target == NULL) {
        return &technique_contact_query_results;
    }
    VecCopy(&target->position, &pos);
    for (i = get_registered_player_count(); i < get_entity_table_count(); i++) {
        pd = TObjPlayer::get_player_data(i);
        if (pd != 0 && (pd->actorFlags & ACTOR_FLAG_ENEMY) && pd->get_entity_id() != player->get_entity_id()) {
            c = target->find_actor_body_contact(pd, range);
            if (c != 0 && ((c->flags & 1) || !(c->flags & 0x02000000))) {
                technique_contact_query_results.bodies[technique_contact_query_results.count] = c;
                technique_contact_query_results.actors[technique_contact_query_results.count] = pd;
                if (++technique_contact_query_results.count >= 16) {
                    technique_contact_query_results.count = 15;
                    break;
                }
            }
        }
    }
    return &technique_contact_query_results;
}

TechniqueContactList *TTecPlayerInfluence::gather_player_contacts(TObjColli *target, CollisionBody *body,
                                                                  void *player) {
    Vec pos;
    TObjPlayer *pl;
    s32 i;
    CollisionBody *c;
    VecCopy(&pos, &position);
    resetTechniqueContactQuery();
    if (target == NULL) {
        return &technique_contact_query_results;
    }
    VecCopy(&target->position, &pos);
    for (i = 0; i < 4; i++) {
        pl = get_player_by_client_id(i);
        if (pl != NULL) {
            c = target->find_actor_body_contact(pl, 10000.0f);
            if (c != NULL) {
                technique_contact_query_results.bodies[technique_contact_query_results.count] = c;
                technique_contact_query_results.actors[technique_contact_query_results.count] = pl;
                if (++technique_contact_query_results.count >= 16) {
                    technique_contact_query_results.count = 15;
                    break;
                }
            }
        }
    }
    return &technique_contact_query_results;
}

TechniqueContactList *TTecPlayerInfluence::find_support_technique_contact(TObjColli *target, CollisionBody *body,
                                                                          TObjBase *player) {
    Vec pos;
    f32 range;
    s32 i;
    TObjPlayer *pd;
    CollisionBody *c;
    if (get_current_floor_area() == AREA_DARK_FALZ) {
        range = 62500.0f;
    } else {
        range = 10000.0f;
    }
    VecCopy(&pos, &this->position);
    resetTechniqueContactQuery();
    if (target == NULL) {
        return &technique_contact_query_results;
    }
    VecCopy(&target->position, &pos);
    for (i = get_registered_player_count(); i < get_entity_table_count(); i++) {
        pd = TObjPlayer::get_player_data(i);
        if (pd != 0 && (pd->actorFlags & ACTOR_FLAG_ENEMY)) {
            c = target->find_actor_body_contact(pd, range);
            if (c != 0 && ((c->flags & 1) || !(c->flags & 0x02000000))) {
                technique_contact_query_results.bodies[technique_contact_query_results.count] = c;
                technique_contact_query_results.actors[technique_contact_query_results.count] = pd;
                if (++technique_contact_query_results.count >= 16) {
                    technique_contact_query_results.count = 15;
                    break;
                }
            }
        }
    }
    return &technique_contact_query_results;
}

s32 TObjColli::is_valid_and_active(const TObjColli *actor) {
    if (actor == NULL) {
        return 0;
    }
    if (obj_is_hit_receivable(actor)) {
        return 1;
    }
    return 0;
}

s32 TObject::is_parents_unqueued(TObject *object) {
    if (object == NULL) {
        return 0;
    }
    if (object->all_parents_unqueued_for_destruction()) {
        return 1;
    }
    return 0;
}

void offset_point_toward_camera(Vec *center, Vec *out, f32 distance) {
    Vec dir;
    if (camera_ctrl_instance != NULL) {
        dir.x = camera_ctrl_instance->pos.x - center->x;
        dir.y = camera_ctrl_instance->pos.y - center->y;
        dir.z = camera_ctrl_instance->pos.z - center->z;
        if (actor_light_zero[0] != vec_squared_length(&dir)) {
            normalize_vector(&dir);
        }
        out->x = __fmadds(dir.x, distance, center->x);
        out->y = __fmadds(dir.y, distance, center->y);
        out->z = __fmadds(dir.z, distance, center->z);
    }
}

TTecLight::TTecLight(f32 step, NJS_ARGB *color, Vec *desired, s32 duration, TObjBase *source, TObject *parent)
    : TObject(parent) {
    NJS_ARGB scene_color;
    this->color = *color;
    VecCopy(&this->desired, desired);
    this->duration = duration;
    age = 0;
    this->step = step;
    this->source = source;
    phase = 0;
    peak = actor_light_one[0];
    intensity = actor_light_one[0];
    actor = this->source->get_entity_id();
    TObjLight::find_light_params(&direction, &scene_color, actor);
}

TTecLight::TTecLight(f32 step, f32 peak, f32 intensity, NJS_ARGB *color, Vec *desired, s32 duration, TObjBase *source,
                     TObject *parent)
    : TObject(parent) {
    NJS_ARGB scene_color;
    this->color = *color;
    VecCopy(&this->desired, desired);
    this->duration = duration;
    age = 0;
    this->step = step;
    this->source = source;
    phase = 1;
    this->peak = peak;
    this->intensity = intensity;
    actor = this->source->get_entity_id();
    TObjLight::find_light_params(&direction, &scene_color, actor);
}

TTecLight::~TTecLight() {}

void TTecLight::run_task() {
    Vec baseDir;
    NJS_ARGB baseColor;
    NJS_ARGB unused;
    f32 mid;
    f32 frac;
    if (get_player_by_client_id(actor) == 0) {
        queue_destruction();
        return;
    }
    TObjLight::find_light_params(&baseDir, &baseColor, actor);
    mid = 0.5f * (f32)duration;
    if (age < (s32)mid) {
        f32 amb1;
        f32 inten1;
        frac = (f32)age / mid;
        amb1 = __fmadds(frac, peak - scene_light_state.ambient, scene_light_state.ambient);
        inten1 = __fmadds(frac, intensity - scene_light_state.intensity, scene_light_state.intensity);
        publish_actor_light_scalars(source->get_entity_id(), inten1, amb1);
        unused = baseColor;
        approach_vector_fixed_distance(&direction, &desired, &direction, step);
        approach_rgb_clamped(&unused, &color, 0.1f);
    } else {
        f32 amb2;
        f32 inten2;
        frac = ((f32)age - mid) / mid;
        amb2 = __fmadds(frac, scene_light_state.ambient - peak, peak);
        inten2 = __fmadds(frac, scene_light_state.intensity - intensity, intensity);
        publish_actor_light_scalars(source->get_entity_id(), inten2, amb2);
        approach_vector_fixed_distance(&direction, &baseDir, &direction, step);
        approach_rgb_clamped(&color, &baseColor, 0.1f);
    }
    publish_light_direction_color(source->get_entity_id(), &direction, &color);
    age++;
    if (duration < age) {
        queue_destruction();
    }
}

TTecSE::TTecSE(Vec *pos, s16 delay, s32 sound_id, TObject *parent) : TObject(parent) {
    m_delay = delay;
    m_timer = 0;
    m_sound_id = sound_id;
    VecCopy(&m_pos, pos);
}

TTecSE::~TTecSE() {}

void TTecSE::run_task() {
    m_timer++;
    if (m_timer > m_delay) {
        play_sound_effect(m_sound_id, &m_pos, 0, 0);
        queue_destruction();
    }
}

TTecSEStop::TTecSEStop(Vec *pos, s16 frames, s32 sound, s32 pitch, TObject *parent) : TObject(parent) {
    this->frames = frames;
    age = 0;
    this->sound = sound;
    sound_handle = play_sound_effect(this->sound, pos, 0, 0);
    if (sound_handle >= 0 && pitch != 0) {
        set_sound_pitch_request(sound_handle, pitch, 0);
    }
}

TTecSEStop::~TTecSEStop() {
    if (sound_handle >= 0) {
        stop_sound_request(sound_handle);
    }
}

void TTecSEStop::run_task() {
    age++;
    if (age > frames) {
        queue_destruction();
    }
}

#include "pso/player/PhotonBlastRequests.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/player/PlayerSlots.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/system/BmlResource.h"
#include "pso/item/mag/TItemMag.h"
#include "pso/item/PhotonBlast.h"
#include "types.h"
#include "pso/object/base/TObjChara.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/network/TLobby.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/effect/photon/PhotonBlastSummon.h"
#include "pso/system/vector.h"
#include "pso/effect/photon/TPhotonEstlla.h"
#include "pso/effect/photon/TPhotonPilla.h"
#include "pso/effect/photon/TPhotonFarlla.h"
#include "pso/effect/photon/TPhotonGolla.h"
#include "pso/player/PlayerCommands.h"
#include "pso/player/TPhotonBlastSequence.h"
#include "pso/player/PhotonBlastResults.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/render/TFogCtrl.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/player/TObjPlayerActions.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/task/TMainTask.h"
#include "pso/network/client_id.h"
#include "pso/effect/photon/TPhotonMagicSquare.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/effect/photon/TPhotonYoulla.h"
#include "pso/effect/photon/TPhotonMylla.h"
#include "pso/effect/photon/TPhotonRainbow.h"
#include "pso/effect/photon/TPhotonLeilla.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/map/area/AreaScene.h"
#include "pso/object/base/TObjBase.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/player/PlayerSlots.h"
#include "pso/audio/MusicControl.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/object/base/AttackKind.h"
#include "pso/map/FloorResourceCallbacks.h"

PhotonBlastEntry photon_blast_entry_table[PHOTON_BLAST_COUNT] = {
    { 500.0f, 15.0f, 150.0f, 10.0f, 0, 10, 20, 4, 0x2AAA, 0x1555, 10, 10, 0, 0, 0 },
    { 350.0f, 15.0f, 150.0f, 10.0f, 0, 10, 20, 4, 0x2AAA, 0x1555, 10, 10, 0, 0, 0 },
    { 1200.0f, 15.0f, 150.0f, 10.0f, 0, 10, 20, 4, 0x2AAA, 0x1555, 10, 10, 0, 0, 0 },
    { 500.0f, 15.0f, 150.0f, 10.0f, 0, 10, 20, 4, 0x2AAA, 0x1555, 10, 10, 0, 0, 0 },
    { 150.0f, 15.0f, 150.0f, 10.0f, 0, 10, 20, 4, 0x1555, 0x1555, 10, 10, 0, 0, 0 },
    { 0.0f, 15.0f, 150.0f, 10.0f, 0, 10, 20, 4, 0x1555, 0x1555, 10, 10, 0, 0, 0 },
};

const char *pm_mdl_model_names[13] = {
    "farlla_body.nj",
    "leilla_body.nj",
    "mahoujin_base.nj",
    "pm1_s_body.nj",
    "pm2_s_body.nj",
    "pmback_s_niji.nj",
    "pmback_s_niji2.nj",
    "pmback_s_nijia.nj",
    "pmback_s_nijia2.nj",
    "pm_b_estlla_body.nj",
    "pm_b_mylla_body.nj",
    "pm_b_youlla_body.nj",
    NULL,
};
const char *pm_mdl_motion_names[16] = {
    "farlla_body.njm",           "leilla_body.njm",          "mahoujin_base.njm",         "pm1cam_pm1_s_body.njm",
    "pm2cam_pm2_s_body.njm",     "pm_b_estlla_body.njm",     "pm_b_mylla_body.njm",       "pm_b_youlla_body.njm",
    "wait_farlla_body.njm",      "wait_leilla_body.njm",     "wait_pm1_s_body.njm",       "wait_pm2_s_body.njm",
    "wait_pm_b_estlla_body.njm", "wait_pm_b_mylla_body.njm", "wait_pm_b_youlla_body.njm", NULL,
};

BmlResourceDescriptor photon_blast_resource_descriptor = { "pm_mdl.bml", pm_mdl_model_names, pm_mdl_motion_names, 12,
                                                           15 };

const PhotonBlastChainCounts photon_blast_result_counts_init = { 0, 0, 0, 0 };

s32 photon_blast_donation_flags[4];
PhotonBlastChain photon_blast_sequence_table[4];

BmlResource *photon_blast_shared_resource;
// One create/release pair per photon blast model: load_photon_blast_resources runs the
// table forwards, release_photon_blast_resources runs it backwards.
FloorResourceCallbacks photon_blast_load_callback_table[10] = {
    { create_golla_photon_blast_model, destroy_golla_photon_blast_model },
    { create_pilla_photon_blast_model, destroy_pilla_photon_blast_model },
    { create_leilla_photon_blast_model, destroy_leilla_photon_blast_model },
    { create_farlla_photon_blast_model, destroy_farlla_photon_blast_model },
    { create_estlla_photon_blast_model, destroy_estlla_photon_blast_model },
    { create_youlla_photon_blast_model, destroy_youlla_photon_blast_model },
    { create_mylla_photon_blast_model, destroy_mylla_photon_blast_model },
    { create_magic_square_photon_blast_model, destroy_magic_square_photon_blast_model },
    { load_photon_rainbow_resources, release_photon_rainbow_resources },
    { load_photon_laser_resources, release_photon_laser_resources },
};

PhotonBlastRequestSlot &PhotonBlastRequestSlot::operator=(PhotonBlastRequestSlot &other) {
    client_id = other.client_id;
    amount = other.amount;
    return *this;
}

PhotonBlastRequest &PhotonBlastRequest::operator=(PhotonBlastRequest &other) {
    client_id = other.client_id;
    kind = other.kind;
    flags.bits = other.flags.bits;
    slots[0] = other.slots[0];
    slots[1] = other.slots[1];
    slots[2] = other.slots[2];
    slots[3] = other.slots[3];
    return *this;
}

u16 PhotonBlastRequestSlot::get_client_id() {
    return client_id;
}

void PhotonBlastRequestSlot::clear() {
    client_id = NO_ENTITY_ID;
    amount = 0;
}

PhotonBlastRequestSlot::PhotonBlastRequestSlot() {
    clear();
}

PhotonBlastRequest::PhotonBlastRequest() {
    reset();
}

PhotonBlastRequestSlot::~PhotonBlastRequestSlot() {}

PhotonBlastRequest::~PhotonBlastRequest() {}

void PhotonBlastRequest::set_client_id(u16 client_id) {
    this->client_id = client_id;
}

void PhotonBlastRequest::set_kind(s16 kind) {
    this->kind = kind;
}

u16 PhotonBlastRequest::get_client_id() {
    return client_id;
}

s16 TObjPlayer::get_evp() {
    return evp;
}

void load_photon_blast_resources(void) {
    s32 i;
    photon_blast_shared_resource = new BmlResource(1, &photon_blast_resource_descriptor, 0, 0, NULL);
    run_load_callback_table(photon_blast_load_callback_table, sizeof(photon_blast_load_callback_table));
    for (i = 0; i < ARRAY_COUNT(photon_blast_donation_flags); i++) {
        photon_blast_donation_flags[i] = 0;
    }
    TObjPlayer::clear_photon_blast_slots();
}

void TObjPlayer::clear_photon_blast_slots() {
    s32 i;
    s32 j;
    for (i = 0; i < ARRAY_COUNT(photon_blast_sequence_table); i++) {
        for (j = 0; j < 4; j++) {
            photon_blast_sequence_table[i].kinds[j] = -1;
            photon_blast_sequence_table[i].participants[j] = NO_ENTITY_ID;
        }
        photon_blast_sequence_table[i].state = PHOTON_BLAST_CHAIN_NONE;
    }
}

void release_photon_blast_resources(void) {
    s32 i;
    call_funcs_reverse(photon_blast_load_callback_table, sizeof(photon_blast_load_callback_table));
    if (photon_blast_shared_resource != NULL) {
        delete photon_blast_shared_resource;
        photon_blast_shared_resource = NULL;
    }
    for (i = 0; i < ARRAY_COUNT(photon_blast_donation_flags); i++) {
        photon_blast_donation_flags[i] = 0;
    }
    TObjPlayer::clear_photon_blast_slots();
}

PhotonBlastEntry *get_photon_blast_entry(int kind) {
    return &photon_blast_entry_table[kind];
}

void TObjPlayer::start_photon_blast(s32 kind, s32 client_id) {
    TObjPlayer *player;
    PhotonBlastEntry *entry;

    player = get_player_by_client_id(client_id);
    if (player != NULL) {
        entry = get_photon_blast_entry(kind);
        if (player->is_locally_controlled()) {
            send_impose_hold(player, entry->effect_id);
        }
        spawn_particle_effect(&player->position, 317);
        TCameraCtrl::set_shake_preset(CAMERA_SHAKE_LIGHT);
        switch (kind) {
        case PHOTON_BLAST_GOLLA:
            new TPhotonMagicSquare(tl_07, 2, client_id);
            break;
        case PHOTON_BLAST_PILLA:
            new TPhotonMagicSquare(tl_07, 3, client_id);
            break;
        case PHOTON_BLAST_LEILLA:
            new TPhotonMagicSquare(tl_07, 4, client_id);
            break;
        case PHOTON_BLAST_FARLLA:
            new TPhotonMagicSquare(tl_07, 0, client_id);
            break;
        case PHOTON_BLAST_ESTLLA:
            new TPhotonMagicSquare(tl_07, 1, client_id);
            break;
        case PHOTON_BLAST_MYLLA_YOULLA:
            new TPhotonMagicSquare(tl_07, 5, client_id);
            break;
        }
    }
}

photon_blast_chain_state get_photon_blast_chain(PhotonBlastChainCopy *output, s32 player) {
    s32 i;
    if (photon_blast_sequence_table[player].state == PHOTON_BLAST_CHAIN_NONE) {
        return PHOTON_BLAST_CHAIN_NONE;
    }
    if (photon_blast_sequence_table[player].state == PHOTON_BLAST_CHAIN_RUNNING) {
        for (i = 0; i < ARRAY_COUNT(output->participants); i++) {
            output->kinds[i] = photon_blast_sequence_table[player].kinds[i];
            output->participants[i] = photon_blast_sequence_table[player].participants[i];
        }
        return PHOTON_BLAST_CHAIN_RUNNING;
    }
    if (photon_blast_sequence_table[player].state == PHOTON_BLAST_CHAIN_PENDING) {
        for (i = 0; i < ARRAY_COUNT(output->participants); i++) {
            output->kinds[i] = photon_blast_sequence_table[player].kinds[i];
            output->participants[i] = photon_blast_sequence_table[player].participants[i];
        }
        return PHOTON_BLAST_CHAIN_PENDING;
    }
    return PHOTON_BLAST_CHAIN_NONE;
}

TPhotonBlastSequence::TPhotonBlastSequence(s32 owner_client_id, PhotonBlastRequest *requests, s32 *counts, s32 animated,
                                           s32 delay)
    : TObject(tl_07) {
    TObjPlayer *player;
    s32 i;
    s32 j;
    PhotonBlastRequestSlot *donor;

    this->owner_client_id = owner_client_id;
    this->delay = delay;
    elapsed = 0;
    this->animated = animated;
    for (i = 0; i < ARRAY_COUNT(holds); i++) {
        levels[i] = counts[i] + 1;
        kinds[i] = -1;
        holds[i] = NO_ENTITY_ID;
    }
    power_level = 0;
    player = get_player_by_client_id(owner_client_id);
    if (player != NULL) {
        power_level = player->get_photon_blast_charge();
    }
    for (i = 0; i < ARRAY_COUNT(participants); i++) {
        participants[i] = NO_ENTITY_ID;
    }
    summon_count = ARRAY_COUNT(participants);
    for (i = 0; i < ARRAY_COUNT(participants); i++) {
        if (requests->get_kind() == -1) {
            summon_count = i;
            break;
        }
        kinds[i] = requests->get_kind();
        participants[i] = requests->get_client_id();
        requests++;
    }
    owner = get_player_by_client_id(owner_client_id);
    apply_photon_blast_action_hold(this, summon_count * 150 + 100, owner_client_id);
    if (this->animated != 0) {
        send_neg30();
        TWindowCtrl::disable_client_main_menu(local_client_id);
        if (owner != NULL) {
            VecCopy(&position, &owner->position);
            play_sound_effect(0x40021927, &position, 0, 0);
        }
        clear_photon_blast_hits();
    } else {
        clear_deferred_photon_blast_hits();
        TFogCtrl::select_fog_for_viewport(this->owner_client_id, 0x3E, 0);
    }
    for (i = 0; i < ARRAY_COUNT(participants); i++) {
        if (participants[i] < 4) {
            if (photon_blast_sequence_table[participants[i]].state != PHOTON_BLAST_CHAIN_RUNNING) {
                for (j = 0; j < ARRAY_COUNT(participants); j++) {
                    photon_blast_sequence_table[participants[i]].kinds[j] = kinds[j];
                    photon_blast_sequence_table[participants[i]].participants[j] = participants[j];
                }
            }
            photon_blast_sequence_table[participants[i]].state = PHOTON_BLAST_CHAIN_RUNNING;
        }
    }
    state = STATE_NEXT_SUMMON;
    summon = NULL;
    summon_index = 0;
    for (s32 k = 0; k < ARRAY_COUNT(recipients); k++) {
        recipients[k] = NO_ENTITY_ID;
    }
    if (owner != NULL && get_player_by_client_id(local_client_id) != NULL) {
        donor = TObjPlayer::find_photon_blast_by_section_id(owner->get_entity_id());
        if (donor != NULL) {
            for (i = 0; i < ARRAY_COUNT(recipients); i++) {
                if (donor->get_client_id() != NO_ENTITY_ID && this->owner_client_id != donor->get_client_id()) {
                    recipients[i] = donor->get_client_id();
                }
                donor++;
            }
        }
    }
    if (this->animated != 0) {
        player = get_player_by_client_id(this->owner_client_id);
        if (player != NULL) {
            freeze_players_for_photon_blast(player->get_room(), holds);
        }
    }
}

TPhotonBlastSequence::~TPhotonBlastSequence() {
    s32 i;
    s32 j;
    if (animated != 0) {
        set_and_notify_default();
        release_photon_blast_player_holds(holds);
        if (get_player_by_client_id(local_client_id) != NULL) {
            TWindowCtrl::enable_client_main_menu(local_client_id);
            TCameraCtrl::release_photon_blast_camera();
            restore_player_cameras();
            reset_cameras_to_actor(get_player_by_client_id(local_client_id), 0);
        }
    } else {
        TFogCtrl::restore_fog_for_player(owner_client_id, 0);
    }
    if (owner_client_id != NO_ENTITY_ID && owner_client_id < 4) {
        for (i = 0; i < ARRAY_COUNT(participants); i++) {
            if (participants[i] < 4) {
                for (j = 0; j < ARRAY_COUNT(participants); j++) {
                    photon_blast_sequence_table[participants[i]].kinds[j] = -1;
                    photon_blast_sequence_table[participants[i]].participants[j] = NO_ENTITY_ID;
                }
                photon_blast_sequence_table[participants[i]].state = PHOTON_BLAST_CHAIN_NONE;
            }
        }
    }
}

void TPhotonBlastSequence::run_task() {
    owner = get_player_by_client_id(owner_client_id);
    if (animated != 0) {
        step_photon_blast_sequence();
        return;
    }
    update_and_destroy();
}

void TPhotonBlastSequence::update_and_destroy() {
    s32 kind;
    s32 j;
    s32 i;
    u32 recipient;

    elapsed += 1;
    if (delay < elapsed) {
        for (j = 0; j < 4; j++) {
            kind = kinds[j];
            if (kind == PHOTON_BLAST_LEILLA || kind == PHOTON_BLAST_MYLLA_YOULLA) {
                for (i = 0; i < ARRAY_COUNT(participants); i++) {
                    recipient = participants[i];
                    if (recipient < 4) {
                        queue_deferred_photon_blast_support(recipient, kinds[j], 1);
                    }
                }
            }
        }
        deliver_photon_blast_results_delayed();
        queue_destruction();
    }
}

void TPhotonBlastSequence::step_photon_blast_sequence() {
    PhotonSummonParams params;
    s32 first_summon;
    s32 j;

    VecCopy(&params.position, &this->position);
    if (this->owner != NULL) {
        params.owner_id = this->owner->get_entity_id();
    } else {
        params.owner_id = NO_ENTITY_ID;
    }
    switch (this->state) {
    case STATE_NEXT_SUMMON:
        if (this->summon_index != 0 && this->summon->all_parents_unqueued_for_destruction()) {
            break;
        }
        if (this->summon_index == this->summon_count) {
            this->state = STATE_DELIVER_RESULTS;
            break;
        }
        if (this->summon_index != 0) {
            switch (this->kinds[this->summon_index]) {
            case PHOTON_BLAST_GOLLA:
            case PHOTON_BLAST_PILLA: {
                TObjChara *anchor = (TObjChara *)find_entity_by_id(last_photon_blast_hit_identity);
                if (anchor != NULL) {
                    VecCopy(&this->position, &anchor->position);
                }
                break;
            }
            }
        }
        first_summon = this->summon_index == 0 ? 1 : 0;
        params.has_more = this->summon_index != this->summon_count - 1 ? 1 : 0;
        params.is_first = first_summon;
        params.count = this->summon_count;
        params.level = this->levels[this->summon_index];
        switch (this->kinds[this->summon_index]) {
        case PHOTON_BLAST_GOLLA:
            this->summon = new TPhotonGolla(&params);
            break;
        case PHOTON_BLAST_PILLA:
            this->summon = new TPhotonPilla(&params);
            break;
        case PHOTON_BLAST_LEILLA:
            this->summon = new TPhotonLeilla(&params);
            for (j = 0; j < ARRAY_COUNT(this->participants); j++) {
                if (this->participants[j] < 4) {
                    queue_photon_blast_support(this->participants[j], PHOTON_BLAST_LEILLA, 1);
                }
            }
            break;
        case PHOTON_BLAST_FARLLA:
            this->summon = new TPhotonFarlla(&params);
            break;
        case PHOTON_BLAST_ESTLLA:
            this->summon = new TPhotonEstlla(&params);
            break;
        case PHOTON_BLAST_MYLLA_YOULLA:
            this->summon = new TPhotonMylla(&params);
            for (j = 0; j < ARRAY_COUNT(this->participants); j++) {
                if (this->participants[j] < 4) {
                    queue_photon_blast_support(this->participants[j], PHOTON_BLAST_MYLLA_YOULLA, 1);
                }
            }
            break;
        }
        this->summon->suspend_update();
        this->summon->disallow_rendering();
        this->summon_index++;
        this->state = STATE_START_SUMMON;
        break;
    case STATE_START_SUMMON:
        this->summon->clear_update_suspension();
        this->summon->allow_rendering();
        this->state = STATE_NEXT_SUMMON;
        break;
    case STATE_DELIVER_RESULTS:
        play_sound_effect(0x40021927, &this->position, 0, 0);
        deliver_photon_blast_results_animated();
        this->queue_destruction();
        break;
    }
}

void clear_photon_blast_donations(void);

void TPhotonBlastSequence::deliver_photon_blast_results_delayed() {
    s32 i;
    for (i = 0; i < deferred_photon_blast_hit_count; i++) {
        TObjChara *target = (TObjChara *)find_entity_by_id(deferred_photon_blast_hit_queue[i].identity);
        if (target != NULL) {
            DirectAttackPayload payload;
            f32 power = calc_photon_blast_power(deferred_photon_blast_hit_queue[i].kind,
                                                deferred_photon_blast_hit_queue[i].value);
            payload.power = power * (0.01 * (power_level * summon_count));
            if (deferred_photon_blast_hit_queue[i].kind == PHOTON_BLAST_LEILLA) {
                payload.kind = ATTACK_KIND_HEAL;
                for (s32 j = 0; j < ARRAY_COUNT(recipients); j++) {
                    TObjPlayer *player = get_player_by_client_id(recipients[j]);
                    if (player != NULL) {
                        player->receive_direct_attack(owner, payload, NULL, -1, -1);
                        TParticleCtrl *aura =
                            (TParticleCtrl *)spawn_particle_effect_with_flags(&player->body_center, 504, 0x10);
                        if (aura != NULL) {
                            aura->set_owner_id(player->get_entity_id());
                        }
                    }
                }
                if (local_client_id == target->get_entity_id()) {
                    play_sound_effect(0x4002AB0E, NULL, 0, 0);
                }
                target->receive_direct_attack(owner, payload, NULL, -1, -1);
                TParticleCtrl *aura =
                    (TParticleCtrl *)spawn_particle_effect_with_flags(&target->body_center, 504, 0x10);
                if (aura != NULL) {
                    aura->set_owner_id(target->get_entity_id());
                }
                TParticleCtrl *effect = spawn_particle_effect_with_flags(&target->position, 364, 0x10);
                if (effect != NULL) {
                    effect->set_owner_id(target->get_entity_id());
                }
                effect = spawn_particle_effect_with_flags(&target->position, 365, 0x10);
                if (effect != NULL) {
                    effect->set_owner_id(target->get_entity_id());
                }
            } else if (deferred_photon_blast_hit_queue[i].kind == PHOTON_BLAST_MYLLA_YOULLA) {
                for (s32 j = 0; j < ARRAY_COUNT(recipients); j++) {
                    payload.kind = ATTACK_KIND_ANTI;
                    TObjPlayer *player = get_player_by_client_id(recipients[j]);
                    if (player != NULL) {
                        if (player->actorFlags & ACTOR_FLAG_DEAD) {
                            payload.kind = ATTACK_KIND_REVIVE;
                        }
                        player->receive_direct_attack(owner, payload, NULL, -1, -1);
                        TParticleCtrl *aura =
                            (TParticleCtrl *)spawn_particle_effect_with_flags(&player->body_center, 504, 0x10);
                        if (aura != NULL) {
                            aura->set_owner_id(player->get_entity_id());
                        }
                    }
                }
                payload.kind = ATTACK_KIND_ANTI;
                if (target->actorFlags & ACTOR_FLAG_DEAD) {
                    payload.kind = ATTACK_KIND_REVIVE;
                }
                target->receive_direct_attack(owner, payload, NULL, -1, -1);
                TParticleCtrl *aura =
                    (TParticleCtrl *)spawn_particle_effect_with_flags(&target->body_center, 504, 0x10);
                if (aura != NULL) {
                    aura->set_owner_id(target->get_entity_id());
                }
                payload.kind = ATTACK_KIND_DEBAND;
                for (s32 j = 0; j < ARRAY_COUNT(recipients); j++) {
                    TObjPlayer *player = get_player_by_client_id(recipients[j]);
                    if (player != NULL) {
                        player->receive_direct_attack(owner, payload, NULL, -1, -1);
                    }
                }
                target->receive_direct_attack(owner, payload, NULL, -1, -1);
                payload.kind = ATTACK_KIND_SHIFTA;
                for (s32 j = 0; j < ARRAY_COUNT(recipients); j++) {
                    TObjPlayer *player = get_player_by_client_id(recipients[j]);
                    if (player != NULL) {
                        player->receive_direct_attack(owner, payload, NULL, -1, -1);
                    }
                }
                target->receive_direct_attack(owner, payload, NULL, -1, -1);
                if (local_client_id == target->get_entity_id()) {
                    play_sound_effect(0x4002AB10, NULL, 0, 0);
                    play_sound_effect(0x4002AD14, NULL, 0, 0);
                    play_sound_effect(0x4002AA16, NULL, 0, 0);
                }
                TParticleCtrl *effect = create_timed_particle_emitter_with_flags(&target->position, 366, 0, 15, 0x10);
                if (effect != NULL) {
                    effect->set_owner_id(target->get_entity_id());
                }
                effect = spawn_particle_effect_with_flags(&target->position, 367, 0x10);
                if (effect != NULL) {
                    effect->set_owner_id(target->get_entity_id());
                }
            } else {
                payload.kind = ATTACK_KIND_LIGHT;
                target->receive_direct_attack(owner, payload, NULL, -1, -1);
            }
        }
    }
    clear_photon_blast_donations();
}

void TPhotonBlastSequence::deliver_photon_blast_results_animated() {
    s32 i;
    for (i = 0; i < photon_blast_hit_count; i++) {
        TObjChara *target = (TObjChara *)find_entity_by_id(photon_blast_hit_queue[i].identity);
        if (target != NULL) {
            DirectAttackPayload payload;
            f32 power = calc_photon_blast_power(photon_blast_hit_queue[i].kind, photon_blast_hit_queue[i].value);
            payload.power = power * (0.01 * (power_level * summon_count));
            if (photon_blast_hit_queue[i].kind == PHOTON_BLAST_LEILLA) {
                payload.kind = ATTACK_KIND_HEAL;
                for (s32 j = 0; j < ARRAY_COUNT(recipients); j++) {
                    TObjPlayer *player = get_player_by_client_id(recipients[j]);
                    if (player != NULL) {
                        player->receive_direct_attack(owner, payload, NULL, -1, -1);
                        TParticleCtrl *aura =
                            (TParticleCtrl *)spawn_particle_effect_with_flags(&player->body_center, 504, 0x10);
                        if (aura != NULL) {
                            aura->set_owner_id(player->get_entity_id());
                        }
                    }
                }
                if (local_client_id == target->get_entity_id()) {
                    play_sound_effect(0x4002AB0E, NULL, 0, 0);
                }
                target->receive_direct_attack(owner, payload, NULL, -1, -1);
                TParticleCtrl *aura =
                    (TParticleCtrl *)spawn_particle_effect_with_flags(&target->body_center, 504, 0x10);
                if (aura != NULL) {
                    aura->set_owner_id(target->get_entity_id());
                }
                TParticleCtrl *effect = spawn_particle_effect_with_flags(&target->position, 364, 0x10);
                if (effect != NULL) {
                    effect->set_owner_id(target->get_entity_id());
                }
                effect = spawn_particle_effect_with_flags(&target->position, 365, 0x10);
                if (effect != NULL) {
                    effect->set_owner_id(target->get_entity_id());
                }
            } else if (photon_blast_hit_queue[i].kind == PHOTON_BLAST_MYLLA_YOULLA) {
                for (s32 j = 0; j < ARRAY_COUNT(recipients); j++) {
                    payload.kind = ATTACK_KIND_ANTI;
                    TObjPlayer *player = get_player_by_client_id(recipients[j]);
                    if (player != NULL) {
                        if (player->actorFlags & ACTOR_FLAG_DEAD) {
                            payload.kind = ATTACK_KIND_REVIVE;
                        }
                        player->receive_direct_attack(owner, payload, NULL, -1, -1);
                        TParticleCtrl *aura =
                            (TParticleCtrl *)spawn_particle_effect_with_flags(&player->body_center, 504, 0x10);
                        if (aura != NULL) {
                            aura->set_owner_id(player->get_entity_id());
                        }
                    }
                }
                payload.kind = ATTACK_KIND_ANTI;
                if (target->actorFlags & ACTOR_FLAG_DEAD) {
                    payload.kind = ATTACK_KIND_REVIVE;
                }
                target->receive_direct_attack(owner, payload, NULL, -1, -1);
                TParticleCtrl *aura =
                    (TParticleCtrl *)spawn_particle_effect_with_flags(&target->body_center, 504, 0x10);
                if (aura != NULL) {
                    aura->set_owner_id(target->get_entity_id());
                }
                payload.kind = ATTACK_KIND_DEBAND;
                for (s32 j = 0; j < ARRAY_COUNT(recipients); j++) {
                    TObjPlayer *player = get_player_by_client_id(recipients[j]);
                    if (player != NULL) {
                        player->receive_direct_attack(owner, payload, NULL, -1, -1);
                    }
                }
                target->receive_direct_attack(owner, payload, NULL, -1, -1);
                payload.kind = ATTACK_KIND_SHIFTA;
                for (s32 j = 0; j < ARRAY_COUNT(recipients); j++) {
                    TObjPlayer *player = get_player_by_client_id(recipients[j]);
                    if (player != NULL) {
                        player->receive_direct_attack(owner, payload, NULL, -1, -1);
                    }
                }
                target->receive_direct_attack(owner, payload, NULL, -1, -1);
                if (local_client_id == target->get_entity_id()) {
                    play_sound_effect(0x4002AB10, NULL, 0, 0);
                    play_sound_effect(0x4002AD14, NULL, 0, 0);
                    play_sound_effect(0x4002AA16, NULL, 0, 0);
                }
                TParticleCtrl *effect = create_timed_particle_emitter_with_flags(&target->position, 366, 0, 15, 0x10);
                if (effect != NULL) {
                    effect->set_owner_id(target->get_entity_id());
                }
                effect = spawn_particle_effect_with_flags(&target->position, 367, 0x10);
                if (effect != NULL) {
                    effect->set_owner_id(target->get_entity_id());
                }
            } else {
                payload.kind = ATTACK_KIND_LIGHT;
                target->receive_direct_attack(owner, payload, NULL, -1, -1);
            }
        }
    }
    clear_photon_blast_donations();
}

s32 is_photon_blast_presentation_admitted(u32 owner_id, PhotonBlastRequest *requests);

void admit_photon_blast_sequence(PhotonBlastRequest *requests, TObjPlayer *owner) {
    PhotonBlastRequest a[4];
    PhotonBlastRequest b[4];
    s32 n;
    s32 j;
    s32 k;
    s32 flag;
    s32 delay;
    TObjPlayer *p;
    s32 i;
    s32 idx;
    s32 m;
    TObjPlayer *q;
    PhotonBlastChainCounts counts = photon_blast_result_counts_init;
    for (n = 0; n < 4; n++) {
        b[n].set_client_id(NO_ENTITY_ID);
        b[n].set_kind(-1);
    }
    n = 0;
    k = 0;
    for (j = 0; j < 4; j++, requests++) {
        p = get_player_by_client_id(requests->get_client_id());
        if (p != NULL && p->get_room() == owner->get_room() && requests->get_kind() != -1) {
            a[n].set_client_id(requests->get_client_id());
            a[n].set_kind(requests->get_kind());
            n++;
        }
    }
    for (i = n; i < 4; i++) {
        a[i].set_client_id(NO_ENTITY_ID);
        a[i].set_kind(-1);
    }
    for (m = 0; m < 4; m++) {
        if (m != 0) {
            if (a[m].get_kind() != -1) {
                if (b[k].get_kind() == a[m].get_kind()) {
                    counts.count[k]++;
                } else {
                    k++;
                }
            } else {
                k++;
            }
        }
        b[k] = a[m];
    }
    flag = 0;
    for (i = 0; i < 4; i++) {
        if (i != owner->get_entity_id()) {
            q = get_player_by_client_id(i);
            if (q != NULL && q->get_room() == owner->get_room() &&
                photon_blast_sequence_table[q->get_entity_id()].state != PHOTON_BLAST_CHAIN_NONE) {
                flag = 1;
            }
        }
    }
    if (flag != 0) {
        return;
    }
    if (is_photon_blast_presentation_admitted(owner->get_entity_id(), b)) {
        new TPhotonBlastSequence(owner->get_entity_id(), b, counts.count, 1, 0);
    } else {
        idx = 0;
        for (i = 0; i < 4; i++) {
            if (b[i].get_kind() == -1) {
                idx = i;
                break;
            }
        }
        delay = idx * 150 + 100;
        new TPhotonBlastSequence(owner->get_entity_id(), b, counts.count, 0, delay);
    }
}

void clear_photon_blast_donations(void) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(photon_blast_donation_flags); i++) {
        photon_blast_donation_flags[i] = 0;
    }
}

void apply_photon_blast_action_hold(TPhotonBlastSequence *unused, s32 duration, s32 owner_client_id) {
    TObjPlayer *player;
    TObjCollidable *owner;
    s32 i;
    DirectAttackPayload hold1;
    DirectAttackPayload hold2;

    owner = find_entity_by_id(owner_client_id);
    for (i = TLobby::get_game_mode(); i < TLobby::get_game_mode() + TObjEneDD::get_enemy_count(); i++) {
        player = TObjPlayer::get_player_data(i);
        if (player != NULL && !(player->actorFlags & ACTOR_FLAG_OBJECT)) {
            if (is_split_screen()) {
                hold1.power = (f32)duration;
                hold1.kind = ATTACK_KIND_ACTION_HOLD;
                player->receive_direct_attack(owner, hold1, NULL, -1, -1);
            } else if (player->room == ((TObjBase *)owner)->get_room()) {
                hold2.power = (f32)duration;
                hold2.kind = ATTACK_KIND_ACTION_HOLD;
                player->receive_direct_attack(owner, hold2, NULL, -1, -1);
            }
        }
    }
}

s32 is_photon_blast_presentation_admitted(u32 owner_id, PhotonBlastRequest *requests) {
    TObjPlayer *local;
    TObjPlayer *owner;
    s32 room;
    if (is_split_screen()) {
        return 1;
    }
    if (local_client_id == requests->get_client_id()) {
        return 1;
    }
    local = get_player_by_client_id(local_client_id);
    if (local == NULL) {
        return 0;
    }
    room = local->get_room();
    owner = get_player_by_client_id(owner_id);
    if (owner != NULL) {
        if (local->get_floor() == owner->get_floor() && room == owner->get_room()) {
            return 1;
        }
    }
    return 0;
}

s32 is_any_teammate_in_state() {
    PhotonBlastChainCopy chain;
    s32 floor;
    s32 client;

    floor = get_current_floor();
    for (client = 0; client < 4; client++) {
        TObjPlayer *player = get_player_by_client_id(client);
        if (player != NULL && floor == player->get_floor() &&
            get_photon_blast_chain(&chain, client) == PHOTON_BLAST_CHAIN_RUNNING) {
            return 1;
        }
    }
    return 0;
}

f32 TPhotonBlastSequence::calc_photon_blast_power(s32 kind, f32 base_power) {
    f32 power;
    TItemMag *mag;
    power = 0.0f;
    if (owner != NULL) {
        mag = (TItemMag *)owner->get_equipped_mag();
        if (mag != 0) {
            switch (kind) {
            case PHOTON_BLAST_FARLLA:
                power = base_power +
                        __fmadds(2.5f, (f32)mag->get_iq(),
                                 0.025f * (f32)(mag->get_synchro() *
                                                (owner->get_atp() + owner->get_actor_attack_params_atp_min())));
                break;
            case PHOTON_BLAST_ESTLLA:
                power = base_power +
                        __fmadds(15.0f, (f32)mag->get_iq(), 0.15f * (f32)(owner->get_evp() * mag->get_synchro()));
                break;
            case PHOTON_BLAST_GOLLA:
                power = base_power +
                        __fmadds(7.5f, (f32)mag->get_iq(),
                                 0.075f * (f32)(mag->get_synchro() *
                                                (owner->get_atp() + owner->get_actor_attack_params_atp_min())));
                break;
            case PHOTON_BLAST_PILLA:
                power = base_power +
                        __fmadds(7.5f, (f32)mag->get_iq(), 0.075f * (f32)(owner->get_ata() * mag->get_synchro()));
                break;
            case PHOTON_BLAST_LEILLA:
                power = __fmadds(0.5f, (f32)mag->get_iq(), base_power);
                break;
            case PHOTON_BLAST_MYLLA_YOULLA:
                power = 0.1f * (f32)mag->get_iq();
                if (power >= 20.0f) {
                    power = 20.0f;
                }
                break;
            }
        }
    }
    return power;
}

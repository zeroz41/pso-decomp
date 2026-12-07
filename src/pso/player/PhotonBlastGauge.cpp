#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/network/protocol/subcommand_validation_player.h"
#include "pso/network/TGameProtocol.h"
#include "types.h"
#include "pso/system/data/FlagWord.h"
#include "pso/system/byteswap.h"
#include "pso/item/mag/TItemMag.h"
#include "pso/ui/hud/TMainCursor.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PhotonBlastGauge.h"
#include "pso/player/PlayerBattleScore.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/TObjChara.h"
#include "pso/map/FloorArea.h"
#include "pso/object/base/TObjBase.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/player/PlayerSlots.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"

// amount weighted by the slot's per-target-kind factor: the bonus weight for
// player targets (ACTOR_FLAG_PLAYER), the normal weight otherwise.
f32 damage_weight(DamageStatSlot *slot, TObject *target, s32 amount) {
    f32 v;
    f32 k = (f32)amount;

    v = slot->normal_weight;
    if (static_cast<TObjCollidable *>(target)->test_actor_flags(ACTOR_FLAG_PLAYER)) {
        v = slot->bonus_weight;
    }
    return k * v;
}

s32 accumulate_damage_stats(DamageStatSlot *slot, TObject *target, s32 amount) {
    f32 value;
    f32 weighted;
    value = (f32)amount;
    slot->accumulated = slot->accumulated + value;
    value = damage_weight(slot, target, amount);
    weighted = value;
    slot->total = slot->total + weighted;
    return (s32)weighted;
}

PlayerSubObjectSlots::PlayerSubObjectSlots() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(pad_0); i++) {
        pad_0[i] = 0;
    }
    pad_10 = 0;
    score = 0;
}

G_SetPhotonBlastReadyFlag_6x39 &G_SetPhotonBlastReadyFlag_6x39::operator=(const G_SetPhotonBlastReadyFlag_6x39 &src) {
    copy_subcommand_header(&header, &src.header);
    return *this;
}

void G_DonateToPhotonBlast_6x38::send_state() {
    bswap_fields();
    send_subcommand(this);
}

void G_DonateToPhotonBlast_6x38::init_subcommand_6x38() {
    target_client_id = NO_ENTITY_ID;
    unused = 0;
    header.subcommand = SUBCMD_6x38_DONATE_TO_PHOTON_BLAST;
    header.size = 2;
}

void *G_DonateToPhotonBlast_6x38::copy_packet_header_6x38(G_DonateToPhotonBlast_6x38 *src) {
    copy_subcommand_header(&header, &src->header);
    target_client_id = src->target_client_id;
    unused = src->unused;
    return this;
}

void G_DonateToPhotonBlast_6x38::bswap_fields() {
    header.bswap();
    bswap_16(&target_client_id);
    bswap_16((u16 *)&unused);
}

void G_SetPhotonBlastReadyFlag_6x39::send() {
    bswap_g_client_id_header(&header);
    send_subcommand(this);
}

void G_SetPhotonBlastReadyFlag_6x39::init() {
    header.subcommand = SUBCMD_6x39_SET_PHOTON_BLAST_READY_FLAG;
    header.size = 1;
}

void G_ClearPhotonBlastReadyFlag_6x3A::send() {
    bswap_g_client_id_header(&header);
    send_subcommand(this);
}

void G_ClearPhotonBlastReadyFlag_6x3A::init() {
    header.subcommand = SUBCMD_6x3A_CLEAR_PHOTON_BLAST_READY_FLAG;
    header.size = 1;
}

void G_ClearTemporaryPhotonBlastStateFlags_6x3B::send() {
    bswap_g_client_id_header(&header);
    send_subcommand(this);
}

void G_ClearTemporaryPhotonBlastStateFlags_6x3B::init() {
    header.subcommand = SUBCMD_6x3B_CLEAR_TEMPORARY_PHOTON_BLAST_STATE_FLAGS;
    header.size = 1;
}

G_ClearTemporaryPhotonBlastStateFlags_6x3B &
G_ClearTemporaryPhotonBlastStateFlags_6x3B::operator=(const G_ClearTemporaryPhotonBlastStateFlags_6x3B &src) {
    copy_subcommand_header(&header, &src.header);
    return *this;
}

void *PhotonBlastDonation::init_reset_fields() {
    reset_fields();
    return this;
}

void PhotonBlastGauge::reset_blast() {
    blast = 6;
}

s32 PhotonBlastGauge::is_photon_blast_charge_full() {
    return charge >= 100.0f;
}

u16 PhotonBlastGauge::get_type() {
    return client_id;
}

void PhotonBlastGauge::set_charge_capped() {
    flags.set(0x10);
}

void PhotonBlastGauge::clear_charge_capped() {
    flags.clear(0x10);
}

void PhotonBlastGauge::set_donated() {
    flags.set(0x20);
}

void PhotonBlastDonation::add_count(int n) {
    count = count + n;
}

void PhotonBlastDonation::set_target_index(s32 v) {
    state = v;
}

void PhotonBlastDonation::set_target_count(s32 v) {
    count = v;
}

void PhotonBlastGauge::clear_donated() {
    flags.clear(0x20);
}

s32 PhotonBlastDonation::get_count() {
    return count;
}

s32 PhotonBlastDonation::get_state() {
    return state;
}

void PhotonBlastGauge::set_ready_flag() {
    flags.set(2);
}

G_ClearPhotonBlastReadyFlag_6x3A &
G_ClearPhotonBlastReadyFlag_6x3A::operator=(const G_ClearPhotonBlastReadyFlag_6x3A &src) {
    copy_subcommand_header(&header, &src.header);
    return *this;
}

void PhotonBlastGauge::clear_ready_flag() {
    flags.clear(2);
}

void PhotonBlastDonation::reset_fields() {
    state = 0;
    count = 0;
}

int PhotonBlastGauge::is_valid_index(s16 index) {
    u8 valid;
    valid = 0;
    if (((index >= 0) && (index < 6)) || (index == -1)) {
        valid = 1;
    }
    return valid;
}

PhotonBlastGauge::PhotonBlastGauge() {
    donation.init_reset_fields();
    reset_state();
}

void PhotonBlastGauge::reset_state() {
    s32 i;
    s32 k;
    s8 *fp;
    i = 0;
    client_id = NO_ENTITY_ID;
    blast = 0;
    target_count = 0;
    countdown = 0;
    frame_step = 1.0f;
    complete_threshold = 0.0f;
    do {
        targets[i].reset();
        i++;
    } while (i < ARRAY_COUNT(targets));
    charge = 0.0f;
    flags.reset();
    for (k = 0, fp = blast_levels; k < 6; k++, fp++) {
        *fp = 0;
    }
    donation.reset_fields();
}

void PhotonBlastGauge::reset_photon_blast_gauge() {
    s32 i;
    reset_blast();
    set_section_index(0);
    for (i = 0; i < ARRAY_COUNT(targets); i++) {
        targets[i].reset();
    }
    clear_charge();
    clear_photon_blast_state();
    donation.reset_fields();
}

void PhotonBlastGauge::update_if_ready() {
    if (is_photon_blast_charge_full()) {
        set_ready_flag();
    }
}

void PhotonBlastGauge::send_photon_blast_ready() {
    TObjPlayer *tmp_player;
    if ((tmp_player = get_player_by_client_id(get_type())) != NULL) {
        tmp_player->play_photon_blast_feedback();
    }
}

void PhotonBlastGauge::add_photon_blast_charge(f32 amount) {
    f32 current;
    current = charge;
    if (current < 100.0f) {
        charge = current + amount;
        if (charge >= 100.0f) {
            charge = 100.0f;
            send_6x39_photon_blast_ready();
        }
    }
}

void add_photon_blast_chain_charge(PhotonBlastGauge *gauge, f32 amount) {
    f32 charge = gauge->charge;
    if (charge < 100.0f) {
        gauge->charge = charge + amount;
        if (gauge->charge >= 100.0f) {
            gauge->send_6x39_photon_blast_ready();
        }
    } else if (charge < 400.0f) {
        gauge->charge = charge + amount;
        if (gauge->charge >= 400.0f) {
            gauge->charge = 400.0f;
            gauge->set_ready_flag();
            gauge->set_charge_capped();
        }
    }
}

s32 PhotonBlastGauge::subtract_photon_blast_charge(f32 amount) {
    f32 charge = this->charge;
    if (charge < 100.0f) {
        this->charge = charge - amount;
        if (this->charge < 0.0f) {
            this->charge = 0.0f;
            return 0;
        }
    } else {
        this->charge = charge - amount;
        charge = this->charge;
        if (charge < 100.0f) {
            send_6x3A_clear_photon_blast_ready_flag();
        } else if (charge < 400.0f) {
            clear_charge_capped();
        }
    }
    return 1;
}

void PhotonBlastGauge::donate_to_photon_blast(TObjChara *donor, u16 target_id) {
    G_DonateToPhotonBlast_6x38 pkt;

    set_donated();
    subtract_photon_blast_charge(10.0f);
    donation.set_target_index(8);
    donation.add_count(1);
    TWindowCtrl::create_party_effect(donor->get_entity_id(), target_id);
    if ((donor == NULL) || !donor->obj_isState2_324()) {
        pkt.init_subcommand_6x38();
        pkt.header.client_id = donor->get_entity_id();
        pkt.target_client_id = target_id;
        pkt.send_state();
    }
}

void handle_6x38_donate_to_photon_blast(game_subcommand *subcommand) {
    G_DonateToPhotonBlast_6x38 *src = static_cast<G_DonateToPhotonBlast_6x38 *>(subcommand);
    G_DonateToPhotonBlast_6x38 cmd;
    TObjPlayer *player;
    cmd.init_subcommand_6x38();
    cmd.copy_packet_header_6x38(src);
    cmd.bswap_fields();
    if (validate_6x38_donate_to_photon_blast(&cmd)) {
        player = get_player_by_client_id(cmd.header.client_id);
        if ((player != NULL) && is_current_area_item_enabled()) {
            if (get_current_floor() == player->get_floor()) {
                TObjPlayer::create_photon_blast_party_effects(cmd.header.client_id);
            }
        }
    }
}

void PhotonBlastGauge::reset_targets() {
    donation.set_target_index(0);
    donation.set_target_count(0);
    clear_donated();
}

s32 PhotonBlastGauge::is_ready() {
    if ((donation.get_count() < 3) && (charge > 10.0f) && (donation.get_state() < 0)) {
        return 1;
    }
    return 0;
}

void PhotonBlastGauge::send_6x39_photon_blast_ready() {
    G_SetPhotonBlastReadyFlag_6x39 pk;
    pk.init();
    pk.header.client_id = client_id;
    pk.send();
}

void handle_6x39_set_photon_blast_ready_flag(game_subcommand *subcommand) {
    G_SetPhotonBlastReadyFlag_6x39 *src = static_cast<G_SetPhotonBlastReadyFlag_6x39 *>(subcommand);
    G_SetPhotonBlastReadyFlag_6x39 pkt;
    s32 player_floor;
    TObjPlayer *player;
    s32 v;
    pkt.init();
    pkt = *src;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6x39_set_photon_blast_ready_flag(&pkt.header)) {
        player = get_player_by_client_id(pkt.header.client_id);
        if ((player != NULL) && is_current_area_item_enabled()) {
            player_floor = player->get_floor();
            v = get_current_floor();
            if (v == player_floor) {
                player->photon_blast_gauge.set_ready_flag();
                player->photon_blast_gauge.send_photon_blast_ready();
            }
        }
    }
}

void PhotonBlastGauge::send_6x3A_clear_photon_blast_ready_flag() {
    G_ClearPhotonBlastReadyFlag_6x3A pkt;
    TObjChara *chara = (TObjChara *)get_player_by_client_id(client_id);
    if (chara == NULL || !chara->obj_isState2_324()) {
        pkt.init();
        pkt.header.client_id = client_id;
        pkt.send();
    }
}

void handle_6x3A_clear_photon_blast_ready_flag(game_subcommand *subcommand) {
    G_ClearPhotonBlastReadyFlag_6x3A *src = static_cast<G_ClearPhotonBlastReadyFlag_6x3A *>(subcommand);
    G_ClearPhotonBlastReadyFlag_6x3A pkt;
    TObjPlayer *player;
    pkt.init();
    pkt = *src;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6x3A_clear_photon_blast_ready_flag(&pkt.header)) {
        player = get_player_by_client_id(pkt.header.client_id);
        if (player != NULL) {
            player->photon_blast_gauge.clear_ready_flag();
        }
    }
}

void PhotonBlastGauge::reinit_photon_blast_gauge() {
    G_ClearTemporaryPhotonBlastStateFlags_6x3B pkt;
    clear_photon_blast_state();
    donation.reset_fields();
    pkt.init();
    pkt.header.client_id = client_id;
    pkt.send();
}

void handle_6x3B_clear_temporary_photon_blast_state_flags(game_subcommand *subcommand) {
    G_ClearTemporaryPhotonBlastStateFlags_6x3B *src =
        static_cast<G_ClearTemporaryPhotonBlastStateFlags_6x3B *>(subcommand);
    G_ClearTemporaryPhotonBlastStateFlags_6x3B pkt;
    TObjPlayer *player;
    pkt.init();
    pkt = *src;
    bswap_g_client_id_header(&pkt.header);
    if (validate_6x3B_clear_temporary_photon_blast_state_flags(&pkt.header)) {
        player = get_player_by_client_id(pkt.header.client_id);
        if (player != NULL) {
            player->photon_blast_gauge.clear_photon_blast_state();
            if (player->is_locally_controlled()) {
                TObjPlayer::update_photon_blast_state();
            }
        }
    }
}

void PhotonBlastGauge::set_section_index(s16 count) {
    s16 clamped;

    clamped = count;
    if ((clamped < 0) || (clamped > 10)) {
        clamped = 0;
    }
    target_count = clamped;
}

s16 PhotonBlastGauge::get_valid_index() {
    s16 index;

    index = blast;
    if (!is_valid_index(index)) {
        index = 0;
    }
    return index;
}

s32 PhotonBlastGauge::get_target_count() {
    if ((target_count < 0) || (target_count > 10)) {
        set_section_index(0);
    }
    return target_count;
}

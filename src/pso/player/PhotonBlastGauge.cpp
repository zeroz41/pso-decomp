#include "pso/network/protocol/protocol_types.h"
#include "pso/network/protocol/subcmd_6x.h"
#include "pso/network/protocol/subcmd_6x_player.h"
#include "pso/player/TObjPlayerFloorInline.h"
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
#include "pso/object/base/TObjAction.h"
#include "pso/map/FloorArea.h"
#include "pso/object/base/TObjBase.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/player/PlayerSlots.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/system/data/FlagWordInline.h"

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

void PhotonBlastGauge::donate_to_photon_blast(TObjAction *donor, u16 target_id) {
    G_DonateToPhotonBlast_6x38 pkt;

    set_donated();
    subtract_photon_blast_charge(10.0f);
    donation.set_target_index(8);
    donation.add_count(1);
    TWindowCtrl::create_party_effect(donor->get_entity_id(), target_id);
    if ((donor == NULL) || !donor->is_remotely_controlled()) {
        pkt.init_subcommand_6x38();
        pkt.entity_id = donor->get_entity_id();
        pkt.target_client_id = target_id;
        pkt.send_state();
    }
}

void handle_6x38_donate_to_photon_blast(game_subcommand *subcommand) {
    G_DonateToPhotonBlast_6x38 *src = static_cast<G_DonateToPhotonBlast_6x38 *>(subcommand);
    G_DonateToPhotonBlast_6x38 cmd;
    TObjPlayer *player;
    cmd.init_subcommand_6x38();
    cmd = *src;
    cmd.bswap_fields();
    if (validate_6x38_donate_to_photon_blast(&cmd)) {
        player = get_player_by_client_id(cmd.entity_id);
        if ((player != NULL) && is_current_area_item_enabled()) {
            if (get_current_floor() == player->get_floor()) {
                TObjPlayer::create_photon_blast_party_effects(cmd.entity_id);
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
    pk.entity_id = client_id;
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
    pkt.bswap();
    if (validate_6x39_set_photon_blast_ready_flag(&pkt)) {
        player = get_player_by_client_id(pkt.entity_id);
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
    TObjAction *chara = (TObjAction *)get_player_by_client_id(client_id);
    if (chara == NULL || !chara->is_remotely_controlled()) {
        pkt.init();
        pkt.entity_id = client_id;
        pkt.send();
    }
}

void handle_6x3A_clear_photon_blast_ready_flag(game_subcommand *subcommand) {
    G_ClearPhotonBlastReadyFlag_6x3A *src = static_cast<G_ClearPhotonBlastReadyFlag_6x3A *>(subcommand);
    G_ClearPhotonBlastReadyFlag_6x3A pkt;
    TObjPlayer *player;
    pkt.init();
    pkt = *src;
    pkt.bswap();
    if (validate_6x3A_clear_photon_blast_ready_flag(&pkt)) {
        player = get_player_by_client_id(pkt.entity_id);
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
    pkt.entity_id = client_id;
    pkt.send();
}

void handle_6x3B_clear_temporary_photon_blast_state_flags(game_subcommand *subcommand) {
    G_ClearTemporaryPhotonBlastStateFlags_6x3B *src =
        static_cast<G_ClearTemporaryPhotonBlastStateFlags_6x3B *>(subcommand);
    G_ClearTemporaryPhotonBlastStateFlags_6x3B pkt;
    TObjPlayer *player;
    pkt.init();
    pkt = *src;
    pkt.bswap();
    if (validate_6x3B_clear_temporary_photon_blast_state_flags(&pkt)) {
        player = get_player_by_client_id(pkt.entity_id);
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

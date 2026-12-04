#include "types.h"
#include "pso/system/data/FlagWord.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PhotonBlastResults.h"
#include "pso/player/PhotonBlastRequests.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/player/PlayerSlots.h"
#include "pso/object/base/EntityId.h"

int PhotonBlastRequest::get_slot_count() {
    return 4;
}

void PhotonBlastRequestSlot::add_amount(s32 n) {
    amount = amount + n;
}

void PhotonBlastRequestSlot::set_client_id(u16 id) {
    client_id = id;
}

int PhotonBlastRequest::is_free() {
    return flags.test_flags_any(1) == 0;
}

void PhotonBlastRequest::mark_in_use() {
    flags.set(1);
}

void PhotonBlastRegistry::reset_request(s32 index) {
    slots[index].reset();
}

PhotonBlastRequestSlot *PhotonBlastRequest::get_slot(s32 i) {
    return &slots[i];
}

int get_photon_blast_request_count() {
    return 4;
}

int PhotonBlastGauge::is_blast_requested() {
    return flags.test_flags_any(4);
}

void PhotonBlastRequest::reset() {
    client_id = NO_ENTITY_ID;
    kind = -1;
    flags.reset();
    clear_slots();
}

s16 PhotonBlastRequest::get_kind() {
    if ((kind < 0 || kind >= 6) && kind != -1) {
        return 0;
    }
    return kind;
}

void PhotonBlastRequest::clear_slots() {
    int n = get_slot_count();
    int i;
    for (i = 0; i < n; i++) {
        slots[i].clear();
    }
}

void PhotonBlastRequest::add_donor(u16 client_id) {
    s32 n;
    s32 i;
    PhotonBlastRequestSlot *slot;
    n = get_slot_count();
    for (i = 0; i < n; i++) {
        slot = get_slot(i);
        if (client_id == slot->get_client_id()) {
            slot->add_amount(10);
            return;
        }
        if (slot->get_client_id() == NO_ENTITY_ID) {
            slot->set_client_id(client_id);
            slot->add_amount(10);
            return;
        }
    }
}

PhotonBlastRequest *find_free_photon_blast_request(PhotonBlastRegistry *registry) {
    for (s32 index = 0; index < 4; index++) {
        PhotonBlastRequest *request = registry->get_element(index);
        if (request->is_free()) {
            return request;
        }
    }
    return NULL;
}

void append_photon_blast_request(PhotonBlastRegistry *registry, u16 client_id, s16 kind) {
    PhotonBlastRequest *request = find_free_photon_blast_request(registry);
    if (request != NULL) {
        request->mark_in_use();
        request->set_client_id(client_id);
        request->set_kind(kind);
    }
}

void PhotonBlastRegistry::process_all_elements() {
    int n = get_photon_blast_request_count();
    int i;
    for (i = 0; i < n; i++) {
        reset_request(i);
    }
}

void PhotonBlastRegistry::reset_client_requests(s32 client_id) {
    s32 n = get_photon_blast_request_count();
    s32 i;
    for (i = 0; i < n; i++) {
        if ((u16)client_id == get_element(i)->get_client_id()) {
            reset_request(i);
        }
    }
}

u16 PhotonBlastRegistry::find_first_valid_target_id() {
    s32 n;
    s32 i;
    PhotonBlastRequest *request;
    TObjPlayer *player;
    n = get_photon_blast_request_count();
    for (i = 0; i < n; i++) {
        request = get_element(i);
        player = get_player_by_client_id(request->get_client_id());
        if (player != NULL && player->photon_blast_gauge.is_blast_requested()) {
            return request->get_client_id();
        }
    }
    return NO_ENTITY_ID;
}

void PhotonBlastRegistry::create_party_effects(u16 id) {
    s32 n;
    s32 i;
    u16 client_id;
    TObjPlayer *player;
    PhotonBlastRequest *request;
    n = get_photon_blast_request_count();
    for (i = 0; i < n; i++) {
        request = get_element(i);
        client_id = request->get_client_id();
        player = get_player_by_client_id(client_id);
        if (player != NULL && id != client_id && player->photon_blast_gauge.is_blast_requested()) {
            TWindowCtrl::create_party_effect(id, client_id);
            request->add_donor(id);
            player->gain_photon_blast_chain_charge(10.0f);
        }
    }
}

PhotonBlastRequestSlot *PhotonBlastRegistry::find_by_section_id(u16 section) {
    s32 n;
    s32 i;
    PhotonBlastRequest *request;
    n = get_photon_blast_request_count();
    for (i = 0; i < n; i++) {
        request = get_element(i);
        if (section == request->get_client_id()) {
            return request->get_slot(0);
        }
    }
    return 0;
}

void release_photon_blast_requests(PhotonBlastRegistry *registry) {
    s32 count;
    s32 i;
    TObjPlayer *owner;
    count = get_photon_blast_request_count();
    for (i = 0; i < count; i++) {
        u16 client_id = registry->get_element(i)->get_client_id();
        if (client_id != NO_ENTITY_ID) {
            owner = get_player_by_client_id(client_id);
            if (owner != NULL) {
                owner->photon_blast_gauge.check_photon_blast_flag();
                owner->photon_blast_gauge.trigger_photon_blast();
            }
        }
    }
}

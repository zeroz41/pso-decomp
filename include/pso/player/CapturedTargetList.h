#ifndef PSO_PLAYER_CAPTUREDTARGETLIST_H
#define PSO_PLAYER_CAPTUREDTARGETLIST_H

#include "types.h"
#include "pso/object/base/EntityId.h"
#include "pso/system/byteswap.h"

// One captured lock-on target: the target's entity id and the collider it is locked on.
struct CapturedTarget {
    u16 uid;
    s16 collider_index;

    // Builds the entry cleared.
    CapturedTarget();
    void clear();
    void set_uid(u16 id);
    void set_collider_index(s16 index);
    s16 get_captured_target_collider_index();
    u16 get_uid();
    void bswap();
};

// The lock-on target list a player's attack state keeps at +0x30 and the Heaven Punisher copies.
struct CapturedTargetList {
    s32 count;
    CapturedTarget entries[10];

    // Builds the entries, then clears the list.
    CapturedTargetList();
    void clear_lockon_list();
    void set_count(s32 n);
    CapturedTarget *get_captured_target_entry(s32 i);
    s32 get_captured_target_count();
    // Receive-side swap: the count first, so the loop reads it native.
    void bswap_received();
    // Send-side swap: the entries while the count is native, then the count.
    void bswap_for_send();
};

// One photon blast target: the entity id and its part index (find_entity_by_id
// and set_cursor_pos read them).
struct PhotonBlastTarget {
    PhotonBlastTarget();
    // No target: entity_id NO_ENTITY_ID, part 0.
    void reset();
    void set_entity_id(u16 id);
    void set_index(s16 part);
    void bswap();

    u16 entity_id;
    s16 index;
};

inline CapturedTargetList::CapturedTargetList() {
    clear_lockon_list();
}

inline CapturedTarget::CapturedTarget() {
    clear();
}

inline void CapturedTarget::clear() {
    uid = NO_ENTITY_ID;
    collider_index = 0;
}

inline s16 CapturedTarget::get_captured_target_collider_index() {
    return collider_index;
}

inline u16 CapturedTarget::get_uid() {
    return uid;
}

inline CapturedTarget *CapturedTargetList::get_captured_target_entry(s32 i) {
    return &entries[i];
}

inline s32 CapturedTargetList::get_captured_target_count() {
    s32 n = count;
    if ((n < 0) || (n > 10)) {
        return 0;
    }
    return n;
}

inline void CapturedTargetList::set_count(s32 n) {
    count = n;
}

inline void CapturedTarget::set_uid(u16 id) {
    uid = id;
}

inline void CapturedTarget::set_collider_index(s16 index) {
    collider_index = index;
}

inline void PhotonBlastTarget::reset() {
    entity_id = NO_ENTITY_ID;
    index = 0;
}

inline PhotonBlastTarget::PhotonBlastTarget() {
    reset();
}

inline void PhotonBlastTarget::set_entity_id(u16 id) {
    entity_id = id;
}

inline void PhotonBlastTarget::set_index(s16 part) {
    index = part;
}

inline void PhotonBlastTarget::bswap() {
    bswap_16(&entity_id);
    bswap_16((u16 *)&index);
}

#endif

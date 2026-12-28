#ifndef PSO_MAP_CSN_GROUND_QUERY_H
#define PSO_MAP_CSN_GROUND_QUERY_H
#include "types.h"
#include <dolphin/mtx.h>

struct CsnGroundSurface {
    Vec point;
    Vec normal;
    u32 flags;
    u8 pad_1C[0x1C];
    Vec point_38;
    u8 pad_44[0x10];
    Vec point_54;
};

struct CsnGroundHit {
    u32 flags;
    CsnGroundSurface *surface;
};

// Ground and segment queries share this record and its contact array.
struct CsnContact {
    Vec point;
    Vec normal;
    u32 flags;

    CsnContact();
    void reset();
};

struct CsnHit {
    u32 hit_mask;
    CsnContact *contact;

    CsnHit();
    void init_csn_hit();
};

LAYOUT_ASSERT(CsnContactSize, sizeof(CsnContact) == 0x1C);
LAYOUT_ASSERT(CsnHitSize, sizeof(CsnHit) == 8);

// A cached query uses caller-provided storage for up to 14 groups and a null terminator.
struct CsnGroup;
class TObjColli;
CsnHit *csnVectorUnder(Vec *origin, CsnGroup **cached_groups, u32 mask);
// The ground straight below origin, NULL for none.
CsnHit *csnVecterUnder(Vec *origin, u32 mask);

extern CsnContact csn_query_contacts[32];

inline CsnHit::CsnHit() {
    init_csn_hit();
}

inline void CsnHit::init_csn_hit() {
    hit_mask = 0;
    contact = csn_query_contacts;
}

inline CsnContact::CsnContact() {
    reset();
}

inline void CsnContact::reset() {
    point.z = 0.0f;
    point.y = 0.0f;
    point.x = 0.0f;
    normal.z = 0.0f;
    normal.y = 0.0f;
    normal.x = 0.0f;
    flags = 0;
}

#endif

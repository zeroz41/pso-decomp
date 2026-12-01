#ifndef PSO_MAP_CSNQUERYHELPERS_H
#define PSO_MAP_CSNQUERYHELPERS_H

#ifndef CSNQUERY_CPP
#error "CsnQueryHelpers.h holds definitions of CsnQuery.cpp; include it only there"
#endif

// Accessors and constructors of the collision query records, defined here and compiled only by CsnQuery.cpp,
// which includes this before its wall buffer functions.

#include "pso/map/CsnQuery.h"
#include "pso/map/MapCollisionSetup.h"
#include "pso/map/TMapCsnCtrl.h"
#include "pso/map/TObjMapCsn.h"

extern CsnContact csn_query_contacts[32];

CsnGroup **TMapCsnCtrl::get_collision_groups() { return groups; }

TMapCsnCtrl *TObjMapCsn::get_collision_controller() {
    return map_csn_ctrl_instance;
}

WallRayResult::WallRayResult() {
    index = -1;
    depth = -1.0f;
}

CsnHit::CsnHit() { init_csn_hit(this); }

void init_csn_hit(CsnHit *hit) {
    hit->hit_mask = 0;
    hit->contact = csn_query_contacts;
}

CsnContact::CsnContact() { reset(); }

void CsnContact::reset() {
    point.z = 0.0f;
    point.y = 0.0f;
    point.x = 0.0f;
    normal.z = 0.0f;
    normal.y = 0.0f;
    normal.x = 0.0f;
    flags = 0;
}

#endif

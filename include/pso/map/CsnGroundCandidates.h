#ifndef PSO_MAP_CSN_GROUND_CANDIDATES_H
#define PSO_MAP_CSN_GROUND_CANDIDATES_H

struct CsnGroup;

// The collision groups csnVectorUnder last found under an object; ground
// probes search these first.
struct CsnGroundCandidates {
    CsnGroundCandidates();
    void clear();
    CsnGroup *groups[16];
};

#include "ArrayCount.h"
#include "types.h"

inline void CsnGroundCandidates::clear() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(this->groups); i++) {
        this->groups[i] = NULL;
    }
}

inline CsnGroundCandidates::CsnGroundCandidates() {
    clear();
}

#endif

#ifndef PSO_PLAYER_PHOTONBLASTREGISTRYINLINE_H
#define PSO_PLAYER_PHOTONBLASTREGISTRYINLINE_H

// PhotonBlastRegistry's inline members, included at the end of PhotonBlastRequests.h.

#include "pso/player/PhotonBlastRequests.h"

inline PhotonBlastRegistry::~PhotonBlastRegistry() {}

inline PhotonBlastRegistry::PhotonBlastRegistry() {}

inline PhotonBlastRequest *PhotonBlastRegistry::get_element(s32 index) {
    return &slots[index];
}

#endif

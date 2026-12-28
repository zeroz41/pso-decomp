#ifndef PSO_PLAYER_PHOTONBLASTREGISTRYINLINE_H
#define PSO_PLAYER_PHOTONBLASTREGISTRYINLINE_H

// PhotonBlastRegistry's members, defined inline for the player files that include this header.

inline PhotonBlastRegistry::~PhotonBlastRegistry() {}

inline PhotonBlastRegistry::PhotonBlastRegistry() {}

SHARED_INLINE PhotonBlastRequest *PhotonBlastRegistry::get_element(s32 index) {
    return &slots[index];
}

#endif

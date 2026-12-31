#ifndef PSO_PLAYER_TPLYHARDWAREID_H
#define PSO_PLAYER_TPLYHARDWAREID_H

#include "types.h"
#include "pso/macros.h"
#include "pso/network/protocol/protocol.h"

// The hardware id the login packets carry: two zero bytes and the six bytes of the id (TProtocol::TProtocol), swapped
// as two words.
class TPlyHardwareId {
public:
    TPlyHardwareId();
    TPlyHardwareId &operator=(const TPlyHardwareId &other);

    void bswap();

public:
    u8 m_high[4];
    u8 m_low[4];
};

#endif

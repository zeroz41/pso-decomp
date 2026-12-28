#ifndef PSO_SYSTEM_DATA_FLAGWORDINLINE_H
#define PSO_SYSTEM_DATA_FLAGWORDINLINE_H

// FlagWord's, PacketVelocityXZ's and VectorXZF's members, defined inline for the files that include this header.

#include "pso/system/byteswap.h"
#include "pso/system/data/FlagWord.h"
#include "pso/network/protocol/protocol_types.h"

inline s32 FlagWord::get_bits() {
    return bits;
}

inline void FlagWord::bswap() {
    bswap_32((u32 *)&bits);
}

inline void FlagWord::reset() {
    bits = 0;
}

inline FlagWord::FlagWord() {
    reset();
}

inline s32 FlagWord::test_flags_any(u32 mask) {
    return (bits & mask) != 0;
}

inline void FlagWord::clear(u32 mask) {
    bits &= ~mask;
}

inline void FlagWord::set(u32 mask) {
    bits |= mask;
}

inline void PacketVelocityXZ::bswap() {
    bswap_32((u32 *)&xz[0]);
    bswap_32((u32 *)&xz[1]);
}

inline void VectorXZF::bswap() {
    bswap_32((u32 *)&x);
    bswap_32((u32 *)&z);
}

#endif

#ifndef PSO_SYSTEM_DATA_FLAGWORDINLINE_H
#define PSO_SYSTEM_DATA_FLAGWORDINLINE_H

// FlagWord's and PacketVelocityXZ's members, defined inline for the player files that include this header.

SHARED_INLINE s32 FlagWord::get_bits() {
    return bits;
}

inline void FlagWord::bswap() {
    bswap_32((u32 *)&bits);
}

SHARED_INLINE void FlagWord::reset() {
    bits = 0;
}

SHARED_INLINE FlagWord::FlagWord() {
    reset();
}

SHARED_INLINE s32 FlagWord::test_flags_any(u32 mask) {
    return (bits & mask) != 0;
}

SHARED_INLINE void FlagWord::clear(u32 mask) {
    bits &= ~mask;
}

SHARED_INLINE void FlagWord::set(u32 mask) {
    bits |= mask;
}

inline void PacketVelocityXZ::bswap() {
    bswap_32((u32 *)&xz[0]);
    bswap_32((u32 *)&xz[1]);
}

SHARED_INLINE void VectorXZF::bswap() {
    bswap_32((u32 *)&x);
    bswap_32((u32 *)&z);
}

#endif

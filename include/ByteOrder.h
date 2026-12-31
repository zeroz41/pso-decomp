#ifndef BYTEORDER_H
#define BYTEORDER_H

#include "types.h"

// 1 when the CPU stores a word's least significant byte first, else 0 (the GameCube's CPU is big-endian).
// Colour types order their byte members by it, so each member is the same channel of the colour word.
#if (defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__) ||      \
    defined(_WIN32)
#define PSO_LITTLE_ENDIAN 1
#else
#define PSO_LITTLE_ENDIAN 0
#endif

#if PSO_LITTLE_ENDIAN
// Index into a big-endian scalar's byte array (0 = most significant byte).
static inline s32 pso_be_byte_index(s32 size, s32 i) {
    return size - 1 - i;
}

static inline u16 pso_read_be16(const u16 *p) {
    const u8 *b = (const u8 *)p;
    return (u16)(((u16)b[0] << 8) | b[1]);
}

static inline s16 pso_read_be_s16(const s16 *p) {
    const u8 *b = (const u8 *)p;
    return (s16)(((u16)b[0] << 8) | b[1]);
}

static inline void pso_write_be16(u16 *p, u16 v) {
    u8 *b = (u8 *)p;
    b[0] = (u8)(v >> 8);
    b[1] = (u8)v;
}

static inline u32 pso_read_be32(const u32 *p) {
    const u8 *b = (const u8 *)p;
    return ((u32)b[0] << 24) | ((u32)b[1] << 16) | ((u32)b[2] << 8) | b[3];
}

static inline void pso_write_be32(u32 *p, u32 v) {
    u8 *b = (u8 *)p;
    b[0] = (u8)(v >> 24);
    b[1] = (u8)(v >> 16);
    b[2] = (u8)(v >> 8);
    b[3] = (u8)v;
}

static inline u16 pso_read_le16(const u16 *p) {
    return *p;
}

// A big-endian field in memory to the CPU's order.
static inline void pso_be16_to_cpu(u16 *p) {
    *p = pso_read_be16(p);
}

static inline void pso_be32_to_cpu(u32 *p) {
    *p = pso_read_be32(p);
}

static inline u16 pso_read_be16_bytes(const void *p) {
    const u8 *b = (const u8 *)p;
    return (u16)(((u16)b[0] << 8) | b[1]);
}

static inline void pso_write_be16_bytes(void *p, u16 v) {
    u8 *b = (u8 *)p;
    b[0] = (u8)(v >> 8);
    b[1] = (u8)v;
}

static inline u16 pso_read_le16_bytes(const void *p) {
    const u8 *b = (const u8 *)p;
    return (u16)(b[0] | ((u16)b[1] << 8));
}

static inline void pso_write_le16_bytes(void *p, u16 v) {
    u8 *b = (u8 *)p;
    b[0] = (u8)v;
    b[1] = (u8)(v >> 8);
}

static inline u32 pso_read_be32_bytes(const void *p) {
    const u8 *b = (const u8 *)p;
    return ((u32)b[0] << 24) | ((u32)b[1] << 16) | ((u32)b[2] << 8) | b[3];
}

static inline void pso_write_be32_bytes(void *p, u32 v) {
    u8 *b = (u8 *)p;
    b[0] = (u8)(v >> 24);
    b[1] = (u8)(v >> 16);
    b[2] = (u8)(v >> 8);
    b[3] = (u8)v;
}

static inline void pso_write_be64_bytes(void *p, u64 v) {
    u8 *b = (u8 *)p;
    b[0] = (u8)(v >> 56);
    b[1] = (u8)(v >> 48);
    b[2] = (u8)(v >> 40);
    b[3] = (u8)(v >> 32);
    b[4] = (u8)(v >> 24);
    b[5] = (u8)(v >> 16);
    b[6] = (u8)(v >> 8);
    b[7] = (u8)v;
}

#ifdef __cplusplus
// The big-endian CPU's macros read and write a field at its own signedness; so do these.
extern "C++" {
static inline s16 pso_read_be16(const s16 *p) {
    return (s16)pso_read_be16((const u16 *)p);
}

static inline s32 pso_read_be32(const s32 *p) {
    return (s32)pso_read_be32((const u32 *)p);
}

static inline void pso_write_be16(s16 *p, s16 v) {
    pso_write_be16((u16 *)p, (u16)v);
}

static inline void pso_write_be32(s32 *p, s32 v) {
    pso_write_be32((u32 *)p, (u32)v);
}
}
#endif
#else
#define pso_be_byte_index(size, i) (i)
#define pso_read_be16(p)           (*(p))
#define pso_read_be_s16(p)         (*(p))
#define pso_write_be16(p, v)       (*(p) = (v))
#define pso_read_be32(p)           (*(p))
#define pso_read_le16(p)           (((*(p) & 0xFF) << 8) | ((*(p) >> 8) & 0xFF))
#define pso_write_be32(p, v)       (*(p) = (v))
#define pso_be16_to_cpu(p)         ((void)0)
#define pso_be32_to_cpu(p)         ((void)0)
#endif

#endif

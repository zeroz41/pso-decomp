#ifndef AVETCP_NETBYTEORDER_H
#define AVETCP_NETBYTEORDER_H

#include "types.h"
#include "ByteOrder.h"

/* A number as a packet holds it, most significant byte first.  An IPv4 address is always kept that way (NetworkAddress
 * .ipv4 and every u32 address), so it is converted only where its value is tested.  The checksum functions sum the
 * packet's 16-bit numbers unconverted, and their result goes into the packet unconverted: a ones' complement sum
 * comes out right in either byte order (RFC 1071). */
typedef u16 net16;
typedef u32 net32;

#if PSO_LITTLE_ENDIAN
static inline u16 net_to_cpu16(net16 v) {
    return (u16)((v << 8) | (v >> 8));
}

static inline u32 net_to_cpu32(net32 v) {
    return (v << 24) | ((v & 0xFF00) << 8) | ((v >> 8) & 0xFF00) | (v >> 24);
}

#define cpu_to_net16(v) net_to_cpu16(v)
#define cpu_to_net32(v) net_to_cpu32(v)
#else
#define net_to_cpu16(v) (v)
#define net_to_cpu32(v) (v)
#define cpu_to_net16(v) (v)
#define cpu_to_net32(v) (v)
#endif

#endif

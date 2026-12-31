#ifndef AVETCP_IPV4HEADER_H
#define AVETCP_IPV4HEADER_H

#include <avetcp/NetByteOrder.h>
#include "types.h"

/* An IPv4 header as it is on the wire (RFC 791), without options. */
typedef struct IPv4Header {
    u8 ver_ihl;
    u8 tos;
    net16 len;
    net16 id;
    net16 frag;
    u8 ttl;
    u8 proto;
    net16 cksum;
    u32 src;
    u32 dst;
} IPv4Header;
LAYOUT_ASSERT(IPv4Header_size_check, sizeof(IPv4Header) == 0x14);

#endif

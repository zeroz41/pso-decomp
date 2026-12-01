/* Big-endian (network byte order) read and write helpers (a C library, built with GC/1.2.5n). NetByteOrder is
 * an inferred name. */
#include "types.h"
#include <avetcp/PppChap.h>
#include <avetcp/Ppp.h>
#include <avetcp/NetStack.h>
#include <avetcp/NetIpv6Route.h>
/* This file's functions. */
u8 *write_network_u32_be(u8 *p, u32 v);
#include <avetcp/NetworkRuntime.h>
#include <avetcp/PppVj.h>
#include <avetcp/NetworkTransport.h>

#include <stddef.h>
#include <avetcp/NetStackTypes.h>

u16 read_network_u16_be(u8 *p) {
    u16 v = *p++;
    v <<= 8;
    v |= *p;
    return v;
}

u32 read_network_u32_be(u8 *p) {
    u32 v = *p++;
    v <<= 8;
    v |= *p++;
    v <<= 8;
    v |= *p++;
    v <<= 8;
    v |= *p;
    return v;
}

u8 *write_network_u16_be(u8 *p, u16 v) {
    *p++ = v >> 8;
    *p++ = v;
    return p;
}

u8 *write_network_u32_be(u8 *p, u32 v) {
    *p++ = v >> 24;
    *p++ = v >> 16;
    *p++ = v >> 8;
    *p++ = v;
    return p;
}

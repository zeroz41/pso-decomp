#ifndef AVETCP_NETARP_H
#define AVETCP_NETARP_H
/* ARP (arp_state, PppFraming.c): the address cache, the interfaces ARP runs on, the packets
 * held until their next hop's address is known and the other protocol addresses an interface answers for.
 * init_net_buffer_config sets the counts and the arrays; age_arp_cache ages the cache once a minute. */
#include <avetcp/NetByteOrder.h>
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

/* The fixed part of an ARP packet; the sender's and the target's addresses follow it. */
typedef struct ArpHeader {
    net16 htype;                /* hardware type */
    net16 ptype;                /* 0x02: protocol type */
    u8 hlen;                    /* 0x04: hardware address length */
    u8 plen;                    /* 0x05: protocol address length */
    net16 op;                   /* 0x06: 1 request, 2 reply */
} ArpHeader;

/* Where the fields of an ARP packet being built or read are. */
typedef struct ArpFields {
    ArpHeader *hdr;
    u8 *sha;                    /* 0x04: sender hardware address */
    u8 *spa;                    /* 0x08: sender protocol address */
    u8 *tha;                    /* 0x0C: target hardware address */
    u8 *tpa;                    /* 0x10: target protocol address */
} ArpFields;

struct ArpEntry;

/* A packet held until its next hop's hardware address is known (one per cache entry). */
typedef struct ArpHold {
    struct ArpEntry *entry;     /* NULL = free */
    s16 used;                   /* 0x04 */
    s16 len;                    /* 0x06 */
    s16 cap;                    /* 0x08: ArpState.hold_size */
    u8 padA[2];
    u8 *data;                   /* 0x0C: its buffer */
} ArpHold;

/* An address cache entry. */
typedef struct ArpEntry {
    s16 state;                  /* 0 free, 1 request sent, 2 resolved; 4 and 8 never expire */
    s16 timer;                  /* 0x02: minutes left */
    u8 hlen;                    /* 0x04 */
    u8 plen;                    /* 0x05 */
    u8 pad6[2];
    ArpHold *hold;              /* 0x08 */
    u8 haddr[6];                /* 0x0C */
    u8 paddr[4];                /* 0x12 */
    u8 pad16[2];
} ArpEntry;

/* Another protocol address an interface answers requests for. */
typedef struct ArpAlias {
    struct ArpAlias *next;
    s16 used;                   /* 0x04 */
    u8 addr[4];                 /* 0x06 */
    u8 padA[2];
} ArpAlias;

/* An interface ARP runs on (registered by register_arp_interface). */
typedef struct ArpIface {
    s16 used;
    s16 handler;                /* 0x02: the link's handler index (LobbyHandler) */
    s16 socket;                 /* 0x04: the socket the packets for resolved addresses are sent on */
    s16 arp_socket;             /* 0x06: the link's ARP socket (EtherType 0x806) */
    s16 index;                  /* 0x08 */
    net16 htype;                /* 0x0A: htype .. plen are the fixed part of its packets (ArpHeader) */
    net16 ptype;                /* 0x0C */
    u8 hlen;                    /* 0x0E */
    u8 plen;                    /* 0x0F */
    s16 op;                     /* 0x10: ArpHeader.op after htype .. plen; cleared at registration, never sent */
    u8 haddr[6];                /* 0x12 */
    u8 paddr[4];                /* 0x18 */
    ArpAlias *aliases;          /* 0x1C */
} ArpIface;

typedef struct ArpState {
    s16 nentries;
    s16 nifaces;                /* 0x02 */
    s16 nholds;                 /* 0x04 */
    s16 hold_size;              /* 0x06 */
    s16 naliases;               /* 0x08: also the longest alias list */
    s16 timeout;                /* 0x0A: minutes a resolved entry stays */
    s16 retry;                  /* 0x0C: minutes an unanswered request stays */
    u8 padE[2];
    ArpEntry *entries;          /* 0x10 */
    ArpIface *ifaces;           /* 0x14 */
    ArpAlias *aliases;          /* 0x18 */
    ArpHold *holds;             /* 0x1C */
    u8 *hold_buffers;           /* 0x20: nholds buffers of hold_size bytes */
    u8 *packet;                 /* 0x24: the buffer requests and replies are built in */
} ArpState;

LAYOUT_ASSERT(ArpHeader_size_check, sizeof(ArpHeader) == 8);
LAYOUT_ASSERT(ArpHold_size_check, sizeof(ArpHold) == 0x10);
LAYOUT_ASSERT(ArpEntry_size_check, sizeof(ArpEntry) == 0x18);
LAYOUT_ASSERT(ArpAlias_size_check, sizeof(ArpAlias) == 0xC);
LAYOUT_ASSERT(ArpIface_size_check, sizeof(ArpIface) == 0x20);
LAYOUT_ASSERT(ArpState_size_check, sizeof(ArpState) == 0x28);

extern ArpState arp_state;

void arp_start(void);
s32 arp_term(void);

#ifdef __cplusplus
}
#endif

#endif

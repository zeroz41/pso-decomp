#ifndef AVETCP_NETDNS_H
#define AVETCP_NETDNS_H
/* The DNS resolver (dns_resolver_state, PppFraming.c).  init_net_config sets its limits and
 * carves its pools out of one static block; dns_init clears them. */
#include <avetcp/NetByteOrder.h>
#include "types.h"
#include <avetcp/UdpRuntime.h>
#include <avetcp/NetworkRuntime.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A message buffer of DnsResolverState.buffer_size bytes. */
typedef struct DnsBuffer {
    s16 used;
    s16 len;                    /* 0x02 */
    u8 *data;                   /* 0x04 */
} DnsBuffer;

/* An address of a DnsHost, from an A or AAAA answer. */
typedef struct DnsAddr {
    s16 used;
    u8 pad2[2];
    NetworkAddress addr;        /* 0x04: family 4 IPv4, 6 IPv6 */
    u16 rtype;                  /* 0x18: DNS_TYPE_A or DNS_TYPE_AAAA */
    u8 pad1A[2];
    s32 ttl;                    /* 0x1C: seconds; counted down by dns_expire_cache, dropped at 0 */
    struct DnsAddr *next;       /* 0x20 */
    struct DnsHost *host;       /* 0x24 */
} DnsAddr;

/* A host name and the addresses found for it. */
typedef struct DnsHost {
    s16 state;                  /* 1 = in use */
    u8 name[256];               /* 0x002 */
    s16 name_len;               /* 0x102 */
    u8 cname[256];              /* 0x104: from a CNAME answer */
    s16 naddrs;                 /* 0x204 */
    u8 pad206[2];
    DnsAddr *addrs;             /* 0x208 */
} DnsHost;

/* The answer of a PTR query (kind 12). */
typedef struct DnsPtr {
    s16 state;                  /* 1 = in use */
    u8 pad2[0x16];
    s32 ttl;                    /* 0x18: seconds; at 0 its queries are reset (reset_connection_requests) */
    u8 name[256];               /* 0x1C: wire format */
} DnsPtr;

/* The fixed part of a resource record of an answer (copied out of the message). */
typedef struct DnsRrHeader {
    net16 type;                   /* DNS_TYPE_* */
    net16 rclass;                 /* 0x02: DNS_CLASS_IN */
    net32 ttl;                    /* 0x04 */
    net16 rdlength;               /* 0x08 */
} DnsRrHeader;

/* Resource record types and class (RFC 1035, RFC 3596 for AAAA). */
#define DNS_TYPE_A 1
#define DNS_TYPE_CNAME 5
#define DNS_TYPE_PTR 12
#define DNS_TYPE_AAAA 0x1C
#define DNS_CLASS_IN 1

/* Size of the message header (id, flags, qdcount, ancount, nscount, arcount). */
#define DNS_HEADER_SIZE 12

/* Size of a question's fixed part after its name (type, class). */
#define DNS_QUESTION_FIXED_SIZE 4

/* Size of a resource record's fixed part in the message (type, class, ttl, rdlength). */
#define DNS_RR_HEADER_SIZE 10

typedef void (*DnsLookupCallback)(s16 id, NetworkAddress *addrs, s16 naddrs, u8 *cname, s16 cname_len);
typedef void (*DnsPtrCallback)(s16 id, u8 *name, s16 len);
/* The lookup callback that asks for no call: the caller polls dns_get_addr until the query is done. */
#define DNS_LOOKUP_POLL ((DnsLookupCallback)-1)
/* The PTR callback that asks for no call. */
#define DNS_NO_PTR_CALLBACK ((DnsPtrCallback)-1)

/* Request of a query of kind 1 (A): look a host name up. */
typedef struct DnsLookupRequest {
    u32 family;                 /* 0 both (AAAA, then A), 4 IPv4 (A), 6 IPv6 (AAAA) */
    NetworkAddress *addrs;      /* 0x04: the addresses found are copied here */
    s16 naddrs;                 /* 0x08: room in addrs; then the count, or the error */
    u8 padA[2];
    u8 *cname;                  /* 0x0C: the canonical name is copied here */
    s16 cname_len;              /* 0x10: room in cname; then its length */
    u8 pad12[2];
    DnsLookupCallback cb;       /* 0x14: NULL = the caller waits, DNS_LOOKUP_POLL = the caller polls */
    DnsHost *host;              /* 0x18 */
} DnsLookupRequest;

/* Request of a query of kind 12 (PTR): look an address up. */
typedef struct DnsPtrRequest {
    u8 *name;                   /* 0x00: the answer's name is copied here; NULL = only its length */
    s16 len;                    /* 0x04: room in name; then the length, or the error */
    u8 pad6[2];
    DnsPtrCallback cb;          /* 0x08: NULL = the caller waits, DNS_NO_PTR_CALLBACK = nobody */
    DnsPtr *entry;              /* 0x0C */
} DnsPtrRequest;

#define DNS_NO_WAITER ((NetThreadHandle)-1)

/* A query (the handle the resolver's callers get is its index). */
typedef struct DnsQuery {
    s16 active;
    s16 index;                  /* 0x02 */
    s16 socket;                 /* 0x04: UDP socket, -1 = none */
    s16 id;                     /* 0x06: transaction id */
    s16 kind;                   /* 0x08: the DNS query type, 1 A or 12 PTR */
    s16 timer;                  /* 0x0A: seconds to the next retry */
    NetThreadHandle waiter;     /* 0x0C: thread waiting for the answer, DNS_NO_WAITER = none */
    s16 status;                 /* 0x10: tries while running, the error once failed (< 0) */
    s16 outstanding;            /* 0x12 */
    s16 server;                 /* 0x14 */
    u8 pad16[2];
    DnsBuffer *msg;             /* 0x18: the query */
    DnsBuffer *reply;           /* 0x1C */
    union {
        DnsLookupRequest lookup;
        DnsPtrRequest ptr;
    } req;                      /* 0x20 */
} DnsQuery;

typedef struct DnsResolverState {
    s16 next_id;                /* 0x00: transaction id of the next query */
    s16 max_label;              /* 0x02: longest name label (63) */
    s16 max_name;               /* 0x04 */
    s16 msg_size;               /* 0x06 */
    s16 f8;
    s16 ntimeouts;              /* 0x0A */
    s16 *timeouts;              /* 0x0C: seconds, one per try */
    s16 nservers;               /* 0x10 */
    u8 pad12[2];
    NetworkAddress *servers;    /* 0x14: family 0 = unused */
    s16 server;                 /* 0x18: the server tried first */
    s16 max_tries;              /* 0x1A */
    s16 buffer_size;            /* 0x1C */
    u8 pad1E[2];
    u8 *buffer_base;            /* 0x20 */
    s16 nbuffers;               /* 0x24 */
    u8 pad26[2];
    DnsBuffer *buffers;         /* 0x28 */
    s16 naddrs;                 /* 0x2C */
    s16 nhosts;                 /* 0x2E */
    s16 nptrs;                  /* 0x30 */
    u8 pad32[2];
    DnsAddr *addrs;             /* 0x34 */
    DnsHost *hosts;             /* 0x38 */
    DnsPtr *ptrs;               /* 0x3C */
    s16 nqueries;               /* 0x40 */
    u8 pad42[2];
    DnsQuery *queries;          /* 0x44 */
} DnsResolverState;

LAYOUT_ASSERT(DnsBuffer_size_check, sizeof(DnsBuffer) == 8);
LAYOUT_ASSERT(DnsAddr_size_check, sizeof(DnsAddr) == 0x28);
LAYOUT_ASSERT(DnsHost_size_check, sizeof(DnsHost) == 0x20C);
LAYOUT_ASSERT(DnsPtr_size_check, sizeof(DnsPtr) == 0x11C);
LAYOUT_ASSERT(DnsQuery_size_check, sizeof(DnsQuery) == 0x3C);
LAYOUT_ASSERT(DnsResolverState_size_check, sizeof(DnsResolverState) == 0x48);

LAYOUT_ASSERT(DnsLookupRequestSize, sizeof(DnsLookupRequest) == 0x1c);
LAYOUT_ASSERT(DnsPtrRequestSize, sizeof(DnsPtrRequest) == 0x10);
LAYOUT_ASSERT(DnsQueryIdOffset, offsetof(DnsQuery, id) == 6);
LAYOUT_ASSERT(DnsQueryKindOffset, offsetof(DnsQuery, kind) == 8);
LAYOUT_ASSERT(DnsQueryTimerOffset, offsetof(DnsQuery, timer) == 0xa);
LAYOUT_ASSERT(DnsQueryStatusOffset, offsetof(DnsQuery, status) == 0x10);
LAYOUT_ASSERT(DnsQueryMessageOffset, offsetof(DnsQuery, msg) == 0x18);
LAYOUT_ASSERT(DnsQueryReplyOffset, offsetof(DnsQuery, reply) == 0x1c);
LAYOUT_ASSERT(DnsQueryRequestOffset, offsetof(DnsQuery, req) == 0x20);
LAYOUT_ASSERT(DnsQueryLookupCallbackOffset, offsetof(DnsQuery, req.lookup.cb) == 0x34);
LAYOUT_ASSERT(DnsQueryLookupHostOffset, offsetof(DnsQuery, req.lookup.host) == 0x38);
LAYOUT_ASSERT(DnsQueryPtrCallbackOffset, offsetof(DnsQuery, req.ptr.cb) == 0x28);
LAYOUT_ASSERT(DnsQueryPtrEntryOffset, offsetof(DnsQuery, req.ptr.entry) == 0x2c);

extern DnsResolverState dns_resolver_state;

s32 build_dns_query_aaaa(DnsQuery *query, char *name, s16 length);
s32 build_dns_query_a(DnsQuery *query, char *name, s16 length);
s32 close_and_reset_connection(DnsQuery *connection);
void dispatch_request_callback(DnsQuery *connection, s16 status);
s16 dns_open_addr(char *name, s16 len, s32 type);
s32 dns_term(void);
s16 dns_set_server(NetworkAddress *server);
// Hands the query's answer to the caller: up to *len addresses into buf, the canonical name into buf2.
// callback NULL waits, DNS_LOOKUP_POLL polls (-1 while the query runs), anything else is called with the answer.
s16 dns_get_addr(s16 idx, NetworkAddress *buf, s16 *len, u8 *buf2, s16 *len2, DnsLookupCallback callback);

s16 dns_parse_reply(DnsQuery *self);
s16 dns_remove_addr(DnsHost *host, DnsAddr *addr);

#ifdef __cplusplus
}
#endif

#endif

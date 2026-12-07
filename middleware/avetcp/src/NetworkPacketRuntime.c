/* The network stack's packet buffers (a C library, built with GC/1.2.5n): the pool of 0x600-byte packet buffers
 * shared by the receive path, taken and released under network_packet_mutex. Its .bss starts at the descriptor
 * table: the code addresses it at offset 0 of the file's .bss, so the DHCP client before it is another file. */
#include <avetcp/NetworkRuntimeSlots.h>
#include <avetcp/NetworkPacketPool.h>
#include <stddef.h>
#include <avetcp/NetworkTransport.h>

#include "types.h"
#include <avetcp/NetApi.h>

NetworkPacketBufferDescriptor network_packet_buffer_descriptors[NETWORK_PACKET_BUFFER_COUNT];
u8 network_packet_buffers[NETWORK_PACKET_BUFFER_COUNT][NETWORK_PACKET_BUFFER_BYTES];
NetMutexHandle network_packet_mutex;

static inline NetworkPacketBufferDescriptor *find_packet_descriptor(u8 *packet) {
    s32 i;
    for (i = 0; i < 32; i++) {
        if (network_packet_buffer_descriptors[i].in_use != 0 && network_packet_buffer_descriptors[i].data <= packet &&
            packet < network_packet_buffer_descriptors[i].data + 0x600) {
            break;
        }
    }
    if (i >= 32) {
        return NULL;
    }
    return &network_packet_buffer_descriptors[i];
}

/* Looks up the descriptor owning a packet buffer under the pool mutex. */
static inline NetworkPacketBufferDescriptor *find_entry_locked(u8 *packet) {
    NetworkPacketBufferDescriptor *e;
    lock_mutex(network_packet_mutex);
    e = find_entry_by_address(packet);
    unlock_mutex(network_packet_mutex);
    return e;
}

void clear_message_entry(u8 *packet) {
    NetworkPacketBufferDescriptor *entry;
    entry = find_entry_locked(packet);
    if (entry != NULL) {
        entry->in_use = 0;
        entry->queued_length = 0;
    }
}

void release_entry_by_id(u8 *packet) {
    NetworkPacketBufferDescriptor *e = find_packet_descriptor(packet);
    if (e != NULL) {
        e->in_use = 0;
        e->queued_length = 0;
    }
}

static inline u8 *alloc_packet_buffer(u32 size) {
    s16 i;
    u8 *buf = NULL;
    if (size > NETWORK_PACKET_BUFFER_BYTES) {
        return NULL;
    }
    for (i = 0; i < NETWORK_PACKET_BUFFER_COUNT; i++) {
        if (network_packet_buffer_descriptors[i].in_use == 0) {
            network_packet_buffer_descriptors[i].in_use = 1;
            buf = network_packet_buffer_descriptors[i].data;
            break;
        }
    }
    if (i >= NETWORK_PACKET_BUFFER_COUNT) {
        return NULL;
    }
    return buf;
}

u8 *alloc_packet_buffer_locked(u32 size) {
    u8 *buf;
    lock_mutex(network_packet_mutex);
    buf = alloc_packet_buffer(size);
    unlock_mutex(network_packet_mutex);
    return buf;
}

u8 *alloc_rx_packet_buffer(u32 size) {
    s16 i;
    u8 *buf = NULL;
    if (size > NETWORK_PACKET_BUFFER_BYTES) {
        return NULL;
    }
    for (i = 0; i < NETWORK_PACKET_BUFFER_COUNT; i++) {
        if (network_packet_buffer_descriptors[i].in_use == 0) {
            network_packet_buffer_descriptors[i].in_use = 1;
            buf = network_packet_buffer_descriptors[i].data;
            break;
        }
    }
    if (i >= NETWORK_PACKET_BUFFER_COUNT) {
        return NULL;
    }
    return buf;
}

NetworkPacketBufferDescriptor *find_packet_buffer_locked(u8 *packet) {
    NetworkPacketBufferDescriptor *e;
    lock_mutex(network_packet_mutex);
    e = find_packet_descriptor(packet);
    unlock_mutex(network_packet_mutex);
    return e;
}

NetworkPacketBufferDescriptor *find_entry_by_address(u8 *packet) {
    s32 i;
    for (i = 0; i < 32; i++) {
        if (network_packet_buffer_descriptors[i].in_use != 0 && network_packet_buffer_descriptors[i].data <= packet && packet < network_packet_buffer_descriptors[i].data + 0x600) {
            break;
        }
    }
    if (i >= 32) {
        return NULL;
    }
    return &network_packet_buffer_descriptors[i];
}

void cancel_alarm_a(void) {
    NetReleaseMutex(network_packet_mutex);
}

s16 initialize_network_packet_pool(void) {
    s32 i;
    if (create_mutex(&network_packet_mutex) < 0) {
        return -1;
    } else {
    for (i = 0; (32) > (i); i++) {
        network_packet_buffer_descriptors[i].in_use = 0;
        network_packet_buffer_descriptors[i].queued_length = 0;
        network_packet_buffer_descriptors[i].data = network_packet_buffers[i];
    }
    }
    return 0;
}


LAYOUT_ASSERT(NetworkPacketDescriptorSize, sizeof(NetworkPacketBufferDescriptor)==12);
LAYOUT_ASSERT(NetworkPacketInUseOffset, offsetof(NetworkPacketBufferDescriptor,in_use)==0);
LAYOUT_ASSERT(NetworkPacketLengthOffset, offsetof(NetworkPacketBufferDescriptor,queued_length)==4);
LAYOUT_ASSERT(NetworkPacketDataOffset, offsetof(NetworkPacketBufferDescriptor,data)==8);

#ifndef PSO_NETWORK_TUDPSOCKET_H
#define PSO_NETWORK_TUDPSOCKET_H

#include <avetcp/UdpRuntime.h>
#include "types.h"
#include "pso/macros.h"
#include "pso/network/TSocket.h"

EXTERN_OBJECT_NAME(TUdpSocket);

class TUdpSocket : public TSocket {
public:
    UdpDatagram m_event; // the last datagram's event, as it was before its data was copied

public:
    TUdpSocket(TObject *parent) : TSocket(parent) {
        m_name = TUdpSocket_name;
    }

    virtual ~TUdpSocket();

    virtual int open();
    virtual void close();
    virtual void recv();
    virtual short send(u8 *data);
    virtual short send(void *data, size_t size);

    static s16 handle_socket_event(s16 received, NetworkReceivePrefix *event);
};

LAYOUT_ASSERT(TUdpSocket_size, sizeof(TUdpSocket) == 0x8B8);

extern TUdpSocket *udp_socket_slots[16];

#endif

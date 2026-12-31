#ifndef PSO_NETWORK_TTCPSOCKET_H
#define PSO_NETWORK_TTCPSOCKET_H

#include "types.h"
#include <string.h>
#include "pso/macros.h"
#include "pso/forward.h"
#include "pso/network/TSocket.h"
#include "libc/ctype.h"
#include "pso/system/task/TObject.h"
#include "pso/network/PSOV3EncryptionTCP.h"

EXTERN_OBJECT_NAME(TTcpSocket);
extern TTcpSocket *tcp_socket_table[16];
extern const char *sock_status_names[17];

class TTcpSocket : public TSocket {
public:
    PSOV3EncryptionTCP m_send_crypt;
    PSOV3EncryptionTCP m_recv_crypt;
    int m_is_encrypted;

public:
    TTcpSocket(TObject *parent);

    virtual ~TTcpSocket();

    virtual int open();
    virtual void close();
    virtual void recv();
    virtual short send(u8 *data);
    virtual short send(void *data, size_t size);

    short stat();
    void some_stub();
    int test_connection();

    static void notify(short size, short sock_fd);
};

// The C library's letter test (the __ctype_map __letter mask).
inline int is_alpha(int c) {
    return __ctype_map[(u8)c] & __letter;
}

#endif

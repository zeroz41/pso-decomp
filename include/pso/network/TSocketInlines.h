#ifndef PSO_NETWORK_TSOCKETINLINES_H
#define PSO_NETWORK_TSOCKETINLINES_H

#include "pso/network/TSocket.h"

// Only the sockets' own file sees this definition, so TSocket's vtable is written there alone, between its
// subclasses' vtables.
inline TSocket::~TSocket() {}

#endif

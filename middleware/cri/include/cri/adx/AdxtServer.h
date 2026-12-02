#ifndef CRI_ADX_ADXTSERVER_H
#define CRI_ADX_ADXTSERVER_H

#include "types.h"

struct AdxtPlayer;

extern "C" {
void adxt_exec_handle(AdxtPlayer *player);
}

#endif

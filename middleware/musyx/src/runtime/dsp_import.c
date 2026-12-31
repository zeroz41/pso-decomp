/* MusyX DSP slave program: the microcode image salInitDsp hands to the DSP task. */
#include "types.h"
#include <musyx/runtime/musyx_internal.h>

#ifdef __cplusplus
extern "C" {
#endif

u8 dspSlave[6624] __attribute__((aligned(32))) = {
#include "assets/dspSlave.inc"
};

u16 dspSlaveLength = sizeof(dspSlave);

#ifdef __cplusplus
}
#endif

#ifndef NTUTL_NTUTL_H
#define NTUTL_NTUTL_H

#include "types.h"
#include <ntutl/SharedMemory.h>

s32 set_shared_memory_data(const void *data, u32 size);
void launch_iwanaga_dol(DolHeader *dol_image, s32 param);
void init_shared_memory();
s32 set_disc_error_message(s32 index, const char *text);
s32 ntUtlExSetDialType(s8 value);
s32 get_network_adapter_type(s32 *out_type);
s32 set_modem_check_char(s8 value);
s32 set_modem_check_param(s32 value);
s32 set_modem_check_param_360(s8 value);
s32 set_modem_flag(s8 value);
s32 set_modem_param(s16 value);
s32 set_modem_trial_param(s16 value);

#ifdef __cplusplus
extern "C" {
#endif
// Resets the shared-memory connect parameters to the modem check defaults.
s32 init_modem_check_params();
s32 set_connect_param_1C2(s16 value);
s32 set_connect_param_13D(s8 value);
s32 set_disc_messages_byte0(s8 value);
#ifdef __cplusplus
}
#endif

#endif

#ifndef PSO_SYSTEM_MAINFRAME_H
#define PSO_SYSTEM_MAINFRAME_H

#include "types.h"

void exit_char_create_scene(void);
// The character-creation phase's per-frame function (main_phase_table's row for it).
void run_char_create_frame(void);

#endif

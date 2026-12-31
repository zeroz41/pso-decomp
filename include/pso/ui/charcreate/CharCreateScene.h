#ifndef PSO_UI_CHARCREATE_CHARCREATESCENE_H
#define PSO_UI_CHARCREATE_CHARCREATESCENE_H

#include "types.h"

void init_char_create_scene(void);
void clear_movie_reset_requested(void);
void exit_char_create_scene(void);
// The character-creation phase's per-frame function (main_phase_table's row for it).
void run_char_create_frame(void);

// Set by TMovie when reset is pressed during the movie before character creation; the character creation
// phase then goes back to the title.
extern u8 movie_reset_requested;

#endif

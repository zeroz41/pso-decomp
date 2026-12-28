#ifndef PSO_UI_WINDOW_HELPTEXT_H
#define PSO_UI_WINDOW_HELPTEXT_H

#include "types.h"

#include "pso/system/TLanguage.h"
#include "pso/system/TextGroup.h"

// A string of the help text group: stat labels, item and technique help lines (text_help_id).
inline const char *get_help_text_string(s32 id) {
    return text_language_group_table[TEXT_GROUP_HELP][id];
}

#endif

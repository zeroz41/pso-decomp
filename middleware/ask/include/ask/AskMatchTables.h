#ifndef ASK_ASKMATCHTABLES_H
#define ASK_ASKMATCHTABLES_H

#include "types.h"
#include <ask/AskRecords.h>

// Tables of ASK's dictionary lookup, defined by AskMatchTables.c.
extern const u8 ask_lz_match_strings[];
extern const AskMatchToken ask_lz_match_entry_table[];
extern const s16 ask_lz_match_index_table[];
extern const AskItemNode ask_lz_default_tokens;
extern const u8 romaji_kana_char_class_table[256];

#endif

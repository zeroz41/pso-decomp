#ifndef ASK_ASKCHARTABLES_H
#define ASK_ASKCHARTABLES_H

#include "types.h"

// Character-code tables of ASK's text converter, defined by AskCharTables.c.

// JIS symbol code and the single-byte code it maps to.
typedef struct JisSymbolEntry {
    u16 key;
    u8 val;
} JisSymbolEntry;

extern const u16 single_byte_to_jis_table[256];
extern const u8 key_symbol_chars[9];
extern const u16 key_symbol_jis[8];
extern const u16 ask_char_code_table[95];
extern const JisSymbolEntry jis_to_single_byte_symbol_table[45];

#endif

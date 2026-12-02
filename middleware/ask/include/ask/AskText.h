#ifndef ASK_ASKTEXT_H
#define ASK_ASKTEXT_H

#include "types.h"
#include <stddef.h>

struct AskInputEntry {
    u16 ch;
    u16 reserved;
    s32 len;
};

// Header shared by decoded dictionary entries and generated numeric text.
struct AskTextRecord {
    u16 key;
    u16 attribute;
    u8 extra;
    u8 text[1];
};
LAYOUT_ASSERT(AskTextRecordAttribute, offsetof(AskTextRecord, attribute) == 2);
LAYOUT_ASSERT(AskTextRecordPayload, offsetof(AskTextRecord, text) == 5);

struct AskRequest {
    char *name;
    s16 len;
    u8 pad6;
    u8 x7;
    u8 x8;
    u8 pad9[3];
    u8 *text;
    s32 calc_text_length() const;
    s32 calc_message_length() const;
};

LAYOUT_ASSERT(AskInputEntrySize, sizeof(AskInputEntry) == 8);
LAYOUT_ASSERT(AskInputEntryLength, offsetof(AskInputEntry, len) == 4);
LAYOUT_ASSERT(AskRequestSize, sizeof(AskRequest) == 0x10);
LAYOUT_ASSERT(AskRequestLength, offsetof(AskRequest, len) == 4);
LAYOUT_ASSERT(AskRequestPad6, offsetof(AskRequest, pad6) == 6);
LAYOUT_ASSERT(AskRequestKind, offsetof(AskRequest, x7) == 7);
LAYOUT_ASSERT(AskRequestExtra, offsetof(AskRequest, x8) == 8);
LAYOUT_ASSERT(AskRequestText, offsetof(AskRequest, text) == 0xC);

extern AskInputEntry ask_entry_table[39];
extern "C" {
LAYOUT_ASSERT(AskInputTableSize, sizeof(ask_entry_table) == 0x138);
}
extern AskInputEntry *input_entry_end;
extern AskInputEntry *input_entry_cursor;

// Native character codes are halfwords; the single-byte conversion returns a byte.
s32 kana_takes_handakuten(u16 code);
s32 kana_takes_dakuten(u16 code);
// The output must have room for two bytes, even when the caller expects one.
s32 jis_to_halfwidth_kana(u8 *output, u16 code);
extern "C" {
u16 sjis_to_jis(u16 code);
}

s32 delete_name_entry(AskRequest *request);
s32 register_name_entry(AskRequest *request);

#endif

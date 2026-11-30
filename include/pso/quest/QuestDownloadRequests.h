#ifndef PSO_QUEST_QUESTDOWNLOADREQUESTS_H
#define PSO_QUEST_QUESTDOWNLOADREQUESTS_H

#include "types.h"

// One word of a conversion request: the handler id, a number argument or a text argument.
union ImeRequestWord {
    s32 value;
    char *text;
    u8 *bytes;
    s16 *count;
};

// keyboard_soft_dispatch_fn_table handlers. args[-1] is the request id, args[0..] its arguments
// (0x16-0x17, 0x1E-0x1F and 0x25-0x2C share one handler each).
s32 quest_download_request_unassigned(ImeRequestWord *);
s32 quest_download_request_convert_as(ImeRequestWord *args);
s32 quest_download_request_next_segment(ImeRequestWord *args);
s32 quest_download_request_prev_segment(ImeRequestWord *args);
s32 quest_download_request_shrink_segment(ImeRequestWord *args);
s32 quest_download_request_extend_segment(ImeRequestWord *args);
s32 quest_download_request_open(ImeRequestWord *args);
s32 quest_download_request_edit_word(ImeRequestWord *args);
s32 reset_download_buffers(ImeRequestWord *);
s32 poll_download_status(ImeRequestWord *);
s32 quest_download_request_select_candidate(ImeRequestWord *args);
s32 quest_download_request_convert_all(ImeRequestWord *args);
s32 quest_download_request_turn_page(ImeRequestWord *args);
s32 handle_list_scroll(ImeRequestWord *args);
s32 quest_download_request_convert(ImeRequestWord *args);
s32 convert_jis_to_sjis_string(ImeRequestWord *args);

// Senders of conversion requests to the keyboard_soft_dispatch_fn_table handlers (same TU).
s32 ime_request_convert_to_fullwidth(char *text, char *rest);
s32 ime_request_convert_to_halfwidth_kana(char *text, char *rest);
s32 ime_request_convert_to_hiragana(char *text, char *rest);
s32 ime_request_convert_to_katakana(char *text, char *rest);
s32 ime_request_next_segment(char *text, char *rest);
s32 ime_request_prev_segment(char *text, char *rest);
s32 ime_request_shrink_segment(char *text, char *rest);
s32 ime_request_extend_segment(char *text, char *rest);
s32 ime_request_open(const char *a, const char *b);
s32 ime_request_poll_status();
s32 ime_request_next_candidate(char *text, char *rest);
s32 ime_request_prev_candidate(char *text, char *rest);
s32 ime_request_convert(const u8 *reading, char *text, char *rest);
s32 ime_request_romaji_to_hiragana(const char *romaji, char *kana);
s32 ime_request_romaji_to_katakana(const char *romaji, char *kana);

struct QuestConvertString {
    char value[0x80];
};

LAYOUT_ASSERT(QuestConvertStringSize, sizeof(QuestConvertString) == 0x80);
extern QuestConvertString quest_convert_string ATTRIBUTE_ALIGN(4);

// A conversion request: the handler id followed by its arguments, each one word wide. A handler reads the
// arguments as words from just past the id, and the id as the word before them (args[-1]).
struct ImeRequest {
    ImeRequestWord id;
};

struct ImeTextRequest : ImeRequest {
    char *text;
    char *rest;
};

struct ImeOpenRequest : ImeRequest {
    const char *a;
    const char *b;
};

struct ImeConvertRequest : ImeRequest {
    const u8 *reading;
    char *text;
    char *rest;
};

struct ImeRomajiRequest : ImeRequest {
    const char *romaji;
    char *kana;
};

#endif

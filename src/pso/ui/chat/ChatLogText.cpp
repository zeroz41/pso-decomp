#include "pso/ui/font/TNECFontEORFunction.h"
#include "types.h"
#include <string.h>
#include "pso/ui/font/MenuFontGlyphs.h"
#include "pso/ui/chat/ChatLogText.h"
#include "pso/system/THeap.h"
#include "pso/ui/Language.h"
#include "pso/ui/window/TWindowMessageLog.h"
#include "ArrayCount.h"

void free_chat_last_line() {
    if (chat_last_line_buffer != NULL) {
        scroll_win_chat_log_heap->heap_free(chat_last_line_buffer);
        chat_last_line_buffer = NULL;
    }
}

THeap *scroll_win_chat_log_heap;
char *chat_last_line_buffer;

void copy_clipped_text(char *dst, const char *src, s32 size) {
    s32 sjis = 0;
    const char *next;
    s32 len;
    s32 n;
    s8 c;
    if (dst != NULL && size > 0) {
        if (src == NULL || size <= 1) {
            *dst = 0;
            return;
        }
        len = strlen(src) + 1;
        if (current_language == LANGUAGE_JAPANESE) {
            sjis = 1;
        }
        while (size < len) {
            if (*src == 0 || len <= 0 || size <= 1) {
                if (size > 0) {
                    *dst = 0;
                }
                return;
            }
            next = parse_text_control_codes(src, &sjis, 0);
            if (next != src) {
                n = next - src;
                if (n >= size) {
                    *dst = 0;
                    return;
                }
                strncpy(dst, src, n);
                src = next;
                dst += n;
                size -= n;
                len -= n;
            } else {
                len--;
                c = *src++;
                if (sjis != 0 && ((c & 0xE0) == 0x80 || (c & 0xE0) == 0xE0)) {
                    src++;
                    len--;
                }
            }
        }
        strncpy(dst, src, len);
        dst[len] = 0;
    }
}

void clear_chat_log() {
    s32 i;
    for (i = ARRAY_COUNT(chat_log_lines) - 1; i >= 0; i--) {
        if (chat_log_lines[i] != NULL) {
            scroll_win_chat_log_heap->heap_free(chat_log_lines[i]);
            chat_log_lines[i] = NULL;
        }
    }
    if (chat_last_line_buffer != NULL) {
        scroll_win_chat_log_heap->heap_free(chat_last_line_buffer);
        chat_last_line_buffer = NULL;
    }
}

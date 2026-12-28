#include "pso/ui/window/TextBuilder.h"
#include "pso/ui/window/TWindowItemString.h"
#include "pso/ui/window/MessageWindowSettingsAbi.h"
#include "pso/system/memory.h"
#include "types.h"
#include "pso/ui/window/WindowScrollBar.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/player/TObjPlayer.h"
#include <stddef.h>
#include <string.h>
#include "pso/ui/window/TWindowMessageLog.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/network/TLobby.h"
#include "pso/ui/frontend/TAdScrollWinGC.h"
#include "pso/system/THeap.h"
#include "pso/ui/chat/ChatLogText.h"
#include "pso/ui/Language.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/system/task/TObject.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/object/base/CollisionActorLookup.h"
#include "pso/network/client_id.h"
#include "ArrayCount.h"
#include "pso/ui/font/TNECFontEORFunction.h"
#include "pso/ui/font/MenuFontGlyphs.h"

char *chat_log_lines[30];
THeap *scroll_win_chat_log_heap;
char *chat_last_line_buffer;

const char *TWindowMessageLog::class_name = "TWindowMessageLog";

void TWindowMessageLog::set_message_log_window() {
    if (TWindowCtrl::instance != NULL) {
        TWindowCtrl::instance->message_log = this;
    }
}

void clear_message_log_window(void) {
    if (TWindowCtrl::instance != NULL) {
        TWindowCtrl::instance->message_log = NULL;
    }
}

TWindowMessageLog *TWindowCtrl::get_message_log() {
    if (instance == NULL) {
        return 0;
    }
    return instance->message_log;
}

void init_chat_log_heap(void) {
    s32 i;
    scroll_win_chat_log_heap = new THeap(0x2000, 8);
    chat_last_line_buffer = NULL;
    for (i = 0; i < ARRAY_COUNT(chat_log_lines); i++) {
        chat_log_lines[i] = NULL;
    }
}

void free_chat_log_lines(void) {
    s32 i;
    char *v;
    for (i = ARRAY_COUNT(chat_log_lines) - 1; i >= 0; i--) {
        v = chat_log_lines[i];
        if (v != 0) {
            scroll_win_chat_log_heap->heap_free(v);
            chat_log_lines[i] = 0;
        }
    }
    if (chat_last_line_buffer != NULL) {
        scroll_win_chat_log_heap->heap_free(chat_last_line_buffer);
        chat_last_line_buffer = NULL;
    }
    delete scroll_win_chat_log_heap;
    scroll_win_chat_log_heap = NULL;
}

TWindowMessageLog::TWindowMessageLog(const NJS_POINT2 *position, s32 client) : TWindowMessage(position, 30, client) {
    NJS_POINT2 extent;
    f32 bar_width;
    m_name = class_name;
    set_message_log_window();
    bar_width = this->target_size[0] - 8.0f;
    extent.y = 0.0f;
    extent.x = bar_width;
    scroll_bar = new WindowScrollBar(&extent);
    this->window_flags |= 0x80;
    this->pending_scroll = 0.0f;
    this->load_chat_history();
}

TWindowMessageLog::~TWindowMessageLog() {
    delete scroll_bar;
    clear_message_log_window();
}

void TWindowMessageLog::run_task() {
    if (!(window_flags & 2)) {
        open_tick = 0x01000000;
    }
    if ((f32)open_tick >= 7.5f) {
        scroll_bar->increment_counter();
    }
    update_scroll_animation();
    update_scroll();
    update_window();
    update_fade_offset();
    update_window_entry_list(&entry_list);
}

void TWindowMessageLog::render() {
    WindowDrawContext *draw_context = get_draw_context();
    draw_window_frame(draw_context);
    draw_visible_window_entries(this, &entry_list, draw_context);
    draw_window_scrollbar(scroll_bar, draw_context, scroll_offset);
}

TWindowMessageLog *create_message_log_window(const NJS_POINT2 *position, const f32 *size, s32 client) {
    set_message_window_size(size, 30);
    return new TWindowMessageLog(position, client);
}

void post_chat_log_message(u16 id, const char *text) {
    char *str;
    if ((s32)id == (s32)local_client_id) {
        cache_last_chat_line(text);
    }
    str = TWindowMessageLog::get_active_photon_object(id);
    text_builder_reset();
    if (str != NULL) {
        text_builder_append(str);
        append_text_space();
        text_builder_append(">");
        append_text_space();
    }
    text_builder_append(text);
    text = get_shared_text_buffer();
    chat_log_add_line(text);
    {
        TWindowMessageLog *log = TWindowCtrl::get_message_log();
        if (log != NULL) {
            log->append_line(text);
        }
    }
}

void chat_log_add_line(const char *text) {
    size_t num = strlen(text);
    s32 slot = find_free_chat_log_slot();
    char *buffer = (char *)scroll_win_chat_log_heap->heap_alloc(num + 1);
    if (buffer == NULL) {
        do {
            chat_log_remove_line(0);
            buffer = (char *)scroll_win_chat_log_heap->heap_alloc(num + 1);
        } while (buffer == NULL);
        slot = find_free_chat_log_slot();
    }
    chat_log_lines[slot] = buffer;
    strncpy(chat_log_lines[slot], text, num);
    *(char *)(num + (size_t)chat_log_lines[slot]) = 0;
}

void cache_last_chat_line(const char *text) {
    s32 lacks_language_tag;
    s32 size;
    char *dest;
    if (chat_last_line_buffer != NULL) {
        scroll_win_chat_log_heap->heap_free(chat_last_line_buffer);
        chat_last_line_buffer = NULL;
    }
    if (text != NULL) {
        lacks_language_tag = chat_text_lacks_language_tag(text);
        size = measure_string_len(text) + 1;
        if (lacks_language_tag != 0) {
            size += 2;
        }
        dest = (char *)scroll_win_chat_log_heap->heap_alloc(size);
        if (dest == NULL) {
            do {
                chat_log_remove_line(0);
                dest = (char *)scroll_win_chat_log_heap->heap_alloc(size);
            } while (dest == NULL);
        }
        chat_last_line_buffer = dest;
        if (lacks_language_tag != 0) {
            dest[0] = '\t';
            if (current_language == LANGUAGE_JAPANESE) {
                dest[1] = 'J';
                dest += 2;
            } else {
                dest[1] = 'E';
                dest += 2;
            }
            size -= 2;
        }
        strncpy(dest, text, size);
    }
}

s32 chat_text_lacks_language_tag(const char *text) {
    if (text[0] != '\t') {
        return 1;
    }
    switch (text[1]) {
    case 'J':
    case 'E':
        return 0;
    }
    return 1;
}

void chat_log_remove_line(s32 index) {
    char **destination = &chat_log_lines[index];
    char *line = *destination;
    if (line != NULL) {
        scroll_win_chat_log_heap->heap_free(line);
        *destination = NULL;
        if (index < ARRAY_COUNT(chat_log_lines) - 1) {
            move_words(destination, &chat_log_lines[index + 1], (ARRAY_COUNT(chat_log_lines) - 1 - index) & 0x3FFFFFFF);
        }
        chat_log_lines[ARRAY_COUNT(chat_log_lines) - 1] = 0;
    }
}

s32 find_free_chat_log_slot() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(chat_log_lines); i++) {
        if (chat_log_lines[i] == 0) {
            return i;
        }
    }
    chat_log_remove_line(0);
    return ARRAY_COUNT(chat_log_lines) - 1;
}

// Grows or shrinks the window to a new height over 3 ticks.
void TWindowMessageLog::set_target_height(f32 height) {
    if (height != target_size[1]) {
        target_size[1] = height;
        tween_ticks = 3;
    }
}

void TWindowMessageLog::append_line(const char *shared_text_buffer) {
    TWindowMessage::append_line(shared_text_buffer, 0x502);
    update_scroll_position();
}

// Same body as advance_scroll; called with the opposite direction.
void TWindowMessageLog::add_pending_scroll(f32 v) {
    pending_scroll += v;
}

void TWindowMessageLog::advance_scroll(f32 v) {
    pending_scroll += v;
}

// Scrolls back to the newest line.
void TWindowMessageLog::reset_scroll() {
    target_scroll_y = 0.0f;
    scroll_offset[1] = 0.0f;
    pending_scroll = 0.0f;
}

void TWindowMessageLog::update_scroll_animation() {
    f32 pending;

    pending = this->pending_scroll;
    if (pending != 0.0f) {
        this->target_scroll_y += pending;
        this->scroll_offset[1] += this->pending_scroll;
        this->pending_scroll *= 0.0f;
        clamp_scroll_offset();
    }
}

void TWindowMessageLog::update_fade_offset() {
    f32 height_change;
    f32 old_height;

    old_height = this->frame_size[1];
    update_fade();
    height_change = this->frame_size[1] - old_height;
    if (height_change != 0.0f) {
        this->target_scroll_y -= height_change;
        this->scroll_offset[1] -= height_change;
        clamp_scroll_offset();
    }
}

void TWindowMessageLog::update_scroll_position() {
    NJS_POINT2 extent;
    TWindowItemString *first_entry;
    TWindowItemString *last_entry;
    s32 first_line = this->next_line;
    s32 last_line = first_line - 1;
    if (last_line < 0) {
        last_line = this->line_count - 1;
    }
    first_entry = static_cast<TWindowItemString *>(this->get_array_entry(first_line));
    last_entry = static_cast<TWindowItemString *>(this->get_array_entry(last_line));
    extent.x = (this->frame_size[0] - 4.0f) - 9.0f;
    extent.y = (last_entry->y + last_entry->height) - first_entry->y;
    scroll_bar->set_extent(&extent);
    this->clamp_scroll_offset();
}

void TWindowMessageLog::clamp_scroll_offset() {
    NJS_POINT2 range;
    range.x = 0.0f;
    range.y = this->frame_size[1] - 20.0f;
    if (scroll_bar->clamp_offset(scroll_offset, &range) != 0) {
        this->target_scroll_y = this->scroll_offset[1];
    }
}

char *TWindowMessageLog::get_active_photon_object(u16 id) {
    TObjPlayer *entity;
    char *name;

    entity = (TObjPlayer *)find_entity_by_id(id);
    if (entity == NULL) {
        return 0;
    }
    if (!entity->is_remotely_controlled() && !entity->is_locally_controlled()) {
        return 0;
    }
    name = entity->appearance.name;
    if (name == 0) {
        name = 0;
    }
    return name;
}

void TWindowMessageLog::load_chat_history() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(chat_log_lines); i++) {
        if (chat_log_lines[i] != 0) {
            append_line(chat_log_lines[i]);
        }
    }
    complete_reveal();
    this->clamp_scroll_offset();
}

void free_chat_last_line() {
    if (chat_last_line_buffer != NULL) {
        scroll_win_chat_log_heap->heap_free(chat_last_line_buffer);
        chat_last_line_buffer = NULL;
    }
}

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

#ifndef ASK_ASKDICFILE_H
#define ASK_ASKDICFILE_H

#include "types.h"

struct AskEntryNode;
#include <ask/AskText.h>

extern "C" {
s32 render_input_entries_text(s32 start, s32 count, u16 *buf, s32 flag);
}
void reset_text_input_state(s32 mode);
void copy_input_entry_text(u8 *dst, s32 start, s32 count, s32 mode);
s32 compose_kana_jis_code(u8 ch, s32 jis);
extern "C" {
u16 single_byte_to_kana_jis_code(u16 ch);
}
s32 get_slot_entry_info(u32 id, s32 *file_offset, s32 *cached_id, s32 *value);
s32 read_name_index_table(void);
s32 write_ask_header(void);
s32 close_ask_dictionary(void);
s32 aram_write_stub(s32 handle, const void *src, s32 size);
void mark_name_cache_dirty(void);
void save_name_cache(void);
s32 get_slot_entry_length(s32 slot_index);
void reset_slot_range(s32 begin, s32 end, s32 mode);
void build_cursor_candidates(void);
void build_best_candidate(s32 pos, s32 x);
extern "C" {
void set_ask_text_run_attr(u16 *run, s32 count, s32 attr);
}
s32 ask_char_is_closing_mark(u8 ch);
s32 ask_char_is_letter(u8 ch);
s32 ask_char_is_digit(u8 ch);
s32 ask_char_is_alnum(u8 ch);
s32 format_number_current_mode(const u8 *input, s32 length, AskTextRecord *output);
s32 release_slot_entry(u32 index);
s32 find_best_slot_entry(s32 id, u8 key, u8 sub_key, AskTextRecord *dst);
s32 save_and_close_ask_dictionary(void);
s32 open_ask_dictionary(s8 *name);
extern "C" {
s32 aram_seek(s32 handle, s32 offset, s32 whence);
}
extern "C" {
s32 aram_open(const char *name, s32 mode);
}

struct IsValidItemForSlotRow { s16 single; s16 pair; };

#endif

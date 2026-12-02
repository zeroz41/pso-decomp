#include <ask/AskWorkspace.h>

// The query workspace and the slots are consecutive in the retail buffer
// pool. The twelve-byte display prefix immediately precedes text scratch.
AskWorkspace conversion_workspace;
AskSlot ask_slot_chain_table[80];
AskDisplayPrefix ask_display_prefix;
AskTextBuffer ask_text_buffer;

// The same TU's .sbss run (a 4-byte pad follows before the next TU's run).
s32 ask_tokens_only;
s32 lbl_805D7884;
s32 ask_convert_mode;

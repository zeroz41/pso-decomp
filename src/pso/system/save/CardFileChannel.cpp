#include "types.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"
#include "pso/system/save/CardFileChannel.h"

s32 card_file_search_channels[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };

s32 find_card_file_channel(const char *name) {
    s32 *p = card_file_search_channels;
    s32 i;
    for (i = 0; i < 2; i++, p++) {
        switch (TAdPlayerLoadGC::find_card_file(*p, name)) {
        case MEMCARD_RESULT_OK:
            return *p;
        case MEMCARD_RESULT_BUSY:
            return -2;
        }
    }
    return -1;
}

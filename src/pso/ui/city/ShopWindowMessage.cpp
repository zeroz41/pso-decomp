#include "types.h"
#include "pso/ui/city/TShopWindowBase.h"

int TShopWindowBase::is_message_ready() {
    return 1;
}

void TShopWindowBase::display_guild_message(s32 index, s32 flags) {}

void TShopWindowBase::display_message(const char *text, s32 flags) {}

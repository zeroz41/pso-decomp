#include "pso/system/TextGroup.h"
#include "pso/ui/window/TWindowMeseta.h"
#include "types.h"
#include "pso/ui/window/MesetaWindowCreate.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/WindowLayout.h"

TWindowMeseta *create_meseta_window(s32 client) {
    return new TWindowMeseta(get_window_layout_position(40), client,
                             TWindowSubStatusDisp::get_message_10(TEXT_MENU_MONEY));
}

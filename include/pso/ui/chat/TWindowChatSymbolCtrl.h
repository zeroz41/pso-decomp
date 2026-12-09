#ifndef PSO_UI_CHAT_TWINDOWCHATSYMBOLCTRL_H
#define PSO_UI_CHAT_TWINDOWCHATSYMBOLCTRL_H
#include "types.h"
#include "pso/system/task/TObject.h"

struct TWindowChatSymbol;
struct TWindowSubComCardList;

class TWindowChatSymbolCtrl : public TObject {
public:
    TWindowChatSymbolCtrl(TObject *parent);
    virtual ~TWindowChatSymbolCtrl();
    virtual void render();
    virtual void run_task();
    int get_selected_index();
    int is_decided();
    int is_cancelled();
    TWindowSubComCardList *preset_list; // the 12 symbol chat presets (inferred)
    TWindowChatSymbol *chat_symbol;     // the symbol chat editor it opens (inferred)
};

LAYOUT_ASSERT(TWindowChatSymbolCtrl_size, sizeof(TWindowChatSymbolCtrl) == 0x24);

#endif

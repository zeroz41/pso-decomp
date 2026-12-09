#ifndef PSO_UI_WINDOW_TWINDOW_COM_CARD_FOLLOWER_H
#define PSO_UI_WINDOW_TWINDOW_COM_CARD_FOLLOWER_H
#include "types.h"
#include "pso/ui/window/TWindowBase.h"

#include "pso/system/NinjaTypes.h"
#include "pso/ui/window/WindowLayoutRecord.h"

// The follower window draws a single HUD sprite.
struct ComCardFollowerLayout {
    u32 cols;
    u32 rows;
    SpritePartLayoutRecord panel;
};

class TWindowComCardFollower : public TWindowBase {
public:
    TWindowComCardFollower(TWindowBase *parent, NJS_POINT2 *offset, s32 column, s32 mode, s32 client);
    virtual ~TWindowComCardFollower();
    void set_selected_index(s32 mode);
    void set_column(s32 column);
    virtual void render();
    virtual void run_task();
    TWindowBase *parent_window;
    NJS_POINT2 offset;
    s32 card_column;
    s32 help_mode;
};

LAYOUT_ASSERT(ComCardFollowerParentOffset, offsetof(TWindowComCardFollower, parent_window) == 0x60);
LAYOUT_ASSERT(ComCardFollowerPositionOffset, offsetof(TWindowComCardFollower, offset) == 0x64);
LAYOUT_ASSERT(ComCardFollowerModeOffset, offsetof(TWindowComCardFollower, help_mode) == 0x70);
LAYOUT_ASSERT(TWindowComCardFollower_size, sizeof(TWindowComCardFollower) == 0x74);

// The status effect icons a TWindowComCardFollower shows beside a status window (TWindowItemTexture::set_help_mode): the
// columns of com_card_help_panel_rect_table.
enum status_effect_icon_id {
    STATUS_EFFECT_ICON_CONFUSE = 0,       // ATTACK_KIND_CONFUSE
    STATUS_EFFECT_ICON_THUNDER = 1,       // ATTACK_KIND_THUNDER
    STATUS_EFFECT_ICON_ICE = 2,           // ATTACK_KIND_ICE
    STATUS_EFFECT_ICON_POISON = 3,        // ATTACK_KIND_POISON
    STATUS_EFFECT_ICON_PARALYSIS = 4,     // ATTACK_KIND_PARALYSIS
    STATUS_EFFECT_ICON_SLOW = 5,          // ATTACK_KIND_SLOW
    STATUS_EFFECT_ICON_SHIFTA = 6,        // ATTACK_KIND_SHIFTA
    STATUS_EFFECT_ICON_JELLEN = 7,        // ATTACK_KIND_JELLEN
    STATUS_EFFECT_ICON_DEBAND = 8,        // ATTACK_KIND_DEBAND
    STATUS_EFFECT_ICON_ZALURE = 9,        // ATTACK_KIND_ZALURE
    STATUS_EFFECT_ICON_CHAIN_FIRST = 10,  // first in a photon blast chain (get_chain_help_mode)
    STATUS_EFFECT_ICON_CHAIN_SECOND = 11, // second in the chain
    STATUS_EFFECT_ICON_CHAIN_THIRD = 12,  // third in the chain
    STATUS_EFFECT_ICON_CHAIN_FOURTH = 13, // fourth in the chain
    STATUS_EFFECT_ICON_NONE = 14,         // no icon: the sprite is hidden
};

// The status icon a TObjAction status effect type (an attack_kind) is shown with.
status_effect_icon_id get_status_effect_icon_index(u32 effect_type);

// The status icon of the player's place in a photon blast chain.
s32 get_chain_help_mode(s32 chain_slot);

// Defined in TWindowComCardFollower.cpp.
void request_active_window_close(void);

#endif

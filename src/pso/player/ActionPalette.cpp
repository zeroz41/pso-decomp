#include "types.h"
#include "pso/player/TPlyDispConfig.h"
#include "pso/player/TObjPlayer.h"
#include "pso/technique/TechniqueId.h"
#include "pso/ui/hud/TLockOnCursor.h"
#include "pso/ui/window/ActionPaletteTag.h"
#include "pso/ui/hud/TMainCursor.h"
#include "pso/system/byteswap.h"
#include "pso/object/warp/TObjWarpBossMulti.h"
#include "pso/player/TPlyDispData.h"
#include "pso/player/TObjEndingPlayer.h"
#include "pso/map/FloorArea.h"
#include "pso/item/TItemData.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/technique/TTecCtrl.h"
#include "pso/player/TPlyItem.h"
#include "pso/weapon/WeaponSpecialSelection.h"
#include "pso/object/base/TObjBase.h"
#include "pso/technique/TechniqueParams.h"
#include "pso/network/client_id.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/hud/LockOnPaletteOverride.h"
#include "pso/item/TItemIdCounters.h"
#include "pso/system/GameModeQueries.h"
#include "ArrayCount.h"
#include "pso/item/ItemType.h"
#include "pso/object/base/ActorStatusFlags.h"
#include "pso/player/TPlyCharData.h"

s32 LockOnPaletteOverride::is_active() {
    return active;
}

void gc_tag::bswap_disp_config_field() {
    bswap_16((u16 *)&tag2);
}

gc_tag *ActionPalette::get_current_row() {
    if (bank == 0) {
        return m_tags;
    }
    return m_tags1;
}

s32 ActionPalette::get_bank() {
    return bank;
}

s32 gc_tag::can_use_palette_action_for_entry(TObjPlayer *player) {
    return player->can_use_palette_action(tag0, tag1);
}

s32 TObjPlayer::can_use_palette_action(u8 kind, u8 arg) {
    TItemData item;
    TItem *w;
    switch (kind) {
    case ACTION_PALETTE_MODE_NONE:
        return 0;
    case ACTION_PALETTE_MODE_INTERACT:
        return 1;
    case ACTION_PALETTE_MODE_ATTACK:
        if (arg == PLAYER_ATTACK_KIND_SPECIAL) {
            w = get_equipped_weapon();
            if (w != NULL) {
                if (!weapon_has_extra_attack((TItemWeapon *)w)) {
                    return 0;
                }
            } else {
                return 0;
            }
        }
        if (is_controls_locked()) {
            return 1;
        }
        break;
    case ACTION_PALETTE_MODE_TECHNIQUE:
        if (validate_and_clear_slot(&technique_state, arg) != 0) {
            return 0;
        }
        if (is_controls_locked()) {
            return 1;
        }
        break;
    case ACTION_PALETTE_MODE_ITEM:
        item.init();
        item.data1.data_u8[0] = ITEM_TYPE_TOOL;
        switch (arg) {
        case ACTION_PALETTE_ITEM_MONOMATE:
            item.data1.data_u8[1] = TOOL_GROUP_MATE;
            item.data1.data_u8[2] = 0;
            break;
        case ACTION_PALETTE_ITEM_DIMATE:
            item.data1.data_u8[1] = TOOL_GROUP_MATE;
            item.data1.data_u8[2] = 1;
            break;
        case ACTION_PALETTE_ITEM_TRIMATE:
            item.data1.data_u8[1] = TOOL_GROUP_MATE;
            item.data1.data_u8[2] = 2;
            break;
        case ACTION_PALETTE_ITEM_MONOFLUID:
            if (is_android()) {
                return 0;
            }
            item.data1.data_u8[1] = TOOL_GROUP_FLUID;
            item.data1.data_u8[2] = 0;
            break;
        case ACTION_PALETTE_ITEM_DIFLUID:
            if (is_android()) {
                return 0;
            }
            item.data1.data_u8[1] = TOOL_GROUP_FLUID;
            item.data1.data_u8[2] = 1;
            break;
        case ACTION_PALETTE_ITEM_TRIFLUID:
            if (is_android()) {
                return 0;
            }
            item.data1.data_u8[1] = TOOL_GROUP_FLUID;
            item.data1.data_u8[2] = 2;
            break;
        case ACTION_PALETTE_ITEM_ANTIDOTE:
            if (is_android()) {
                return 0;
            }
            item.data1.data_u8[1] = TOOL_GROUP_STATUS_CURE;
            item.data1.data_u8[2] = 0;
            break;
        case ACTION_PALETTE_ITEM_ANTIPARALYSIS:
            if (is_android()) {
                return 0;
            }
            item.data1.data_u8[1] = TOOL_GROUP_STATUS_CURE;
            item.data1.data_u8[2] = 1;
            break;
        case ACTION_PALETTE_ITEM_SOL_ATOMIZER:
            item.data1.data_u8[1] = TOOL_GROUP_SOL_ATOMIZER;
            break;
        case ACTION_PALETTE_ITEM_MOON_ATOMIZER:
            item.data1.data_u8[1] = TOOL_GROUP_MOON_ATOMIZER;
            break;
        case ACTION_PALETTE_ITEM_STAR_ATOMIZER:
            item.data1.data_u8[1] = TOOL_GROUP_STAR_ATOMIZER;
            break;
        case ACTION_PALETTE_ITEM_TELEPIPE:
            item.data1.data_u8[1] = TOOL_GROUP_TELEPIPE;
            break;
        case ACTION_PALETTE_ITEM_TRAP_VISION:
            if (is_android()) {
                return 0;
            }
            item.data1.data_u8[1] = TOOL_GROUP_TRAP_VISION;
            break;
        }
        if (arg < 13 || arg > 16) {
            if (inventory_objects->set_mode_and_refresh_object(&item) == 0) {
                return 0;
            }
        } else {
            if (is_boss_area()) {
                return 0;
            }
            switch (arg) {
            case 13:
                if (is_trap_stock_empty(TRAP_KIND_FIRE)) {
                    return 0;
                }
                if (!TWindowCtrl::is_client_countdown_done(get_entity_id())) {
                    return 0;
                }
                break;
            case 14:
                if (is_trap_stock_empty(TRAP_KIND_FREEZE)) {
                    return 0;
                }
                if (!TWindowCtrl::is_client_countdown_done(get_entity_id())) {
                    return 0;
                }
                break;
            case 15:
                if (is_trap_stock_empty(TRAP_KIND_SLOW)) {
                    return 0;
                }
                if (!TWindowCtrl::is_client_countdown_done(get_entity_id())) {
                    return 0;
                }
                break;
            case 16:
                if (is_trap_stock_empty(TRAP_KIND_CONFUSE)) {
                    return 0;
                }
                if (!TWindowCtrl::is_client_countdown_done(get_entity_id())) {
                    return 0;
                }
                break;
            }
        }
        if (is_controls_locked()) {
            return 1;
        }
        break;
    case ACTION_PALETTE_MODE_PHOTON_BLAST:
        if ((s8)photon_blast_gauge.get_blast_level(arg) == (s8)get_empty_action_entry()) {
            return 0;
        }
        break;
    case ACTION_PALETTE_MODE_CURSOR_ACTION:
        return 1;
    }
    return is_palette_entry_displayable(kind, arg) ? 1 : 0;
}

s32 TObjPlayer::is_palette_entry_displayable(u8 kind, u8 sub) {
    s32 tec;

    switch (kind) {
    case ACTION_PALETTE_MODE_NONE:
        return 0;
    case ACTION_PALETTE_MODE_INTERACT:
        return 1;
    case ACTION_PALETTE_MODE_ATTACK:
        if (test_actor_flags(ACTOR_STATUS_PARALYSIS | ACTOR_STATUS_SHOCK | ACTOR_FLAG_ACTIONS_DISABLED) ||
            !is_current_area_item_enabled() || get_camera_field() == 0) {
            return 0;
        }
        if (sub == 2) {
            TItem *weapon = get_equipped_weapon();
            if (weapon != NULL) {
                if (!weapon_has_extra_attack((TItemWeapon *)weapon)) {
                    return 0;
                }
            } else {
                return 0;
            }
        }
        return 1;
    case ACTION_PALETTE_MODE_TECHNIQUE:
        if (technique_state.are_techniques_disabled() ||
            test_actor_flags(ACTOR_STATUS_PARALYSIS | ACTOR_STATUS_SHOCK | ACTOR_FLAG_ACTIONS_DISABLED) ||
            get_camera_field() == 0) {
            return 0;
        }
        if (tp - calc_technique_parameters(tec = sub, technique_state.get_cast_technique_level(sub), get_entity_id())
                     ->tp_cost <
            0) {
            return 0;
        }
        switch (tec) {
        case TECHNIQUE_REVERSER:
            if (get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE) {
                return 0;
            }
            break;
        case TECHNIQUE_RYUKER:
            if (!is_warp_enabled()) {
                return 0;
            }
            if (is_technique_ready() || get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE) {
                return 0;
            }
            break;
        }
        return 1;
    case ACTION_PALETTE_MODE_ITEM:
        if (get_camera_field() == 0) {
            return 0;
        }
        switch (sub) {
        case ACTION_PALETTE_ITEM_MOON_ATOMIZER:
            if (get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE) {
                return 0;
            }
            break;
        case ACTION_PALETTE_ITEM_STAR_ATOMIZER:
            break;
        case ACTION_PALETTE_ITEM_TELEPIPE:
            if (!is_warp_enabled()) {
                return 0;
            }
            if (is_technique_ready()) {
                return 0;
            }
            break;
        }
        return 1;
    case ACTION_PALETTE_MODE_PHOTON_BLAST:
        if (!photon_blast_gauge.has_ready_flag() ||
            test_actor_flags(ACTOR_STATUS_PARALYSIS | ACTOR_STATUS_SHOCK | ACTOR_FLAG_ACTIONS_DISABLED) ||
            get_camera_field() == 0) {
            return 0;
        }
        return 1;
    case ACTION_PALETTE_MODE_CURSOR_ACTION:
        return 1;
    }
    return 0;
}

void ActionPalette::init() {
    s32 i = 0;
    bank = 0;
    do {
        m_tags[i].init();
        m_tags1[i].init();
        i++;
    } while (i < ARRAY_COUNT(m_tags));
}

void ActionPalette::bswap() {
    s32 i;

    bswap_32((u32 *)&bank);
    for (i = 0; i < ARRAY_COUNT(m_tags); i++) {
        m_tags[i].bswap_disp_config_field();
        m_tags1[i].bswap_disp_config_field();
    }
}

void TObjPlayer::update_party_cursors(ActionPalette *palette, TObjPlayer *player) {
    s32 i;
    gc_tag *tag;

    i = 0;
    do {
        tag = &palette->get_current_row()[i];
        if (!player->is_palette_slot_enabled(i)) {
            tag->set_action_channel_inactive();
        } else if (tag->can_use_palette_action_for_entry(player) != 0) {
            tag->set_action_channel_active();
        } else {
            tag->set_action_channel_inactive();
        }
        i += 1;
    } while (i < ACTION_PALETTE_SLOT_COUNT);
}

int ActionPalette::is_bank_empty(s32 bank) {
    s32 i;
    gc_tag *tag;
    if (bank == 0) {
        tag = m_tags;
    } else {
        tag = m_tags1;
    }
    for (i = 0; i < ARRAY_COUNT(m_tags1); i++, tag++) {
        if (tag->get_action_palette_tag_mode() != ACTION_PALETTE_MODE_NONE) {
            return 0;
        }
    }
    return 1;
}

s32 ActionPalette::find_action_slot(TObjPlayer *player, s16 mode, s32 tag_slot, s32 row) {
    LockOnPaletteOverride *forced;
    s32 slot;
    gc_tag *tag;

    if (player != NULL && player->lock_on_cursor != NULL) {
        forced = &player->lock_on_cursor->palette_override;
        if (forced->is_active()) {
            if (forced->get_action_palette_tag_mode() == ACTION_PALETTE_MODE_INTERACT) {
                if (mode == forced->get_action_palette_tag_mode()) {
                    return ACTION_PALETTE_SLOT_TARGET;
                }
            } else if (forced->matches_action_palette_tag(mode, tag_slot)) {
                return ACTION_PALETTE_SLOT_TARGET;
            }
        }
    }
    tag = get_row(row);
    slot = 0;
    do {
        if (tag->get_action_palette_tag_mode() == ACTION_PALETTE_MODE_INTERACT) {
            if (mode == tag->get_action_palette_tag_mode()) {
                return slot;
            }
        } else if (tag->matches_action_palette_tag(mode, tag_slot)) {
            return slot;
        }
        slot++;
        tag++;
    } while (slot < ACTION_PALETTE_SLOT_COUNT);
    return -1;
}

s32 ActionPalette::find_action_slot_for_target(TObjPlayer *player, s16 mode, s32 tag_slot) {
    return find_action_slot(player, mode, tag_slot, get_bank());
}

void assign_photon_blast_palette_slot(TPlyDispConfig *palettes, s32 slot) {
    s32 ids[3] = { ACTION_PALETTE_SLOT_A, ACTION_PALETTE_SLOT_X, ACTION_PALETTE_SLOT_B };
    s32 id;
    s32 i;
    for (i = 0; i < ARRAY_COUNT(ids); i++) {
        id = ids[i];
        if (palettes->m_secondary_palette.get_tag_mode(1, id) == ACTION_PALETTE_MODE_NONE) {
            palettes->m_secondary_palette.set_tag(1, id, ACTION_PALETTE_MODE_PHOTON_BLAST, slot);
            return;
        }
    }
}

void assign_default_photon_blast_palette_slots(TPlyDispConfig *palettes) {
    s32 tbl[3] = { ACTION_PALETTE_SLOT_A, ACTION_PALETTE_SLOT_B, ACTION_PALETTE_SLOT_X };
    s32 i = 0;
    do {
        palettes->m_secondary_palette.set_tag_mode(1, tbl[i], ACTION_PALETTE_MODE_NONE);
        i++;
    } while (i < ARRAY_COUNT(tbl));
}
